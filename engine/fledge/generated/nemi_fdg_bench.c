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
typedef struct S_game_data__Out S_game_data__Out;
typedef struct S_game_data_ShortRow S_game_data_ShortRow;
typedef struct S_game_data__Writer S_game_data__Writer;
typedef struct S_game_data__Listing S_game_data__Listing;
typedef struct S_real_Float S_real_Float;
typedef struct S_bench_recipe__Check S_bench_recipe__Check;
typedef struct S_bench_stats_BenchFrame S_bench_stats_BenchFrame;
typedef struct S_bench_stats_BenchRun S_bench_stats_BenchRun;
typedef struct S_bench_stats__Row S_bench_stats__Row;
typedef struct S_city_CityTold S_city_CityTold;
typedef struct S_json_Reader S_json_Reader;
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
typedef struct S_places__Split S_places__Split;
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
struct S_game_data_ShortRow { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data_ShortRow) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_ShortRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_ShortRow, f1) == 4, "layout");
_Static_assert(sizeof(struct S_game_data_ShortRow) == 8, "layout");
#endif
struct S_real_Float { double f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Float) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Float, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Float) == 8, "layout");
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
struct S_places__Split { uint64_t f0; int32_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_places__Split) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_places__Split, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_places__Split, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_places__Split, f2) == 12, "layout");
_Static_assert(sizeof(struct S_places__Split) == 16, "layout");
#endif
typedef struct { int32_t tag; uint64_t v0_0; } E_3b611457;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_3b611457) == 16, "layout");
_Static_assert(__builtin_offsetof(E_3b611457, v0_0) == 8, "layout");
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
struct S_game_data__Out { tn_arr * f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data__Out) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Out, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Out, f1) == 8, "layout");
#endif
struct S_game_data__Writer { S_game_data__Out * f0; tn_arr * f1; tn_arr * f2; int32_t f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data__Writer) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Writer, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Writer, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Writer, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Writer, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Writer, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Writer, f5) == 32, "layout");
#endif
struct S_game_data__Listing { tn_arr * f0; tn_arr * f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data__Listing) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Listing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Listing, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Listing, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Listing, f3) == 20, "layout");
#endif
struct S_bench_recipe__Check { tn_arr * f0; tn_str * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_recipe__Check) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_recipe__Check, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_recipe__Check, f1) == 8, "layout");
struct S_bench_stats_BenchFrame { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; int64_t f5; int64_t f6; double f7; double f8; double f9; tn_str * f11; uint8_t f10; };
_Static_assert((sizeof(struct S_bench_stats_BenchFrame) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f11) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchFrame, f10) == 88, "layout");
#else
struct S_bench_stats_BenchFrame { int64_t f5; int64_t f6; double f7; double f8; double f9; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_str * f11; uint8_t f10; };
#endif
struct S_bench_stats_BenchRun { double f0; double f1; double f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_stats_BenchRun) + 7) / 8 == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats_BenchRun, f12) == 96, "layout");
struct S_bench_stats__Row { tn_str * f0; double f1; double f2; };
_Static_assert((sizeof(struct S_bench_stats__Row) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats__Row, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats__Row, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_stats__Row, f2) == 16, "layout");
struct S_json_Reader { tn_str * f0; tn_str * f3; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; int32_t f1; int32_t f2; int32_t f4; uint8_t f5; };
_Static_assert((sizeof(struct S_json_Reader) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f6) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f7) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f9) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f1) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f2) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f4) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f5) == 68, "layout");
struct S_json_tree_Tree { tn_str * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_json_tree_Tree) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f0) == 24, "layout");
struct S_0globals { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; tn_map * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; S_city_CityTold f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f52; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; S_replica_layout_ReplicaValue f77; S_replica_server_ReplicaThing f78; S_replica_host_ReplicaMore f79; S_replica_server_ReplicaTrack f80; S_replica_host_ReplicaPeerCounts f81; S_replica_server_ReplicaPick f83; S_replica_server_ReplicaEvent f85; S_replica_layout_ReplicaValue f86; tn_arr * f87; tn_arr * f88; tn_arr * f89; S_sound_mixer_MixField f91; tn_arr * f92; tn_arr * f93; tn_arr * f94; tn_arr * f95; tn_arr * f96; tn_arr * f97; tn_arr * f98; tn_arr * f99; tn_arr * f100; tn_arr * f101; tn_arr * f102; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; tn_arr * f140; tn_arr * f141; double f145; double f146; double f147; double f148; double f149; tn_str * f151; tn_arr * f153; tn_arr * f154; tn_arr * f155; tn_arr * f156; tn_arr * f157; tn_arr * f158; tn_str * f159; double f160; tn_arr * f161; tn_arr * f162; tn_arr * f163; int64_t f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_arr * f170; tn_arr * f171; tn_arr * f172; tn_arr * f173; tn_arr * f176; S_trees_Spot f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; tn_arr * f185; tn_arr * f186; tn_arr * f187; tn_arr * f188; tn_arr * f189; S_real_Float f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_map * f198; tn_arr * f199; tn_arr * f200; tn_arr * f201; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_arr * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_map * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; int64_t f235; tn_u128 f237 TN_WIDE_MEMBER; tn_u128 f238 TN_WIDE_MEMBER; tn_arr * f239; tn_arr * f240; tn_arr * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; tn_arr * f253; tn_map * f254; tn_map * f255; tn_map * f256; tn_map * f257; tn_arr * f258; tn_arr * f259; S_replica_server_ReplicaSpot f82; S_replica_server_ReplicaRank f84; S_sound_space_SoundGrid f90; int32_t f129; int32_t f142; int32_t f143; int32_t f144; int32_t f150; int32_t f152; int32_t f174; int32_t f175; int32_t f236; float f260; };
_Static_assert((sizeof(struct S_0globals) + 7) / 8 == 308, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f43) == 360, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f44) == 368, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f45) == 376, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f46) == 384, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f47) == 392, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f48) == 400, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f49) == 408, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f50) == 416, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f51) == 424, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f52) == 432, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f78) == 664, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f79) == 712, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f80) == 752, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f81) == 808, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f83) == 856, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f85) == 896, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f86) == 912, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f87) == 944, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f88) == 952, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f89) == 960, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f91) == 968, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f92) == 1048, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f93) == 1056, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f94) == 1064, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f95) == 1072, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f96) == 1080, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f97) == 1088, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f98) == 1096, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f99) == 1104, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f100) == 1112, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f101) == 1120, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f102) == 1128, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f130) == 1344, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f131) == 1352, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f132) == 1360, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f133) == 1368, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f134) == 1376, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f135) == 1384, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f136) == 1392, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f137) == 1400, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f138) == 1408, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f139) == 1416, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f140) == 1424, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f141) == 1432, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f145) == 1440, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f146) == 1448, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f147) == 1456, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f148) == 1464, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f149) == 1472, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f151) == 1480, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f153) == 1488, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f154) == 1496, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f155) == 1504, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f156) == 1512, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f157) == 1520, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f158) == 1528, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f159) == 1536, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f160) == 1544, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f161) == 1552, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f162) == 1560, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f163) == 1568, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f176) == 1656, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f177) == 1664, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f178) == 1688, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f179) == 1696, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f180) == 1704, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f181) == 1712, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f182) == 1720, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f183) == 1728, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f184) == 1736, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f185) == 1744, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f186) == 1752, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f187) == 1760, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f188) == 1768, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f237) == 2152, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f238) == 2168, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f239) == 2184, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f240) == 2192, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f241) == 2200, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f242) == 2208, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f243) == 2216, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f244) == 2224, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f245) == 2232, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f246) == 2240, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f247) == 2248, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f248) == 2256, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f249) == 2264, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f250) == 2272, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f251) == 2280, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f252) == 2288, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f253) == 2296, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f254) == 2304, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f255) == 2312, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f256) == 2320, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f257) == 2328, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f258) == 2336, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f259) == 2344, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f82) == 2352, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f84) == 2384, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f90) == 2396, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f129) == 2424, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f142) == 2428, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f143) == 2432, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f144) == 2436, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f150) == 2440, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f152) == 2444, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f174) == 2448, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f175) == 2452, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f236) == 2456, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f260) == 2460, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_20;
_Static_assert((sizeof(V_93a359bc_20) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_20, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_21;
_Static_assert((sizeof(V_93a359bc_21) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_21, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_14;
_Static_assert((sizeof(V_caa9cd69_14) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_14, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_23;
_Static_assert((sizeof(V_93a359bc_23) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_23, f0) == 8, "layout");
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_d67427f5;
_Static_assert((sizeof(V_d67427f5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_d67427f5, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_49;
_Static_assert((sizeof(V_93a359bc_49) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_49, f0) == 8, "layout");
typedef struct { int32_t tag; S_game_data_Node * f0; } V_f198052d;
_Static_assert((sizeof(V_f198052d) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_f198052d, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_73;
_Static_assert((sizeof(V_93a359bc_73) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_73, f0) == 8, "layout");
#else
struct S_bench_stats__Row { double f1; double f2; tn_str * f0; };
struct S_json_Reader { tn_str * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; uint8_t f5; };
struct S_json_tree_Tree { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
struct S_0globals { S_city_CityTold f42; S_replica_layout_ReplicaValue f77; S_replica_server_ReplicaThing f78; S_replica_host_ReplicaMore f79; S_replica_server_ReplicaTrack f80; S_replica_host_ReplicaPeerCounts f81; S_replica_server_ReplicaPick f83; S_replica_server_ReplicaEvent f85; S_replica_layout_ReplicaValue f86; S_sound_mixer_MixField f91; double f145; double f146; double f147; double f148; double f149; double f160; int64_t f164; S_trees_Spot f177; S_real_Float f190; int64_t f235; tn_u128 f237 TN_WIDE_MEMBER; tn_u128 f238 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; tn_map * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f52; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; S_replica_server_ReplicaSpot f82; S_replica_server_ReplicaRank f84; tn_arr * f87; tn_arr * f88; tn_arr * f89; S_sound_space_SoundGrid f90; tn_arr * f92; tn_arr * f93; tn_arr * f94; tn_arr * f95; tn_arr * f96; tn_arr * f97; tn_arr * f98; tn_arr * f99; tn_arr * f100; tn_arr * f101; tn_arr * f102; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; int32_t f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; tn_arr * f140; tn_arr * f141; int32_t f142; int32_t f143; int32_t f144; int32_t f150; tn_str * f151; int32_t f152; tn_arr * f153; tn_arr * f154; tn_arr * f155; tn_arr * f156; tn_arr * f157; tn_arr * f158; tn_str * f159; tn_arr * f161; tn_arr * f162; tn_arr * f163; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_arr * f170; tn_arr * f171; tn_arr * f172; tn_arr * f173; int32_t f174; int32_t f175; tn_arr * f176; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; tn_arr * f185; tn_arr * f186; tn_arr * f187; tn_arr * f188; tn_arr * f189; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_map * f198; tn_arr * f199; tn_arr * f200; tn_arr * f201; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_arr * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_map * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; int32_t f236; tn_arr * f239; tn_arr * f240; tn_arr * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; tn_arr * f253; tn_map * f254; tn_map * f255; tn_map * f256; tn_map * f257; tn_arr * f258; tn_arr * f259; float f260; };
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_20;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_21;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_14;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_23;
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_929f09d7;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_49;
typedef struct { int32_t tag; S_game_data_Node * f0; } V_f8039ef8;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_73;
#endif
#define x_fdg_json_plain fdg_json_plain
#define x_fdg_json_same fdg_json_same
#define x_fdg_json_slot fdg_json_slot
#define x_fdg_json_closing fdg_json_closing
#define x_fdg_json_unescape fdg_json_unescape
static tn_arr * f_bench_recipe_check(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static tn_str * f_bench_recipe_page(void);
static inline uint8_t f_bench_pose_name(tn_str * v0);
static tn_enum * f_bench_start(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static tn_enum * f_bench_start_numbers(tn_str * v0);
static inline uint64_t f_bench_hash(uint64_t v0, tn_arr * v1);
static inline uint64_t f_bench_hash_start(void);
static inline uint64_t f_bench_hash_end(uint64_t v0, uint64_t v1);
static inline int32_t f_bench_inputs_known(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static tn_str * f_bench_inputs_text(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static tn_arr * f_bench_inputs_changed(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static tn_enum * f_bench_light_recipe(tn_str * v0);
static inline int32_t f_bench_bar(double v0);
static tn_arr * f_bench_merged(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static S_bench_stats_BenchFrame * f__frame_bench(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5, int64_t v6, double v7, double v8, double v9, uint8_t v10, tn_str * v11);
static tn_str * f_bench_trace_line(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3, double v4, double v5, double v6, uint8_t v7, tn_str * v8);
static tn_arr * f_bench_slow(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5, double v6, double v7, double v8, uint8_t v9);
static tn_str * f_bench_report(double v0, double v1, double v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12);
static void f_bench_card_shares(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static tn_str * f_bench_card_line(int64_t v0, double v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static tn_str * f_bench_card_report(int64_t v0, int64_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static tn_arr * f_bench_walk_lines(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, uint8_t v7, int32_t v8);
static S_game_data_Node * f__plain_game_data(int32_t v0, tn_str * v1);
static S_game_data_Node * f_nothing_game_data(void);
static S_game_data_Node * f_text_of_game_data(tn_str * v0);
static S_game_data_Node * f_new_list(void);
static S_game_data_Node * f_new_object(void);
static inline int32_t f_place_game_data(S_game_data_Node * v0, tn_str * v1);
static inline uint8_t f_has_name_game_data(S_game_data_Node * v0, tn_str * v1);
static S_game_data_Node * f_member(S_game_data_Node * v0, tn_str * v1);
static tn_str * f_text_in(S_game_data_Node * v0, tn_str * v1, tn_str * v2);
static void f_put_game_data(S_game_data_Node * v0, tn_str * v1, S_game_data_Node * v2);
static S_game_data_Node * f_without_game_data(S_game_data_Node * v0, tn_str * v1);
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
static tn_enum * f_parse_game_data(tn_str * v0);
static void f__say_game_data(S_game_data__Out * v0, tn_str * v1);
static void f__say_part(S_game_data__Out * v0, tn_arr * v1, int32_t v2, int32_t v3);
static void f__say_byte(S_game_data__Out * v0, int32_t v1);
static void f__escape(S_game_data__Out * v0, int32_t v1);
static inline uint8_t f__is_marked(int32_t v0);
static inline uint8_t f__copy_plain(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4);
static void f__quote(S_game_data__Out * v0, tn_arr * v1, int32_t v2, int32_t v3);
static tn_str * f__written_game_data(void * v0);
static void f__quote_all(S_game_data__Out * v0, tn_str * v1);
static void f__write_game_data(S_game_data__Out * v0, S_game_data_Node * v1);
static tn_str * f_write_game_data(S_game_data_Node * v0);
static void f__line_game_data(S_game_data__Writer * v0, int32_t v1);
static inline uint8_t f__one_line_list(S_game_data__Writer * v0, int32_t v1, int32_t v2);
static inline uint8_t f__one_line_object(S_game_data__Writer * v0, int32_t v1, int32_t v2);
static void f__dump_simple(S_game_data__Writer * v0, S_game_data_ShortRow v1);
static inline int32_t f__dump_numbers(S_game_data__Writer * v0, int32_t v1, uint8_t v2);
static void f__dump(S_game_data__Writer * v0, int32_t v1, uint8_t v2);
static inline int32_t f_dump(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static void f__list_row(S_game_data__Listing * v0, int32_t v1, int32_t v2);
static void f__list_text(S_game_data__Listing * v0, int32_t v1, tn_str * v2);
static void f__list_game_data(S_game_data__Listing * v0, S_game_data_Node * v1);
static tn_str * f_indented(S_game_data_Node * v0, int32_t v1);
static inline uint64_t f_more_bench_inputs(uint64_t v0, tn_arr * v1, int32_t v2);
static inline uint64_t f_finish_bench_inputs(uint64_t v0, uint64_t v1);
static tn_str * f__hex_bench_inputs(uint64_t v0);
static E_3b611457 f__from_hex(tn_str * v0);
static S_game_data_Node * f__open_bench_inputs(tn_str * v0);
static tn_str * f__size_bench_inputs(S_game_data_Node * v0);
static inline int32_t f_remembered(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static S_game_data_Node * f__number_bench_inputs(tn_str * v0);
static tn_str * f_listed_bench_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static tn_arr * f_changed_bench_inputs(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static S_game_data_Node * f__without_bench_inputs(S_game_data_Node * v0, tn_arr * v1);
static tn_enum * f_light_recipe(tn_str * v0);
static void f__error_bench_recipe(S_bench_recipe__Check * v0, tn_str * v1, tn_str * v2);
static void f__warn_bench_recipe(S_bench_recipe__Check * v0, tn_str * v1, tn_str * v2);
static inline int32_t f__low_bench_recipe(int32_t v0);
static inline int32_t f__apart_bench_recipe(tn_str * v0, tn_str * v1);
static inline uint8_t f__is_note(tn_str * v0);
static inline double f__number_bench_recipe(S_json_tree_Tree * v0, double v1);
static inline uint8_t f__finite_bench_recipe(S_json_tree_Tree * v0);
static inline uint8_t f__within_bench_recipe(S_json_tree_Tree * v0, double v1, double v2);
static inline uint8_t f__above_zero(S_json_tree_Tree * v0);
static inline uint8_t f__whole_within(S_json_tree_Tree * v0, double v1, double v2);
static inline uint8_t f__three_bench_recipe(S_json_tree_Tree * v0);
static inline uint8_t f__flag_bench_recipe(S_json_tree_Tree * v0, tn_str * v1, uint8_t v2);
static inline uint8_t f__is_kind_bench_recipe(tn_str * v0, S_json_tree_Tree * v1);
static inline uint8_t f__is_profile(tn_str * v0);
static void f__top_bench_recipe(S_bench_recipe__Check * v0, S_json_tree_Tree * v1);
static void f__walk_bench_recipe(S_bench_recipe__Check * v0, S_json_tree_Tree * v1);
static void f__lights_bench_recipe(S_bench_recipe__Check * v0, S_json_tree_Tree * v1);
static void f__bounce(S_bench_recipe__Check * v0, S_json_tree_Tree * v1, uint8_t v2);
static void f__beam_range(S_bench_recipe__Check * v0, S_json_tree_Tree * v1, tn_str * v2, double v3, double v4, uint8_t v5);
static void f__beams(S_bench_recipe__Check * v0, S_json_tree_Tree * v1);
static void f__effects_bench_recipe(S_bench_recipe__Check * v0, S_json_tree_Tree * v1, tn_arr * v2, tn_arr * v3);
static tn_arr * f_check_bench_recipe(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static tn_str * f_reference(void);
static inline int32_t f_bar_bench_stats(double v0);
static tn_str * f__bar_name(int32_t v0);
static inline double f__share_bench_stats(tn_arr * v0, double v1);
static tn_arr * f__sorted_bench_stats(tn_arr * v0);
static inline double f__mean_bench_stats(tn_arr * v0);
static S_game_data_Node * f__number_bench_stats(tn_str * v0);
static S_game_data_Node * f__ms_bench_stats(double v0);
static S_game_data_Node * f__truth_bench_stats(uint8_t v0);
static void f_merged_bench_stats(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static inline double f_streamed(tn_arr * v0, tn_arr * v1);
static tn_str * f_trace_line(S_bench_stats_BenchFrame * v0);
static tn_str * f_slow(S_bench_stats_BenchFrame * v0, tn_arr * v1);
static S_game_data_Node * f__bars(tn_arr * v0);
static tn_str * f_report_bench_stats(S_bench_stats_BenchRun * v0);
static void f_card_shares(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static tn_str * f_card_line(int64_t v0, double v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static S_game_data_Node * f__summary_bench_stats(tn_arr * v0, int64_t v1);
static tn_str * f_card_report(int64_t v0, int64_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static tn_arr * f__rows_bench_stats(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static void f__table_bench_stats(tn_arr * v0, tn_arr * v1, int32_t v2);
static tn_arr * f_walk_lines(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, uint8_t v7, int32_t v8);
static inline uint8_t f__is_letter_bench_walk(int32_t v0);
static inline uint8_t f_is_pose_name(tn_str * v0);
static inline uint8_t f__finite_bench_walk(double v0);
static tn_enum * f_start_bench_walk(tn_str * v0);
static tn_enum * f_start_at(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static S_json_Reader * f_reader_json(tn_str * v0);
static void f_space_json(S_json_Reader * v0);
static void f_done_json(S_json_Reader * v0);
static inline uint8_t f_take_json(S_json_Reader * v0, int32_t v1);
static inline uint8_t f_null_json(S_json_Reader * v0);
static inline uint8_t f_open_json(S_json_Reader * v0, int32_t v1);
static inline uint8_t f_next_item(S_json_Reader * v0);
static inline uint8_t f_next_key(S_json_Reader * v0);
static tn_str * f_string(S_json_Reader * v0);
static tn_str * f_utf8_json(int32_t v0);
static tn_str * f_number_text(S_json_Reader * v0);
static inline uint8_t f_bool_of(S_json_Reader * v0);
static S_json_tree_Tree * f_nothing_json_tree(void);
static S_json_tree_Tree * f_flag_json_tree(uint8_t v0);
static S_json_tree_Tree * f_text_json_tree(tn_str * v0);
static S_json_tree_Tree * f_literal_json_tree(tn_str * v0);
static S_json_tree_Tree * f_list_json_tree(tn_arr * v0);
static S_json_tree_Tree * f_object_json_tree(tn_arr * v0, tn_arr * v1);
static S_json_tree_Tree * f__value_json_tree(S_json_Reader * v0);
static tn_enum * f_read_json_tree(tn_str * v0);
static inline int32_t f_place_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static inline uint8_t f_has_name_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static S_json_tree_Tree * f_part_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static tn_str * f_text_of_json_tree(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2);
static inline uint8_t f_is_text_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static inline double f_number_of_json_tree(S_json_tree_Tree * v0);
static tn_str * f_places_json_tree(double v0, int32_t v1);
static tn_str * f__large_json_tree(double v0, int32_t v1);
static inline float f__within_post_cost(float v0, float v1, float v2);
static inline float f_lens_zoom(float v0);
static inline S_places__Split f__split_places(double v0, int32_t v1);
static tn_str * f__tail_places(int32_t v0, int32_t v1);
static tn_str * f_text_places(double v0, int32_t v1);
static tn_str * f_fixed_places(double v0, int32_t v1);
static tn_str * f_right(tn_str * v0, int32_t v1);
static tn_str * f_left_places(tn_str * v0, int32_t v1);
static tn_str * f__gap_places(int32_t v0);
static inline int64_t f_plain_core(tn_str * v0, int64_t v1, int64_t v2);
static inline uint8_t f_same_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_str * v4, int64_t v5);
static inline int64_t f_slot_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f_closing_core(tn_str * v0, int64_t v1, int64_t v2);
static tn_str * f_unescape_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static void f_fail(S_json_Reader * v0, tn_str * v1);
static void f_expected(S_json_Reader * v0, tn_str * v1);
static inline uint8_t f_close_core(S_json_Reader * v0);
static tn_str * f_known_core(S_json_Reader * v0, int32_t v1, int32_t v2);
static inline int32_t f_hex4(tn_str * v0, int32_t v1, int32_t v2);
static void f_write_lambda_game_data(void * v0, S_game_data__Out * v1);
static inline double f_card_shares_lambda(void * v0, int32_t v1);
struct c_mesh_reduce_223 { S_json_tree_Tree * * p_22; tn_u8 *o_22; };
static void w_mesh_reduce_210(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_223 *c = c_;
S_json_tree_Tree * * p_22 = c->p_22; tn_u8 *o_22 = c->o_22;
S_json_tree_Tree * v6;
for (int64_t i_22 = lo; i_22 < hi; i_22++) {
v6 = p_22[i_22];
uint8_t t_23 = f__within_bench_recipe(v6, (0.0), (1.0));
if ((!t_23)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_224 { S_json_tree_Tree * * p_24; tn_u8 *o_24; };
static void w_mesh_reduce_211(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_224 *c = c_;
S_json_tree_Tree * * p_24 = c->p_24; tn_u8 *o_24 = c->o_24;
S_json_tree_Tree * v4;
for (int64_t i_24 = lo; i_24 < hi; i_24++) {
v4 = p_24[i_24];
uint8_t t_25 = f__whole_within(v4, (1.0), (256.0));
if ((!t_25)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_225 { S_json_tree_Tree * * p_26; tn_u8 *o_26; };
static void w_mesh_reduce_212(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_225 *c = c_;
S_json_tree_Tree * * p_26 = c->p_26; tn_u8 *o_26 = c->o_26;
S_json_tree_Tree * v4;
for (int64_t i_26 = lo; i_26 < hi; i_26++) {
v4 = p_26[i_26];
double t_27 = f_number_of_json_tree(v4);
if (((uint8_t)tn_lt_f64(t_27, (0.0)))) { *acc = 1; return; }
}
}
struct c_mesh_reduce_226 { int32_t * p_28; double *o_28; S_bench_stats_BenchFrame * v0; };
static void w_mesh_reduce_213(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_226 *c = c_;
int32_t * p_28 = c->p_28; double *o_28 = c->o_28;
S_bench_stats_BenchFrame * v0 = c->v0;
int32_t v4;
for (int64_t i_28 = lo; i_28 < hi; i_28++) {
v4 = p_28[i_28];
tn_arr * t_29 = v0->f4;
int64_t t_30 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 2684354654, t_30, t_29->len);
double t_31 = ((double *)t_29->p)[t_30];
o_28[i_28] = (- t_31);
}
}
struct c_mesh_reduce_227 { int32_t * p_32; int32_t *o_32; };
static void w_mesh_reduce_214(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_227 *c = c_;
int32_t * p_32 = c->p_32; int32_t *o_32 = c->o_32;
int32_t v9;
for (int64_t i_32 = lo; i_32 < hi; i_32++) {
v9 = p_32[i_32];
o_32[i_32] = (v9 % 2);
}
}
struct c_mesh_reduce_228 { S_bench_stats__Row * * p_33; double *o_33; };
static void w_mesh_reduce_215(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_228 *c = c_;
S_bench_stats__Row * * p_33 = c->p_33; double *o_33 = c->o_33;
S_bench_stats__Row * v7;
for (int64_t i_33 = lo; i_33 < hi; i_33++) {
v7 = p_33[i_33];
double t_34 = v7->f1;
o_33[i_33] = (- t_34);
}
}
struct c_mesh_reduce_229 { double * p_35; tn_u8 *o_35; };
static void w_mesh_reduce_216(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_229 *c = c_;
double * p_35 = c->p_35; tn_u8 *o_35 = c->o_35;
double v9;
for (int64_t i_35 = lo; i_35 < hi; i_35++) {
v9 = p_35[i_35];
uint8_t t_36 = f__finite_bench_walk(v9);
if ((!t_36)) { *acc = 1; return; }
}
}
static tn_arr * f_bench_recipe_check(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
tn_arr * t_1 = f_check_bench_recipe(v0, v1, v2, v3, v4);
return t_1;
}
static tn_str * f_bench_recipe_page(void) {
tn_str * t_1 = f_reference();
return t_1;
}
static inline uint8_t f_bench_pose_name(tn_str * v0) {
uint8_t t_1 = f_is_pose_name(v0);
return t_1;
}
static tn_enum * f_bench_start(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_enum * t_1 = f_start_at(v0, v1, v2, v3);
return t_1;
}
static tn_enum * f_bench_start_numbers(tn_str * v0) {
tn_enum * t_1 = f_start_bench_walk(v0);
return t_1;
}
static inline uint64_t f_bench_hash(uint64_t v0, tn_arr * v1) {
int32_t t_1 = v1->len;
uint64_t t_2 = f_more_bench_inputs(v0, v1, t_1);
return t_2;
}
static inline uint64_t f_bench_hash_start(void) {
return UINT64_C(11400714819323198485);
}
static inline uint64_t f_bench_hash_end(uint64_t v0, uint64_t v1) {
uint64_t t_1 = f_finish_bench_inputs(v0, v1);
return t_1;
}
static inline int32_t f_bench_inputs_known(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
int32_t t_1 = f_remembered(v0, v1, v2, v3, v4, v5);
return t_1;
}
static tn_str * f_bench_inputs_text(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_str * t_1 = f_listed_bench_inputs(v0, v1, v2, v3);
return t_1;
}
static tn_arr * f_bench_inputs_changed(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_arr * t_1 = f_changed_bench_inputs(v0, v1, v2, v3);
return t_1;
}
static tn_enum * f_bench_light_recipe(tn_str * v0) {
tn_enum * t_1 = f_light_recipe(v0);
return t_1;
}
static inline int32_t f_bench_bar(double v0) {
int32_t t_1 = f_bar_bench_stats(v0);
return t_1;
}
static tn_arr * f_bench_merged(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_arr * v4;
tn_arr * v5;
tn_arr * v6;
int32_t v7;
tn_str * v8;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 66538438692);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 66538438692);
#endif
v4 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 66538438693);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 66538438693);
#endif
v5 = t_2;
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 4776, 66538438694);
v6 = t_3;
f_merged_bench_stats(v0, v1, v2, v4, v5, v6);
int32_t t_4 = v6->len;
int32_t t_5 = t_4;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
int64_t l_7 = v6->len; void *d_7 = (void *)v6->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_5, l_6) && tn_fits(INT64_C(0), 0, t_5, l_7), 1, 1.0)) {
for (v7 = 0; v7 < t_5; v7++) { 
int64_t t_8 = (int64_t)v7;
double t_9 = ((double *)d_7)[(int64_t)v7];
((double *)d_6)[t_8] = t_9;
}
} else {
for (v7 = 0; v7 < t_5; v7++) { 
int64_t t_10 = (int64_t)v7;
int64_t t_11 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_7, 0)) tn_panic(1, 66538438696, t_11, l_7);
double t_12 = ((double *)d_7)[t_11];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 66538438696, t_10, l_6);
((double *)d_6)[t_10] = t_12;
}

}

tn_arr * t_13 = v5;
for (int64_t it_13 = 0; it_13 < t_13->len; it_13++) { 
v8 = ((tn_str * *)t_13->p)[it_13];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = v8;
}


return v4;
}
static inline S_bench_stats_BenchFrame * f__frame_bench(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5, int64_t v6, double v7, double v8, double v9, uint8_t v10, tn_str * v11) {
S_bench_stats_BenchFrame * t_1 = tn_alloc(sizeof(S_bench_stats_BenchFrame));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
t_1->f4 = v4;
t_1->f5 = v5;
t_1->f6 = v6;
t_1->f7 = v7;
t_1->f8 = v8;
t_1->f9 = v9;
t_1->f10 = v10;
t_1->f11 = v11;
return t_1;
}
static tn_str * f_bench_trace_line(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3, double v4, double v5, double v6, uint8_t v7, tn_str * v8) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 66538438705);
tn_arr * t_2 = tn_arr_new(0, 8, 66538438705);
tn_arr * t_3 = tn_arr_new(0, 8, 66538438705);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 66538438705);
tn_arr * t_2 = tn_arr_new(0, 4, 66538438705);
tn_arr * t_3 = tn_arr_new(0, 4, 66538438705);
#endif
S_bench_stats_BenchFrame * t_4 = f__frame_bench(v0, t_1, t_2, t_3, v1, v2, v3, v4, v5, v6, v7, v8);
tn_str * t_5 = f_trace_line(t_4);
return t_5;
}
static tn_arr * f_bench_slow(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5, double v6, double v7, double v8, uint8_t v9) {
tn_arr * v10;
tn_str * v11;
tn_arr * v12;
tn_str * v13;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 66538438709);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 66538438709);
#endif
v10 = t_1;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
S_bench_stats_BenchFrame * t_3 = f__frame_bench(v0, v1, v2, v3, v4, v5, INT64_C(0), v6, v7, v8, v9, ((tn_str *)&s_2));
tn_str * t_4 = f_slow(t_3, v10);
v11 = t_4;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(1, 8, 66538438711);
#else
tn_arr * t_5 = tn_arr_new(1, 4, 66538438711);
#endif
((tn_str * *)t_5->p)[0] = v11;
v12 = t_5;
tn_arr * t_6 = v10;
for (int64_t it_6 = 0; it_6 < t_6->len; it_6++) { 
v13 = ((tn_str * *)t_6->p)[it_6];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 8);
#else
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
#endif
((tn_str * *)v12->p)[v12->len++] = v13;
}


return v12;
}
static tn_str * f_bench_report(double v0, double v1, double v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, tn_arr * v11, tn_arr * v12) {
S_bench_stats_BenchRun * t_1 = tn_alloc(sizeof(S_bench_stats_BenchRun));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
t_1->f4 = v4;
t_1->f5 = v5;
t_1->f6 = v6;
t_1->f7 = v7;
t_1->f8 = v8;
t_1->f9 = v9;
t_1->f10 = v10;
t_1->f11 = v11;
t_1->f12 = v12;
tn_str * t_2 = f_report_bench_stats(t_1);
return t_2;
}
static void f_bench_card_shares(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
f_card_shares(v0, v1, v2, v3);
}
static tn_str * f_bench_card_line(int64_t v0, double v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
tn_str * t_1 = f_card_line(v0, v1, v2, v3, v4);
return t_1;
}
static tn_str * f_bench_card_report(int64_t v0, int64_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
tn_str * t_1 = f_card_report(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static tn_arr * f_bench_walk_lines(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, uint8_t v7, int32_t v8) {
tn_arr * t_1 = f_walk_lines(v0, v1, v2, v3, v4, v5, v6, v7, v8);
return t_1;
}
static inline S_game_data_Node * f__plain_game_data(int32_t v0, tn_str * v1) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 9378463775);
tn_arr * t_2 = tn_arr_new(0, 8, 9378463775);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 9378463775);
tn_arr * t_2 = tn_arr_new(0, 4, 9378463775);
#endif
S_game_data_Node * t_3 = tn_alloc(sizeof(S_game_data_Node));
t_3->f0 = v0;
t_3->f1 = v1;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static S_game_data_Node * f_nothing_game_data(void) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
S_game_data_Node * t_2 = f__plain_game_data(0, ((tn_str *)&s_1));
return t_2;
}
static S_game_data_Node * f_text_of_game_data(tn_str * v0) {
S_game_data_Node * t_1 = f__plain_game_data(3, v0);
return t_1;
}
static S_game_data_Node * f_new_list(void) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
S_game_data_Node * t_2 = f__plain_game_data(4, ((tn_str *)&s_1));
return t_2;
}
static S_game_data_Node * f_new_object(void) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
S_game_data_Node * t_2 = f__plain_game_data(5, ((tn_str *)&s_1));
return t_2;
}
static inline int32_t f_place_game_data(S_game_data_Node * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f2; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 9378463799, t_7, t_6->len);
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
static S_game_data_Node * f_member(S_game_data_Node * v0, tn_str * v1) {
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 9378463810, t_7, t_6->len);
S_game_data_Node * t_8 = ((S_game_data_Node * *)t_6->p)[t_7];
t_2 = t_8;
break;
}
}
return t_2;
}
static tn_str * f_text_in(S_game_data_Node * v0, tn_str * v1, tn_str * v2) {
S_game_data_Node * v3;
S_game_data_Node * t_1 = f_member(v0, v1);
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
static void f_put_game_data(S_game_data_Node * v0, tn_str * v1, S_game_data_Node * v2) {
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_place_game_data(v0, v1);
v3 = t_1;
if ((v3 >= 0)) {
tn_arr * t_2 = v0->f3;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 9378463821, t_3, t_2->len);
((S_game_data_Node * *)t_2->p)[t_3] = v2;
} else {
tn_arr * t_4 = v0->f2;
tn_str * t_5 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 8, ks);
#else
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 4, ks);
#endif
((tn_str * *)t_4->p)[t_4->len++] = t_5;
tn_arr * t_6 = v0->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 8, ks);
#else
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 4, ks);
#endif
((S_game_data_Node * *)t_6->p)[t_6->len++] = v2;
}
}
static S_game_data_Node * f_without_game_data(S_game_data_Node * v0, tn_str * v1) {
int32_t v2;
S_game_data_Node * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_place_game_data(v0, v1);
v2 = t_1;
if ((v2 < 0)) {
return v0;
}
S_game_data_Node * t_2 = f_new_object();
v3 = t_2;
tn_arr * t_3 = v0->f2;
int32_t t_4 = t_3->len;
int32_t t_5 = t_4;
{
for (v4 = 0; v4 < t_5; v4++) { 
if ((v4 != v2)) {
tn_arr * t_6 = v3->f2;
tn_arr * t_7 = v0->f2;
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 9378463834, t_8, t_7->len);
tn_str * t_9 = ((tn_str * *)t_7->p)[t_8];
tn_str * t_10 = tn_keep_ks(t_9, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 8, ks);
#else
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 4, ks);
#endif
((tn_str * *)t_6->p)[t_6->len++] = t_10;
tn_arr * t_11 = v3->f3;
tn_arr * t_12 = v0->f3;
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9378463835, t_13, t_12->len);
S_game_data_Node * t_14 = ((S_game_data_Node * *)t_12->p)[t_13];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow_in(t_11, 8, ks);
#else
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow_in(t_11, 4, ks);
#endif
((S_game_data_Node * *)t_11->p)[t_11->len++] = t_14;
}
}

}

return v3;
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_7, l_8) && tn_counts_in(v2, INT64_C(1), 0, t_7), 1, 1.0)) {
for (v4 = 0; v4 < t_7; v4++) { 
int32_t t_9 = ((tn_u8 *)d_8)[(int64_t)v4];
if ((t_9 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_10), 0)) tn_panic(217, 9378463853, 0, 0);
v3 = t_10;
}
}
} else {
for (v4 = 0; v4 < t_7; v4++) { 
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 9378463849, t_12, t_11->len);
int32_t t_13 = ((tn_u8 *)t_11->p)[t_12];
if ((t_13 == 10)) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_14), 0)) tn_panic(217, 9378463850, 0, 0);
v2 = t_14;
v3 = 1;
} else {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_15), 0)) tn_panic(217, 9378463853, 0, 0);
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 9378463861, t_7, t_5->len);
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 9378463868, t_5, l_3);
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
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 9378463871, t_13, l_3);
int32_t t_14 = ((tn_u8 *)d_3)[t_13];
t_12 = (t_14 == 47);
}
if (t_12) {
for (;;) { 
int32_t t_15 = v1->len;
uint8_t t_16 = (v2 < t_15);
if (t_16) {
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 9378463872, t_17, l_3);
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
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v0, 48, &t_2), 0)) tn_panic(217, 9378463885, 0, 0);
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
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v0, 65, &t_7), 0)) tn_panic(217, 9378463887, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9378463891, t_3, t_1->len);
((S_game_data_TextSpot *)t_1->p)[t_3] = ((S_game_data_TextSpot){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = v4 });
int32_t t_4 = v0->f5;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 9378463892, 0, 0);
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
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 9378463898, 0, 0);
v3 = t_3;
v4 = v3;
for (;;) { 
int32_t t_4 = v2->len;
uint8_t t_5 = (v4 < t_4);
if (t_5) {
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 9378463900, t_6, v2->len);
int32_t t_7 = ((tn_u8 *)v2->p)[t_6];
t_5 = (t_7 != 34);
}
uint8_t t_8 = t_5;
if (t_8) {
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 9378463900, t_9, v2->len);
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
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 9378463901, t_13, v2->len);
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v2, t_4, l_6) && tn_counts_in(v7, INT64_C(1), v2, t_4), 1, 1.0)) {
for (v8 = v2; v8 < t_4; v8++) { 
int64_t t_7 = (int64_t)v7;
int32_t t_8 = ((tn_u8 *)d_6)[(int64_t)v8];
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 9378463917, t_7, l_5);
((tn_u8 *)d_5)[t_7] = t_8;
v7 = (v7 + 1);
}
} else {
for (v8 = v2; v8 < t_4; v8++) { 
int64_t t_9 = (int64_t)v7;
int64_t t_10 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 9378463917, t_10, l_6);
int32_t t_11 = ((tn_u8 *)d_6)[t_10];
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 9378463917, t_9, l_5);
((tn_u8 *)d_5)[t_9] = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_12), 0)) tn_panic(217, 9378463918, 0, 0);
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
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_13, 0)) tn_panic(1, 9378463922, t_18, l_13);
int32_t t_19 = ((tn_u8 *)d_13)[t_18];
v10 = t_19;
if ((v10 == 34)) {
break;
}
v9 = (v9 + 1);
if ((v10 != 92)) {
int64_t t_20 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_14, 0)) tn_panic(1, 9378463926, t_20, l_14);
((tn_u8 *)d_14)[t_20] = v10;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_21), 0)) tn_panic(217, 9378463927, 0, 0);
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
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_13, 0)) tn_panic(1, 9378463932, t_27, l_13);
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
if (__builtin_expect((uint8_t)t_30 != t_30, 0)) tn_panic(17, 9378463935, t_30, 1);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_14, 0)) tn_panic(1, 9378463935, t_29, l_14);
((tn_u8 *)d_14)[t_29] = t_30;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_40), 0)) tn_panic(217, 9378463936, 0, 0);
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
if (__builtin_expect_with_probability(tn_fits_int(t_44, 0, 4) && tn_fits(t_44, 0, 4, l_13), 1, 1.0)) {
for (v13 = 0; v13 < 4; v13++) { tn_release(m_41); tn_del_round(dr_42);
int32_t t_45;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_46), 0)) tn_panic(217, 9378463942, 0, 0);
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
int32_t t_55; if (__builtin_expect(__builtin_mul_overflow(v12, 16, &t_55), 0)) tn_panic(217, 9378463944, 0, 0);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v14, &t_56), 0)) tn_panic(217, 9378463944, 0, 0);
v12 = t_56;
}
} else {
for (v13 = 0; v13 < 4; v13++) { tn_release(m_41); tn_del_round(dr_42);
int32_t t_57;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_58), 0)) tn_panic(217, 9378463942, 0, 0);
int32_t t_59 = v4->len;
uint8_t t_60 = (t_58 <= t_59);
switch (t_60) {
case INT64_C(1):
{
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v9, v13, &t_61), 0)) tn_panic(217, 9378463942, 0, 0);
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_13, 0)) tn_panic(1, 9378463942, t_62, l_13);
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
int32_t t_69; if (__builtin_expect(__builtin_mul_overflow(v12, 16, &t_69), 0)) tn_panic(217, 9378463944, 0, 0);
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(t_69, v14, &t_70), 0)) tn_panic(217, 9378463944, 0, 0);
v12 = t_70;
}
tn_release(m_41); tn_del_round(dr_42);
}
tn_side_exit(&sv1); tn_del_out(dr_42);
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_71), 0)) tn_panic(217, 9378463946, 0, 0);
v9 = t_71;
if ((v12 >= 2048)) {
int64_t t_72 = (int64_t)v7;
int32_t t_73 = (224 | (v12 >> (12 & 31)));
if (__builtin_expect((uint8_t)t_73 != t_73, 0)) tn_panic(17, 9378463948, t_73, 1);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_14, 0)) tn_panic(1, 9378463948, t_72, l_14);
((tn_u8 *)d_14)[t_72] = t_73;
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_74), 0)) tn_panic(217, 9378463949, 0, 0);
int64_t t_75 = (int64_t)t_74;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_14, 0)) tn_panic(1, 9378463949, t_75, l_14);
((tn_u8 *)d_14)[t_75] = (128 | ((v12 >> (6 & 31)) & 63));
int32_t t_76; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_76), 0)) tn_panic(217, 9378463950, 0, 0);
v7 = t_76;
} else {
if ((v12 >= 128)) {
int64_t t_77 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_14, 0)) tn_panic(1, 9378463952, t_77, l_14);
((tn_u8 *)d_14)[t_77] = (192 | (v12 >> (6 & 31)));
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_78), 0)) tn_panic(217, 9378463953, 0, 0);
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
if (__builtin_expect((uint8_t)t_80 != t_80, 0)) tn_panic(17, 9378463955, t_80, 1);
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_14, 0)) tn_panic(1, 9378463955, t_79, l_14);
((tn_u8 *)d_14)[t_79] = t_80;
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_82), 0)) tn_panic(217, 9378463956, 0, 0);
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
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 9378463967, 0, 0);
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
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v2, &t_11), 0)) tn_panic(217, 9378463969, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9378463969, t_12, t_9->len);
int32_t t_13 = ((tn_u8 *)t_9->p)[t_12];
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_8, 0)) tn_panic(1, 9378463969, t_14, l_8);
int32_t t_15 = (uint8_t)((char *)d_8)[t_14];
if ((t_13 != t_15)) {
return 0;
}
}

}

int32_t t_16 = v0->f1;
int32_t t_17 = v1->len;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_16, t_17, &t_18), 0)) tn_panic(217, 9378463971, 0, 0);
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
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 9378463978, t_8, t_6->len);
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
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_19), 0)) tn_panic(217, 9378463984, 0, 0);
v4 = t_19;
int64_t l_20 = v3->len; void *d_20 = (void *)v3->p;
for (;;) { 
int32_t t_21 = v3->len;
if (!(v4 < t_21)) break;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_20, 0)) tn_panic(1, 9378463986, t_22, l_20);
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
tn_str * t_42 = tn_chr(v1, 9378463997);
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
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 9378464010, 0, 0);
v0->f2 = t_13;
int32_t t_14 = v0->f1;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 9378464011, 0, 0);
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
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 9378464019, 0, 0);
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
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_37), 0)) tn_panic(217, 9378464022, 0, 0);
v3 = t_37;
f__skip_game_data(v0);
uint8_t t_38 = f__at_game_data(v0, 44);
if (t_38) {
int32_t t_39 = v0->f1;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, 1, &t_40), 0)) tn_panic(217, 9378464025, 0, 0);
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
tn_str * t_50 = tn_chr(v5, 9378464030);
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
int32_t t_57; if (__builtin_expect(__builtin_sub_overflow(t_56, 1, &t_57), 0)) tn_panic(217, 9378464033, 0, 0);
v0->f2 = t_57;
int32_t t_58 = v0->f1;
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 9378464034, 0, 0);
v0->f1 = t_59;
tn_arr * t_60 = v0->f4;
int64_t t_61 = (int64_t)v2;
int32_t t_62 = v0->f5;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 9378464035, t_61, t_60->len);
((S_game_data_TextSpot *)t_60->p)[t_61] = ((S_game_data_TextSpot){ .f0 = v1, .f1 = v4, .f2 = t_62, .f3 = v3 });
return 1;
}
static tn_arr * f_bytes_of_game_data(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_arr_fill(t_1, &(uint8_t){ 0 }, 1, 9378464040);
v1 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_4, l_5), 1, 1.0)) {
for (v2 = 0; v2 < t_4; v2++) { 
int64_t t_7 = (int64_t)v2;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 9378464041, t_8, l_6);
int32_t t_9 = (uint8_t)((char *)d_6)[t_8];
((tn_u8 *)d_5)[t_7] = t_9;
}
} else {
for (v2 = 0; v2 < t_4; v2++) { 
int64_t t_10 = (int64_t)v2;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_6, 0)) tn_panic(1, 9378464041, t_11, l_6);
int32_t t_12 = (uint8_t)((char *)d_6)[t_11];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 9378464041, t_10, l_5);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9378464062, t_3, t_1->len);
S_game_data_TextSpot t_4 = ((S_game_data_TextSpot *)t_1->p)[t_3];
v1 = t_4;
int32_t t_5 = v0->f3;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 9378464063, 0, 0);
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
tn_arr * t_14 = tn_arr_slice(t_7, t_12, (int64_t)t_13, 1, 9378464064);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9378464068, t_3, t_1->len);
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
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9378464070, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9378464068, t_3, t_1->len);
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
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9378464070, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9378464068, t_3, t_1->len);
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
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9378464070, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9378464068, t_3, t_1->len);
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
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9378464070, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9378464068, t_3, t_1->len);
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
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9378464070, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9378464068, t_3, t_1->len);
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
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9378464070, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 9378464068, t_3, t_1->len);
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
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 9378464070, 0, 0);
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
static tn_enum * f_parse_game_data(tn_str * v0) {
tn_arr * v1;
tn_arr * v2;
tn_arr * v3;
tn_str * v4;
int32_t t_1 = v0->len;
int32_t t_2 = f_most_rows(t_1);
tn_arr * t_3 = tn_arr_fill(t_2, (S_game_data_TextSpot[]){ ((S_game_data_TextSpot){ .f0 = 0, .f1 = 0, .f2 = 0, .f3 = 0 }) }, sizeof(S_game_data_TextSpot), 9378464088);
v1 = t_3;
tn_arr * t_4 = f_bytes_of_game_data(v0);
v2 = t_4;
int32_t t_5 = v2->len;
tn_arr * t_6 = tn_arr_fill(t_5, &(uint8_t){ 0 }, 1, 9378464090);
v3 = t_6;
tn_str * t_7 = f_scan_game_data(v2, v1, v3);
v4 = t_7;
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v4, ((tn_str *)&s_8)))) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_73));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_73));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_73 *)t_9)->f0 = v4;
#else
((V_ea9277c9_73 *)t_9)->f0 = v4;
#endif
return t_9;
}
S_game_data_Node * t_10 = f_tree_game_data(v2, v3, v1, 0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_f198052d));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_f8039ef8));
#endif
t_11->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_f198052d *)t_11)->f0 = t_10;
#else
((V_f8039ef8 *)t_11)->f0 = t_10;
#endif
return t_11;
}
static void f__say_game_data(S_game_data__Out * v0, tn_str * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int32_t t_2 = v0->f1;
v3 = t_2;
int32_t t_3 = v1->len;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, t_3, &t_4), 0)) tn_panic(217, 9378464104, 0, 0);
int32_t t_5 = v2->len;
if ((t_4 <= t_5)) {
int32_t t_6 = v1->len;
int32_t t_7 = t_6;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
int64_t l_9 = v1->len; void *d_9 = (void *)v1->d;
int64_t t_10 = v3;
int64_t t_11 = INT64_C(0) + t_10;
if (__builtin_expect_with_probability(tn_fits_int(t_11, 0, t_7) && tn_fits(t_11, 0, t_7, l_8), 1, 1.0)) {
for (v4 = 0; v4 < t_7; v4++) { 
int64_t t_12 = ((int64_t)v3 + (int64_t)v4);
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_9, 0)) tn_panic(1, 9378464105, t_13, l_9);
int32_t t_14 = (uint8_t)((char *)d_9)[t_13];
((tn_u8 *)d_8)[t_12] = t_14;
}
} else {
for (v4 = 0; v4 < t_7; v4++) { 
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t_15), 0)) tn_panic(217, 9378464105, 0, 0);
int64_t t_16 = (int64_t)t_15;
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_9, 0)) tn_panic(1, 9378464105, t_17, l_9);
int32_t t_18 = (uint8_t)((char *)d_9)[t_17];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_8, 0)) tn_panic(1, 9378464105, t_16, l_8);
((tn_u8 *)d_8)[t_16] = t_18;
}

}

}
int32_t t_19 = v1->len;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v3, t_19, &t_20), 0)) tn_panic(217, 9378464107, 0, 0);
v0->f1 = t_20;
}
static void f__say_part(S_game_data__Out * v0, tn_arr * v1, int32_t v2, int32_t v3) {
tn_arr * v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = v0->f0;
v4 = t_1;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(t_2, v2, &t_3), 0)) tn_panic(217, 9378464112, 0, 0);
v5 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t_4), 0)) tn_panic(217, 9378464113, 0, 0);
int32_t t_5 = v4->len;
if ((t_4 <= t_5)) {
int32_t t_6 = v3;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
int64_t t_9 = v5;
int64_t t_10 = INT64_C(0) + t_9;
if (__builtin_expect_with_probability(tn_fits_int(t_10, v2, t_6) && tn_fits(t_10, v2, t_6, l_7) && tn_fits(INT64_C(0), v2, t_6, l_8), 1, 1.0)) {
for (v6 = v2; v6 < t_6; v6++) { 
int64_t t_11 = ((int64_t)v6 + (int64_t)v5);
int32_t t_12 = ((tn_u8 *)d_8)[(int64_t)v6];
((tn_u8 *)d_7)[t_11] = t_12;
}
} else {
for (v6 = v2; v6 < t_6; v6++) { 
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v6, v5, &t_13), 0)) tn_panic(217, 9378464114, 0, 0);
int64_t t_14 = (int64_t)t_13;
int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_8, 0)) tn_panic(1, 9378464114, t_15, l_8);
int32_t t_16 = ((tn_u8 *)d_8)[t_15];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 9378464114, t_14, l_7);
((tn_u8 *)d_7)[t_14] = t_16;
}

}

}
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t_17), 0)) tn_panic(217, 9378464116, 0, 0);
v0->f1 = t_17;
}
static inline void f__say_byte(S_game_data__Out * v0, int32_t v1) {
int32_t t_1 = v0->f1;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
if ((t_1 < t_3)) {
tn_arr * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint8_t)v1 != v1, 0)) tn_panic(17, 9378464120, v1, 1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 9378464120, t_6, t_4->len);
((tn_u8 *)t_4->p)[t_6] = v1;
}
int32_t t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 9378464121, 0, 0);
v0->f1 = t_8;
}
static void f__escape(S_game_data__Out * v0, int32_t v1) {
f__say_byte(v0, 92);
uint8_t t_1 = (v1 == 34);
if (!t_1) {
t_1 = (v1 == 92);
}
if (t_1) {
f__say_byte(v0, v1);
} else {
uint8_t t_2 = (v1 == 10);
if (!t_2) {
t_2 = (v1 == 13);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v1 == 9);
}
if (t_3) {
int32_t t_4;
uint8_t t_5 = (v1 == 10);
switch (t_5) {
case INT64_C(1):
{
t_4 = 110;
break;
}
default: {
int32_t t_6;
uint8_t t_7 = (v1 == 13);
switch (t_7) {
case INT64_C(1):
{
t_6 = 114;
break;
}
default: {
t_6 = 116;
break;
}
}
t_4 = t_6;
break;
}
}
f__say_byte(v0, t_4);
} else {
tn_str * t_8;
uint8_t t_9 = (v1 < 16);
switch (t_9) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 117,48,48,48,0 } };
t_8 = ((tn_str *)&s_10);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 117,48,48,49,0 } };
t_8 = ((tn_str *)&s_11);
break;
}
}
f__say_game_data(v0, t_8);
static const struct { int32_t len; char d[17]; } s_12 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int64_t t_13 = (int64_t)(v1 % 16);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)((tn_str *)&s_12)->len, 0)) tn_panic(1, 9378464132, t_13, ((tn_str *)&s_12)->len);
int32_t t_14 = (uint8_t)((tn_str *)&s_12)->d[t_13];
f__say_byte(v0, t_14);
}
}
}
static inline uint8_t f__is_marked(int32_t v0) {
uint8_t t_1 = (v0 < 32);
if (!t_1) {
t_1 = (v0 == 34);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 == 92);
}
return t_2;
}
static inline uint8_t f__copy_plain(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v1, v3, &t_1), 0)) tn_panic(217, 9378464140, 0, 0);
v5 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v4, v3, &t_2), 0)) tn_panic(217, 9378464141, 0, 0);
if ((t_2 < 24)) {
int32_t t_3 = v4;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
int64_t t_6 = v5;
int64_t t_7 = INT64_C(0) + t_6;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v3, t_3, l_4) && tn_fits_int(t_7, v3, t_3) && tn_fits(t_7, v3, t_3, l_5), 1, 1.0)) {
for (v6 = v3; v6 < t_3; v6++) { 
int32_t t_8 = ((tn_u8 *)d_4)[(int64_t)v6];
v7 = t_8;
uint8_t t_9 = f__is_marked(v7);
if (t_9) {
return 0;
}
int64_t t_10 = ((int64_t)v6 + (int64_t)v5);
((tn_u8 *)d_5)[t_10] = v7;
}
} else {
for (v6 = v3; v6 < t_3; v6++) { 
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 9378464143, t_11, l_4);
int32_t t_12 = ((tn_u8 *)d_4)[t_11];
v7 = t_12;
uint8_t t_13 = f__is_marked(v7);
if (t_13) {
return 0;
}
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, v5, &t_14), 0)) tn_panic(217, 9378464145, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_5, 0)) tn_panic(1, 9378464145, t_15, l_5);
((tn_u8 *)d_5)[t_15] = v7;
}

}

return 1;
}
v8 = 0;
int32_t t_16 = v4;
int64_t l_17 = v2->len; void *d_17 = (void *)v2->p;
int64_t l_18 = v0->len; void *d_18 = (void *)v0->p;
int64_t t_19 = v5;
int64_t t_20 = INT64_C(0) + t_19;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v3, t_16, l_17) && tn_fits_int(t_20, v3, t_16) && tn_fits(t_20, v3, t_16, l_18), 1, 1.0)) {
for (v9 = v3; v9 < t_16; v9++) { 
int32_t t_21 = ((tn_u8 *)d_17)[(int64_t)v9];
v10 = t_21;
int64_t t_22 = ((int64_t)v9 + (int64_t)v5);
((tn_u8 *)d_18)[t_22] = v10;
int32_t t_23;
uint8_t t_24 = (v10 < 32);
if (!t_24) {
t_24 = (v10 == 34);
}
uint8_t t_25 = t_24;
if (!t_25) {
t_25 = (v10 == 92);
}
uint8_t t_26 = t_25;
switch (t_26) {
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
v8 = (v8 | t_23);
}
} else {
for (v9 = v3; v9 < t_16; v9++) { 
int64_t t_27 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_17, 0)) tn_panic(1, 9378464151, t_27, l_17);
int32_t t_28 = ((tn_u8 *)d_17)[t_27];
v10 = t_28;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v9, v5, &t_29), 0)) tn_panic(217, 9378464152, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_18, 0)) tn_panic(1, 9378464152, t_30, l_18);
((tn_u8 *)d_18)[t_30] = v10;
int32_t t_31;
uint8_t t_32 = (v10 < 32);
if (!t_32) {
t_32 = (v10 == 34);
}
uint8_t t_33 = t_32;
if (!t_33) {
t_33 = (v10 == 92);
}
uint8_t t_34 = t_33;
switch (t_34) {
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
v8 = (v8 | t_31);
}

}

return (v8 == 0);
}
static void f__quote(S_game_data__Out * v0, tn_arr * v1, int32_t v2, int32_t v3) {
tn_arr * v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_arr * t_1 = v0->f0;
v4 = t_1;
int32_t t_2 = v0->f1;
v5 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_3), 0)) tn_panic(217, 9378464162, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, v3, &t_4), 0)) tn_panic(217, 9378464162, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_4, v2, &t_5), 0)) tn_panic(217, 9378464162, 0, 0);
v6 = t_5;
int32_t t_6 = v4->len;
uint8_t t_7 = (v6 < t_6);
if (t_7) {
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_8), 0)) tn_panic(217, 9378464163, 0, 0);
uint8_t t_9 = f__copy_plain(v4, t_8, v1, v2, v3);
t_7 = t_9;
}
if (t_7) {
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v4->len, 0)) tn_panic(1, 9378464164, t_10, v4->len);
((tn_u8 *)v4->p)[t_10] = 34;
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 9378464165, t_11, v4->len);
((tn_u8 *)v4->p)[t_11] = 34;
v0->f1 = (v6 + 1);
return;
}
f__say_byte(v0, 34);
int32_t t_12 = v3;
int64_t l_13 = v1->len; void *d_13 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v2, t_12, l_13), 1, 1.0)) {
for (v7 = v2; v7 < t_12; v7++) { 
int32_t t_14 = ((tn_u8 *)d_13)[(int64_t)v7];
v8 = t_14;
uint8_t t_15 = f__is_marked(v8);
if (t_15) {
f__escape(v0, v8);
} else {
f__say_byte(v0, v8);
}
}
} else {
for (v7 = v2; v7 < t_12; v7++) { 
int64_t t_16 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_13, 0)) tn_panic(1, 9378464171, t_16, l_13);
int32_t t_17 = ((tn_u8 *)d_13)[t_16];
v8 = t_17;
uint8_t t_18 = f__is_marked(v8);
if (t_18) {
f__escape(v0, v8);
} else {
f__say_byte(v0, v8);
}
}

}

f__say_byte(v0, 34);
}
static inline tn_str * f__written_game_data(void * v0) {
S_game_data__Out * v1;
S_game_data__Out * v2;
tn_arr * t_1 = tn_arr_fill(4096, &(uint8_t){ 0 }, 1, 9378464179);
S_game_data__Out * t_2 = tn_alloc(sizeof(S_game_data__Out));
t_2->f0 = t_1;
t_2->f1 = 0;
v1 = t_2;
((void (*)(void *, S_game_data__Out *))*(void **)v0)(v0, v1);
int32_t t_3 = v1->f1;
tn_arr * t_4 = v1->f0;
int32_t t_5 = t_4->len;
if ((t_3 <= t_5)) {
tn_arr * t_6 = v1->f0;
int32_t t_7 = v1->f1;
tn_arr * t_8 = tn_arr_slice(t_6, 0, (int64_t)t_7, 1, 9378464181);
tn_str * t_9 = tn_str_bytes(t_8);
return t_9;
}
int32_t t_10 = v1->f1;
tn_arr * t_11 = tn_arr_fill(t_10, &(uint8_t){ 0 }, 1, 9378464182);
S_game_data__Out * t_12 = tn_alloc(sizeof(S_game_data__Out));
t_12->f0 = t_11;
t_12->f1 = 0;
v2 = t_12;
((void (*)(void *, S_game_data__Out *))*(void **)v0)(v0, v2);
tn_arr * t_13 = v2->f0;
tn_str * t_14 = tn_str_bytes(t_13);
return t_14;
}
static void f__quote_all(S_game_data__Out * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = f_bytes_of_game_data(v1);
int32_t t_3 = v1->len;
f__quote(v0, t_2, 0, t_3);
tn_release(mark); tn_del_out(dr_1);
}
static __attribute__((always_inline)) inline void f__write_game_data__6(S_game_data__Out * v0, S_game_data_Node * v1) {
int32_t v2;
int32_t t_1 = v1->f0;
if ((t_1 == 3)) {
tn_str * t_2 = v1->f1;
f__quote_all(v0, t_2);
} else {
int32_t t_3 = v1->f0;
if ((t_3 == 0)) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 110,117,108,108,0 } };
f__say_game_data(v0, ((tn_str *)&s_4));
} else {
int32_t t_5 = v1->f0;
if ((t_5 < 4)) {
tn_str * t_6 = v1->f1;
f__say_game_data(v0, t_6);
} else {
int32_t t_7;
int32_t t_8 = v1->f0;
uint8_t t_9 = (t_8 == 5);
switch (t_9) {
case INT64_C(1):
{
t_7 = 123;
break;
}
default: {
t_7 = 91;
break;
}
}
f__say_byte(v0, t_7);
tn_arr * t_10 = v1->f3;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
{
for (v2 = 0; v2 < t_12; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9378464205, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9378464208, t_18, t_17->len);
S_game_data_Node * t_19 = ((S_game_data_Node * *)t_17->p)[t_18];
f__write_game_data(v0, t_19);
}

}

int32_t t_20;
int32_t t_21 = v1->f0;
uint8_t t_22 = (t_21 == 5);
switch (t_22) {
case INT64_C(1):
{
t_20 = 125;
break;
}
default: {
t_20 = 93;
break;
}
}
f__say_byte(v0, t_20);
}
}
}
}
static __attribute__((always_inline)) inline void f__write_game_data__5(S_game_data__Out * v0, S_game_data_Node * v1) {
int32_t v2;
int32_t t_1 = v1->f0;
if ((t_1 == 3)) {
tn_str * t_2 = v1->f1;
f__quote_all(v0, t_2);
} else {
int32_t t_3 = v1->f0;
if ((t_3 == 0)) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 110,117,108,108,0 } };
f__say_game_data(v0, ((tn_str *)&s_4));
} else {
int32_t t_5 = v1->f0;
if ((t_5 < 4)) {
tn_str * t_6 = v1->f1;
f__say_game_data(v0, t_6);
} else {
int32_t t_7;
int32_t t_8 = v1->f0;
uint8_t t_9 = (t_8 == 5);
switch (t_9) {
case INT64_C(1):
{
t_7 = 123;
break;
}
default: {
t_7 = 91;
break;
}
}
f__say_byte(v0, t_7);
tn_arr * t_10 = v1->f3;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
{
for (v2 = 0; v2 < t_12; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9378464205, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9378464208, t_18, t_17->len);
S_game_data_Node * t_19 = ((S_game_data_Node * *)t_17->p)[t_18];
f__write_game_data__6(v0, t_19);
}

}

int32_t t_20;
int32_t t_21 = v1->f0;
uint8_t t_22 = (t_21 == 5);
switch (t_22) {
case INT64_C(1):
{
t_20 = 125;
break;
}
default: {
t_20 = 93;
break;
}
}
f__say_byte(v0, t_20);
}
}
}
}
static __attribute__((always_inline)) inline void f__write_game_data__4(S_game_data__Out * v0, S_game_data_Node * v1) {
int32_t v2;
int32_t t_1 = v1->f0;
if ((t_1 == 3)) {
tn_str * t_2 = v1->f1;
f__quote_all(v0, t_2);
} else {
int32_t t_3 = v1->f0;
if ((t_3 == 0)) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 110,117,108,108,0 } };
f__say_game_data(v0, ((tn_str *)&s_4));
} else {
int32_t t_5 = v1->f0;
if ((t_5 < 4)) {
tn_str * t_6 = v1->f1;
f__say_game_data(v0, t_6);
} else {
int32_t t_7;
int32_t t_8 = v1->f0;
uint8_t t_9 = (t_8 == 5);
switch (t_9) {
case INT64_C(1):
{
t_7 = 123;
break;
}
default: {
t_7 = 91;
break;
}
}
f__say_byte(v0, t_7);
tn_arr * t_10 = v1->f3;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
{
for (v2 = 0; v2 < t_12; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9378464205, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9378464208, t_18, t_17->len);
S_game_data_Node * t_19 = ((S_game_data_Node * *)t_17->p)[t_18];
f__write_game_data__5(v0, t_19);
}

}

int32_t t_20;
int32_t t_21 = v1->f0;
uint8_t t_22 = (t_21 == 5);
switch (t_22) {
case INT64_C(1):
{
t_20 = 125;
break;
}
default: {
t_20 = 93;
break;
}
}
f__say_byte(v0, t_20);
}
}
}
}
static __attribute__((always_inline)) inline void f__write_game_data__3(S_game_data__Out * v0, S_game_data_Node * v1) {
int32_t v2;
int32_t t_1 = v1->f0;
if ((t_1 == 3)) {
tn_str * t_2 = v1->f1;
f__quote_all(v0, t_2);
} else {
int32_t t_3 = v1->f0;
if ((t_3 == 0)) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 110,117,108,108,0 } };
f__say_game_data(v0, ((tn_str *)&s_4));
} else {
int32_t t_5 = v1->f0;
if ((t_5 < 4)) {
tn_str * t_6 = v1->f1;
f__say_game_data(v0, t_6);
} else {
int32_t t_7;
int32_t t_8 = v1->f0;
uint8_t t_9 = (t_8 == 5);
switch (t_9) {
case INT64_C(1):
{
t_7 = 123;
break;
}
default: {
t_7 = 91;
break;
}
}
f__say_byte(v0, t_7);
tn_arr * t_10 = v1->f3;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
{
for (v2 = 0; v2 < t_12; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9378464205, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9378464208, t_18, t_17->len);
S_game_data_Node * t_19 = ((S_game_data_Node * *)t_17->p)[t_18];
f__write_game_data__4(v0, t_19);
}

}

int32_t t_20;
int32_t t_21 = v1->f0;
uint8_t t_22 = (t_21 == 5);
switch (t_22) {
case INT64_C(1):
{
t_20 = 125;
break;
}
default: {
t_20 = 93;
break;
}
}
f__say_byte(v0, t_20);
}
}
}
}
static __attribute__((always_inline)) inline void f__write_game_data__2(S_game_data__Out * v0, S_game_data_Node * v1) {
int32_t v2;
int32_t t_1 = v1->f0;
if ((t_1 == 3)) {
tn_str * t_2 = v1->f1;
f__quote_all(v0, t_2);
} else {
int32_t t_3 = v1->f0;
if ((t_3 == 0)) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 110,117,108,108,0 } };
f__say_game_data(v0, ((tn_str *)&s_4));
} else {
int32_t t_5 = v1->f0;
if ((t_5 < 4)) {
tn_str * t_6 = v1->f1;
f__say_game_data(v0, t_6);
} else {
int32_t t_7;
int32_t t_8 = v1->f0;
uint8_t t_9 = (t_8 == 5);
switch (t_9) {
case INT64_C(1):
{
t_7 = 123;
break;
}
default: {
t_7 = 91;
break;
}
}
f__say_byte(v0, t_7);
tn_arr * t_10 = v1->f3;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
{
for (v2 = 0; v2 < t_12; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9378464205, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9378464208, t_18, t_17->len);
S_game_data_Node * t_19 = ((S_game_data_Node * *)t_17->p)[t_18];
f__write_game_data__3(v0, t_19);
}

}

int32_t t_20;
int32_t t_21 = v1->f0;
uint8_t t_22 = (t_21 == 5);
switch (t_22) {
case INT64_C(1):
{
t_20 = 125;
break;
}
default: {
t_20 = 93;
break;
}
}
f__say_byte(v0, t_20);
}
}
}
}
static __attribute__((always_inline)) inline void f__write_game_data__1(S_game_data__Out * v0, S_game_data_Node * v1) {
int32_t v2;
int32_t t_1 = v1->f0;
if ((t_1 == 3)) {
tn_str * t_2 = v1->f1;
f__quote_all(v0, t_2);
} else {
int32_t t_3 = v1->f0;
if ((t_3 == 0)) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 110,117,108,108,0 } };
f__say_game_data(v0, ((tn_str *)&s_4));
} else {
int32_t t_5 = v1->f0;
if ((t_5 < 4)) {
tn_str * t_6 = v1->f1;
f__say_game_data(v0, t_6);
} else {
int32_t t_7;
int32_t t_8 = v1->f0;
uint8_t t_9 = (t_8 == 5);
switch (t_9) {
case INT64_C(1):
{
t_7 = 123;
break;
}
default: {
t_7 = 91;
break;
}
}
f__say_byte(v0, t_7);
tn_arr * t_10 = v1->f3;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
{
for (v2 = 0; v2 < t_12; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9378464205, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9378464208, t_18, t_17->len);
S_game_data_Node * t_19 = ((S_game_data_Node * *)t_17->p)[t_18];
f__write_game_data__2(v0, t_19);
}

}

int32_t t_20;
int32_t t_21 = v1->f0;
uint8_t t_22 = (t_21 == 5);
switch (t_22) {
case INT64_C(1):
{
t_20 = 125;
break;
}
default: {
t_20 = 93;
break;
}
}
f__say_byte(v0, t_20);
}
}
}
}
static void f__write_game_data(S_game_data__Out * v0, S_game_data_Node * v1) {
int32_t v2;
int32_t t_1 = v1->f0;
if ((t_1 == 3)) {
tn_str * t_2 = v1->f1;
f__quote_all(v0, t_2);
} else {
int32_t t_3 = v1->f0;
if ((t_3 == 0)) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 110,117,108,108,0 } };
f__say_game_data(v0, ((tn_str *)&s_4));
} else {
int32_t t_5 = v1->f0;
if ((t_5 < 4)) {
tn_str * t_6 = v1->f1;
f__say_game_data(v0, t_6);
} else {
int32_t t_7;
int32_t t_8 = v1->f0;
uint8_t t_9 = (t_8 == 5);
switch (t_9) {
case INT64_C(1):
{
t_7 = 123;
break;
}
default: {
t_7 = 91;
break;
}
}
f__say_byte(v0, t_7);
tn_arr * t_10 = v1->f3;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
{
for (v2 = 0; v2 < t_12; v2++) { 
if ((v2 > 0)) {
f__say_byte(v0, 44);
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9378464205, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9378464208, t_18, t_17->len);
S_game_data_Node * t_19 = ((S_game_data_Node * *)t_17->p)[t_18];
f__write_game_data__1(v0, t_19);
}

}

int32_t t_20;
int32_t t_21 = v1->f0;
uint8_t t_22 = (t_21 == 5);
switch (t_22) {
case INT64_C(1):
{
t_20 = 125;
break;
}
default: {
t_20 = 93;
break;
}
}
f__say_byte(v0, t_20);
}
}
}
}
static tn_str * f_write_game_data(S_game_data_Node * v0) {
S_game_data__Out * v1;
#if __SIZEOF_POINTER__ == 8
void * t_1 = tn_alloc(16);
#else
void * t_1 = tn_alloc(12);
#endif
*(void **)t_1 = (void *)f_write_lambda_game_data;
*(S_game_data_Node * *)((char *)t_1 + 8) = v0;
tn_str * t_2 = f__written_game_data(t_1);
return t_2;
}
static void f__line_game_data(S_game_data__Writer * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
S_game_data__Out * t_1 = v0->f0;
tn_arr * t_2 = t_1->f0;
v2 = t_2;
S_game_data__Out * t_3 = v0->f0;
int32_t t_4 = t_3->f1;
v3 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_5), 0)) tn_panic(217, 9378464229, 0, 0);
int32_t t_6 = v0->f3;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v1, t_6, &t_7), 0)) tn_panic(217, 9378464229, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_5, t_7, &t_8), 0)) tn_panic(217, 9378464229, 0, 0);
v4 = t_8;
int32_t t_9 = v2->len;
if ((v4 <= t_9)) {
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 9378464231, t_10, v2->len);
((tn_u8 *)v2->p)[t_10] = 10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 9378464232, 0, 0);
int32_t t_12 = v4;
int64_t l_13 = v2->len; void *d_13 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), t_11, t_12, l_13), 1, 1.0)) {
for (v5 = t_11; v5 < t_12; v5++) { 
int64_t t_14 = (int64_t)v5;
((tn_u8 *)d_13)[t_14] = 32;
}
} else {
for (v5 = t_11; v5 < t_12; v5++) { 
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_13, 0)) tn_panic(1, 9378464232, t_15, l_13);
((tn_u8 *)d_13)[t_15] = 32;
}

}

}
S_game_data__Out * t_16 = v0->f0;
t_16->f1 = v4;
}
static inline uint8_t f__one_line_list(S_game_data__Writer * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
S_game_data_ShortRow v6;
int32_t v7;
tn_arr * t_1 = v0->f1;
v3 = t_1;
uint8_t t_2 = (v2 > 0);
if (t_2) {
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9378464240, t_3, v3->len);
int32_t t_4 = ((S_game_data_ShortRow *)v3->p)[t_3].f0;
t_2 = (t_4 == 3);
}
if (t_2) {
v4 = 0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_5), 0)) tn_panic(217, 9378464242, 0, 0);
int32_t t_6 = t_5;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v1, t_6, l_7), 1, 1.0)) {
for (v5 = v1; v5 < t_6; v5++) { 
S_game_data_ShortRow t_8 = ((S_game_data_ShortRow *)d_7)[(int64_t)v5];
v6 = t_8;
int32_t t_9;
int32_t t_10 = v6.f0;
uint8_t t_11 = (t_10 == 1);
switch (t_11) {
case INT64_C(1):
{
t_9 = 0;
break;
}
default: {
int32_t t_12 = v6.f1;
t_9 = t_12;
break;
}
}
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_9, 2, &t_13), 0)) tn_panic(217, 9378464244, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v4, t_13, &t_14), 0)) tn_panic(217, 9378464244, 0, 0);
v4 = t_14;
int32_t t_15 = v6.f0;
uint8_t t_16 = (t_15 >= 4);
if (!t_16) {
t_16 = (v4 >= 80);
}
if (t_16) {
return 0;
}
}
} else {
for (v5 = v1; v5 < t_6; v5++) { 
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_7, 0)) tn_panic(1, 9378464243, t_17, l_7);
S_game_data_ShortRow t_18 = ((S_game_data_ShortRow *)d_7)[t_17];
v6 = t_18;
int32_t t_19;
int32_t t_20 = v6.f0;
uint8_t t_21 = (t_20 == 1);
switch (t_21) {
case INT64_C(1):
{
t_19 = 0;
break;
}
default: {
int32_t t_22 = v6.f1;
t_19 = t_22;
break;
}
}
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_19, 2, &t_23), 0)) tn_panic(217, 9378464244, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v4, t_23, &t_24), 0)) tn_panic(217, 9378464244, 0, 0);
v4 = t_24;
int32_t t_25 = v6.f0;
uint8_t t_26 = (t_25 >= 4);
if (!t_26) {
t_26 = (v4 >= 80);
}
if (t_26) {
return 0;
}
}

}

return 1;
}
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_27), 0)) tn_panic(217, 9378464249, 0, 0);
int32_t t_28 = t_27;
int64_t l_29 = v3->len; void *d_29 = (void *)v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v1, t_28, l_29), 1, 1.0)) {
for (v7 = v1; v7 < t_28; v7++) { 
int64_t t_30 = (int64_t)v7;
int32_t t_31 = ((S_game_data_ShortRow *)d_29)[t_30].f0;
if ((t_31 >= 4)) {
return 0;
}
}
} else {
for (v7 = v1; v7 < t_28; v7++) { 
int64_t t_32 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_29, 0)) tn_panic(1, 9378464250, t_32, l_29);
int32_t t_33 = ((S_game_data_ShortRow *)d_29)[t_32].f0;
if ((t_33 >= 4)) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__one_line_object(S_game_data__Writer * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
S_game_data_ShortRow v7;
int32_t v8;
if ((v2 > 4)) {
return 0;
}
tn_arr * t_1 = v0->f1;
v3 = t_1;
v4 = 0;
v5 = v1;
int32_t t_2 = v2;
int64_t l_3 = v3->len; void *d_3 = (void *)v3->p;
{
for (v6 = 0; v6 < t_2; v6++) { 
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_4), 0)) tn_panic(217, 9378464262, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 9378464262, t_5, l_3);
S_game_data_ShortRow t_6 = ((S_game_data_ShortRow *)d_3)[t_5];
v7 = t_6;
int32_t t_7 = v7.f0;
uint8_t t_8 = (t_7 == 5);
if (!t_8) {
int32_t t_9 = v7.f0;
uint8_t t_10 = (t_9 == 4);
if (t_10) {
int32_t t_11 = v7.f1;
t_10 = (t_11 > 4);
}
t_8 = t_10;
}
if (t_8) {
return 0;
}
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 9378464264, t_12, l_3);
int32_t t_13 = ((S_game_data_ShortRow *)d_3)[t_12].f1;
int32_t t_14;
int32_t t_15 = v7.f0;
uint8_t t_16 = (t_15 == 2);
if (!t_16) {
int32_t t_17 = v7.f0;
t_16 = (t_17 == 3);
}
uint8_t t_18 = t_16;
switch (t_18) {
case INT64_C(1):
{
int32_t t_19 = v7.f1;
t_14 = t_19;
break;
}
default: {
t_14 = 0;
break;
}
}
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_13, t_14, &t_20), 0)) tn_panic(217, 9378464264, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 6, &t_21), 0)) tn_panic(217, 9378464264, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v4, t_21, &t_22), 0)) tn_panic(217, 9378464264, 0, 0);
v4 = t_22;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_23), 0)) tn_panic(217, 9378464265, 0, 0);
v5 = t_23;
int32_t t_24 = v7.f0;
if ((t_24 == 4)) {
int32_t t_25 = v7.f1;
int32_t t_26 = t_25;
if (tn_counts_in(v5, INT64_C(1), 0, t_26)) {
for (v8 = 0; v8 < t_26; v8++) { 
int64_t t_27 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_3, 0)) tn_panic(1, 9378464268, t_27, l_3);
int32_t t_28 = ((S_game_data_ShortRow *)d_3)[t_27].f0;
if ((t_28 >= 4)) {
return 0;
}
v5 = (v5 + 1);
}
} else {
for (v8 = 0; v8 < t_26; v8++) { 
int64_t t_29 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_3, 0)) tn_panic(1, 9378464268, t_29, l_3);
int32_t t_30 = ((S_game_data_ShortRow *)d_3)[t_29].f0;
if ((t_30 >= 4)) {
return 0;
}
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_31), 0)) tn_panic(217, 9378464269, 0, 0);
v5 = t_31;
}

}

}
}

}

return (v4 <= 90);
}
static void f__dump_simple(S_game_data__Writer * v0, S_game_data_ShortRow v1) {
int32_t v2;
int32_t t_1 = v0->f4;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 9378464278, 0, 0);
v0->f4 = t_2;
int32_t t_3 = v1.f0;
uint8_t t_4 = (t_3 == 2);
if (!t_4) {
int32_t t_5 = v1.f0;
t_4 = (t_5 == 3);
}
if (t_4) {
int32_t t_6 = v0->f5;
v2 = t_6;
int32_t t_7 = v1.f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v2, t_7, &t_8), 0)) tn_panic(217, 9378464281, 0, 0);
v0->f5 = t_8;
int32_t t_9 = v1.f0;
if ((t_9 == 3)) {
S_game_data__Out * t_10 = v0->f0;
tn_arr * t_11 = v0->f2;
int32_t t_12 = v1.f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, t_12, &t_13), 0)) tn_panic(217, 9378464282, 0, 0);
f__quote(t_10, t_11, v2, t_13);
} else {
S_game_data__Out * t_14 = v0->f0;
tn_arr * t_15 = v0->f2;
int32_t t_16 = v1.f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v2, t_16, &t_17), 0)) tn_panic(217, 9378464282, 0, 0);
f__say_part(t_14, t_15, v2, t_17);
}
} else {
S_game_data__Out * t_18 = v0->f0;
tn_str * t_19;
int32_t t_20 = v1.f0;
uint8_t t_21 = (t_20 == 0);
switch (t_21) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_22 = { 4, { 110,117,108,108,0 } };
t_19 = ((tn_str *)&s_22);
break;
}
default: {
tn_str * t_23;
int32_t t_24 = v1.f1;
uint8_t t_25 = (t_24 > 0);
switch (t_25) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 116,114,117,101,0 } };
t_23 = ((tn_str *)&s_26);
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 102,97,108,115,101,0 } };
t_23 = ((tn_str *)&s_27);
break;
}
}
t_19 = t_23;
break;
}
}
f__say_game_data(t_18, t_19);
}
}
static inline int32_t f__dump_numbers(S_game_data__Writer * v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
tn_arr * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
S_game_data_ShortRow v10;
int32_t v11;
int32_t v12;
tn_arr * t_1 = v0->f1;
v3 = t_1;
tn_arr * t_2 = v0->f2;
v4 = t_2;
S_game_data__Out * t_3 = v0->f0;
tn_arr * t_4 = t_3->f0;
v5 = t_4;
int32_t t_5 = v0->f4;
v6 = t_5;
S_game_data__Out * t_6 = v0->f0;
int32_t t_7 = t_6->f1;
v7 = t_7;
int32_t t_8 = v0->f5;
v8 = t_8;
v9 = 0;
int64_t l_9 = v3->len; void *d_9 = (void *)v3->p;
int64_t l_10 = v5->len; void *d_10 = (void *)v5->p;
int64_t l_11 = v4->len; void *d_11 = (void *)v4->p;
for (;;) { 
if (!(v9 < v1)) break;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v6, v9, &t_12), 0)) tn_panic(217, 9378464298, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_9, 0)) tn_panic(1, 9378464298, t_13, l_9);
S_game_data_ShortRow t_14 = ((S_game_data_ShortRow *)d_9)[t_13];
v10 = t_14;
int32_t t_15 = v10.f0;
uint8_t t_16 = (t_15 != 2);
if (!t_16) {
int32_t t_17 = v10.f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v7, t_17, &t_18), 0)) tn_panic(217, 9378464299, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 10, &t_19), 0)) tn_panic(217, 9378464299, 0, 0);
int32_t t_20 = v5->len;
t_16 = (t_19 > t_20);
}
uint8_t t_21 = t_16;
if (!t_21) {
int32_t t_22 = v10.f1;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v8, t_22, &t_23), 0)) tn_panic(217, 9378464299, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 8, &t_24), 0)) tn_panic(217, 9378464299, 0, 0);
int32_t t_25 = v4->len;
t_21 = (t_24 > t_25);
}
if (t_21) {
break;
}
if ((v9 > 0)) {
int64_t t_26 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_10, 0)) tn_panic(1, 9378464301, t_26, l_10);
((tn_u8 *)d_10)[t_26] = 44;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_27), 0)) tn_panic(217, 9378464302, 0, 0);
v7 = t_27;
if (v2) {
int64_t t_28 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_10, 0)) tn_panic(1, 9378464304, t_28, l_10);
((tn_u8 *)d_10)[t_28] = 32;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_29), 0)) tn_panic(217, 9378464305, 0, 0);
v7 = t_29;
}
}
int32_t t_30 = v10.f1;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, 7, &t_31), 0)) tn_panic(217, 9378464309, 0, 0);
int32_t t_32 = (t_31 / 8);
{
for (v11 = 0; v11 < t_32; v11++) { 
int64_t t_33 = v7;
int64_t t_34 = 8;
int64_t t_35 = v11;
int64_t t_36 = t_34 * t_35;
int64_t t_37 = t_33 + t_36;
int64_t t_38 = INT64_C(0) + t_37;
int64_t t_39 = v8;
int64_t t_40 = 8;
int64_t t_41 = v11;
int64_t t_42 = t_40 * t_41;
int64_t t_43 = t_39 + t_42;
int64_t t_44 = INT64_C(0) + t_43;
if (__builtin_expect_with_probability(t_37 == (int32_t)t_37 && tn_fits_int(t_38, 0, 8) && tn_fits(t_38, 0, 8, l_10) && t_43 == (int32_t)t_43 && tn_fits_int(t_44, 0, 8) && tn_fits(t_44, 0, 8, l_11), 1, 1.0)) {
for (v12 = 0; v12 < 8; v12++) { 
int64_t t_45 = (((int64_t)v7 + ((int64_t)8 * (int64_t)v11)) + (int64_t)v12);
int32_t t_46 = ((tn_u8 *)d_11)[(((int64_t)v8 + ((int64_t)8 * (int64_t)v11)) + (int64_t)v12)];
((tn_u8 *)d_10)[t_45] = t_46;
}
} else {
for (v12 = 0; v12 < 8; v12++) { 
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v7, (8 * v11), &t_47), 0)) tn_panic(217, 9378464310, 0, 0);
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(t_47, v12, &t_48), 0)) tn_panic(217, 9378464310, 0, 0);
int64_t t_49 = (int64_t)t_48;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v8, (8 * v11), &t_50), 0)) tn_panic(217, 9378464310, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(t_50, v12, &t_51), 0)) tn_panic(217, 9378464310, 0, 0);
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_11, 0)) tn_panic(1, 9378464310, t_52, l_11);
int32_t t_53 = ((tn_u8 *)d_11)[t_52];
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_10, 0)) tn_panic(1, 9378464310, t_49, l_10);
((tn_u8 *)d_10)[t_49] = t_53;
}

}

}

}

int32_t t_54 = v10.f1;
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v7, t_54, &t_55), 0)) tn_panic(217, 9378464312, 0, 0);
v7 = t_55;
int32_t t_56 = v10.f1;
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(v8, t_56, &t_57), 0)) tn_panic(217, 9378464313, 0, 0);
v8 = t_57;
v9 = (v9 + 1);
}


int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v6, v9, &t_58), 0)) tn_panic(217, 9378464316, 0, 0);
v0->f4 = t_58;
v0->f5 = v8;
S_game_data__Out * t_59 = v0->f0;
t_59->f1 = v7;
return v9;
}
static __attribute__((always_inline)) inline void f__dump__3(S_game_data__Writer * v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
S_game_data_ShortRow v4;
S_game_data__Out * v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
S_game_data_ShortRow v11;
tn_arr * t_1 = v0->f1;
v3 = t_1;
int32_t t_2 = v0->f4;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9378464325, t_3, v3->len);
S_game_data_ShortRow t_4 = ((S_game_data_ShortRow *)v3->p)[t_3];
v4 = t_4;
int32_t t_5 = v4.f0;
if ((t_5 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t_6 = v0->f4;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 9378464330, 0, 0);
v0->f4 = t_7;
S_game_data__Out * t_8 = v0->f0;
v5 = t_8;
int32_t t_9 = v4.f0;
v6 = (t_9 == 5);
uint8_t t_10 = v2;
if (t_10) {
uint8_t t_11;
uint8_t t_12 = v6;
switch (t_12) {
case INT64_C(1):
{
int32_t t_13 = v0->f4;
int32_t t_14 = v4.f1;
uint8_t t_15 = f__one_line_object(v0, t_13, t_14);
t_11 = t_15;
break;
}
default: {
int32_t t_16 = v0->f4;
int32_t t_17 = v4.f1;
uint8_t t_18 = f__one_line_list(v0, t_16, t_17);
t_11 = t_18;
break;
}
}
t_10 = t_11;
}
v7 = t_10;
uint8_t t_19 = v2;
if (t_19) {
t_19 = (!v7);
}
uint8_t t_20 = t_19;
if (t_20) {
int32_t t_21 = v4.f1;
t_20 = (t_21 > 0);
}
v8 = t_20;
int32_t t_22;
uint8_t t_23 = v6;
switch (t_23) {
case INT64_C(1):
{
t_22 = 123;
break;
}
default: {
t_22 = 91;
break;
}
}
f__say_byte(v5, t_22);
int32_t t_24;
uint8_t t_25 = v6;
if (!t_25) {
t_25 = v8;
}
uint8_t t_26 = t_25;
switch (t_26) {
case INT64_C(1):
{
t_24 = 0;
break;
}
default: {
int32_t t_27 = v4.f1;
int32_t t_28 = f__dump_numbers(v0, t_27, v7);
t_24 = t_28;
break;
}
}
int32_t t_29 = v4.f1;
int32_t t_30 = t_29;
int64_t l_31 = v3->len; void *d_31 = (void *)v3->p;
{
for (v9 = t_24; v9 < t_30; v9++) { 
if ((v9 > 0)) {
f__say_byte(v5, 44);
if (v7) {
f__say_byte(v5, 32);
}
}
if (v8) {
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_32), 0)) tn_panic(217, 9378464341, 0, 0);
f__line_game_data(v0, t_32);
}
if (v6) {
int32_t t_33 = v0->f5;
v10 = t_33;
int32_t t_34 = v0->f4;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 9378464344, t_35, l_31);
int32_t t_36 = ((S_game_data_ShortRow *)d_31)[t_35].f1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v10, t_36, &t_37), 0)) tn_panic(217, 9378464344, 0, 0);
v0->f5 = t_37;
int32_t t_38 = v0->f4;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 9378464345, 0, 0);
v0->f4 = t_39;
tn_arr * t_40 = v0->f2;
int32_t t_41 = v0->f5;
f__quote(v5, t_40, v10, t_41);
f__say_byte(v5, 58);
if (v2) {
f__say_byte(v5, 32);
}
}
int32_t t_42 = v0->f4;
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_31, 0)) tn_panic(1, 9378464350, t_43, l_31);
S_game_data_ShortRow t_44 = ((S_game_data_ShortRow *)d_31)[t_43];
v11 = t_44;
int32_t t_45 = v11.f0;
if ((t_45 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_46), 0)) tn_panic(217, 9378464351, 0, 0);
f__dump(v0, t_46, v8);
}
}

}

if (v8) {
f__line_game_data(v0, v1);
}
int32_t t_47;
uint8_t t_48 = v6;
switch (t_48) {
case INT64_C(1):
{
t_47 = 125;
break;
}
default: {
t_47 = 93;
break;
}
}
f__say_byte(v5, t_47);
}
static __attribute__((always_inline)) inline void f__dump__2(S_game_data__Writer * v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
S_game_data_ShortRow v4;
S_game_data__Out * v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
S_game_data_ShortRow v11;
tn_arr * t_1 = v0->f1;
v3 = t_1;
int32_t t_2 = v0->f4;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9378464325, t_3, v3->len);
S_game_data_ShortRow t_4 = ((S_game_data_ShortRow *)v3->p)[t_3];
v4 = t_4;
int32_t t_5 = v4.f0;
if ((t_5 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t_6 = v0->f4;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 9378464330, 0, 0);
v0->f4 = t_7;
S_game_data__Out * t_8 = v0->f0;
v5 = t_8;
int32_t t_9 = v4.f0;
v6 = (t_9 == 5);
uint8_t t_10 = v2;
if (t_10) {
uint8_t t_11;
uint8_t t_12 = v6;
switch (t_12) {
case INT64_C(1):
{
int32_t t_13 = v0->f4;
int32_t t_14 = v4.f1;
uint8_t t_15 = f__one_line_object(v0, t_13, t_14);
t_11 = t_15;
break;
}
default: {
int32_t t_16 = v0->f4;
int32_t t_17 = v4.f1;
uint8_t t_18 = f__one_line_list(v0, t_16, t_17);
t_11 = t_18;
break;
}
}
t_10 = t_11;
}
v7 = t_10;
uint8_t t_19 = v2;
if (t_19) {
t_19 = (!v7);
}
uint8_t t_20 = t_19;
if (t_20) {
int32_t t_21 = v4.f1;
t_20 = (t_21 > 0);
}
v8 = t_20;
int32_t t_22;
uint8_t t_23 = v6;
switch (t_23) {
case INT64_C(1):
{
t_22 = 123;
break;
}
default: {
t_22 = 91;
break;
}
}
f__say_byte(v5, t_22);
int32_t t_24;
uint8_t t_25 = v6;
if (!t_25) {
t_25 = v8;
}
uint8_t t_26 = t_25;
switch (t_26) {
case INT64_C(1):
{
t_24 = 0;
break;
}
default: {
int32_t t_27 = v4.f1;
int32_t t_28 = f__dump_numbers(v0, t_27, v7);
t_24 = t_28;
break;
}
}
int32_t t_29 = v4.f1;
int32_t t_30 = t_29;
int64_t l_31 = v3->len; void *d_31 = (void *)v3->p;
{
for (v9 = t_24; v9 < t_30; v9++) { 
if ((v9 > 0)) {
f__say_byte(v5, 44);
if (v7) {
f__say_byte(v5, 32);
}
}
if (v8) {
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_32), 0)) tn_panic(217, 9378464341, 0, 0);
f__line_game_data(v0, t_32);
}
if (v6) {
int32_t t_33 = v0->f5;
v10 = t_33;
int32_t t_34 = v0->f4;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 9378464344, t_35, l_31);
int32_t t_36 = ((S_game_data_ShortRow *)d_31)[t_35].f1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v10, t_36, &t_37), 0)) tn_panic(217, 9378464344, 0, 0);
v0->f5 = t_37;
int32_t t_38 = v0->f4;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 9378464345, 0, 0);
v0->f4 = t_39;
tn_arr * t_40 = v0->f2;
int32_t t_41 = v0->f5;
f__quote(v5, t_40, v10, t_41);
f__say_byte(v5, 58);
if (v2) {
f__say_byte(v5, 32);
}
}
int32_t t_42 = v0->f4;
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_31, 0)) tn_panic(1, 9378464350, t_43, l_31);
S_game_data_ShortRow t_44 = ((S_game_data_ShortRow *)d_31)[t_43];
v11 = t_44;
int32_t t_45 = v11.f0;
if ((t_45 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_46), 0)) tn_panic(217, 9378464351, 0, 0);
f__dump__3(v0, t_46, v8);
}
}

}

if (v8) {
f__line_game_data(v0, v1);
}
int32_t t_47;
uint8_t t_48 = v6;
switch (t_48) {
case INT64_C(1):
{
t_47 = 125;
break;
}
default: {
t_47 = 93;
break;
}
}
f__say_byte(v5, t_47);
}
static __attribute__((always_inline)) inline void f__dump__1(S_game_data__Writer * v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
S_game_data_ShortRow v4;
S_game_data__Out * v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
S_game_data_ShortRow v11;
tn_arr * t_1 = v0->f1;
v3 = t_1;
int32_t t_2 = v0->f4;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9378464325, t_3, v3->len);
S_game_data_ShortRow t_4 = ((S_game_data_ShortRow *)v3->p)[t_3];
v4 = t_4;
int32_t t_5 = v4.f0;
if ((t_5 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t_6 = v0->f4;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 9378464330, 0, 0);
v0->f4 = t_7;
S_game_data__Out * t_8 = v0->f0;
v5 = t_8;
int32_t t_9 = v4.f0;
v6 = (t_9 == 5);
uint8_t t_10 = v2;
if (t_10) {
uint8_t t_11;
uint8_t t_12 = v6;
switch (t_12) {
case INT64_C(1):
{
int32_t t_13 = v0->f4;
int32_t t_14 = v4.f1;
uint8_t t_15 = f__one_line_object(v0, t_13, t_14);
t_11 = t_15;
break;
}
default: {
int32_t t_16 = v0->f4;
int32_t t_17 = v4.f1;
uint8_t t_18 = f__one_line_list(v0, t_16, t_17);
t_11 = t_18;
break;
}
}
t_10 = t_11;
}
v7 = t_10;
uint8_t t_19 = v2;
if (t_19) {
t_19 = (!v7);
}
uint8_t t_20 = t_19;
if (t_20) {
int32_t t_21 = v4.f1;
t_20 = (t_21 > 0);
}
v8 = t_20;
int32_t t_22;
uint8_t t_23 = v6;
switch (t_23) {
case INT64_C(1):
{
t_22 = 123;
break;
}
default: {
t_22 = 91;
break;
}
}
f__say_byte(v5, t_22);
int32_t t_24;
uint8_t t_25 = v6;
if (!t_25) {
t_25 = v8;
}
uint8_t t_26 = t_25;
switch (t_26) {
case INT64_C(1):
{
t_24 = 0;
break;
}
default: {
int32_t t_27 = v4.f1;
int32_t t_28 = f__dump_numbers(v0, t_27, v7);
t_24 = t_28;
break;
}
}
int32_t t_29 = v4.f1;
int32_t t_30 = t_29;
int64_t l_31 = v3->len; void *d_31 = (void *)v3->p;
{
for (v9 = t_24; v9 < t_30; v9++) { 
if ((v9 > 0)) {
f__say_byte(v5, 44);
if (v7) {
f__say_byte(v5, 32);
}
}
if (v8) {
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_32), 0)) tn_panic(217, 9378464341, 0, 0);
f__line_game_data(v0, t_32);
}
if (v6) {
int32_t t_33 = v0->f5;
v10 = t_33;
int32_t t_34 = v0->f4;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 9378464344, t_35, l_31);
int32_t t_36 = ((S_game_data_ShortRow *)d_31)[t_35].f1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v10, t_36, &t_37), 0)) tn_panic(217, 9378464344, 0, 0);
v0->f5 = t_37;
int32_t t_38 = v0->f4;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 9378464345, 0, 0);
v0->f4 = t_39;
tn_arr * t_40 = v0->f2;
int32_t t_41 = v0->f5;
f__quote(v5, t_40, v10, t_41);
f__say_byte(v5, 58);
if (v2) {
f__say_byte(v5, 32);
}
}
int32_t t_42 = v0->f4;
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_31, 0)) tn_panic(1, 9378464350, t_43, l_31);
S_game_data_ShortRow t_44 = ((S_game_data_ShortRow *)d_31)[t_43];
v11 = t_44;
int32_t t_45 = v11.f0;
if ((t_45 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_46), 0)) tn_panic(217, 9378464351, 0, 0);
f__dump__2(v0, t_46, v8);
}
}

}

if (v8) {
f__line_game_data(v0, v1);
}
int32_t t_47;
uint8_t t_48 = v6;
switch (t_48) {
case INT64_C(1):
{
t_47 = 125;
break;
}
default: {
t_47 = 93;
break;
}
}
f__say_byte(v5, t_47);
}
static void f__dump(S_game_data__Writer * v0, int32_t v1, uint8_t v2) {
tn_arr * v3;
S_game_data_ShortRow v4;
S_game_data__Out * v5;
uint8_t v6;
uint8_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
S_game_data_ShortRow v11;
tn_arr * t_1 = v0->f1;
v3 = t_1;
int32_t t_2 = v0->f4;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9378464325, t_3, v3->len);
S_game_data_ShortRow t_4 = ((S_game_data_ShortRow *)v3->p)[t_3];
v4 = t_4;
int32_t t_5 = v4.f0;
if ((t_5 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t_6 = v0->f4;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 9378464330, 0, 0);
v0->f4 = t_7;
S_game_data__Out * t_8 = v0->f0;
v5 = t_8;
int32_t t_9 = v4.f0;
v6 = (t_9 == 5);
uint8_t t_10 = v2;
if (t_10) {
uint8_t t_11;
uint8_t t_12 = v6;
switch (t_12) {
case INT64_C(1):
{
int32_t t_13 = v0->f4;
int32_t t_14 = v4.f1;
uint8_t t_15 = f__one_line_object(v0, t_13, t_14);
t_11 = t_15;
break;
}
default: {
int32_t t_16 = v0->f4;
int32_t t_17 = v4.f1;
uint8_t t_18 = f__one_line_list(v0, t_16, t_17);
t_11 = t_18;
break;
}
}
t_10 = t_11;
}
v7 = t_10;
uint8_t t_19 = v2;
if (t_19) {
t_19 = (!v7);
}
uint8_t t_20 = t_19;
if (t_20) {
int32_t t_21 = v4.f1;
t_20 = (t_21 > 0);
}
v8 = t_20;
int32_t t_22;
uint8_t t_23 = v6;
switch (t_23) {
case INT64_C(1):
{
t_22 = 123;
break;
}
default: {
t_22 = 91;
break;
}
}
f__say_byte(v5, t_22);
int32_t t_24;
uint8_t t_25 = v6;
if (!t_25) {
t_25 = v8;
}
uint8_t t_26 = t_25;
switch (t_26) {
case INT64_C(1):
{
t_24 = 0;
break;
}
default: {
int32_t t_27 = v4.f1;
int32_t t_28 = f__dump_numbers(v0, t_27, v7);
t_24 = t_28;
break;
}
}
int32_t t_29 = v4.f1;
int32_t t_30 = t_29;
int64_t l_31 = v3->len; void *d_31 = (void *)v3->p;
{
for (v9 = t_24; v9 < t_30; v9++) { 
if ((v9 > 0)) {
f__say_byte(v5, 44);
if (v7) {
f__say_byte(v5, 32);
}
}
if (v8) {
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_32), 0)) tn_panic(217, 9378464341, 0, 0);
f__line_game_data(v0, t_32);
}
if (v6) {
int32_t t_33 = v0->f5;
v10 = t_33;
int32_t t_34 = v0->f4;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 9378464344, t_35, l_31);
int32_t t_36 = ((S_game_data_ShortRow *)d_31)[t_35].f1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v10, t_36, &t_37), 0)) tn_panic(217, 9378464344, 0, 0);
v0->f5 = t_37;
int32_t t_38 = v0->f4;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 9378464345, 0, 0);
v0->f4 = t_39;
tn_arr * t_40 = v0->f2;
int32_t t_41 = v0->f5;
f__quote(v5, t_40, v10, t_41);
f__say_byte(v5, 58);
if (v2) {
f__say_byte(v5, 32);
}
}
int32_t t_42 = v0->f4;
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_31, 0)) tn_panic(1, 9378464350, t_43, l_31);
S_game_data_ShortRow t_44 = ((S_game_data_ShortRow *)d_31)[t_43];
v11 = t_44;
int32_t t_45 = v11.f0;
if ((t_45 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_46), 0)) tn_panic(217, 9378464351, 0, 0);
f__dump__1(v0, t_46, v8);
}
}

}

if (v8) {
f__line_game_data(v0, v1);
}
int32_t t_47;
uint8_t t_48 = v6;
switch (t_48) {
case INT64_C(1):
{
t_47 = 125;
break;
}
default: {
t_47 = 93;
break;
}
}
f__say_byte(v5, t_47);
}
static inline int32_t f_dump(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
S_game_data__Writer * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_game_data__Out * t_2 = tn_alloc(sizeof(S_game_data__Out));
t_2->f0 = v3;
t_2->f1 = 0;
int32_t t_3 = v2 > 0 ? v2 : 0;
S_game_data__Writer * t_4 = tn_alloc(sizeof(S_game_data__Writer));
t_4->f0 = t_2;
t_4->f1 = v0;
t_4->f2 = v1;
t_4->f3 = t_3;
t_4->f4 = 0;
t_4->f5 = 0;
v4 = t_4;
int32_t t_5 = v0->len;
if ((t_5 > 0)) {
f__dump(v4, 0, (v2 >= 0));
}
S_game_data__Out * t_6 = v4->f0;
int32_t t_7 = t_6->f1;
int32_t t_8 = t_7;
tn_release(mark); tn_del_out(dr_1); return t_8;
}
static inline void f__list_row(S_game_data__Listing * v0, int32_t v1, int32_t v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f2;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
if ((t_1 < t_3)) {
tn_arr * t_4 = v0->f0;
int32_t t_5 = v0->f2;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 9378464369, t_6, t_4->len);
((S_game_data_ShortRow *)t_4->p)[t_6] = ((S_game_data_ShortRow){ .f0 = v1, .f1 = v2 });
}
int32_t t_7 = v0->f2;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 9378464370, 0, 0);
v0->f2 = t_8;
}
static void f__list_text(S_game_data__Listing * v0, int32_t v1, tn_str * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v2->len;
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, v1, t_1);
tn_arr * t_2 = v0->f1;
v3 = t_2;
int32_t t_3 = v0->f3;
v4 = t_3;
int32_t t_4 = v2->len;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v4, t_4, &t_5), 0)) tn_panic(217, 9378464377, 0, 0);
int32_t t_6 = v3->len;
if ((t_5 <= t_6)) {
int32_t t_7 = v2->len;
int32_t t_8 = t_7;
int64_t l_9 = v3->len; void *d_9 = (void *)v3->p;
int64_t l_10 = v2->len; void *d_10 = (void *)v2->d;
int64_t t_11 = v4;
int64_t t_12 = INT64_C(0) + t_11;
if (__builtin_expect_with_probability(tn_fits_int(t_12, 0, t_8) && tn_fits(t_12, 0, t_8, l_9), 1, 1.0)) {
for (v5 = 0; v5 < t_8; v5++) { 
int64_t t_13 = ((int64_t)v4 + (int64_t)v5);
int64_t t_14 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_10, 0)) tn_panic(1, 9378464378, t_14, l_10);
int32_t t_15 = (uint8_t)((char *)d_10)[t_14];
((tn_u8 *)d_9)[t_13] = t_15;
}
} else {
for (v5 = 0; v5 < t_8; v5++) { 
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v4, v5, &t_16), 0)) tn_panic(217, 9378464378, 0, 0);
int64_t t_17 = (int64_t)t_16;
int64_t t_18 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_10, 0)) tn_panic(1, 9378464378, t_18, l_10);
int32_t t_19 = (uint8_t)((char *)d_10)[t_18];
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_9, 0)) tn_panic(1, 9378464378, t_17, l_9);
((tn_u8 *)d_9)[t_17] = t_19;
}

}

}
int32_t t_20 = v2->len;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v4, t_20, &t_21), 0)) tn_panic(217, 9378464380, 0, 0);
v0->f3 = t_21;
}
static __attribute__((always_inline)) inline void f__list_game_data__6(S_game_data__Listing * v0, S_game_data_Node * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
if ((t_1 >= 4)) {
int32_t t_2 = v1->f0;
tn_arr * t_3 = v1->f3;
int32_t t_4 = t_3->len;
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_2, t_4);
tn_arr * t_5 = v1->f3;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
{
for (v2 = 0; v2 < t_7; v2++) { 
int32_t t_8 = v1->f0;
if ((t_8 == 5)) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9378464387, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9378464388, t_13, t_12->len);
S_game_data_Node * t_14 = ((S_game_data_Node * *)t_12->p)[t_13];
tn_ks = ks; tn_ksd = 0;
f__list_game_data(v0, t_14);
}

}

} else {
int32_t t_15 = v1->f0;
uint8_t t_16 = (t_15 == 2);
if (!t_16) {
int32_t t_17 = v1->f0;
t_16 = (t_17 == 3);
}
if (t_16) {
int32_t t_18 = v1->f0;
tn_str * t_19 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, t_18, t_19);
} else {
int32_t t_20 = v1->f0;
int32_t t_21;
int32_t t_22 = v1->f0;
uint8_t t_23 = (t_22 == 1);
if (t_23) {
tn_str * t_24 = v1->f1;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,114,117,101,0 } };
t_23 = ((uint8_t)tn_streq(t_24, ((tn_str *)&s_25)));
}
uint8_t t_26 = t_23;
switch (t_26) {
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
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_20, t_21);
}
}
}
static __attribute__((always_inline)) inline void f__list_game_data__5(S_game_data__Listing * v0, S_game_data_Node * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
if ((t_1 >= 4)) {
int32_t t_2 = v1->f0;
tn_arr * t_3 = v1->f3;
int32_t t_4 = t_3->len;
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_2, t_4);
tn_arr * t_5 = v1->f3;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
{
for (v2 = 0; v2 < t_7; v2++) { 
int32_t t_8 = v1->f0;
if ((t_8 == 5)) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9378464387, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9378464388, t_13, t_12->len);
S_game_data_Node * t_14 = ((S_game_data_Node * *)t_12->p)[t_13];
tn_ks = ks; tn_ksd = 0;
f__list_game_data__6(v0, t_14);
}

}

} else {
int32_t t_15 = v1->f0;
uint8_t t_16 = (t_15 == 2);
if (!t_16) {
int32_t t_17 = v1->f0;
t_16 = (t_17 == 3);
}
if (t_16) {
int32_t t_18 = v1->f0;
tn_str * t_19 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, t_18, t_19);
} else {
int32_t t_20 = v1->f0;
int32_t t_21;
int32_t t_22 = v1->f0;
uint8_t t_23 = (t_22 == 1);
if (t_23) {
tn_str * t_24 = v1->f1;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,114,117,101,0 } };
t_23 = ((uint8_t)tn_streq(t_24, ((tn_str *)&s_25)));
}
uint8_t t_26 = t_23;
switch (t_26) {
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
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_20, t_21);
}
}
}
static __attribute__((always_inline)) inline void f__list_game_data__4(S_game_data__Listing * v0, S_game_data_Node * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
if ((t_1 >= 4)) {
int32_t t_2 = v1->f0;
tn_arr * t_3 = v1->f3;
int32_t t_4 = t_3->len;
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_2, t_4);
tn_arr * t_5 = v1->f3;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
{
for (v2 = 0; v2 < t_7; v2++) { 
int32_t t_8 = v1->f0;
if ((t_8 == 5)) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9378464387, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9378464388, t_13, t_12->len);
S_game_data_Node * t_14 = ((S_game_data_Node * *)t_12->p)[t_13];
tn_ks = ks; tn_ksd = 0;
f__list_game_data__5(v0, t_14);
}

}

} else {
int32_t t_15 = v1->f0;
uint8_t t_16 = (t_15 == 2);
if (!t_16) {
int32_t t_17 = v1->f0;
t_16 = (t_17 == 3);
}
if (t_16) {
int32_t t_18 = v1->f0;
tn_str * t_19 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, t_18, t_19);
} else {
int32_t t_20 = v1->f0;
int32_t t_21;
int32_t t_22 = v1->f0;
uint8_t t_23 = (t_22 == 1);
if (t_23) {
tn_str * t_24 = v1->f1;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,114,117,101,0 } };
t_23 = ((uint8_t)tn_streq(t_24, ((tn_str *)&s_25)));
}
uint8_t t_26 = t_23;
switch (t_26) {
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
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_20, t_21);
}
}
}
static __attribute__((always_inline)) inline void f__list_game_data__3(S_game_data__Listing * v0, S_game_data_Node * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
if ((t_1 >= 4)) {
int32_t t_2 = v1->f0;
tn_arr * t_3 = v1->f3;
int32_t t_4 = t_3->len;
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_2, t_4);
tn_arr * t_5 = v1->f3;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
{
for (v2 = 0; v2 < t_7; v2++) { 
int32_t t_8 = v1->f0;
if ((t_8 == 5)) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9378464387, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9378464388, t_13, t_12->len);
S_game_data_Node * t_14 = ((S_game_data_Node * *)t_12->p)[t_13];
tn_ks = ks; tn_ksd = 0;
f__list_game_data__4(v0, t_14);
}

}

} else {
int32_t t_15 = v1->f0;
uint8_t t_16 = (t_15 == 2);
if (!t_16) {
int32_t t_17 = v1->f0;
t_16 = (t_17 == 3);
}
if (t_16) {
int32_t t_18 = v1->f0;
tn_str * t_19 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, t_18, t_19);
} else {
int32_t t_20 = v1->f0;
int32_t t_21;
int32_t t_22 = v1->f0;
uint8_t t_23 = (t_22 == 1);
if (t_23) {
tn_str * t_24 = v1->f1;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,114,117,101,0 } };
t_23 = ((uint8_t)tn_streq(t_24, ((tn_str *)&s_25)));
}
uint8_t t_26 = t_23;
switch (t_26) {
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
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_20, t_21);
}
}
}
static __attribute__((always_inline)) inline void f__list_game_data__2(S_game_data__Listing * v0, S_game_data_Node * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
if ((t_1 >= 4)) {
int32_t t_2 = v1->f0;
tn_arr * t_3 = v1->f3;
int32_t t_4 = t_3->len;
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_2, t_4);
tn_arr * t_5 = v1->f3;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
{
for (v2 = 0; v2 < t_7; v2++) { 
int32_t t_8 = v1->f0;
if ((t_8 == 5)) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9378464387, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9378464388, t_13, t_12->len);
S_game_data_Node * t_14 = ((S_game_data_Node * *)t_12->p)[t_13];
tn_ks = ks; tn_ksd = 0;
f__list_game_data__3(v0, t_14);
}

}

} else {
int32_t t_15 = v1->f0;
uint8_t t_16 = (t_15 == 2);
if (!t_16) {
int32_t t_17 = v1->f0;
t_16 = (t_17 == 3);
}
if (t_16) {
int32_t t_18 = v1->f0;
tn_str * t_19 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, t_18, t_19);
} else {
int32_t t_20 = v1->f0;
int32_t t_21;
int32_t t_22 = v1->f0;
uint8_t t_23 = (t_22 == 1);
if (t_23) {
tn_str * t_24 = v1->f1;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,114,117,101,0 } };
t_23 = ((uint8_t)tn_streq(t_24, ((tn_str *)&s_25)));
}
uint8_t t_26 = t_23;
switch (t_26) {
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
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_20, t_21);
}
}
}
static __attribute__((always_inline)) inline void f__list_game_data__1(S_game_data__Listing * v0, S_game_data_Node * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
if ((t_1 >= 4)) {
int32_t t_2 = v1->f0;
tn_arr * t_3 = v1->f3;
int32_t t_4 = t_3->len;
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_2, t_4);
tn_arr * t_5 = v1->f3;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
{
for (v2 = 0; v2 < t_7; v2++) { 
int32_t t_8 = v1->f0;
if ((t_8 == 5)) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9378464387, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9378464388, t_13, t_12->len);
S_game_data_Node * t_14 = ((S_game_data_Node * *)t_12->p)[t_13];
tn_ks = ks; tn_ksd = 0;
f__list_game_data__2(v0, t_14);
}

}

} else {
int32_t t_15 = v1->f0;
uint8_t t_16 = (t_15 == 2);
if (!t_16) {
int32_t t_17 = v1->f0;
t_16 = (t_17 == 3);
}
if (t_16) {
int32_t t_18 = v1->f0;
tn_str * t_19 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, t_18, t_19);
} else {
int32_t t_20 = v1->f0;
int32_t t_21;
int32_t t_22 = v1->f0;
uint8_t t_23 = (t_22 == 1);
if (t_23) {
tn_str * t_24 = v1->f1;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,114,117,101,0 } };
t_23 = ((uint8_t)tn_streq(t_24, ((tn_str *)&s_25)));
}
uint8_t t_26 = t_23;
switch (t_26) {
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
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_20, t_21);
}
}
}
static void f__list_game_data(S_game_data__Listing * v0, S_game_data_Node * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
if ((t_1 >= 4)) {
int32_t t_2 = v1->f0;
tn_arr * t_3 = v1->f3;
int32_t t_4 = t_3->len;
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_2, t_4);
tn_arr * t_5 = v1->f3;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
{
for (v2 = 0; v2 < t_7; v2++) { 
int32_t t_8 = v1->f0;
if ((t_8 == 5)) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9378464387, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9378464388, t_13, t_12->len);
S_game_data_Node * t_14 = ((S_game_data_Node * *)t_12->p)[t_13];
tn_ks = ks; tn_ksd = 0;
f__list_game_data__1(v0, t_14);
}

}

} else {
int32_t t_15 = v1->f0;
uint8_t t_16 = (t_15 == 2);
if (!t_16) {
int32_t t_17 = v1->f0;
t_16 = (t_17 == 3);
}
if (t_16) {
int32_t t_18 = v1->f0;
tn_str * t_19 = v1->f1;
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, t_18, t_19);
} else {
int32_t t_20 = v1->f0;
int32_t t_21;
int32_t t_22 = v1->f0;
uint8_t t_23 = (t_22 == 1);
if (t_23) {
tn_str * t_24 = v1->f1;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,114,117,101,0 } };
t_23 = ((uint8_t)tn_streq(t_24, ((tn_str *)&s_25)));
}
uint8_t t_26 = t_23;
switch (t_26) {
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
tn_ks = ks; tn_ksd = 0;
f__list_row(v0, t_20, t_21);
}
}
}
static tn_str * f_indented(S_game_data_Node * v0, int32_t v1) {
S_game_data__Listing * v2;
tn_arr * v3;
tn_arr * v4;
tn_arr * v5;
int32_t v6;
tn_arr * v7;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_game_data_ShortRow), 9378464399);
tn_arr * t_2 = tn_del_arr_new(0, 0, 1, 4766, 9378464399);
S_game_data__Listing * t_3 = tn_alloc(sizeof(S_game_data__Listing));
t_3->f0 = t_1;
t_3->f1 = t_2;
t_3->f2 = 0;
t_3->f3 = 0;
v2 = t_3;
f__list_game_data(v2, v0);
int32_t t_4 = v2->f2;
tn_arr * t_5 = tn_arr_fill(t_4, (S_game_data_ShortRow[]){ ((S_game_data_ShortRow){ .f0 = 0, .f1 = 0 }) }, sizeof(S_game_data_ShortRow), 9378464401);
v3 = t_5;
int32_t t_6 = v2->f3;
tn_arr * t_7 = tn_arr_fill(t_6, &(uint8_t){ 0 }, 1, 9378464402);
v4 = t_7;
S_game_data__Listing * t_8 = tn_alloc(sizeof(S_game_data__Listing));
t_8->f0 = v3;
t_8->f1 = v4;
t_8->f2 = 0;
t_8->f3 = 0;
f__list_game_data(t_8, v0);
int32_t t_9 = v4->len;
int32_t t_10 = v4->len;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_9, (t_10 / 8), &t_11), 0)) tn_panic(217, 9378464405, 0, 0);
int32_t t_12 = v3->len;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(3, v1, &t_13), 0)) tn_panic(217, 9378464405, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(8, t_13, &t_14), 0)) tn_panic(217, 9378464405, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(t_12, t_14, &t_15), 0)) tn_panic(217, 9378464405, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_11, t_15, &t_16), 0)) tn_panic(217, 9378464405, 0, 0);
tn_arr * t_17 = tn_arr_fill(t_16, &(uint8_t){ 0 }, 1, 9378464405);
v5 = t_17;
int32_t t_18 = f_dump(v3, v4, v1, v5);
v6 = t_18;
int32_t t_19 = v5->len;
if ((v6 <= t_19)) {
tn_arr * t_20 = tn_arr_slice(v5, 0, (int64_t)v6, 1, 9378464407);
tn_str * t_21 = tn_str_bytes(t_20);
return t_21;
}
tn_arr * t_22 = tn_arr_fill(v6, &(uint8_t){ 0 }, 1, 9378464408);
v7 = t_22;
int32_t t_23 = f_dump(v3, v4, v1, v7);
tn_str * t_24 = tn_str_bytes(v7);
return t_24;
}
static inline uint64_t f_more_bench_inputs(uint64_t v0, tn_arr * v1, int32_t v2) {
uint64_t v3;
int32_t v4;
uint64_t v5;
uint64_t v6;
v3 = v0;
v4 = 0;
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
for (;;) { 
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_2), 0)) tn_panic(217, 26960986125, 0, 0);
if (!(t_2 <= v2)) break;
int64_t t_3 = (int64_t)v4;
int64_t i_4 = t_3;
if (__builtin_expect((uint64_t)i_4 >= (uint64_t)(l_1 > 3 ? l_1 - 3 : 0), 0)) { static const int64_t L[] = { 2348810254, 2348810254, 2348810254, 2348810254 }; int64_t k = i_4 < 0 || i_4 >= l_1 ? 0 : l_1 - i_4; tn_panic(1, L[k], i_4 + k, l_1); }
const uint8_t *p_4 = (const uint8_t *)d_1 + i_4;
uint64_t t_5 = (uint64_t)((uint64_t)p_4[0] << 0 | (uint64_t)p_4[1] << 8 | (uint64_t)p_4[2] << 16 | (uint64_t)p_4[3] << 24);
v5 = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_6), 0)) tn_panic(217, 26960986127, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_1, 0)) tn_panic(1, 26960986127, t_7, l_1);
int32_t t_8 = ((tn_u8 *)d_1)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v4, 5, &t_9), 0)) tn_panic(217, 26960986127, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_1, 0)) tn_panic(1, 26960986127, t_10, l_1);
int32_t t_11 = ((tn_u8 *)d_1)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_12), 0)) tn_panic(217, 26960986127, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_1, 0)) tn_panic(1, 26960986127, t_13, l_1);
int32_t t_14 = ((tn_u8 *)d_1)[t_13];
uint64_t t_15 = (((uint64_t)((int64_t)t_8)) | ((uint64_t)((uint64_t)((uint64_t)((int64_t)t_11)) << (8 & 63)))) | ((uint64_t)((uint64_t)((uint64_t)((int64_t)t_14)) << (16 & 63)));
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v4, 7, &t_16), 0)) tn_panic(217, 26960986127, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_1, 0)) tn_panic(1, 26960986127, t_17, l_1);
int32_t t_18 = ((tn_u8 *)d_1)[t_17];
v6 = (t_15 | ((uint64_t)((uint64_t)((uint64_t)((int64_t)t_18)) << (24 & 63))));
v3 = ((v3 ^ (v5 | ((uint64_t)((uint64_t)v6 << (32 & 63))))) * UINT64_C(1099511628211));
v3 = (v3 ^ (v3 >> (29 & 63)));
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_19), 0)) tn_panic(217, 26960986130, 0, 0);
v4 = t_19;
}


int64_t l_20 = v1->len; void *d_20 = (void *)v1->p;
for (;;) { 
if (!(v4 < v2)) break;
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_20, 0)) tn_panic(1, 26960986133, t_21, l_20);
int32_t t_22 = ((tn_u8 *)d_20)[t_21];
v3 = ((v3 ^ ((uint64_t)((int64_t)t_22))) * UINT64_C(1099511628211));
v3 = (v3 ^ (v3 >> (31 & 63)));
v4 = (v4 + 1);
}


return v3;
}
static inline uint64_t f_finish_bench_inputs(uint64_t v0, uint64_t v1) {
return (v0 ^ (v1 * ((uint64_t)UINT64_C(18397679294719823053))));
}
static tn_str * f__hex_bench_inputs(uint64_t v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
tn_arr * t_1 = tn_arr_fill(16, &(uint8_t){ 0 }, 1, 26960986143);
v1 = t_1;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 16, l_2), 1, 1.0)) {
for (v2 = 0; v2 < 16; v2++) { 
uint64_t t_3 = ((v0 >> ((60 - (4 * v2)) & 63)) & ((uint64_t)UINT64_C(15)));
if (__builtin_expect(t_3 > INT32_MAX, 0)) tn_panic(117, 26960986145, t_3, 4);
v3 = ((int32_t)t_3);
int64_t t_4 = (int64_t)v2;
int32_t t_5;
uint8_t t_6 = (v3 < 10);
switch (t_6) {
case INT64_C(1):
{
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(48, v3, &t_7), 0)) tn_panic(217, 26960986146, 0, 0);
t_5 = t_7;
break;
}
default: {
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(87, v3, &t_8), 0)) tn_panic(217, 26960986146, 0, 0);
t_5 = t_8;
break;
}
}
if (__builtin_expect((uint8_t)t_5 != t_5, 0)) tn_panic(17, 26960986146, t_5, 1);
((tn_u8 *)d_2)[t_4] = t_5;
}
} else {
for (v2 = 0; v2 < 16; v2++) { 
uint64_t t_9 = ((v0 >> ((60 - (4 * v2)) & 63)) & ((uint64_t)UINT64_C(15)));
if (__builtin_expect(t_9 > INT32_MAX, 0)) tn_panic(117, 26960986145, t_9, 4);
v3 = ((int32_t)t_9);
int64_t t_10 = (int64_t)v2;
int32_t t_11;
uint8_t t_12 = (v3 < 10);
switch (t_12) {
case INT64_C(1):
{
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(48, v3, &t_13), 0)) tn_panic(217, 26960986146, 0, 0);
t_11 = t_13;
break;
}
default: {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(87, v3, &t_14), 0)) tn_panic(217, 26960986146, 0, 0);
t_11 = t_14;
break;
}
}
if (__builtin_expect((uint8_t)t_11 != t_11, 0)) tn_panic(17, 26960986146, t_11, 1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_2, 0)) tn_panic(1, 26960986146, t_10, l_2);
((tn_u8 *)d_2)[t_10] = t_11;
}

}

tn_str * t_15 = tn_str_bytes(v1);
return t_15;
}
static E_3b611457 f__from_hex(tn_str * v0) {
uint64_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 > 16);
}
if (t_2) {
return ((E_3b611457){ .tag = 1 });
}
v1 = ((uint64_t)UINT64_C(0));
int32_t t_4 = v0->len;
int32_t t_5 = t_4;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
{
for (v2 = 0; v2 < t_5; v2++) { 
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_6, 0)) tn_panic(1, 26960986155, t_7, l_6);
int32_t t_8 = (uint8_t)((char *)d_6)[t_7];
v3 = t_8;
int32_t t_9;
uint8_t t_10 = (v3 >= 48);
if (t_10) {
t_10 = (v3 <= 57);
}
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = (v3 - 48);
break;
}
default: {
int32_t t_12;
uint8_t t_13 = (v3 >= 97);
if (t_13) {
t_13 = (v3 <= 102);
}
uint8_t t_14 = t_13;
switch (t_14) {
case INT64_C(1):
{
t_12 = (v3 - 87);
break;
}
default: {
t_12 = (-1);
break;
}
}
t_9 = t_12;
break;
}
}
v4 = t_9;
if ((v4 < 0)) {
return ((E_3b611457){ .tag = 1 });
}
v1 = (((uint64_t)((uint64_t)v1 << (4 & 63))) | ((uint64_t)((int64_t)v4)));
}

}

return ((E_3b611457){ .tag = 0, .v0_0 = v1 });
}
static S_game_data_Node * f__open_bench_inputs(tn_str * v0) {
S_game_data_Node * v1;
S_game_data_Node * v2;
S_game_data_Node * t_1;
tn_enum * t_2 = f_parse_game_data(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_f198052d *)t_3)->f0;
#else
v1 = ((V_f8039ef8 *)t_3)->f0;
#endif
t_1 = v1;
break;
}
case INT64_C(1):
{
S_game_data_Node * t_4 = f_nothing_game_data();
t_1 = t_4;
break;
}
default: __builtin_unreachable();
}
v2 = t_1;
S_game_data_Node * t_5;
int32_t t_6 = v2->f0;
uint8_t t_7 = (t_6 == 5);
switch (t_7) {
case INT64_C(1):
{
t_5 = v2;
break;
}
default: {
S_game_data_Node * t_8 = f_new_object();
t_5 = t_8;
break;
}
}
return t_5;
}
static tn_str * f__size_bench_inputs(S_game_data_Node * v0) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 115,105,122,101,0 } };
S_game_data_Node * t_2 = f_member(v0, ((tn_str *)&s_1));
tn_str * t_3 = t_2->f1;
return t_3;
}
static inline int32_t f_remembered(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
S_game_data_Node * v6;
int32_t v7;
S_game_data_Node * v8;
uint64_t v9;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_game_data_Node * t_2 = f__open_bench_inputs(v0);
v6 = t_2;
int32_t t_3 = v1->len;
int32_t t_4 = t_3;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
int64_t l_8 = v4->len; void *d_8 = (void *)v4->p;
int64_t l_9 = v5->len; void *d_9 = (void *)v5->p;
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6) && tn_fits(INT64_C(0), 0, t_4, l_7) && tn_fits(INT64_C(0), 0, t_4, l_8) && tn_fits(INT64_C(0), 0, t_4, l_9), 1, 1.0)) {
for (v7 = 0; v7 < t_4; v7++) { tn_release(m_10); tn_del_round(dr_11);
tn_str * t_12 = ((tn_str * *)d_5)[(int64_t)v7];
S_game_data_Node * t_13 = f_member(v6, t_12);
v8 = t_13;
tn_str * t_14 = f__size_bench_inputs(v8);
int64_t t_15 = ((int64_t *)d_6)[(int64_t)v7];
tn_str * t_16 = tn_str_int(t_15);
uint8_t t_17 = ((uint8_t)!tn_streq(t_14, t_16));
if (!t_17) {
static const struct { int32_t len; char d[6]; } s_18 = { 5, { 109,116,105,109,101,0 } };
static const struct { int32_t len; char d[1]; } s_19 = { 0, { 0 } };
tn_str * t_20 = f_text_in(v8, ((tn_str *)&s_18), ((tn_str *)&s_19));
tn_str * t_21 = ((tn_str * *)d_7)[(int64_t)v7];
t_17 = ((uint8_t)!tn_streq(t_20, t_21));
}
if (t_17) {
continue;
}
static const struct { int32_t len; char d[5]; } s_22 = { 4, { 104,97,115,104,0 } };
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
tn_str * t_24 = f_text_in(v8, ((tn_str *)&s_22), ((tn_str *)&s_23));
E_3b611457 t_25 = f__from_hex(t_24);
E_3b611457 t_26 = t_25;
switch (t_26.tag) {
case INT64_C(0):
{
v9 = t_26.v0_0;
int64_t t_27 = (int64_t)v7;
((uint64_t *)d_8)[t_27] = v9;
int64_t t_28 = (int64_t)v7;
((tn_u8 *)d_9)[t_28] = 1;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
} else {
for (v7 = 0; v7 < t_4; v7++) { tn_release(m_10); tn_del_round(dr_11);
int64_t t_29 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_5, 0)) tn_panic(1, 26960986175, t_29, l_5);
tn_str * t_30 = ((tn_str * *)d_5)[t_29];
S_game_data_Node * t_31 = f_member(v6, t_30);
v8 = t_31;
tn_str * t_32 = f__size_bench_inputs(v8);
int64_t t_33 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_6, 0)) tn_panic(1, 26960986176, t_33, l_6);
int64_t t_34 = ((int64_t *)d_6)[t_33];
tn_str * t_35 = tn_str_int(t_34);
uint8_t t_36 = ((uint8_t)!tn_streq(t_32, t_35));
if (!t_36) {
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 109,116,105,109,101,0 } };
static const struct { int32_t len; char d[1]; } s_38 = { 0, { 0 } };
tn_str * t_39 = f_text_in(v8, ((tn_str *)&s_37), ((tn_str *)&s_38));
int64_t t_40 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_7, 0)) tn_panic(1, 26960986176, t_40, l_7);
tn_str * t_41 = ((tn_str * *)d_7)[t_40];
t_36 = ((uint8_t)!tn_streq(t_39, t_41));
}
if (t_36) {
continue;
}
static const struct { int32_t len; char d[5]; } s_42 = { 4, { 104,97,115,104,0 } };
static const struct { int32_t len; char d[1]; } s_43 = { 0, { 0 } };
tn_str * t_44 = f_text_in(v8, ((tn_str *)&s_42), ((tn_str *)&s_43));
E_3b611457 t_45 = f__from_hex(t_44);
E_3b611457 t_46 = t_45;
switch (t_46.tag) {
case INT64_C(0):
{
v9 = t_46.v0_0;
int64_t t_47 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_8, 0)) tn_panic(1, 26960986178, t_47, l_8);
((uint64_t *)d_8)[t_47] = v9;
int64_t t_48 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_9, 0)) tn_panic(1, 26960986179, t_48, l_9);
((tn_u8 *)d_9)[t_48] = 1;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_10); tn_del_round(dr_11);
}
 tn_del_out(dr_11);
tn_arr * t_49 = v6->f2;
int32_t t_50 = t_49->len;
int32_t t_51 = t_50;
tn_release(mark); tn_del_out(dr_1); return t_51;
}
static inline S_game_data_Node * f__number_bench_inputs(tn_str * v0) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 26960986185);
tn_arr * t_2 = tn_arr_new(0, 8, 26960986185);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 26960986185);
tn_arr * t_2 = tn_arr_new(0, 4, 26960986185);
#endif
S_game_data_Node * t_3 = tn_alloc(sizeof(S_game_data_Node));
t_3->f0 = 2;
t_3->f1 = v0;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static tn_str * f_listed_bench_inputs(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
S_game_data_Node * v4;
int32_t v5;
S_game_data_Node * v6;
S_game_data_Node * v7;
tn_str * v8;
S_game_data_Node * v9;
int32_t v10;
S_game_data_Node * v11;
tn_str * v12;
S_game_data_Node * v13;
int32_t v14;
S_game_data_Node * v15;
tn_str * v16;
S_game_data_Node * v17;
int32_t v18;
S_game_data_Node * v19;
tn_str * v20;
S_game_data_Node * v21;
int32_t v22;
S_game_data_Node * t_1 = f_new_object();
v4 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
{
for (v5 = 0; v5 < t_3; v5++) { 
S_game_data_Node * t_4 = f_new_object();
v6 = t_4;
v7 = v6;
int64_t t_5 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 26960986192, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
tn_str * t_7 = tn_str_int(t_6);
S_game_data_Node * t_8 = f__number_bench_inputs(t_7);
v9 = t_8;
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 115,105,122,101,0 } };
int32_t t_10 = f_place_game_data(v7, ((tn_str *)&s_9));
v10 = t_10;
if ((v10 >= 0)) {
tn_arr * t_11 = v7->f3;
int64_t t_12 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 9378463821, t_12, t_11->len);
((S_game_data_Node * *)t_11->p)[t_12] = v9;
} else {
tn_arr * t_13 = v7->f2;
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 115,105,122,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 8);
#else
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
#endif
((tn_str * *)t_13->p)[t_13->len++] = ((tn_str *)&s_14);
tn_arr * t_15 = v7->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow(t_15, 8);
#else
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow(t_15, 4);
#endif
((S_game_data_Node * *)t_15->p)[t_15->len++] = v9;
}
int32_t t_16 = v2->len;
if ((t_16 > 0)) {
v11 = v6;
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 26960986193, t_17, v2->len);
tn_str * t_18 = ((tn_str * *)v2->p)[t_17];
S_game_data_Node * t_19 = f_text_of_game_data(t_18);
v13 = t_19;
static const struct { int32_t len; char d[6]; } s_20 = { 5, { 109,116,105,109,101,0 } };
int32_t t_21 = f_place_game_data(v11, ((tn_str *)&s_20));
v14 = t_21;
if ((v14 >= 0)) {
tn_arr * t_22 = v11->f3;
int64_t t_23 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 9378463821, t_23, t_22->len);
((S_game_data_Node * *)t_22->p)[t_23] = v13;
} else {
tn_arr * t_24 = v11->f2;
static const struct { int32_t len; char d[6]; } s_25 = { 5, { 109,116,105,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 8);
#else
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
#endif
((tn_str * *)t_24->p)[t_24->len++] = ((tn_str *)&s_25);
tn_arr * t_26 = v11->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_26->len == t_26->cap, 0)) tn_grow(t_26, 8);
#else
if (__builtin_expect(t_26->len == t_26->cap, 0)) tn_grow(t_26, 4);
#endif
((S_game_data_Node * *)t_26->p)[t_26->len++] = v13;
}
}
v15 = v6;
int64_t t_27 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 26960986194, t_27, v3->len);
uint64_t t_28 = ((uint64_t *)v3->p)[t_27];
tn_str * t_29 = f__hex_bench_inputs(t_28);
S_game_data_Node * t_30 = f_text_of_game_data(t_29);
v17 = t_30;
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 104,97,115,104,0 } };
int32_t t_32 = f_place_game_data(v15, ((tn_str *)&s_31));
v18 = t_32;
if ((v18 >= 0)) {
tn_arr * t_33 = v15->f3;
int64_t t_34 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 9378463821, t_34, t_33->len);
((S_game_data_Node * *)t_33->p)[t_34] = v17;
} else {
tn_arr * t_35 = v15->f2;
static const struct { int32_t len; char d[5]; } s_36 = { 4, { 104,97,115,104,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow(t_35, 8);
#else
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow(t_35, 4);
#endif
((tn_str * *)t_35->p)[t_35->len++] = ((tn_str *)&s_36);
tn_arr * t_37 = v15->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow(t_37, 8);
#else
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow(t_37, 4);
#endif
((S_game_data_Node * *)t_37->p)[t_37->len++] = v17;
}
v19 = v4;
int64_t t_38 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 26960986195, t_38, v0->len);
tn_str * t_39 = ((tn_str * *)v0->p)[t_38];
v20 = t_39;
int32_t t_40 = f_place_game_data(v19, v20);
v22 = t_40;
if ((v22 >= 0)) {
tn_arr * t_41 = v19->f3;
int64_t t_42 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 9378463821, t_42, t_41->len);
((S_game_data_Node * *)t_41->p)[t_42] = v6;
} else {
tn_arr * t_43 = v19->f2;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_43->len == t_43->cap, 0)) tn_grow(t_43, 8);
#else
if (__builtin_expect(t_43->len == t_43->cap, 0)) tn_grow(t_43, 4);
#endif
((tn_str * *)t_43->p)[t_43->len++] = v20;
tn_arr * t_44 = v19->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_44->len == t_44->cap, 0)) tn_grow(t_44, 8);
#else
if (__builtin_expect(t_44->len == t_44->cap, 0)) tn_grow(t_44, 4);
#endif
((S_game_data_Node * *)t_44->p)[t_44->len++] = v6;
}
}

}

tn_str * t_45 = f_indented(v4, 2);
return t_45;
}
static tn_arr * f_changed_bench_inputs(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
S_game_data_Node * v4;
tn_arr * v5;
int32_t v6;
S_game_data_Node * v7;
tn_str * v8;
S_game_data_Node * t_1 = f__open_bench_inputs(v0);
v4 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 26960986203);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 26960986203);
#endif
v5 = t_2;
int32_t t_3 = v1->len;
int32_t t_4 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
{
for (v6 = 0; v6 < t_4; v6++) { tn_release(m_5); tn_del_round(dr_6);
int64_t t_7 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 26960986205, t_7, v1->len);
tn_str * t_8 = ((tn_str * *)v1->p)[t_7];
S_game_data_Node * t_9 = f_member(v4, t_8);
v7 = t_9;
int32_t t_10 = v7->f0;
if ((t_10 != 5)) {
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 26960986207, t_11, v1->len);
tn_str * t_12 = ((tn_str * *)v1->p)[t_11];
static const struct { int32_t len; char d[8]; } s_13 = { 7, { 58,32,97,100,100,101,100,0 } };
tn_str * t_14 = tn_concat(t_12, ((tn_str *)&s_13));
tn_str * t_15 = tn_keep_str(t_14, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((tn_str * *)v5->p)[v5->len++] = t_15;
} else {
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 104,97,115,104,0 } };
static const struct { int32_t len; char d[1]; } s_17 = { 0, { 0 } };
tn_str * t_18 = f_text_in(v7, ((tn_str *)&s_16), ((tn_str *)&s_17));
int64_t t_19 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v3->len, 0)) tn_panic(1, 26960986208, t_19, v3->len);
uint64_t t_20 = ((uint64_t *)v3->p)[t_19];
tn_str * t_21 = f__hex_bench_inputs(t_20);
if (((uint8_t)!tn_streq(t_18, t_21))) {
int64_t t_22 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 26960986209, t_22, v1->len);
tn_str * t_23 = ((tn_str * *)v1->p)[t_22];
tn_str * t_24;
tn_str * t_25 = f__size_bench_inputs(v7);
int64_t t_26 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 26960986209, t_26, v2->len);
int64_t t_27 = ((int64_t *)v2->p)[t_26];
tn_str * t_28 = tn_str_int(t_27);
uint8_t t_29 = ((uint8_t)tn_streq(t_25, t_28));
switch (t_29) {
case INT64_C(1):
{
static const struct { int32_t len; char d[89]; } s_30 = { 88, { 58,32,99,111,110,116,101,110,116,32,99,104,97,110,103,101,100,44,32,115,97,109,101,32,115,105,122,101,32,40,118,101,114,116,101,120,32,111,114,100,101,114,32,111,114,32,118,97,108,117,101,115,59,32,98,97,107,101,100,32,85,86,115,32,47,32,108,105,103,104,116,32,110,111,32,108,111,110,103,101,114,32,109,97,116,99,104,41,0 } };
t_24 = ((tn_str *)&s_30);
break;
}
default: {
static const struct { int32_t len; char d[25]; } s_31 = { 24, { 58,32,99,111,110,116,101,110,116,32,99,104,97,110,103,101,100,32,40,115,105,122,101,32,0 } };
tn_str * t_32;
tn_str * t_33 = f__size_bench_inputs(v7);
static const struct { int32_t len; char d[1]; } s_34 = { 0, { 0 } };
uint8_t t_35 = ((uint8_t)tn_streq(t_33, ((tn_str *)&s_34)));
switch (t_35) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 48,0 } };
t_32 = ((tn_str *)&s_36);
break;
}
default: {
tn_str * t_37 = f__size_bench_inputs(v7);
t_32 = t_37;
break;
}
}
static const struct { int32_t len; char d[5]; } s_38 = { 4, { 32,45,62,32,0 } };
int64_t t_39 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v2->len, 0)) tn_panic(1, 26960986210, t_39, v2->len);
int64_t t_40 = ((int64_t *)v2->p)[t_39];
_Alignas(8) char b_41[72];
tn_str * t_42 = tn_str_int_at(b_41, t_40);
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 41,0 } };
tn_str * t_44 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_31), t_32, ((tn_str *)&s_38), t_42, ((tn_str *)&s_43) }, 5);
t_24 = t_44;
break;
}
}
tn_str * t_45 = tn_concat(t_23, t_24);
tn_str * t_46 = tn_keep_str(t_45, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((tn_str * *)v5->p)[v5->len++] = t_46;
}
}
}
tn_release(m_5); tn_del_round(dr_6);
}
tn_side_exit(&sv0); tn_del_out(dr_6);
tn_arr * t_47 = v4->f2;
tn_arr * t_48 = t_47;
for (int64_t it_48 = 0; it_48 < t_48->len; it_48++) { 
v8 = ((tn_str * *)t_48->p)[it_48];
uint8_t t_49 = tn_index_str(v1, (int64_t)v8) >= 0;
if ((!t_49)) {
static const struct { int32_t len; char d[10]; } s_50 = { 9, { 58,32,114,101,109,111,118,101,100,0 } };
tn_str * t_51 = tn_concat(v8, ((tn_str *)&s_50));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((tn_str * *)v5->p)[v5->len++] = t_51;
}
}


return v5;
}
static S_game_data_Node * f__without_bench_inputs(S_game_data_Node * v0, tn_arr * v1) {
S_game_data_Node * v2;
tn_str * v3;
v2 = v0;
tn_arr * t_1 = v1;
for (int64_t it_1 = 0; it_1 < t_1->len; it_1++) { 
v3 = ((tn_str * *)t_1->p)[it_1];
S_game_data_Node * t_2 = f_without_game_data(v2, v3);
v2 = t_2;
}


return v2;
}
static tn_enum * f_light_recipe(tn_str * v0) {
tn_str * v1;
S_game_data_Node * v2;
S_game_data_Node * v3;
S_game_data_Node * v4;
uint8_t v5;
S_game_data_Node * v6;
S_game_data_Node * v7;
S_game_data_Node * v8;
S_game_data_Node * v9;
S_game_data_Node * v10;
S_game_data_Node * v11;
int32_t v12;
S_game_data_Node * v13;
S_game_data_Node * v14;
tn_str * v15;
S_game_data_Node * v16;
int32_t v17;
S_game_data_Node * v18;
tn_str * v19;
S_game_data_Node * v20;
int32_t v21;
S_game_data_Node * t_1;
tn_enum * t_2 = f_parse_game_data(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_f198052d *)t_3)->f0;
#else
v2 = ((V_f8039ef8 *)t_3)->f0;
#endif
t_1 = v2;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_93a359bc_73 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_21));
#else
v1 = ((V_ea9277c9_73 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_4)->f0 = v1;
#else
((V_ea9277c9_21 *)t_4)->f0 = v1;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 99,97,109,101,114,97,115,0 } };
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 112,111,115,116,102,120,0 } };
static const struct { int32_t len; char d[3]; } s_7 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[9]; } s_8 = { 8, { 115,117,110,83,116,117,100,121,0 } };
static const struct { int32_t len; char d[14]; } s_9 = { 13, { 109,101,115,104,79,99,99,108,117,115,105,111,110,0 } };
static const struct { int32_t len; char d[16]; } s_10 = { 15, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,0 } };
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 108,111,111,107,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_12 = tn_arr_new(7, 8, 26960986228);
#else
tn_arr * t_12 = tn_arr_new(7, 4, 26960986228);
#endif
((tn_str * *)t_12->p)[0] = ((tn_str *)&s_5);
((tn_str * *)t_12->p)[1] = ((tn_str *)&s_6);
((tn_str * *)t_12->p)[2] = ((tn_str *)&s_7);
((tn_str * *)t_12->p)[3] = ((tn_str *)&s_8);
((tn_str * *)t_12->p)[4] = ((tn_str *)&s_9);
((tn_str * *)t_12->p)[5] = ((tn_str *)&s_10);
((tn_str * *)t_12->p)[6] = ((tn_str *)&s_11);
S_game_data_Node * t_13 = f__without_bench_inputs(t_1, t_12);
v3 = t_13;
int32_t t_14 = v3->f0;
if ((t_14 != 5)) {
S_game_data_Node * t_15 = f_new_object();
v3 = t_15;
}
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 109,111,100,101,108,115,0 } };
uint8_t t_17 = f_has_name_game_data(v3, ((tn_str *)&s_16));
if (t_17) {
S_game_data_Node * t_18 = f_new_list();
v4 = t_18;
v5 = 0;
static const struct { int32_t len; char d[7]; } s_19 = { 6, { 109,111,100,101,108,115,0 } };
S_game_data_Node * t_20 = f_member(v3, ((tn_str *)&s_19));
v6 = t_20;
int32_t t_21 = v6->f0;
if ((t_21 == 4)) {
tn_arr * t_22 = v6->f3;
tn_arr * t_23 = t_22;
for (int64_t it_23 = 0; it_23 < t_23->len; it_23++) { 
v7 = ((S_game_data_Node * *)t_23->p)[it_23];
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 98,97,107,101,0 } };
S_game_data_Node * t_25 = f_member(v7, ((tn_str *)&s_24));
v8 = t_25;
int32_t t_26 = v8->f0;
uint8_t t_27 = (t_26 == 1);
if (t_27) {
tn_str * t_28 = v8->f1;
static const struct { int32_t len; char d[5]; } s_29 = { 4, { 116,114,117,101,0 } };
t_27 = ((uint8_t)!tn_streq(t_28, ((tn_str *)&s_29)));
}
if (t_27) {
v5 = 1;
continue;
}
static const struct { int32_t len; char d[14]; } s_30 = { 13, { 109,101,115,104,79,99,99,108,117,115,105,111,110,0 } };
S_game_data_Node * t_31 = f_without_game_data(v7, ((tn_str *)&s_30));
v9 = t_31;
static const struct { int32_t len; char d[10]; } s_32 = { 9, { 109,97,116,101,114,105,97,108,115,0 } };
uint8_t t_33 = f_has_name_game_data(v9, ((tn_str *)&s_32));
if (t_33) {
static const struct { int32_t len; char d[10]; } s_34 = { 9, { 109,97,116,101,114,105,97,108,115,0 } };
S_game_data_Node * t_35 = f_member(v9, ((tn_str *)&s_34));
v10 = t_35;
S_game_data_Node * t_36 = f_new_object();
v11 = t_36;
tn_arr * t_37 = v10->f2;
int32_t t_38 = t_37->len;
int32_t t_39 = t_38;
{
for (v12 = 0; v12 < t_39; v12++) { 
tn_arr * t_40 = v10->f3;
int64_t t_41 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 26960986246, t_41, t_40->len);
S_game_data_Node * t_42 = ((S_game_data_Node * *)t_40->p)[t_41];
static const struct { int32_t len; char d[10]; } s_43 = { 9, { 114,111,117,103,104,110,101,115,115,0 } };
S_game_data_Node * t_44 = f_without_game_data(t_42, ((tn_str *)&s_43));
v13 = t_44;
tn_arr * t_45 = v13->f2;
int32_t t_46 = t_45->len;
if ((t_46 > 0)) {
v14 = v11;
tn_arr * t_47 = v10->f2;
int64_t t_48 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 26960986247, t_48, t_47->len);
tn_str * t_49 = ((tn_str * *)t_47->p)[t_48];
v15 = t_49;
int32_t t_50 = f_place_game_data(v14, v15);
v17 = t_50;
if ((v17 >= 0)) {
tn_arr * t_51 = v14->f3;
int64_t t_52 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 9378463821, t_52, t_51->len);
((S_game_data_Node * *)t_51->p)[t_52] = v13;
} else {
tn_arr * t_53 = v14->f2;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_53->len == t_53->cap, 0)) tn_grow(t_53, 8);
#else
if (__builtin_expect(t_53->len == t_53->cap, 0)) tn_grow(t_53, 4);
#endif
((tn_str * *)t_53->p)[t_53->len++] = v15;
tn_arr * t_54 = v14->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_54->len == t_54->cap, 0)) tn_grow(t_54, 8);
#else
if (__builtin_expect(t_54->len == t_54->cap, 0)) tn_grow(t_54, 4);
#endif
((S_game_data_Node * *)t_54->p)[t_54->len++] = v13;
}
}
}

}

tn_arr * t_55 = v11->f2;
int32_t t_56 = t_55->len;
if ((t_56 == 0)) {
static const struct { int32_t len; char d[10]; } s_57 = { 9, { 109,97,116,101,114,105,97,108,115,0 } };
S_game_data_Node * t_58 = f_without_game_data(v9, ((tn_str *)&s_57));
v9 = t_58;
} else {
v18 = v9;
static const struct { int32_t len; char d[10]; } s_59 = { 9, { 109,97,116,101,114,105,97,108,115,0 } };
int32_t t_60 = f_place_game_data(v18, ((tn_str *)&s_59));
v21 = t_60;
if ((v21 >= 0)) {
tn_arr * t_61 = v18->f3;
int64_t t_62 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 9378463821, t_62, t_61->len);
((S_game_data_Node * *)t_61->p)[t_62] = v11;
} else {
tn_arr * t_63 = v18->f2;
static const struct { int32_t len; char d[10]; } s_64 = { 9, { 109,97,116,101,114,105,97,108,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_63->len == t_63->cap, 0)) tn_grow(t_63, 8);
#else
if (__builtin_expect(t_63->len == t_63->cap, 0)) tn_grow(t_63, 4);
#endif
((tn_str * *)t_63->p)[t_63->len++] = ((tn_str *)&s_64);
tn_arr * t_65 = v18->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_65->len == t_65->cap, 0)) tn_grow(t_65, 8);
#else
if (__builtin_expect(t_65->len == t_65->cap, 0)) tn_grow(t_65, 4);
#endif
((S_game_data_Node * *)t_65->p)[t_65->len++] = v11;
}
}
}
tn_arr * t_66 = v4->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_66->len == t_66->cap, 0)) tn_grow(t_66, 8);
#else
if (__builtin_expect(t_66->len == t_66->cap, 0)) tn_grow(t_66, 4);
#endif
((S_game_data_Node * *)t_66->p)[t_66->len++] = v9;
}


}
uint8_t t_67 = v5;
if (t_67) {
tn_arr * t_68 = v4->f3;
int32_t t_69 = t_68->len;
t_67 = (t_69 == 0);
}
if (t_67) {
static const struct { int32_t len; char d[7]; } s_70 = { 6, { 109,111,100,101,108,115,0 } };
S_game_data_Node * t_71 = f_without_game_data(v3, ((tn_str *)&s_70));
v3 = t_71;
} else {
static const struct { int32_t len; char d[7]; } s_72 = { 6, { 109,111,100,101,108,115,0 } };
f_put_game_data(v3, ((tn_str *)&s_72), v4);
}
}
static const struct { int32_t len; char d[8]; } s_73 = { 7, { 112,114,111,98,101,71,73,0 } };
static const struct { int32_t len; char d[8]; } s_74 = { 7, { 112,114,111,98,101,71,73,0 } };
S_game_data_Node * t_75 = f_member(v3, ((tn_str *)&s_74));
static const struct { int32_t len; char d[8]; } s_76 = { 7, { 113,117,97,108,105,116,121,0 } };
static const struct { int32_t len; char d[7]; } s_77 = { 6, { 112,111,105,110,116,115,0 } };
static const struct { int32_t len; char d[4]; } s_78 = { 3, { 115,117,110,0 } };
static const struct { int32_t len; char d[4]; } s_79 = { 3, { 115,107,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_80 = tn_arr_new(4, 8, 26960986256);
#else
tn_arr * t_80 = tn_arr_new(4, 4, 26960986256);
#endif
((tn_str * *)t_80->p)[0] = ((tn_str *)&s_76);
((tn_str * *)t_80->p)[1] = ((tn_str *)&s_77);
((tn_str * *)t_80->p)[2] = ((tn_str *)&s_78);
((tn_str * *)t_80->p)[3] = ((tn_str *)&s_79);
S_game_data_Node * t_81 = f__without_bench_inputs(t_75, t_80);
f_put_game_data(v3, ((tn_str *)&s_73), t_81);
tn_str * t_82 = f_indented(v3, 2);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_83 = tn_alloc(sizeof(V_93a359bc_20));
#else
tn_enum * t_83 = tn_alloc(sizeof(V_ea9277c9_20));
#endif
t_83->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_20 *)t_83)->f0 = t_82;
#else
((V_ea9277c9_20 *)t_83)->f0 = t_82;
#endif
return t_83;
}
static inline void f__error_bench_recipe(S_bench_recipe__Check * v0, tn_str * v1, tn_str * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 101,114,114,111,114,0 } };
tn_str * t_3 = tn_keep_str(((tn_str *)&s_2), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_3;
tn_arr * t_4 = v0->f0;
tn_str * t_5 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 8, ks);
#else
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 4, ks);
#endif
((tn_str * *)t_4->p)[t_4->len++] = t_5;
tn_arr * t_6 = v0->f0;
tn_str * t_7 = tn_keep_ks(v2, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 8, ks);
#else
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 4, ks);
#endif
((tn_str * *)t_6->p)[t_6->len++] = t_7;
}
static inline void f__warn_bench_recipe(S_bench_recipe__Check * v0, tn_str * v1, tn_str * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 119,97,114,110,105,110,103,0 } };
tn_str * t_3 = tn_keep_str(((tn_str *)&s_2), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_3;
tn_arr * t_4 = v0->f0;
tn_str * t_5 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 8, ks);
#else
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 4, ks);
#endif
((tn_str * *)t_4->p)[t_4->len++] = t_5;
tn_arr * t_6 = v0->f0;
tn_str * t_7 = tn_keep_ks(v2, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 8, ks);
#else
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 4, ks);
#endif
((tn_str * *)t_6->p)[t_6->len++] = t_7;
}
static inline int32_t f__low_bench_recipe(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 >= 65);
if (t_2) {
t_2 = (v0 <= 90);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v0, 32, &t_4), 0)) tn_panic(217, 82376130685, 0, 0);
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
static inline int32_t f__apart_bench_recipe(tn_str * v0, tn_str * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1->len;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 82376130689, 0, 0);
tn_arr * t_4 = tn_arr_fill(t_3, &(int32_t){ 0 }, 4, 82376130689);
v2 = t_4;
int32_t t_5 = v1->len;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 82376130690, 0, 0);
int32_t t_7 = t_6;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_7, l_8), 1, 1.0)) {
for (v3 = 0; v3 < t_7; v3++) { 
int64_t t_9 = (int64_t)v3;
((int32_t *)d_8)[t_9] = v3;
}
} else {
for (v3 = 0; v3 < t_7; v3++) { 
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_8, 0)) tn_panic(1, 82376130690, t_10, l_8);
((int32_t *)d_8)[t_10] = v3;
}

}

int32_t t_11 = v0->len;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 82376130691, 0, 0);
int32_t t_13 = t_12;
int64_t l_14 = v2->len; void *d_14 = (void *)v2->p;
int64_t l_15 = v0->len; void *d_15 = (void *)v0->d;
int64_t l_16 = v1->len; void *d_16 = (void *)v1->d;
{
for (v4 = 1; v4 < t_13; v4++) { 
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_14, 0)) tn_panic(1, 82376130692, t_17, l_14);
int32_t t_18 = ((int32_t *)d_14)[t_17];
v5 = t_18;
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_14, 0)) tn_panic(1, 82376130693, t_19, l_14);
((int32_t *)d_14)[t_19] = v4;
int32_t t_20 = v1->len;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 1, &t_21), 0)) tn_panic(217, 82376130694, 0, 0);
int32_t t_22 = t_21;
int64_t t_23 = 1;
int64_t t_24 = INT64_C(0) - t_23;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 1, t_22, l_14) && tn_fits(t_24, 1, t_22, l_14), 1, 1.0)) {
for (v6 = 1; v6 < t_22; v6++) { 
int32_t t_25 = ((int32_t *)d_14)[(int64_t)v6];
v7 = t_25;
int64_t t_26 = (int64_t)v6;
int32_t t_27 = ((int32_t *)d_14)[(int64_t)v6];
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, 1, &t_28), 0)) tn_panic(217, 82376130696, 0, 0);
int32_t t_29 = ((int32_t *)d_14)[((int64_t)v6 - (int64_t)1)];
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, 1, &t_30), 0)) tn_panic(217, 82376130696, 0, 0);
int32_t t_31 = t_30 < t_28 ? t_30 : t_28;
int32_t t_32;
int64_t t_33 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_15, 0)) tn_panic(1, 82376130696, t_33, l_15);
int32_t t_34 = (uint8_t)((char *)d_15)[t_33];
int32_t t_35 = f__low_bench_recipe(t_34);
int64_t t_36 = ((int64_t)v6 - (int64_t)1);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_16, 0)) tn_panic(1, 82376130696, t_36, l_16);
int32_t t_37 = (uint8_t)((char *)d_16)[t_36];
int32_t t_38 = f__low_bench_recipe(t_37);
uint8_t t_39 = (t_35 == t_38);
switch (t_39) {
case INT64_C(1):
{
t_32 = 0;
break;
}
default: {
t_32 = 1;
break;
}
}
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v5, t_32, &t_40), 0)) tn_panic(217, 82376130696, 0, 0);
int32_t t_41 = t_40 < t_31 ? t_40 : t_31;
((int32_t *)d_14)[t_26] = t_41;
v5 = v7;
}
} else {
for (v6 = 1; v6 < t_22; v6++) { 
int64_t t_42 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_14, 0)) tn_panic(1, 82376130695, t_42, l_14);
int32_t t_43 = ((int32_t *)d_14)[t_42];
v7 = t_43;
int64_t t_44 = (int64_t)v6;
int64_t t_45 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_14, 0)) tn_panic(1, 82376130696, t_45, l_14);
int32_t t_46 = ((int32_t *)d_14)[t_45];
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, 1, &t_47), 0)) tn_panic(217, 82376130696, 0, 0);
int64_t t_48 = ((int64_t)v6 - (int64_t)1);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_14, 0)) tn_panic(1, 82376130696, t_48, l_14);
int32_t t_49 = ((int32_t *)d_14)[t_48];
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, 1, &t_50), 0)) tn_panic(217, 82376130696, 0, 0);
int32_t t_51 = t_50 < t_47 ? t_50 : t_47;
int32_t t_52;
int64_t t_53 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_15, 0)) tn_panic(1, 82376130696, t_53, l_15);
int32_t t_54 = (uint8_t)((char *)d_15)[t_53];
int32_t t_55 = f__low_bench_recipe(t_54);
int64_t t_56 = ((int64_t)v6 - (int64_t)1);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_16, 0)) tn_panic(1, 82376130696, t_56, l_16);
int32_t t_57 = (uint8_t)((char *)d_16)[t_56];
int32_t t_58 = f__low_bench_recipe(t_57);
uint8_t t_59 = (t_55 == t_58);
switch (t_59) {
case INT64_C(1):
{
t_52 = 0;
break;
}
default: {
t_52 = 1;
break;
}
}
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v5, t_52, &t_60), 0)) tn_panic(217, 82376130696, 0, 0);
int32_t t_61 = t_60 < t_51 ? t_60 : t_51;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_14, 0)) tn_panic(1, 82376130696, t_44, l_14);
((int32_t *)d_14)[t_44] = t_61;
v5 = v7;
}

}

}

}

int32_t t_62 = v1->len;
int64_t t_63 = (int64_t)t_62;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v2->len, 0)) tn_panic(1, 82376130700, t_63, v2->len);
int32_t t_64 = ((int32_t *)v2->p)[t_63];
int32_t t_65 = t_64;
tn_release(mark); tn_del_out(dr_1); return t_65;
}
static inline uint8_t f__is_note(tn_str * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[3]; } s_2 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 97,115,115,101,116,76,111,99,107,0 } };
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 36,115,99,104,101,109,97,0 } };
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 99,111,109,109,101,110,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(4, 8, 82376130705);
#else
tn_arr * t_6 = tn_arr_new(4, 4, 82376130705);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_2);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_3);
((tn_str * *)t_6->p)[2] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[3] = ((tn_str *)&s_5);
uint8_t t_7 = tn_index_str(t_6, (int64_t)v0) >= 0;
if (t_7) {
uint8_t t_8 = 1;
tn_release(mark); tn_del_out(dr_1); return t_8;
}
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 78,111,116,101,0 } };
uint8_t t_10 = tn_ends(v0, ((tn_str *)&s_9));
uint8_t t_11 = t_10;
if (t_11) {
int32_t t_12 = v0->len;
t_11 = (t_12 > 4);
}
uint8_t t_13 = t_11;
if (!t_13) {
static const struct { int32_t len; char d[12]; } s_14 = { 11, { 70,105,110,103,101,114,112,114,105,110,116,0 } };
uint8_t t_15 = tn_ends(v0, ((tn_str *)&s_14));
uint8_t t_16 = t_15;
if (t_16) {
int32_t t_17 = v0->len;
t_16 = (t_17 > 11);
}
t_13 = t_16;
}
uint8_t t_18 = t_13;
tn_release(mark); tn_del_out(dr_1); return t_18;
}
static inline double f__number_bench_recipe(S_json_tree_Tree * v0, double v1) {
double t_1;
int32_t t_2 = v0->f0;
uint8_t t_3 = (t_2 == 2);
switch (t_3) {
case INT64_C(1):
{
double t_4 = f_number_of_json_tree(v0);
t_1 = t_4;
break;
}
default: {
t_1 = v1;
break;
}
}
return t_1;
}
static inline uint8_t f__finite_bench_recipe(S_json_tree_Tree * v0) {
double v1;
double t_1 = f_number_of_json_tree(v0);
v1 = t_1;
int32_t t_2 = v0->f0;
uint8_t t_3 = (t_2 == 2);
if (t_3) {
tn_str * t_4 = v0->f1;
uint8_t t_5 = tn_is_float(t_4, 82376130713);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
t_6 = ((v1 - v1) == (0.0));
}
return t_6;
}
static inline uint8_t f__within_bench_recipe(S_json_tree_Tree * v0, double v1, double v2) {
uint8_t t_1 = f__finite_bench_recipe(v0);
uint8_t t_2 = t_1;
if (t_2) {
double t_3 = f_number_of_json_tree(v0);
t_2 = (t_3 >= v1);
}
uint8_t t_4 = t_2;
if (t_4) {
double t_5 = f_number_of_json_tree(v0);
t_4 = (t_5 <= v2);
}
return t_4;
}
static inline uint8_t f__above_zero(S_json_tree_Tree * v0) {
uint8_t t_1 = f__finite_bench_recipe(v0);
uint8_t t_2 = t_1;
if (t_2) {
double t_3 = f_number_of_json_tree(v0);
t_2 = ((uint8_t)tn_lt_f64((0.0), t_3));
}
return t_2;
}
static inline uint8_t f__whole_within(S_json_tree_Tree * v0, double v1, double v2) {
uint8_t t_1 = f__within_bench_recipe(v0, v1, v2);
uint8_t t_2 = t_1;
if (t_2) {
double t_3 = f_number_of_json_tree(v0);
double t_4 = floor(t_3);
double t_5 = f_number_of_json_tree(v0);
t_2 = (t_4 == t_5);
}
return t_2;
}
static inline uint8_t f__three_bench_recipe(S_json_tree_Tree * v0) {
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 == 4);
if (t_2) {
tn_arr * t_3 = v0->f3;
int32_t t_4 = t_3->len;
t_2 = (t_4 == 3);
}
uint8_t t_5 = t_2;
if (t_5) {
tn_arr * t_6 = v0->f3;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 82376130724, t_7, t_6->len);
S_json_tree_Tree * t_8 = ((S_json_tree_Tree * *)t_6->p)[t_7];
uint8_t t_9 = f__finite_bench_recipe(t_8);
t_5 = t_9;
}
uint8_t t_10 = t_5;
if (t_10) {
tn_arr * t_11 = v0->f3;
int64_t t_12 = (int64_t)1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 82376130724, t_12, t_11->len);
S_json_tree_Tree * t_13 = ((S_json_tree_Tree * *)t_11->p)[t_12];
uint8_t t_14 = f__finite_bench_recipe(t_13);
t_10 = t_14;
}
uint8_t t_15 = t_10;
if (t_15) {
tn_arr * t_16 = v0->f3;
int64_t t_17 = (int64_t)2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 82376130724, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
uint8_t t_19 = f__finite_bench_recipe(t_18);
t_15 = t_19;
}
return t_15;
}
static inline uint8_t f__flag_bench_recipe(S_json_tree_Tree * v0, tn_str * v1, uint8_t v2) {
S_json_tree_Tree * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_json_tree_Tree * t_2 = f_part_json_tree(v0, v1);
v3 = t_2;
uint8_t t_3;
int32_t t_4 = v3->f0;
uint8_t t_5 = (t_4 == 1);
switch (t_5) {
case INT64_C(1):
{
tn_str * t_6 = v3->f1;
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
t_3 = ((uint8_t)!tn_streq(t_6, ((tn_str *)&s_7)));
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
static inline uint8_t f__is_kind_bench_recipe(tn_str * v0, S_json_tree_Tree * v1) {
uint8_t t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 110,117,109,98,101,114,0 } };
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 105,110,116,101,103,101,114,0 } };
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 98,111,111,108,101,97,110,0 } };
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 115,116,114,105,110,103,0 } };
static const struct { int32_t len; char d[10]; } s_7 = { 9, { 91,120,44,32,121,44,32,122,93,0 } };
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 97,114,114,97,121,0 } };
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 111,98,106,101,99,116,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
uint8_t t_10 = f__finite_bench_recipe(v1);
t_1 = t_10;
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
uint8_t t_11 = f__finite_bench_recipe(v1);
uint8_t t_12 = t_11;
if (t_12) {
double t_13 = f_number_of_json_tree(v1);
double t_14 = floor(t_13);
double t_15 = f_number_of_json_tree(v1);
t_12 = (t_14 == t_15);
}
t_1 = t_12;
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
int32_t t_16 = v1->f0;
t_1 = (t_16 == 1);
} else
if (tn_streq(t_2, ((tn_str *)&s_6))) {
int32_t t_17 = v1->f0;
t_1 = (t_17 == 3);
} else
if (tn_streq(t_2, ((tn_str *)&s_7))) {
uint8_t t_18 = f__three_bench_recipe(v1);
t_1 = t_18;
} else
if (tn_streq(t_2, ((tn_str *)&s_8))) {
int32_t t_19 = v1->f0;
t_1 = (t_19 == 4);
} else
if (tn_streq(t_2, ((tn_str *)&s_9))) {
int32_t t_20 = v1->f0;
t_1 = (t_20 == 5);
} else
if (1) {
t_1 = 1;
} else
__builtin_unreachable();
return t_1;
}
static inline uint8_t f__is_profile(tn_str * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[9]; } s_2 = { 8, { 98,97,115,101,108,105,110,101,0 } };
static const struct { int32_t len; char d[4]; } s_3 = { 3, { 104,100,114,0 } };
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 102,117,108,108,0 } };
static const struct { int32_t len; char d[4]; } s_5 = { 3, { 108,111,119,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(4, 8, 82376130744);
#else
tn_arr * t_6 = tn_arr_new(4, 4, 82376130744);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_2);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_3);
((tn_str * *)t_6->p)[2] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[3] = ((tn_str *)&s_5);
uint8_t t_7 = tn_index_str(t_6, (int64_t)v0) >= 0;
uint8_t t_8 = t_7;
tn_release(mark); tn_del_out(dr_1); return t_8;
}
static void f__top_bench_recipe(S_bench_recipe__Check * v0, S_json_tree_Tree * v1) {
int32_t v2;
tn_str * v3;
int32_t v4;
int32_t v5;
tn_str * v6;
int32_t v7;
int32_t v8;
int32_t v9;
S_json_tree_Tree * v10;
int32_t v11;
tn_str * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v1->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5);
tn_arr * t_6 = v1->f2;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 82376130748, t_7, t_6->len);
tn_str * t_8 = ((tn_str * *)t_6->p)[t_7];
v3 = t_8;
v4 = (-1);
S_0globals * t_9 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_10 = t_9->f25;
int32_t t_11 = t_10->len;
int32_t t_12 = (t_11 / 4);
int64_t t_13 = INT64_C(0) * 4;
{
for (v5 = 0; v5 < t_12; v5++) { 
S_0globals * t_14 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_15 = t_14->f25;
int64_t t_16 = ((int64_t)v5 * (int64_t)4);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 82376130751, t_16, t_15->len);
tn_str * t_17 = ((tn_str * *)t_15->p)[t_16];
if (((uint8_t)tn_streq(t_17, v3))) {
v4 = (v5 * 4);
}
}

}

if ((v4 >= 0)) {
S_0globals * t_18 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_19 = t_18->f25;
int64_t t_20 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 82376130754, t_20, t_19->len);
tn_str * t_21 = ((tn_str * *)t_19->p)[t_20];
tn_arr * t_22 = v1->f3;
int64_t t_23 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 82376130754, t_23, t_22->len);
S_json_tree_Tree * t_24 = ((S_json_tree_Tree * *)t_22->p)[t_23];
uint8_t t_25 = f__is_kind_bench_recipe(t_21, t_24);
if ((!t_25)) {
static const struct { int32_t len; char d[10]; } s_26 = { 9, { 101,120,112,101,99,116,101,100,32,0 } };
S_0globals * t_27 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_28 = t_27->f25;
int64_t t_29 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 82376130754, t_29, t_28->len);
tn_str * t_30 = ((tn_str * *)t_28->p)[t_29];
tn_str * t_31 = tn_concat(((tn_str *)&s_26), t_30);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, v3, t_31);
}
continue;
}
uint8_t t_32 = f__is_note(v3);
if (t_32) {
continue;
}
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
v6 = ((tn_str *)&s_33);
v7 = 99;
S_0globals * t_34 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_35 = t_34->f25;
int32_t t_36 = t_35->len;
int32_t t_37 = (t_36 / 4);
int64_t t_38 = INT64_C(0) * 4;
int64_t t_39 = INT64_C(0) * 4;
{
for (v8 = 0; v8 < t_37; v8++) { 
S_0globals * t_40 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_41 = t_40->f25;
int64_t t_42 = ((int64_t)v8 * (int64_t)4);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 82376130761, t_42, t_41->len);
tn_str * t_43 = ((tn_str * *)t_41->p)[t_42];
int32_t t_44 = f__apart_bench_recipe(v3, t_43);
v9 = t_44;
if ((v9 < v7)) {
v7 = v9;
S_0globals * t_45 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_46 = t_45->f25;
int64_t t_47 = ((int64_t)v8 * (int64_t)4);
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 82376130764, t_47, t_46->len);
tn_str * t_48 = ((tn_str * *)t_46->p)[t_47];
v6 = t_48;
}
}

}

static const struct { int32_t len; char d[21]; } s_49 = { 20, { 117,110,107,110,111,119,110,32,107,101,121,44,32,105,103,110,111,114,101,100,0 } };
tn_str * t_50;
uint8_t t_51 = (v7 <= 3);
switch (t_51) {
case INT64_C(1):
{
static const struct { int32_t len; char d[17]; } s_52 = { 16, { 32,40,100,105,100,32,121,111,117,32,109,101,97,110,32,34,0 } };
static const struct { int32_t len; char d[4]; } s_53 = { 3, { 34,63,41,0 } };
tn_str * t_54 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_52), v6, ((tn_str *)&s_53) }, 3);
t_50 = t_54;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_55 = { 0, { 0 } };
t_50 = ((tn_str *)&s_55);
break;
}
}
tn_str * t_56 = tn_concat(((tn_str *)&s_49), t_50);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__warn_bench_recipe(v0, v3, t_56);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
static const struct { int32_t len; char d[6]; } s_57 = { 5, { 109,111,100,101,108,0 } };
uint8_t t_58 = f_has_name_json_tree(v1, ((tn_str *)&s_57));
uint8_t t_59 = (!t_58);
if (t_59) {
static const struct { int32_t len; char d[14]; } s_60 = { 13, { 103,101,111,109,101,116,114,121,83,99,101,110,101,0 } };
uint8_t t_61 = f_has_name_json_tree(v1, ((tn_str *)&s_60));
t_59 = (!t_61);
}
if (t_59) {
static const struct { int32_t len; char d[6]; } s_62 = { 5, { 109,111,100,101,108,0 } };
static const struct { int32_t len; char d[45]; } s_63 = { 44, { 114,101,113,117,105,114,101,100,32,40,109,97,105,110,32,103,108,84,70,32,109,111,100,101,108,44,32,111,114,32,103,101,111,109,101,116,114,121,83,99,101,110,101,41,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_62), ((tn_str *)&s_63));
}
static const struct { int32_t len; char d[11]; } s_64 = { 10, { 119,101,98,80,114,111,102,105,108,101,0 } };
uint8_t t_65 = f_has_name_json_tree(v1, ((tn_str *)&s_64));
uint8_t t_66 = t_65;
if (t_66) {
static const struct { int32_t len; char d[11]; } s_67 = { 10, { 119,101,98,80,114,111,102,105,108,101,0 } };
static const struct { int32_t len; char d[1]; } s_68 = { 0, { 0 } };
tn_str * t_69 = f_text_of_json_tree(v1, ((tn_str *)&s_67), ((tn_str *)&s_68));
uint8_t t_70 = f__is_profile(t_69);
t_66 = (!t_70);
}
if (t_66) {
static const struct { int32_t len; char d[11]; } s_71 = { 10, { 119,101,98,80,114,111,102,105,108,101,0 } };
static const struct { int32_t len; char d[35]; } s_72 = { 34, { 109,117,115,116,32,98,101,32,98,97,115,101,108,105,110,101,44,32,104,100,114,44,32,102,117,108,108,32,111,114,32,108,111,119,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_71), ((tn_str *)&s_72));
}
static const struct { int32_t len; char d[16]; } s_73 = { 15, { 109,97,116,101,114,105,97,108,81,117,97,108,105,116,121,0 } };
uint8_t t_74 = f_has_name_json_tree(v1, ((tn_str *)&s_73));
uint8_t t_75 = t_74;
if (t_75) {
static const struct { int32_t len; char d[4]; } s_76 = { 3, { 108,111,119,0 } };
static const struct { int32_t len; char d[7]; } s_77 = { 6, { 109,101,100,105,117,109,0 } };
static const struct { int32_t len; char d[5]; } s_78 = { 4, { 104,105,103,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_79 = tn_arr_new(3, 8, 82376130771);
#else
tn_arr * t_79 = tn_arr_new(3, 4, 82376130771);
#endif
((tn_str * *)t_79->p)[0] = ((tn_str *)&s_76);
((tn_str * *)t_79->p)[1] = ((tn_str *)&s_77);
((tn_str * *)t_79->p)[2] = ((tn_str *)&s_78);
static const struct { int32_t len; char d[16]; } s_80 = { 15, { 109,97,116,101,114,105,97,108,81,117,97,108,105,116,121,0 } };
static const struct { int32_t len; char d[1]; } s_81 = { 0, { 0 } };
tn_str * t_82 = f_text_of_json_tree(v1, ((tn_str *)&s_80), ((tn_str *)&s_81));
uint8_t t_83 = tn_index_str(t_79, (int64_t)t_82) >= 0;
t_75 = (!t_83);
}
if (t_75) {
static const struct { int32_t len; char d[16]; } s_84 = { 15, { 109,97,116,101,114,105,97,108,81,117,97,108,105,116,121,0 } };
static const struct { int32_t len; char d[28]; } s_85 = { 27, { 109,117,115,116,32,98,101,32,108,111,119,44,32,109,101,100,105,117,109,32,111,114,32,104,105,103,104,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_84), ((tn_str *)&s_85));
}
static const struct { int32_t len; char d[8]; } s_86 = { 7, { 99,97,109,101,114,97,115,0 } };
S_json_tree_Tree * t_87 = f_part_json_tree(v1, ((tn_str *)&s_86));
v10 = t_87;
int32_t t_88 = v10->f0;
if ((t_88 == 4)) {
tn_arr * t_89 = v10->f3;
int32_t t_90 = t_89->len;
int32_t t_91 = t_90;
tn_side sv1; tn_side_enter(&sv1);
char *m_92 = tn_mark();
int64_t dr_93 = tn_del_in();
{
for (v11 = 0; v11 < t_91; v11++) { tn_release(m_92); tn_del_round(dr_93);
static const struct { int32_t len; char d[4]; } s_94 = { 3, { 101,121,101,0 } };
static const struct { int32_t len; char d[7]; } s_95 = { 6, { 116,97,114,103,101,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_96 = tn_arr_new(2, 8, 82376130777);
#else
tn_arr * t_96 = tn_arr_new(2, 4, 82376130777);
#endif
((tn_str * *)t_96->p)[0] = ((tn_str *)&s_94);
((tn_str * *)t_96->p)[1] = ((tn_str *)&s_95);
tn_arr * t_97 = t_96;
tn_side sv2; tn_side_enter(&sv2);
char *m_98 = tn_mark();
int64_t dr_99 = tn_del_in();
for (int64_t it_97 = 0; it_97 < t_97->len; it_97++) { tn_release(m_98); tn_del_round(dr_99);
v12 = ((tn_str * *)t_97->p)[it_97];
tn_arr * t_100 = v10->f3;
int64_t t_101 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 82376130778, t_101, t_100->len);
S_json_tree_Tree * t_102 = ((S_json_tree_Tree * *)t_100->p)[t_101];
S_json_tree_Tree * t_103 = f_part_json_tree(t_102, v12);
uint8_t t_104 = f__three_bench_recipe(t_103);
if ((!t_104)) {
static const struct { int32_t len; char d[9]; } s_105 = { 8, { 99,97,109,101,114,97,115,91,0 } };
_Alignas(8) char b_106[72];
tn_str * t_107 = tn_str_int_at(b_106, v11);
static const struct { int32_t len; char d[3]; } s_108 = { 2, { 93,46,0 } };
tn_str * t_109 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_105), t_107, ((tn_str *)&s_108), v12 }, 4);
static const struct { int32_t len; char d[19]; } s_110 = { 18, { 101,120,112,101,99,116,101,100,32,91,120,44,32,121,44,32,122,93,0 } };
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__error_bench_recipe(v0, t_109, ((tn_str *)&s_110));
}
}
tn_release(m_98); tn_del_round(dr_99);
tn_side_exit(&sv2); tn_del_out(dr_99);
}
tn_release(m_92); tn_del_round(dr_93);
}
tn_side_exit(&sv1); tn_del_out(dr_93);
}
}
static void f__walk_bench_recipe(S_bench_recipe__Check * v0, S_json_tree_Tree * v1) {
tn_str * v2;
tn_str * v3;
tn_str * v4;
S_json_tree_Tree * v5;
int32_t v6;
tn_str * v7;
tn_str * v8;
S_json_tree_Tree * v9;
int32_t v10;
tn_str * v11;
S_json_tree_Tree * v12;
uint8_t v13;
S_json_tree_Tree * v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[6]; } s_1 = { 5, { 115,116,97,114,116,0 } };
uint8_t t_2 = f_has_name_json_tree(v1, ((tn_str *)&s_1));
uint8_t t_3 = t_2;
if (t_3) {
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 115,116,97,114,116,0 } };
S_json_tree_Tree * t_5 = f_part_json_tree(v1, ((tn_str *)&s_4));
uint8_t t_6 = f__three_bench_recipe(t_5);
t_3 = (!t_6);
}
if (t_3) {
static const struct { int32_t len; char d[11]; } s_7 = { 10, { 119,97,108,107,46,115,116,97,114,116,0 } };
static const struct { int32_t len; char d[45]; } s_8 = { 44, { 101,120,112,101,99,116,101,100,32,91,120,44,32,121,44,32,122,93,32,40,102,101,101,116,32,112,111,115,105,116,105,111,110,32,105,110,32,109,101,116,114,101,115,41,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_7), ((tn_str *)&s_8));
}
static const struct { int32_t len; char d[10]; } s_9 = { 9, { 101,121,101,72,101,105,103,104,116,0 } };
static const struct { int32_t len; char d[10]; } s_10 = { 9, { 119,97,108,107,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[9]; } s_11 = { 8, { 114,117,110,83,112,101,101,100,0 } };
static const struct { int32_t len; char d[7]; } s_12 = { 6, { 114,97,100,105,117,115,0 } };
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 104,101,105,103,104,116,0 } };
static const struct { int32_t len; char d[12]; } s_14 = { 11, { 115,101,110,115,105,116,105,118,105,116,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(6, 8, 82376130788);
#else
tn_arr * t_15 = tn_arr_new(6, 4, 82376130788);
#endif
((tn_str * *)t_15->p)[0] = ((tn_str *)&s_9);
((tn_str * *)t_15->p)[1] = ((tn_str *)&s_10);
((tn_str * *)t_15->p)[2] = ((tn_str *)&s_11);
((tn_str * *)t_15->p)[3] = ((tn_str *)&s_12);
((tn_str * *)t_15->p)[4] = ((tn_str *)&s_13);
((tn_str * *)t_15->p)[5] = ((tn_str *)&s_14);
tn_arr * t_16 = t_15;
tn_side sv0; tn_side_enter(&sv0);
char *m_17 = tn_mark();
int64_t dr_18 = tn_del_in();
for (int64_t it_16 = 0; it_16 < t_16->len; it_16++) { tn_release(m_17); tn_del_round(dr_18);
v2 = ((tn_str * *)t_16->p)[it_16];
uint8_t t_19 = f_has_name_json_tree(v1, v2);
uint8_t t_20 = t_19;
if (t_20) {
S_json_tree_Tree * t_21 = f_part_json_tree(v1, v2);
uint8_t t_22 = f__above_zero(t_21);
t_20 = (!t_22);
}
if (t_20) {
static const struct { int32_t len; char d[6]; } s_23 = { 5, { 119,97,108,107,46,0 } };
tn_str * t_24 = tn_concat(((tn_str *)&s_23), v2);
static const struct { int32_t len; char d[26]; } s_25 = { 25, { 109,117,115,116,32,98,101,32,97,32,112,111,115,105,116,105,118,101,32,110,117,109,98,101,114,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_24, ((tn_str *)&s_25));
}
}
tn_release(m_17); tn_del_round(dr_18);
tn_side_exit(&sv0); tn_del_out(dr_18);
static const struct { int32_t len; char d[11]; } s_26 = { 10, { 115,116,101,112,72,101,105,103,104,116,0 } };
uint8_t t_27 = f_has_name_json_tree(v1, ((tn_str *)&s_26));
uint8_t t_28 = t_27;
if (t_28) {
static const struct { int32_t len; char d[11]; } s_29 = { 10, { 115,116,101,112,72,101,105,103,104,116,0 } };
S_json_tree_Tree * t_30 = f_part_json_tree(v1, ((tn_str *)&s_29));
uint8_t t_31 = f__within_bench_recipe(t_30, (0.0), (1.7976931348623157e308));
t_28 = (!t_31);
}
if (t_28) {
static const struct { int32_t len; char d[16]; } s_32 = { 15, { 119,97,108,107,46,115,116,101,112,72,101,105,103,104,116,0 } };
static const struct { int32_t len; char d[13]; } s_33 = { 12, { 109,117,115,116,32,98,101,32,62,61,32,48,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_32), ((tn_str *)&s_33));
}
static const struct { int32_t len; char d[11]; } s_34 = { 10, { 121,97,119,68,101,103,114,101,101,115,0 } };
static const struct { int32_t len; char d[13]; } s_35 = { 12, { 112,105,116,99,104,68,101,103,114,101,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_36 = tn_arr_new(2, 8, 82376130792);
#else
tn_arr * t_36 = tn_arr_new(2, 4, 82376130792);
#endif
((tn_str * *)t_36->p)[0] = ((tn_str *)&s_34);
((tn_str * *)t_36->p)[1] = ((tn_str *)&s_35);
tn_arr * t_37 = t_36;
tn_side sv1; tn_side_enter(&sv1);
char *m_38 = tn_mark();
int64_t dr_39 = tn_del_in();
for (int64_t it_37 = 0; it_37 < t_37->len; it_37++) { tn_release(m_38); tn_del_round(dr_39);
v3 = ((tn_str * *)t_37->p)[it_37];
uint8_t t_40 = f_has_name_json_tree(v1, v3);
uint8_t t_41 = t_40;
if (t_41) {
S_json_tree_Tree * t_42 = f_part_json_tree(v1, v3);
uint8_t t_43 = f__finite_bench_recipe(t_42);
t_41 = (!t_43);
}
if (t_41) {
static const struct { int32_t len; char d[6]; } s_44 = { 5, { 119,97,108,107,46,0 } };
tn_str * t_45 = tn_concat(((tn_str *)&s_44), v3);
static const struct { int32_t len; char d[27]; } s_46 = { 26, { 109,117,115,116,32,98,101,32,97,32,110,117,109,98,101,114,32,40,100,101,103,114,101,101,115,41,0 } };
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__error_bench_recipe(v0, t_45, ((tn_str *)&s_46));
}
}
tn_release(m_38); tn_del_round(dr_39);
tn_side_exit(&sv1); tn_del_out(dr_39);
static const struct { int32_t len; char d[13]; } s_47 = { 12, { 103,114,97,112,104,105,99,115,84,105,101,114,0 } };
uint8_t t_48 = f_has_name_json_tree(v1, ((tn_str *)&s_47));
uint8_t t_49 = t_48;
if (t_49) {
static const struct { int32_t len; char d[13]; } s_50 = { 12, { 103,114,97,112,104,105,99,115,84,105,101,114,0 } };
S_json_tree_Tree * t_51 = f_part_json_tree(v1, ((tn_str *)&s_50));
uint8_t t_52 = f__whole_within(t_51, (0.0), (2.0));
t_49 = (!t_52);
}
if (t_49) {
static const struct { int32_t len; char d[18]; } s_53 = { 17, { 119,97,108,107,46,103,114,97,112,104,105,99,115,84,105,101,114,0 } };
static const struct { int32_t len; char d[18]; } s_54 = { 17, { 109,117,115,116,32,98,101,32,48,44,32,49,32,111,114,32,50,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_53), ((tn_str *)&s_54));
}
static const struct { int32_t len; char d[11]; } s_55 = { 10, { 99,111,110,116,114,111,108,66,97,114,0 } };
static const struct { int32_t len; char d[18]; } s_56 = { 17, { 104,105,100,101,66,97,114,87,104,101,110,76,111,99,107,101,100,0 } };
static const struct { int32_t len; char d[10]; } s_57 = { 9, { 99,114,111,115,115,104,97,105,114,0 } };
static const struct { int32_t len; char d[6]; } s_58 = { 5, { 115,116,97,116,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_59 = tn_arr_new(4, 8, 82376130796);
#else
tn_arr * t_59 = tn_arr_new(4, 4, 82376130796);
#endif
((tn_str * *)t_59->p)[0] = ((tn_str *)&s_55);
((tn_str * *)t_59->p)[1] = ((tn_str *)&s_56);
((tn_str * *)t_59->p)[2] = ((tn_str *)&s_57);
((tn_str * *)t_59->p)[3] = ((tn_str *)&s_58);
tn_arr * t_60 = t_59;
tn_side sv2; tn_side_enter(&sv2);
char *m_61 = tn_mark();
int64_t dr_62 = tn_del_in();
for (int64_t it_60 = 0; it_60 < t_60->len; it_60++) { tn_release(m_61); tn_del_round(dr_62);
v4 = ((tn_str * *)t_60->p)[it_60];
uint8_t t_63 = f_has_name_json_tree(v1, v4);
uint8_t t_64 = t_63;
if (t_64) {
S_json_tree_Tree * t_65 = f_part_json_tree(v1, v4);
int32_t t_66 = t_65->f0;
t_64 = (t_66 != 1);
}
if (t_64) {
static const struct { int32_t len; char d[6]; } s_67 = { 5, { 119,97,108,107,46,0 } };
tn_str * t_68 = tn_concat(((tn_str *)&s_67), v4);
static const struct { int32_t len; char d[17]; } s_69 = { 16, { 101,120,112,101,99,116,101,100,32,98,111,111,108,101,97,110,0 } };
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f__error_bench_recipe(v0, t_68, ((tn_str *)&s_69));
}
}
tn_release(m_61); tn_del_round(dr_62);
tn_side_exit(&sv2); tn_del_out(dr_62);
tn_str * t_70;
static const struct { int32_t len; char d[8]; } s_71 = { 7, { 98,111,100,121,67,97,109,0 } };
uint8_t t_72 = f_has_name_json_tree(v1, ((tn_str *)&s_71));
uint8_t t_73 = t_72;
switch (t_73) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_74 = { 7, { 98,111,100,121,67,97,109,0 } };
t_70 = ((tn_str *)&s_74);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_75 = { 7, { 98,111,100,121,99,97,109,0 } };
t_70 = ((tn_str *)&s_75);
break;
}
}
S_json_tree_Tree * t_76 = f_part_json_tree(v1, t_70);
v5 = t_76;
int32_t t_77 = v5->f0;
uint8_t t_78 = (t_77 != 0);
if (t_78) {
int32_t t_79 = v5->f0;
t_78 = (t_79 != 5);
}
if (t_78) {
static const struct { int32_t len; char d[13]; } s_80 = { 12, { 119,97,108,107,46,98,111,100,121,67,97,109,0 } };
static const struct { int32_t len; char d[16]; } s_81 = { 15, { 101,120,112,101,99,116,101,100,32,111,98,106,101,99,116,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_80), ((tn_str *)&s_81));
}
tn_arr * t_82 = v5->f2;
int32_t t_83 = t_82->len;
int32_t t_84 = t_83;
tn_side sv3; tn_side_enter(&sv3);
char *m_85 = tn_mark();
int64_t dr_86 = tn_del_in();
{
for (v6 = 0; v6 < t_84; v6++) { tn_release(m_85); tn_del_round(dr_86);
tn_arr * t_87 = v5->f2;
int64_t t_88 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_87->len, 0)) tn_panic(1, 82376130802, t_88, t_87->len);
tn_str * t_89 = ((tn_str * *)t_87->p)[t_88];
v7 = t_89;
static const struct { int32_t len; char d[8]; } s_90 = { 7, { 101,110,97,98,108,101,100,0 } };
if (((uint8_t)tn_streq(v7, ((tn_str *)&s_90)))) {
tn_arr * t_91 = v5->f3;
int64_t t_92 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)t_91->len, 0)) tn_panic(1, 82376130804, t_92, t_91->len);
S_json_tree_Tree * t_93 = ((S_json_tree_Tree * *)t_91->p)[t_92];
int32_t t_94 = t_93->f0;
if ((t_94 != 1)) {
static const struct { int32_t len; char d[14]; } s_95 = { 13, { 119,97,108,107,46,98,111,100,121,67,97,109,46,0 } };
tn_str * t_96 = tn_concat(((tn_str *)&s_95), v7);
static const struct { int32_t len; char d[17]; } s_97 = { 16, { 101,120,112,101,99,116,101,100,32,98,111,111,108,101,97,110,0 } };
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f__error_bench_recipe(v0, t_96, ((tn_str *)&s_97));
}
} else {
static const struct { int32_t len; char d[13]; } s_98 = { 12, { 115,116,114,105,100,101,76,101,110,103,116,104,0 } };
static const struct { int32_t len; char d[4]; } s_99 = { 3, { 98,111,98,0 } };
static const struct { int32_t len; char d[7]; } s_100 = { 6, { 114,117,110,66,111,98,0 } };
static const struct { int32_t len; char d[5]; } s_101 = { 4, { 115,119,97,121,0 } };
static const struct { int32_t len; char d[12]; } s_102 = { 11, { 114,111,108,108,68,101,103,114,101,101,115,0 } };
static const struct { int32_t len; char d[12]; } s_103 = { 11, { 106,111,108,116,68,101,103,114,101,101,115,0 } };
static const struct { int32_t len; char d[14]; } s_104 = { 13, { 98,114,101,97,116,104,68,101,103,114,101,101,115,0 } };
static const struct { int32_t len; char d[14]; } s_105 = { 13, { 116,114,101,109,111,114,68,101,103,114,101,101,115,0 } };
static const struct { int32_t len; char d[11]; } s_106 = { 10, { 108,97,103,83,101,99,111,110,100,115,0 } };
static const struct { int32_t len; char d[8]; } s_107 = { 7, { 108,97,110,100,68,105,112,0 } };
static const struct { int32_t len; char d[12]; } s_108 = { 11, { 108,101,97,110,68,101,103,114,101,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_109 = tn_arr_new(11, 8, 82376130805);
#else
tn_arr * t_109 = tn_arr_new(11, 4, 82376130805);
#endif
((tn_str * *)t_109->p)[0] = ((tn_str *)&s_98);
((tn_str * *)t_109->p)[1] = ((tn_str *)&s_99);
((tn_str * *)t_109->p)[2] = ((tn_str *)&s_100);
((tn_str * *)t_109->p)[3] = ((tn_str *)&s_101);
((tn_str * *)t_109->p)[4] = ((tn_str *)&s_102);
((tn_str * *)t_109->p)[5] = ((tn_str *)&s_103);
((tn_str * *)t_109->p)[6] = ((tn_str *)&s_104);
((tn_str * *)t_109->p)[7] = ((tn_str *)&s_105);
((tn_str * *)t_109->p)[8] = ((tn_str *)&s_106);
((tn_str * *)t_109->p)[9] = ((tn_str *)&s_107);
((tn_str * *)t_109->p)[10] = ((tn_str *)&s_108);
uint8_t t_110 = tn_index_str(t_109, (int64_t)v7) >= 0;
if ((!t_110)) {
static const struct { int32_t len; char d[14]; } s_111 = { 13, { 119,97,108,107,46,98,111,100,121,67,97,109,46,0 } };
tn_str * t_112 = tn_concat(((tn_str *)&s_111), v7);
static const struct { int32_t len; char d[21]; } s_113 = { 20, { 117,110,107,110,111,119,110,32,107,101,121,44,32,105,103,110,111,114,101,100,0 } };
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f__warn_bench_recipe(v0, t_112, ((tn_str *)&s_113));
} else {
tn_arr * t_114 = v5->f3;
int64_t t_115 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)t_114->len, 0)) tn_panic(1, 82376130807, t_115, t_114->len);
S_json_tree_Tree * t_116 = ((S_json_tree_Tree * *)t_114->p)[t_115];
uint8_t t_117 = f__within_bench_recipe(t_116, (0.0), (10.0));
if ((!t_117)) {
static const struct { int32_t len; char d[14]; } s_118 = { 13, { 119,97,108,107,46,98,111,100,121,67,97,109,46,0 } };
tn_str * t_119 = tn_concat(((tn_str *)&s_118), v7);
static const struct { int32_t len; char d[23]; } s_120 = { 22, { 109,117,115,116,32,98,101,32,97,32,110,117,109,98,101,114,32,48,46,46,49,48,0 } };
tn_ks = (ks ? ks : &sv3); tn_ksd = 0;
f__error_bench_recipe(v0, t_119, ((tn_str *)&s_120));
}
}
}
}
tn_release(m_85); tn_del_round(dr_86);
}
tn_side_exit(&sv3); tn_del_out(dr_86);
static const struct { int32_t len; char d[6]; } s_121 = { 5, { 116,105,116,108,101,0 } };
static const struct { int32_t len; char d[5]; } s_122 = { 4, { 102,111,110,116,0 } };
static const struct { int32_t len; char d[5]; } s_123 = { 4, { 104,101,108,112,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_124 = tn_arr_new(3, 8, 82376130809);
#else
tn_arr * t_124 = tn_arr_new(3, 4, 82376130809);
#endif
((tn_str * *)t_124->p)[0] = ((tn_str *)&s_121);
((tn_str * *)t_124->p)[1] = ((tn_str *)&s_122);
((tn_str * *)t_124->p)[2] = ((tn_str *)&s_123);
tn_arr * t_125 = t_124;
tn_side sv4; tn_side_enter(&sv4);
char *m_126 = tn_mark();
int64_t dr_127 = tn_del_in();
for (int64_t it_125 = 0; it_125 < t_125->len; it_125++) { tn_release(m_126); tn_del_round(dr_127);
v8 = ((tn_str * *)t_125->p)[it_125];
uint8_t t_128 = f_has_name_json_tree(v1, v8);
uint8_t t_129 = t_128;
if (t_129) {
uint8_t t_130 = f_is_text_json_tree(v1, v8);
t_129 = (!t_130);
}
if (t_129) {
static const struct { int32_t len; char d[6]; } s_131 = { 5, { 119,97,108,107,46,0 } };
tn_str * t_132 = tn_concat(((tn_str *)&s_131), v8);
static const struct { int32_t len; char d[16]; } s_133 = { 15, { 101,120,112,101,99,116,101,100,32,115,116,114,105,110,103,0 } };
tn_ks = (ks ? ks : &sv4); tn_ksd = 0;
f__error_bench_recipe(v0, t_132, ((tn_str *)&s_133));
}
}
tn_release(m_126); tn_del_round(dr_127);
tn_side_exit(&sv4); tn_del_out(dr_127);
static const struct { int32_t len; char d[6]; } s_134 = { 5, { 112,111,115,101,115,0 } };
S_json_tree_Tree * t_135 = f_part_json_tree(v1, ((tn_str *)&s_134));
v9 = t_135;
static const struct { int32_t len; char d[6]; } s_136 = { 5, { 112,111,115,101,115,0 } };
uint8_t t_137 = f_has_name_json_tree(v1, ((tn_str *)&s_136));
uint8_t t_138 = t_137;
if (t_138) {
int32_t t_139 = v9->f0;
t_138 = (t_139 != 5);
}
if (t_138) {
static const struct { int32_t len; char d[11]; } s_140 = { 10, { 119,97,108,107,46,112,111,115,101,115,0 } };
static const struct { int32_t len; char d[48]; } s_141 = { 47, { 101,120,112,101,99,116,101,100,32,111,98,106,101,99,116,32,123,110,97,109,101,58,32,91,120,44,32,121,44,32,122,44,32,121,97,119,63,44,32,112,105,116,99,104,63,93,125,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_140), ((tn_str *)&s_141));
}
tn_arr * t_142 = v9->f2;
int32_t t_143 = t_142->len;
int32_t t_144 = t_143;
tn_side sv5; tn_side_enter(&sv5);
char *m_145 = tn_mark();
int64_t dr_146 = tn_del_in();
{
for (v10 = 0; v10 < t_144; v10++) { tn_release(m_145); tn_del_round(dr_146);
tn_arr * t_147 = v9->f2;
int64_t t_148 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)t_147->len, 0)) tn_panic(1, 82376130815, t_148, t_147->len);
tn_str * t_149 = ((tn_str * *)t_147->p)[t_148];
v11 = t_149;
uint8_t t_150 = f_is_pose_name(v11);
if ((!t_150)) {
static const struct { int32_t len; char d[12]; } s_151 = { 11, { 119,97,108,107,46,112,111,115,101,115,46,0 } };
tn_str * t_152 = tn_concat(((tn_str *)&s_151), v11);
static const struct { int32_t len; char d[67]; } s_153 = { 66, { 112,111,115,101,32,110,97,109,101,115,32,115,116,97,114,116,32,119,105,116,104,32,97,32,108,101,116,116,101,114,32,97,110,100,32,117,115,101,32,108,101,116,116,101,114,115,44,32,100,105,103,105,116,115,44,32,39,95,39,32,111,114,32,39,45,39,0 } };
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f__error_bench_recipe(v0, t_152, ((tn_str *)&s_153));
}
tn_arr * t_154 = v9->f3;
int64_t t_155 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)t_154->len, 0)) tn_panic(1, 82376130817, t_155, t_154->len);
S_json_tree_Tree * t_156 = ((S_json_tree_Tree * *)t_154->p)[t_155];
v12 = t_156;
int32_t t_157 = v12->f0;
uint8_t t_158 = (t_157 == 4);
if (t_158) {
tn_arr * t_159 = v12->f3;
int32_t t_160 = t_159->len;
t_158 = (t_160 >= 3);
}
uint8_t t_161 = t_158;
if (t_161) {
tn_arr * t_162 = v12->f3;
int32_t t_163 = t_162->len;
t_161 = (t_163 <= 5);
}
v13 = t_161;
tn_arr * t_164 = v12->f3;
tn_arr * t_165 = t_164;
int32_t t_166 = t_165->len;
for (int64_t it_165 = 0; it_165 < t_166; it_165++) { 
v14 = ((S_json_tree_Tree * *)t_165->p)[it_165];
uint8_t t_167 = v13;
if (t_167) {
uint8_t t_168 = f__finite_bench_recipe(v14);
t_167 = t_168;
}
v13 = t_167;
}


if ((!v13)) {
static const struct { int32_t len; char d[12]; } s_169 = { 11, { 119,97,108,107,46,112,111,115,101,115,46,0 } };
tn_str * t_170 = tn_concat(((tn_str *)&s_169), v11);
static const struct { int32_t len; char d[51]; } s_171 = { 50, { 101,120,112,101,99,116,101,100,32,91,120,44,32,121,44,32,122,44,32,121,97,119,63,44,32,112,105,116,99,104,63,93,32,40,109,101,116,114,101,115,44,32,100,101,103,114,101,101,115,41,0 } };
tn_ks = (ks ? ks : &sv5); tn_ksd = 0;
f__error_bench_recipe(v0, t_170, ((tn_str *)&s_171));
}
}
tn_release(m_145); tn_del_round(dr_146);
}
tn_side_exit(&sv5); tn_del_out(dr_146);
}
static void f__lights_bench_recipe(S_bench_recipe__Check * v0, S_json_tree_Tree * v1) {
int32_t v2;
S_json_tree_Tree * v3;
tn_str * v4;
S_json_tree_Tree * v5;
S_json_tree_Tree * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
if ((t_1 != 4)) {
return;
}
tn_arr * t_2 = v1->f3;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
{
for (v2 = 0; v2 < t_4; v2++) { tn_release(m_5); tn_del_round(dr_6);
tn_arr * t_7 = v1->f3;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 82376130827, t_8, t_7->len);
S_json_tree_Tree * t_9 = ((S_json_tree_Tree * *)t_7->p)[t_8];
v3 = t_9;
static const struct { int32_t len; char d[13]; } s_10 = { 12, { 112,111,105,110,116,76,105,103,104,116,115,91,0 } };
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, v2);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 93,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), t_12, ((tn_str *)&s_13) }, 3);
v4 = t_14;
static const struct { int32_t len; char d[9]; } s_15 = { 8, { 112,111,115,105,116,105,111,110,0 } };
S_json_tree_Tree * t_16 = f_part_json_tree(v3, ((tn_str *)&s_15));
uint8_t t_17 = f__three_bench_recipe(t_16);
if ((!t_17)) {
static const struct { int32_t len; char d[10]; } s_18 = { 9, { 46,112,111,115,105,116,105,111,110,0 } };
tn_str * t_19 = tn_concat(v4, ((tn_str *)&s_18));
static const struct { int32_t len; char d[19]; } s_20 = { 18, { 101,120,112,101,99,116,101,100,32,91,120,44,32,121,44,32,122,93,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_19, ((tn_str *)&s_20));
}
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 99,111,108,111,114,0 } };
S_json_tree_Tree * t_22 = f_part_json_tree(v3, ((tn_str *)&s_21));
v5 = t_22;
uint8_t t_23 = f__three_bench_recipe(v5);
if ((!t_23)) {
static const struct { int32_t len; char d[7]; } s_24 = { 6, { 46,99,111,108,111,114,0 } };
tn_str * t_25 = tn_concat(v4, ((tn_str *)&s_24));
static const struct { int32_t len; char d[19]; } s_26 = { 18, { 101,120,112,101,99,116,101,100,32,91,114,44,32,103,44,32,98,93,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_25, ((tn_str *)&s_26));
} else {
tn_arr * t_27 = v5->f3;
tn_arr *x_28 = t_27;
int64_t n_28 = x_28->len;
S_json_tree_Tree * *p_28 = x_28->p;
uint8_t t_28 = 0;
struct c_mesh_reduce_223 c_mesh_reduce_223 = { p_28, 0 };
if (tn_par(w_mesh_reduce_210, &c_mesh_reduce_223, sizeof c_mesh_reduce_223, n_28, 413, 1)) {
t_28 = tn_par_any();
} else {
for (int64_t i_28 = 0; i_28 < n_28; i_28++) {
v6 = p_28[i_28];
uint8_t t_29 = f__within_bench_recipe(v6, (0.0), (1.0));
if ((!t_29)) { t_28 = 1; break; }
}
}
if (t_28) {
static const struct { int32_t len; char d[7]; } s_30 = { 6, { 46,99,111,108,111,114,0 } };
tn_str * t_31 = tn_concat(v4, ((tn_str *)&s_30));
static const struct { int32_t len; char d[65]; } s_32 = { 64, { 99,104,97,110,110,101,108,115,32,109,117,115,116,32,98,101,32,48,46,46,49,32,40,108,105,110,101,97,114,32,82,71,66,59,32,117,115,101,32,105,110,116,101,110,115,105,116,121,32,102,111,114,32,98,114,105,103,104,116,110,101,115,115,41,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_31, ((tn_str *)&s_32));
}
}
static const struct { int32_t len; char d[7]; } s_33 = { 6, { 114,97,100,105,117,115,0 } };
S_json_tree_Tree * t_34 = f_part_json_tree(v3, ((tn_str *)&s_33));
uint8_t t_35 = f__above_zero(t_34);
if ((!t_35)) {
static const struct { int32_t len; char d[8]; } s_36 = { 7, { 46,114,97,100,105,117,115,0 } };
tn_str * t_37 = tn_concat(v4, ((tn_str *)&s_36));
static const struct { int32_t len; char d[12]; } s_38 = { 11, { 109,117,115,116,32,98,101,32,62,32,48,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_37, ((tn_str *)&s_38));
}
static const struct { int32_t len; char d[10]; } s_39 = { 9, { 105,110,116,101,110,115,105,116,121,0 } };
uint8_t t_40 = f_has_name_json_tree(v3, ((tn_str *)&s_39));
uint8_t t_41 = t_40;
if (t_41) {
static const struct { int32_t len; char d[10]; } s_42 = { 9, { 105,110,116,101,110,115,105,116,121,0 } };
S_json_tree_Tree * t_43 = f_part_json_tree(v3, ((tn_str *)&s_42));
uint8_t t_44 = f__within_bench_recipe(t_43, (0.0), (1000000.0));
t_41 = (!t_44);
}
if (t_41) {
static const struct { int32_t len; char d[11]; } s_45 = { 10, { 46,105,110,116,101,110,115,105,116,121,0 } };
tn_str * t_46 = tn_concat(v4, ((tn_str *)&s_45));
static const struct { int32_t len; char d[15]; } s_47 = { 14, { 109,117,115,116,32,98,101,32,48,46,46,49,101,54,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_46, ((tn_str *)&s_47));
}
static const struct { int32_t len; char d[17]; } s_48 = { 16, { 115,104,97,100,111,119,82,101,115,111,108,117,116,105,111,110,0 } };
uint8_t t_49 = f_has_name_json_tree(v3, ((tn_str *)&s_48));
if (t_49) {
static const struct { int32_t len; char d[17]; } s_50 = { 16, { 115,104,97,100,111,119,82,101,115,111,108,117,116,105,111,110,0 } };
S_json_tree_Tree * t_51 = f_part_json_tree(v3, ((tn_str *)&s_50));
v7 = t_51;
double t_52 = f__number_bench_recipe(v7, (-1.0));
uint8_t t_53 = (t_52 != (0.0));
if (t_53) {
uint8_t t_54 = f__whole_within(v7, (16.0), (256.0));
t_53 = (!t_54);
}
if (t_53) {
static const struct { int32_t len; char d[18]; } s_55 = { 17, { 46,115,104,97,100,111,119,82,101,115,111,108,117,116,105,111,110,0 } };
tn_str * t_56 = tn_concat(v4, ((tn_str *)&s_55));
static const struct { int32_t len; char d[27]; } s_57 = { 26, { 109,117,115,116,32,98,101,32,97,110,32,105,110,116,101,103,101,114,32,49,54,46,46,50,53,54,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_56, ((tn_str *)&s_57));
}
}
static const struct { int32_t len; char d[13]; } s_58 = { 12, { 115,111,117,114,99,101,82,97,100,105,117,115,0 } };
uint8_t t_59 = f_has_name_json_tree(v3, ((tn_str *)&s_58));
if (t_59) {
static const struct { int32_t len; char d[13]; } s_60 = { 12, { 115,111,117,114,99,101,82,97,100,105,117,115,0 } };
S_json_tree_Tree * t_61 = f_part_json_tree(v3, ((tn_str *)&s_60));
v8 = t_61;
uint8_t t_62 = f__within_bench_recipe(v8, (0.0), (1.0));
uint8_t t_63 = (!t_62);
if (!t_63) {
double t_64 = f_number_of_json_tree(v8);
t_63 = (t_64 == (1.0));
}
if (t_63) {
static const struct { int32_t len; char d[14]; } s_65 = { 13, { 46,115,111,117,114,99,101,82,97,100,105,117,115,0 } };
tn_str * t_66 = tn_concat(v4, ((tn_str *)&s_65));
static const struct { int32_t len; char d[16]; } s_67 = { 15, { 109,117,115,116,32,98,101,32,48,46,46,48,46,57,57,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_66, ((tn_str *)&s_67));
}
}
}
tn_release(m_5); tn_del_round(dr_6);
}
tn_side_exit(&sv0); tn_del_out(dr_6);
}
static void f__bounce(S_bench_recipe__Check * v0, S_json_tree_Tree * v1, uint8_t v2) {
S_json_tree_Tree * v3;
S_json_tree_Tree * v4;
tn_str * v5;
tn_str * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[11]; } s_1 = { 10, { 100,105,109,101,110,115,105,111,110,115,0 } };
uint8_t t_2 = f_has_name_json_tree(v1, ((tn_str *)&s_1));
if (t_2) {
static const struct { int32_t len; char d[11]; } s_3 = { 10, { 100,105,109,101,110,115,105,111,110,115,0 } };
S_json_tree_Tree * t_4 = f_part_json_tree(v1, ((tn_str *)&s_3));
v3 = t_4;
uint8_t t_5 = f__three_bench_recipe(v3);
uint8_t t_6 = (!t_5);
if (!t_6) {
tn_arr * t_7 = v3->f3;
tn_arr *x_8 = t_7;
int64_t n_8 = x_8->len;
S_json_tree_Tree * *p_8 = x_8->p;
uint8_t t_8 = 0;
struct c_mesh_reduce_224 c_mesh_reduce_224 = { p_8, 0 };
if (tn_par(w_mesh_reduce_211, &c_mesh_reduce_224, sizeof c_mesh_reduce_224, n_8, 655, 1)) {
t_8 = tn_par_any();
} else {
for (int64_t i_8 = 0; i_8 < n_8; i_8++) {
v4 = p_8[i_8];
uint8_t t_9 = f__whole_within(v4, (1.0), (256.0));
if ((!t_9)) { t_8 = 1; break; }
}
}
t_6 = t_8;
}
if (t_6) {
static const struct { int32_t len; char d[21]; } s_10 = { 20, { 100,121,110,97,109,105,99,71,73,46,100,105,109,101,110,115,105,111,110,115,0 } };
static const struct { int32_t len; char d[34]; } s_11 = { 33, { 109,117,115,116,32,98,101,32,91,120,44,32,121,44,32,122,93,32,105,110,116,101,103,101,114,115,32,49,46,46,50,53,54,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_10), ((tn_str *)&s_11));
}
}
static const struct { int32_t len; char d[8]; } s_12 = { 7, { 115,97,109,112,108,101,115,0 } };
uint8_t t_13 = f_has_name_json_tree(v1, ((tn_str *)&s_12));
uint8_t t_14 = t_13;
if (t_14) {
static const struct { int32_t len; char d[8]; } s_15 = { 7, { 115,97,109,112,108,101,115,0 } };
S_json_tree_Tree * t_16 = f_part_json_tree(v1, ((tn_str *)&s_15));
uint8_t t_17 = f__whole_within(t_16, (8.0), (128.0));
t_14 = (!t_17);
}
if (t_14) {
static const struct { int32_t len; char d[18]; } s_18 = { 17, { 100,121,110,97,109,105,99,71,73,46,115,97,109,112,108,101,115,0 } };
static const struct { int32_t len; char d[26]; } s_19 = { 25, { 109,117,115,116,32,98,101,32,97,110,32,105,110,116,101,103,101,114,32,56,46,46,49,50,56,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_18), ((tn_str *)&s_19));
}
static const struct { int32_t len; char d[9]; } s_20 = { 8, { 99,97,115,99,97,100,101,115,0 } };
uint8_t t_21 = f_has_name_json_tree(v1, ((tn_str *)&s_20));
uint8_t t_22 = t_21;
if (t_22) {
static const struct { int32_t len; char d[9]; } s_23 = { 8, { 99,97,115,99,97,100,101,115,0 } };
S_json_tree_Tree * t_24 = f_part_json_tree(v1, ((tn_str *)&s_23));
uint8_t t_25 = f__whole_within(t_24, (1.0), (3.0));
t_22 = (!t_25);
}
if (t_22) {
static const struct { int32_t len; char d[19]; } s_26 = { 18, { 100,121,110,97,109,105,99,71,73,46,99,97,115,99,97,100,101,115,0 } };
static const struct { int32_t len; char d[24]; } s_27 = { 23, { 109,117,115,116,32,98,101,32,97,110,32,105,110,116,101,103,101,114,32,49,46,46,51,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_26), ((tn_str *)&s_27));
}
static const struct { int32_t len; char d[8]; } s_28 = { 7, { 115,112,97,99,105,110,103,0 } };
static const struct { int32_t len; char d[9]; } s_29 = { 8, { 100,105,115,116,97,110,99,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_30 = tn_arr_new(2, 8, 82376130854);
#else
tn_arr * t_30 = tn_arr_new(2, 4, 82376130854);
#endif
((tn_str * *)t_30->p)[0] = ((tn_str *)&s_28);
((tn_str * *)t_30->p)[1] = ((tn_str *)&s_29);
tn_arr * t_31 = t_30;
tn_side sv0; tn_side_enter(&sv0);
char *m_32 = tn_mark();
int64_t dr_33 = tn_del_in();
for (int64_t it_31 = 0; it_31 < t_31->len; it_31++) { tn_release(m_32); tn_del_round(dr_33);
v5 = ((tn_str * *)t_31->p)[it_31];
uint8_t t_34 = f_has_name_json_tree(v1, v5);
uint8_t t_35 = t_34;
if (t_35) {
S_json_tree_Tree * t_36 = f_part_json_tree(v1, v5);
uint8_t t_37 = f__above_zero(t_36);
t_35 = (!t_37);
}
if (t_35) {
static const struct { int32_t len; char d[11]; } s_38 = { 10, { 100,121,110,97,109,105,99,71,73,46,0 } };
tn_str * t_39 = tn_concat(((tn_str *)&s_38), v5);
static const struct { int32_t len; char d[12]; } s_40 = { 11, { 109,117,115,116,32,98,101,32,62,32,48,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_39, ((tn_str *)&s_40));
}
}
tn_release(m_32); tn_del_round(dr_33);
tn_side_exit(&sv0); tn_del_out(dr_33);
static const struct { int32_t len; char d[8]; } s_41 = { 7, { 98,97,99,107,101,110,100,0 } };
uint8_t t_42 = f_has_name_json_tree(v1, ((tn_str *)&s_41));
uint8_t t_43 = t_42;
if (t_43) {
static const struct { int32_t len; char d[5]; } s_44 = { 4, { 97,117,116,111,0 } };
static const struct { int32_t len; char d[4]; } s_45 = { 3, { 99,112,117,0 } };
static const struct { int32_t len; char d[4]; } s_46 = { 3, { 103,112,117,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_47 = tn_arr_new(3, 8, 82376130857);
#else
tn_arr * t_47 = tn_arr_new(3, 4, 82376130857);
#endif
((tn_str * *)t_47->p)[0] = ((tn_str *)&s_44);
((tn_str * *)t_47->p)[1] = ((tn_str *)&s_45);
((tn_str * *)t_47->p)[2] = ((tn_str *)&s_46);
static const struct { int32_t len; char d[8]; } s_48 = { 7, { 98,97,99,107,101,110,100,0 } };
static const struct { int32_t len; char d[1]; } s_49 = { 0, { 0 } };
tn_str * t_50 = f_text_of_json_tree(v1, ((tn_str *)&s_48), ((tn_str *)&s_49));
uint8_t t_51 = tn_index_str(t_47, (int64_t)t_50) >= 0;
t_43 = (!t_51);
}
if (t_43) {
static const struct { int32_t len; char d[18]; } s_52 = { 17, { 100,121,110,97,109,105,99,71,73,46,98,97,99,107,101,110,100,0 } };
static const struct { int32_t len; char d[25]; } s_53 = { 24, { 109,117,115,116,32,98,101,32,97,117,116,111,44,32,99,112,117,32,111,114,32,103,112,117,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_52), ((tn_str *)&s_53));
}
static const struct { int32_t len; char d[7]; } s_54 = { 6, { 111,114,105,103,105,110,0 } };
static const struct { int32_t len; char d[13]; } s_55 = { 12, { 115,117,110,68,105,114,101,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[9]; } s_56 = { 8, { 115,117,110,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[9]; } s_57 = { 8, { 115,107,121,67,111,108,111,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_58 = tn_arr_new(4, 8, 82376130858);
#else
tn_arr * t_58 = tn_arr_new(4, 4, 82376130858);
#endif
((tn_str * *)t_58->p)[0] = ((tn_str *)&s_54);
((tn_str * *)t_58->p)[1] = ((tn_str *)&s_55);
((tn_str * *)t_58->p)[2] = ((tn_str *)&s_56);
((tn_str * *)t_58->p)[3] = ((tn_str *)&s_57);
tn_arr * t_59 = t_58;
tn_side sv1; tn_side_enter(&sv1);
char *m_60 = tn_mark();
int64_t dr_61 = tn_del_in();
for (int64_t it_59 = 0; it_59 < t_59->len; it_59++) { tn_release(m_60); tn_del_round(dr_61);
v6 = ((tn_str * *)t_59->p)[it_59];
uint8_t t_62 = f_has_name_json_tree(v1, v6);
uint8_t t_63 = t_62;
if (t_63) {
S_json_tree_Tree * t_64 = f_part_json_tree(v1, v6);
uint8_t t_65 = f__three_bench_recipe(t_64);
t_63 = (!t_65);
}
if (t_63) {
static const struct { int32_t len; char d[11]; } s_66 = { 10, { 100,121,110,97,109,105,99,71,73,46,0 } };
tn_str * t_67 = tn_concat(((tn_str *)&s_66), v6);
static const struct { int32_t len; char d[19]; } s_68 = { 18, { 101,120,112,101,99,116,101,100,32,91,120,44,32,121,44,32,122,93,0 } };
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__error_bench_recipe(v0, t_67, ((tn_str *)&s_68));
}
}
tn_release(m_60); tn_del_round(dr_61);
tn_side_exit(&sv1); tn_del_out(dr_61);
static const struct { int32_t len; char d[18]; } s_69 = { 17, { 109,97,120,80,114,111,98,101,115,80,101,114,70,114,97,109,101,0 } };
uint8_t t_70 = f_has_name_json_tree(v1, ((tn_str *)&s_69));
uint8_t t_71 = t_70;
if (t_71) {
static const struct { int32_t len; char d[18]; } s_72 = { 17, { 109,97,120,80,114,111,98,101,115,80,101,114,70,114,97,109,101,0 } };
S_json_tree_Tree * t_73 = f_part_json_tree(v1, ((tn_str *)&s_72));
uint8_t t_74 = f__whole_within(t_73, (1.0), (1024.0));
t_71 = (!t_74);
}
if (t_71) {
static const struct { int32_t len; char d[28]; } s_75 = { 27, { 100,121,110,97,109,105,99,71,73,46,109,97,120,80,114,111,98,101,115,80,101,114,70,114,97,109,101,0 } };
static const struct { int32_t len; char d[27]; } s_76 = { 26, { 109,117,115,116,32,98,101,32,97,110,32,105,110,116,101,103,101,114,32,49,46,46,49,48,50,52,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_75), ((tn_str *)&s_76));
}
static const struct { int32_t len; char d[18]; } s_77 = { 17, { 105,110,100,105,114,101,99,116,73,110,116,101,110,115,105,116,121,0 } };
uint8_t t_78 = f_has_name_json_tree(v1, ((tn_str *)&s_77));
uint8_t t_79 = t_78;
if (t_79) {
static const struct { int32_t len; char d[18]; } s_80 = { 17, { 105,110,100,105,114,101,99,116,73,110,116,101,110,115,105,116,121,0 } };
S_json_tree_Tree * t_81 = f_part_json_tree(v1, ((tn_str *)&s_80));
uint8_t t_82 = f__within_bench_recipe(t_81, (0.0), (16.0));
t_79 = (!t_82);
}
if (t_79) {
static const struct { int32_t len; char d[28]; } s_83 = { 27, { 100,121,110,97,109,105,99,71,73,46,105,110,100,105,114,101,99,116,73,110,116,101,110,115,105,116,121,0 } };
static const struct { int32_t len; char d[14]; } s_84 = { 13, { 109,117,115,116,32,98,101,32,48,46,46,49,54,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_83), ((tn_str *)&s_84));
}
static const struct { int32_t len; char d[20]; } s_85 = { 19, { 115,104,111,119,87,104,105,108,101,67,111,110,118,101,114,103,105,110,103,0 } };
uint8_t t_86 = f_has_name_json_tree(v1, ((tn_str *)&s_85));
uint8_t t_87 = t_86;
if (t_87) {
static const struct { int32_t len; char d[20]; } s_88 = { 19, { 115,104,111,119,87,104,105,108,101,67,111,110,118,101,114,103,105,110,103,0 } };
S_json_tree_Tree * t_89 = f_part_json_tree(v1, ((tn_str *)&s_88));
int32_t t_90 = t_89->f0;
t_87 = (t_90 != 1);
}
if (t_87) {
static const struct { int32_t len; char d[30]; } s_91 = { 29, { 100,121,110,97,109,105,99,71,73,46,115,104,111,119,87,104,105,108,101,67,111,110,118,101,114,103,105,110,103,0 } };
static const struct { int32_t len; char d[17]; } s_92 = { 16, { 101,120,112,101,99,116,101,100,32,98,111,111,108,101,97,110,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_91), ((tn_str *)&s_92));
}
if (v2) {
static const struct { int32_t len; char d[10]; } s_93 = { 9, { 100,121,110,97,109,105,99,71,73,0 } };
static const struct { int32_t len; char d[32]; } s_94 = { 31, { 99,97,110,110,111,116,32,98,101,32,99,111,109,98,105,110,101,100,32,119,105,116,104,32,112,114,111,98,101,71,73,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_93), ((tn_str *)&s_94));
}
}
static void f__beam_range(S_bench_recipe__Check * v0, S_json_tree_Tree * v1, tn_str * v2, double v3, double v4, uint8_t v5) {
S_json_tree_Tree * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_has_name_json_tree(v1, v2);
if ((!t_1)) {
return;
}
S_json_tree_Tree * t_2 = f_part_json_tree(v1, v2);
v6 = t_2;
uint8_t t_3 = f__within_bench_recipe(v6, v3, v4);
uint8_t t_4 = (!t_3);
if (!t_4) {
uint8_t t_5 = v5;
if (t_5) {
double t_6 = f_number_of_json_tree(v6);
t_5 = (t_6 == v3);
}
t_4 = t_5;
}
if (t_4) {
static const struct { int32_t len; char d[17]; } s_7 = { 16, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,46,0 } };
tn_str * t_8 = tn_concat(((tn_str *)&s_7), v2);
static const struct { int32_t len; char d[9]; } s_9 = { 8, { 109,117,115,116,32,98,101,32,0 } };
tn_str * t_10;
uint8_t t_11 = v5;
switch (t_11) {
case INT64_C(1):
{
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 62,32,0 } };
t_10 = ((tn_str *)&s_12);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_10 = ((tn_str *)&s_13);
break;
}
}
tn_str * t_14 = f_places_json_tree(v3, 3);
static const struct { int32_t len; char d[3]; } s_15 = { 2, { 46,46,0 } };
tn_str * t_16 = f_places_json_tree(v4, 3);
tn_str * t_17 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_9), t_10, t_14, ((tn_str *)&s_15), t_16 }, 5);
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, t_8, t_17);
}
}
static void f__beams(S_bench_recipe__Check * v0, S_json_tree_Tree * v1) {
tn_str * v2;
S_json_tree_Tree * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * v5;
double v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[8]; } s_1 = { 7, { 100,101,110,115,105,116,121,0 } };
tn_ks = ks; tn_ksd = 0;
f__beam_range(v0, v1, ((tn_str *)&s_1), (0.0), (1.0), 0);
static const struct { int32_t len; char d[11]; } s_2 = { 10, { 97,110,105,115,111,116,114,111,112,121,0 } };
tn_ks = ks; tn_ksd = 0;
f__beam_range(v0, v1, ((tn_str *)&s_2), (-0.95), (0.95), 0);
static const struct { int32_t len; char d[12]; } s_3 = { 11, { 109,97,120,68,105,115,116,97,110,99,101,0 } };
tn_ks = ks; tn_ksd = 0;
f__beam_range(v0, v1, ((tn_str *)&s_3), (0.0), (1000.0), 1);
static const struct { int32_t len; char d[15]; } s_4 = { 14, { 97,109,98,105,101,110,116,68,101,110,115,105,116,121,0 } };
tn_ks = ks; tn_ksd = 0;
f__beam_range(v0, v1, ((tn_str *)&s_4), (0.0), (1.0), 0);
static const struct { int32_t len; char d[13]; } s_5 = { 12, { 97,109,98,105,101,110,116,83,116,97,114,116,0 } };
tn_ks = ks; tn_ksd = 0;
f__beam_range(v0, v1, ((tn_str *)&s_5), (0.0), (1000000000.0), 0);
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 115,116,101,112,115,0 } };
uint8_t t_7 = f_has_name_json_tree(v1, ((tn_str *)&s_6));
uint8_t t_8 = t_7;
if (t_8) {
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 115,116,101,112,115,0 } };
S_json_tree_Tree * t_10 = f_part_json_tree(v1, ((tn_str *)&s_9));
uint8_t t_11 = f__whole_within(t_10, (4.0), (32.0));
t_8 = (!t_11);
}
if (t_8) {
static const struct { int32_t len; char d[22]; } s_12 = { 21, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,46,115,116,101,112,115,0 } };
static const struct { int32_t len; char d[25]; } s_13 = { 24, { 109,117,115,116,32,98,101,32,97,110,32,105,110,116,101,103,101,114,32,52,46,46,51,50,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_12), ((tn_str *)&s_13));
}
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 116,105,110,116,0 } };
static const struct { int32_t len; char d[8]; } s_15 = { 7, { 97,109,98,105,101,110,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_16 = tn_arr_new(2, 8, 82376130882);
#else
tn_arr * t_16 = tn_arr_new(2, 4, 82376130882);
#endif
((tn_str * *)t_16->p)[0] = ((tn_str *)&s_14);
((tn_str * *)t_16->p)[1] = ((tn_str *)&s_15);
tn_arr * t_17 = t_16;
tn_side sv0; tn_side_enter(&sv0);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
for (int64_t it_17 = 0; it_17 < t_17->len; it_17++) { tn_release(m_18); tn_del_round(dr_19);
v2 = ((tn_str * *)t_17->p)[it_17];
S_json_tree_Tree * t_20 = f_part_json_tree(v1, v2);
v3 = t_20;
uint8_t t_21 = f_has_name_json_tree(v1, v2);
uint8_t t_22 = t_21;
if (t_22) {
uint8_t t_23 = f__three_bench_recipe(v3);
uint8_t t_24 = (!t_23);
if (!t_24) {
tn_arr * t_25 = v3->f3;
tn_arr *x_26 = t_25;
int64_t n_26 = x_26->len;
S_json_tree_Tree * *p_26 = x_26->p;
uint8_t t_26 = 0;
struct c_mesh_reduce_225 c_mesh_reduce_225 = { p_26, 0 };
if (tn_par(w_mesh_reduce_212, &c_mesh_reduce_225, sizeof c_mesh_reduce_225, n_26, 117, 1)) {
t_26 = tn_par_any();
} else {
for (int64_t i_26 = 0; i_26 < n_26; i_26++) {
v4 = p_26[i_26];
double t_27 = f_number_of_json_tree(v4);
if (((uint8_t)tn_lt_f64(t_27, (0.0)))) { t_26 = 1; break; }
}
}
t_24 = t_26;
}
t_22 = t_24;
}
if (t_22) {
static const struct { int32_t len; char d[17]; } s_28 = { 16, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,46,0 } };
tn_str * t_29 = tn_concat(((tn_str *)&s_28), v2);
static const struct { int32_t len; char d[24]; } s_30 = { 23, { 101,120,112,101,99,116,101,100,32,91,114,44,32,103,44,32,98,93,32,62,61,32,48,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, t_29, ((tn_str *)&s_30));
}
}
tn_release(m_18); tn_del_round(dr_19);
tn_side_exit(&sv0); tn_del_out(dr_19);
static const struct { int32_t len; char d[13]; } s_31 = { 12, { 97,108,116,105,116,117,100,101,70,97,100,101,0 } };
uint8_t t_32 = f_has_name_json_tree(v1, ((tn_str *)&s_31));
if (t_32) {
static const struct { int32_t len; char d[13]; } s_33 = { 12, { 97,108,116,105,116,117,100,101,70,97,100,101,0 } };
S_json_tree_Tree * t_34 = f_part_json_tree(v1, ((tn_str *)&s_33));
v5 = t_34;
static const struct { int32_t len; char d[6]; } s_35 = { 5, { 115,99,97,108,101,0 } };
S_json_tree_Tree * t_36 = f_part_json_tree(v5, ((tn_str *)&s_35));
double t_37 = f__number_bench_recipe(t_36, (1.0));
v6 = t_37;
static const struct { int32_t len; char d[4]; } s_38 = { 3, { 101,110,100,0 } };
S_json_tree_Tree * t_39 = f_part_json_tree(v5, ((tn_str *)&s_38));
double t_40 = f__number_bench_recipe(t_39, (0.0));
static const struct { int32_t len; char d[6]; } s_41 = { 5, { 115,116,97,114,116,0 } };
S_json_tree_Tree * t_42 = f_part_json_tree(v5, ((tn_str *)&s_41));
double t_43 = f__number_bench_recipe(t_42, (0.0));
uint8_t t_44 = (!((uint8_t)tn_lt_f64(t_43, t_40)));
if (!t_44) {
uint8_t t_45 = (v6 >= (0.0));
if (t_45) {
t_45 = (v6 <= (1.0));
}
t_44 = (!t_45);
}
if (t_44) {
static const struct { int32_t len; char d[29]; } s_46 = { 28, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,46,97,108,116,105,116,117,100,101,70,97,100,101,0 } };
static const struct { int32_t len; char d[36]; } s_47 = { 35, { 114,101,113,117,105,114,101,115,32,115,116,97,114,116,32,60,32,101,110,100,32,97,110,100,32,115,99,97,108,101,32,48,46,46,49,0 } };
tn_ks = ks; tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_46), ((tn_str *)&s_47));
}
}
}
static void f__effects_bench_recipe(S_bench_recipe__Check * v0, S_json_tree_Tree * v1, tn_arr * v2, tn_arr * v3) {
tn_str * v4;
uint8_t v5;
S_json_tree_Tree * v6;
S_json_tree_Tree * v7;
tn_str * v8;
double v9;
double v10;
double v11;
tn_str * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
uint8_t t_2 = (t_1 != 5);
if (t_2) {
int32_t t_3 = v1->f0;
t_2 = (t_3 != 4);
}
if (t_2) {
return;
}
tn_arr * t_4 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (int64_t it_4 = 0; it_4 < t_4->len; it_4++) { tn_release(m_5); tn_del_round(dr_6);
v4 = ((tn_str * *)t_4->p)[it_4];
static const struct { int32_t len; char d[13]; } s_7 = { 12, { 32,99,108,97,109,112,101,100,32,116,111,32,0 } };
uint8_t t_8 = tn_find(v4, ((tn_str *)&s_7)) >= 0;
if (t_8) {
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 112,111,115,116,102,120,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__warn_bench_recipe(v0, ((tn_str *)&s_9), v4);
} else {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 112,111,115,116,102,120,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_10), v4);
}
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 104,100,114,0 } };
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 97,117,116,111,0 } };
tn_str * t_13 = f_text_of_json_tree(v1, ((tn_str *)&s_11), ((tn_str *)&s_12));
static const struct { int32_t len; char d[4]; } s_14 = { 3, { 111,102,102,0 } };
v5 = ((uint8_t)tn_streq(t_13, ((tn_str *)&s_14)));
S_json_tree_Tree * t_15;
int32_t t_16 = v1->f0;
uint8_t t_17 = (t_16 == 4);
switch (t_17) {
case INT64_C(1):
{
t_15 = v1;
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_18 = { 7, { 101,102,102,101,99,116,115,0 } };
S_json_tree_Tree * t_19 = f_part_json_tree(v1, ((tn_str *)&s_18));
t_15 = t_19;
break;
}
}
v6 = t_15;
int32_t t_20 = v6->f0;
if ((t_20 == 4)) {
tn_arr * t_21 = v6->f3;
tn_arr * t_22 = t_21;
tn_side sv1; tn_side_enter(&sv1);
char *m_23 = tn_mark();
int64_t dr_24 = tn_del_in();
for (int64_t it_22 = 0; it_22 < t_22->len; it_22++) { tn_release(m_23); tn_del_round(dr_24);
v7 = ((S_json_tree_Tree * *)t_22->p)[it_22];
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_26 = { 0, { 0 } };
tn_str * t_27 = f_text_of_json_tree(v7, ((tn_str *)&s_25), ((tn_str *)&s_26));
v8 = t_27;
static const struct { int32_t len; char d[10]; } s_28 = { 9, { 116,104,114,101,115,104,111,108,100,0 } };
S_json_tree_Tree * t_29 = f_part_json_tree(v7, ((tn_str *)&s_28));
double t_30 = f__number_bench_recipe(t_29, (1.0));
v9 = t_30;
static const struct { int32_t len; char d[10]; } s_31 = { 9, { 108,101,110,115,70,108,97,114,101,0 } };
uint8_t t_32 = ((uint8_t)tn_streq(v8, ((tn_str *)&s_31)));
if (t_32) {
t_32 = (!v5);
}
uint8_t t_33 = t_32;
if (t_33) {
t_33 = (v9 < (4.0));
}
if (t_33) {
static const struct { int32_t len; char d[17]; } s_34 = { 16, { 112,111,115,116,102,120,32,108,101,110,115,70,108,97,114,101,0 } };
static const struct { int32_t len; char d[11]; } s_35 = { 10, { 116,104,114,101,115,104,111,108,100,32,0 } };
tn_str * t_36 = f_places_json_tree(v9, 3);
static const struct { int32_t len; char d[166]; } s_37 = { 165, { 32,105,110,32,72,68,82,32,116,117,114,110,115,32,101,118,101,114,121,32,115,117,110,108,105,116,32,115,117,114,102,97,99,101,32,105,110,116,111,32,103,104,111,115,116,115,59,32,115,116,97,114,116,32,110,101,97,114,32,116,104,114,101,115,104,111,108,100,32,50,48,45,51,48,32,97,110,100,32,105,110,116,101,110,115,105,116,121,32,48,46,48,53,32,40,115,101,101,32,115,107,105,108,108,115,47,118,105,115,117,97,108,115,47,110,101,109,105,45,112,114,105,115,109,97,47,114,101,102,101,114,101,110,99,101,115,47,98,114,105,103,104,116,45,115,117,110,45,97,110,100,45,105,110,116,101,114,105,111,114,115,46,109,100,41,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_35), t_36, ((tn_str *)&s_37) }, 3);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__warn_bench_recipe(v0, ((tn_str *)&s_34), t_38);
}
static const struct { int32_t len; char d[11]; } s_39 = { 10, { 100,105,115,116,111,114,116,105,111,110,0 } };
S_json_tree_Tree * t_40 = f_part_json_tree(v7, ((tn_str *)&s_39));
double t_41 = f__number_bench_recipe(t_40, (0.0));
v10 = t_41;
static const struct { int32_t len; char d[6]; } s_42 = { 5, { 115,99,97,108,101,0 } };
S_json_tree_Tree * t_43 = f_part_json_tree(v7, ((tn_str *)&s_42));
double t_44 = f__number_bench_recipe(t_43, (1.0));
v11 = t_44;
static const struct { int32_t len; char d[15]; } s_45 = { 14, { 108,101,110,115,68,105,115,116,111,114,116,105,111,110,0 } };
uint8_t t_46 = ((uint8_t)tn_streq(v8, ((tn_str *)&s_45)));
if (t_46) {
t_46 = ((uint8_t)tn_lt_f64((0.0), v10));
}
uint8_t t_47 = t_46;
if (t_47) {
static const struct { int32_t len; char d[10]; } s_48 = { 9, { 97,117,116,111,83,99,97,108,101,0 } };
uint8_t t_49 = f__flag_bench_recipe(v7, ((tn_str *)&s_48), 0);
t_47 = (!t_49);
}
uint8_t t_50 = t_47;
if (t_50) {
float t_51 = f_lens_zoom(((float)v10));
t_50 = ((uint8_t)tn_lt_f64(v11, (((double)t_51) - (0.001))));
}
if (t_50) {
static const struct { int32_t len; char d[22]; } s_52 = { 21, { 112,111,115,116,102,120,32,108,101,110,115,68,105,115,116,111,114,116,105,111,110,0 } };
static const struct { int32_t len; char d[30]; } s_53 = { 29, { 98,97,114,114,101,108,32,100,105,115,116,111,114,116,105,111,110,32,119,105,116,104,32,115,99,97,108,101,32,0 } };
tn_str * t_54 = f_places_json_tree(v11, 3);
static const struct { int32_t len; char d[44]; } s_55 = { 43, { 32,115,104,111,119,115,32,98,108,97,99,107,32,99,111,114,110,101,114,115,59,32,115,101,116,32,34,97,117,116,111,83,99,97,108,101,34,58,32,116,114,117,101,0 } };
tn_str * t_56 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_53), t_54, ((tn_str *)&s_55) }, 3);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__warn_bench_recipe(v0, ((tn_str *)&s_52), t_56);
}
}
tn_release(m_23); tn_del_round(dr_24);
tn_side_exit(&sv1); tn_del_out(dr_24);
}
tn_arr * t_57 = v3;
tn_side sv2; tn_side_enter(&sv2);
char *m_58 = tn_mark();
int64_t dr_59 = tn_del_in();
for (int64_t it_57 = 0; it_57 < t_57->len; it_57++) { tn_release(m_58); tn_del_round(dr_59);
v12 = ((tn_str * *)t_57->p)[it_57];
static const struct { int32_t len; char d[19]; } s_60 = { 18, { 112,111,115,116,102,120,46,112,104,121,115,105,99,97,108,83,107,121,0 } };
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f__error_bench_recipe(v0, ((tn_str *)&s_60), v12);
}
tn_release(m_58); tn_del_round(dr_59);
tn_side_exit(&sv2); tn_del_out(dr_59);
}
static tn_arr * f_check_bench_recipe(tn_str * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
S_bench_recipe__Check * v5;
S_json_tree_Tree * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
S_json_tree_Tree * v9;
S_json_tree_Tree * v10;
int32_t v11;
int32_t v12;
tn_str * v13;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 82376130923);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 82376130923);
#endif
S_bench_recipe__Check * t_2 = tn_alloc(sizeof(S_bench_recipe__Check));
t_2->f0 = t_1;
t_2->f1 = v1;
v5 = t_2;
S_json_tree_Tree * t_3;
tn_enum * t_4 = f_read_json_tree(v0);
tn_enum * t_5 = t_4;
switch (t_5->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_d67427f5 *)t_5)->f0;
#else
v6 = ((V_929f09d7 *)t_5)->f0;
#endif
t_3 = v6;
break;
}
case INT64_C(1):
{
S_json_tree_Tree * t_6 = f_nothing_json_tree();
t_3 = t_6;
break;
}
default: __builtin_unreachable();
}
v7 = t_3;
int32_t t_7 = v7->f0;
if ((t_7 != 5)) {
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
static const struct { int32_t len; char d[33]; } s_9 = { 32, { 115,99,101,110,101,46,106,115,111,110,32,109,117,115,116,32,98,101,32,97,32,74,83,79,78,32,111,98,106,101,99,116,0 } };
f__error_bench_recipe(v5, ((tn_str *)&s_8), ((tn_str *)&s_9));
tn_arr * t_10 = v5->f0;
return t_10;
}
uint8_t t_11 = f__is_profile(v1);
if ((!t_11)) {
static const struct { int32_t len; char d[8]; } s_12 = { 7, { 112,114,111,102,105,108,101,0 } };
static const struct { int32_t len; char d[35]; } s_13 = { 34, { 109,117,115,116,32,98,101,32,98,97,115,101,108,105,110,101,44,32,104,100,114,44,32,102,117,108,108,32,111,114,32,108,111,119,0 } };
f__error_bench_recipe(v5, ((tn_str *)&s_12), ((tn_str *)&s_13));
}
f__top_bench_recipe(v5, v7);
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 119,97,108,107,0 } };
S_json_tree_Tree * t_15 = f_part_json_tree(v7, ((tn_str *)&s_14));
v8 = t_15;
int32_t t_16 = v8->f0;
if ((t_16 == 5)) {
f__walk_bench_recipe(v5, v8);
}
static const struct { int32_t len; char d[12]; } s_17 = { 11, { 112,111,105,110,116,76,105,103,104,116,115,0 } };
S_json_tree_Tree * t_18 = f_part_json_tree(v7, ((tn_str *)&s_17));
f__lights_bench_recipe(v5, t_18);
static const struct { int32_t len; char d[10]; } s_19 = { 9, { 100,121,110,97,109,105,99,71,73,0 } };
S_json_tree_Tree * t_20 = f_part_json_tree(v7, ((tn_str *)&s_19));
v9 = t_20;
int32_t t_21 = v9->f0;
if ((t_21 == 5)) {
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 112,114,111,98,101,71,73,0 } };
uint8_t t_23 = f_has_name_json_tree(v7, ((tn_str *)&s_22));
f__bounce(v5, v9, t_23);
}
static const struct { int32_t len; char d[16]; } s_24 = { 15, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,0 } };
S_json_tree_Tree * t_25 = f_part_json_tree(v7, ((tn_str *)&s_24));
v10 = t_25;
int32_t t_26 = v10->f0;
if ((t_26 == 5)) {
f__beams(v5, v10);
}
int32_t t_27 = v2->len;
int32_t t_28 = t_27;
tn_side sv0; tn_side_enter(&sv0);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
{
for (v11 = 0; v11 < t_28; v11++) { tn_release(m_29); tn_del_round(dr_30);
int64_t t_31 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 82376130939, t_31, v2->len);
tn_str * t_32 = ((tn_str * *)v2->p)[t_31];
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_32, ((tn_str *)&s_33)))) {
static const struct { int32_t len; char d[17]; } s_34 = { 16, { 105,110,116,101,114,105,111,114,86,111,108,117,109,101,115,91,0 } };
_Alignas(8) char b_35[72];
tn_str * t_36 = tn_str_int_at(b_35, v11);
static const struct { int32_t len; char d[2]; } s_37 = { 1, { 93,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), t_36, ((tn_str *)&s_37) }, 3);
int64_t t_39 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v2->len, 0)) tn_panic(1, 82376130939, t_39, v2->len);
tn_str * t_40 = ((tn_str * *)v2->p)[t_39];
tn_ks = &sv0; tn_ksd = 0;
f__error_bench_recipe(v5, t_38, t_40);
}
}
tn_release(m_29); tn_del_round(dr_30);
}
tn_side_exit(&sv0); tn_del_out(dr_30);
static const struct { int32_t len; char d[7]; } s_41 = { 6, { 112,111,115,116,102,120,0 } };
S_json_tree_Tree * t_42 = f_part_json_tree(v7, ((tn_str *)&s_41));
f__effects_bench_recipe(v5, t_42, v3, v4);
S_0globals * t_43 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_44 = t_43->f26;
int32_t t_45 = t_44->len;
int32_t t_46 = (t_45 / 3);
tn_side sv1; tn_side_enter(&sv1);
char *m_47 = tn_mark();
int64_t dr_48 = tn_del_in();
{
for (v12 = 0; v12 < t_46; v12++) { tn_release(m_47); tn_del_round(dr_48);
S_0globals * t_49 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_50 = t_49->f26;
int64_t t_51 = ((int64_t)v12 * (int64_t)3);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 82376130943, t_51, t_50->len);
tn_str * t_52 = ((tn_str * *)t_50->p)[t_51];
v13 = t_52;
uint8_t t_53 = f_has_name_json_tree(v7, v13);
uint8_t t_54 = (!t_53);
if (!t_54) {
static const struct { int32_t len; char d[16]; } s_55 = { 15, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,0 } };
uint8_t t_56 = ((uint8_t)tn_streq(v13, ((tn_str *)&s_55)));
if (t_56) {
static const struct { int32_t len; char d[8]; } s_57 = { 7, { 101,110,97,98,108,101,100,0 } };
uint8_t t_58 = f__flag_bench_recipe(v10, ((tn_str *)&s_57), 1);
t_56 = (!t_58);
}
t_54 = t_56;
}
if (t_54) {
continue;
}
S_0globals * t_59 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_60 = t_59->f26;
int64_t t_61 = (((int64_t)v12 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 82376130945, t_61, t_60->len);
tn_str * t_62 = ((tn_str * *)t_60->p)[t_61];
static const struct { int32_t len; char d[2]; } s_63 = { 1, { 32,0 } };
tn_arr * t_64 = tn_split(t_62, ((tn_str *)&s_63), 82376130945);
uint8_t t_65 = tn_index_str(t_64, (int64_t)v1) >= 0;
if (t_65) {
S_0globals * t_66 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_67 = t_66->f26;
int64_t t_68 = (((int64_t)v12 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 82376130945, t_68, t_67->len);
tn_str * t_69 = ((tn_str * *)t_67->p)[t_68];
static const struct { int32_t len; char d[11]; } s_70 = { 10, { 32,40,114,117,110,110,105,110,103,32,0 } };
static const struct { int32_t len; char d[11]; } s_71 = { 10, { 41,59,32,105,103,110,111,114,101,100,0 } };
tn_str * t_72 = tn_concat_n((tn_str *[]){ t_69, ((tn_str *)&s_70), v1, ((tn_str *)&s_71) }, 4);
tn_ks = &sv1; tn_ksd = 0;
f__warn_bench_recipe(v5, v13, t_72);
}
}
tn_release(m_47); tn_del_round(dr_48);
}
tn_side_exit(&sv1); tn_del_out(dr_48);
tn_arr * t_73 = v5->f0;
return t_73;
}
static tn_str * f_reference(void) {
tn_arr * v0;
tn_str * v1;
int32_t v2;
int32_t v3;
tn_str * v4;
int32_t v5;
int own1 = 0;
int own4 = 0;
static const struct { int32_t len; char d[39]; } s_1 = { 38, { 35,32,82,101,110,100,101,114,98,101,110,99,104,32,115,99,101,110,101,32,114,101,99,105,112,101,32,114,101,102,101,114,101,110,99,101,10,10,0 } };
static const struct { int32_t len; char d[113]; } s_2 = { 112, { 60,33,45,45,32,71,101,110,101,114,97,116,101,100,32,98,121,32,96,110,101,109,105,95,115,99,101,110,101,95,99,104,101,99,107,32,45,45,114,101,102,101,114,101,110,99,101,96,32,102,114,111,109,32,101,110,103,105,110,101,47,102,108,101,100,103,101,47,98,101,110,99,104,95,114,101,99,105,112,101,46,102,100,103,46,32,68,111,32,110,111,116,32,101,100,105,116,32,98,121,32,104,97,110,100,46,32,45,45,62,10,10,0 } };
static const struct { int32_t len; char d[108]; } s_3 = { 107, { 96,115,99,101,110,101,46,106,115,111,110,96,32,100,114,105,118,101,115,32,96,110,101,109,105,95,114,101,110,100,101,114,98,101,110,99,104,96,32,40,98,101,110,99,104,109,97,114,107,115,44,32,116,104,101,32,101,110,103,105,110,101,32,109,117,115,101,117,109,44,32,119,97,108,107,45,116,104,114,111,117,103,104,32,100,101,109,111,115,41,46,32,67,104,101,99,107,32,97,32,114,101,99,105,112,101,32,0 } };
static const struct { int32_t len; char d[107]; } s_4 = { 106, { 111,102,102,108,105,110,101,32,119,105,116,104,32,96,110,101,109,105,95,115,99,101,110,101,95,99,104,101,99,107,32,60,115,99,101,110,101,46,106,115,111,110,62,32,91,45,45,112,114,111,102,105,108,101,32,102,117,108,108,93,96,58,32,105,116,32,114,101,112,111,114,116,115,32,101,118,101,114,121,32,112,114,111,98,108,101,109,32,105,110,32,111,110,101,32,112,97,115,115,44,32,119,105,116,104,32,0 } };
static const struct { int32_t len; char d[110]; } s_5 = { 109, { 116,104,101,32,115,97,109,101,32,114,97,110,103,101,115,32,114,101,110,100,101,114,98,101,110,99,104,32,101,110,102,111,114,99,101,115,46,32,80,82,73,83,77,65,32,96,112,111,115,116,102,120,96,32,101,102,102,101,99,116,115,32,97,114,101,32,99,104,101,99,107,101,100,32,98,121,32,116,104,101,32,80,82,73,83,77,65,32,112,97,114,115,101,114,32,105,116,115,101,108,102,59,32,116,104,101,105,114,32,0 } };
static const struct { int32_t len; char d[107]; } s_6 = { 106, { 112,97,114,97,109,101,116,101,114,115,32,97,114,101,32,105,110,32,91,116,104,101,32,80,82,73,83,77,65,32,115,107,105,108,108,93,40,46,46,47,115,107,105,108,108,115,47,118,105,115,117,97,108,115,47,110,101,109,105,45,112,114,105,115,109,97,47,83,75,73,76,76,46,109,100,41,46,32,87,101,98,32,85,82,76,32,112,97,114,97,109,101,116,101,114,115,32,97,110,100,32,119,97,108,107,32,0 } };
static const struct { int32_t len; char d[62]; } s_7 = { 61, { 115,116,105,108,108,115,58,32,91,114,101,110,100,101,114,98,101,110,99,104,45,119,97,108,107,45,119,101,98,46,109,100,93,40,114,101,110,100,101,114,98,101,110,99,104,45,119,97,108,107,45,119,101,98,46,109,100,41,46,10,10,0 } };
static const struct { int32_t len; char d[75]; } s_8 = { 74, { 75,101,121,115,32,101,110,100,105,110,103,32,105,110,32,96,78,111,116,101,96,32,111,114,32,96,70,105,110,103,101,114,112,114,105,110,116,96,44,32,97,110,100,32,96,105,100,96,44,32,97,114,101,32,102,114,101,101,45,102,111,114,109,32,109,101,116,97,100,97,116,97,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(8, 8, 82376130952);
#else
tn_arr * t_9 = tn_arr_new(8, 4, 82376130952);
#endif
((tn_str * *)t_9->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_9->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_9->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_9->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_9->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_9->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_9->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_9->p)[7] = ((tn_str *)&s_8);
v0 = t_9;
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
v1 = ((tn_str *)&s_10);
own1 = 0;
S_0globals * t_11 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_12 = t_11->f25;
int32_t t_13 = t_12->len;
int32_t t_14 = (t_13 / 4);
tn_side sv0; tn_side_enter(&sv0);
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
{
for (v2 = 0; v2 < t_14; v2++) { tn_release(m_15); tn_del_round(dr_16);
v3 = (v2 * 4);
S_0globals * t_17 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_18 = t_17->f25;
int64_t t_19 = ((int64_t)v3 + (int64_t)2);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 82376130965, t_19, t_18->len);
tn_str * t_20 = ((tn_str * *)t_18->p)[t_19];
if (((uint8_t)!tn_streq(v1, t_20))) {
S_0globals * t_21 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_22 = t_21->f25;
int64_t t_23 = ((int64_t)v3 + (int64_t)2);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 82376130966, t_23, t_22->len);
tn_str * t_24 = ((tn_str * *)t_22->p)[t_23];
v1 = tn_set_in(v1, own1, t_24, &sv0); own1 = 1;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 10,35,35,32,0 } };
static const struct { int32_t len; char d[42]; } s_26 = { 41, { 10,10,124,32,75,101,121,32,124,32,84,121,112,101,32,124,32,77,101,97,110,105,110,103,32,124,10,124,45,45,45,124,45,45,45,124,45,45,45,124,10,0 } };
tn_str * t_27 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_25), v1, ((tn_str *)&s_26) }, 3);
tn_str * t_28 = tn_keep_str(t_27, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, &sv0);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, &sv0);
#endif
((tn_str * *)v0->p)[v0->len++] = t_28;
}
S_0globals * t_29 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_30 = t_29->f25;
int64_t t_31 = ((int64_t)v3 + (int64_t)3);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 82376130969, t_31, t_30->len);
tn_str * t_32 = ((tn_str * *)t_30->p)[t_31];
v4 = t_32;
own4 = 0;
S_0globals * t_33 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_34 = t_33->f26;
int32_t t_35 = t_34->len;
int32_t t_36 = (t_35 / 3);
int64_t t_37 = INT64_C(0) * 3;
{
for (v5 = 0; v5 < t_36; v5++) { 
S_0globals * t_38 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_39 = t_38->f26;
int64_t t_40 = ((int64_t)v5 * (int64_t)3);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 82376130971, t_40, t_39->len);
tn_str * t_41 = ((tn_str * *)t_39->p)[t_40];
S_0globals * t_42 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_43 = t_42->f25;
int64_t t_44 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 82376130971, t_44, t_43->len);
tn_str * t_45 = ((tn_str * *)t_43->p)[t_44];
if (((uint8_t)tn_streq(t_41, t_45))) {
static const struct { int32_t len; char d[21]; } s_46 = { 20, { 32,73,103,110,111,114,101,100,32,105,110,32,112,114,111,102,105,108,101,32,0 } };
S_0globals * t_47 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_48 = t_47->f26;
int64_t t_49 = (((int64_t)v5 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 82376130971, t_49, t_48->len);
tn_str * t_50 = ((tn_str * *)t_48->p)[t_49];
static const struct { int32_t len; char d[2]; } s_51 = { 1, { 46,0 } };
v4 = tn_append(v4, own4, ((tn_str *)&s_46)); own4 = 1;
v4 = tn_append(v4, own4, t_50); own4 = 1;
v4 = tn_append(v4, own4, ((tn_str *)&s_51)); own4 = 1;
}
}

}

static const struct { int32_t len; char d[4]; } s_52 = { 3, { 124,32,96,0 } };
S_0globals * t_53 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_54 = t_53->f25;
int64_t t_55 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 82376130973, t_55, t_54->len);
tn_str * t_56 = ((tn_str * *)t_54->p)[t_55];
static const struct { int32_t len; char d[5]; } s_57 = { 4, { 96,32,124,32,0 } };
S_0globals * t_58 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_59 = t_58->f25;
int64_t t_60 = ((int64_t)v3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 82376130973, t_60, t_59->len);
tn_str * t_61 = ((tn_str * *)t_59->p)[t_60];
static const struct { int32_t len; char d[4]; } s_62 = { 3, { 32,124,32,0 } };
own4 = 0;
static const struct { int32_t len; char d[2]; } s_63 = { 1, { 124,0 } };
static const struct { int32_t len; char d[3]; } s_64 = { 2, { 92,124,0 } };
tn_str * t_65 = tn_replace(v4, ((tn_str *)&s_63), ((tn_str *)&s_64), 82376130973);
static const struct { int32_t len; char d[4]; } s_66 = { 3, { 32,124,10,0 } };
tn_str * t_67 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_52), t_56, ((tn_str *)&s_57), t_61, ((tn_str *)&s_62), t_65, ((tn_str *)&s_66) }, 7);
tn_str * t_68 = tn_keep_str(t_67, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, &sv0);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, &sv0);
#endif
((tn_str * *)v0->p)[v0->len++] = t_68;
}
tn_release(m_15); tn_del_round(dr_16);
}
tn_side_exit(&sv0); tn_del_out(dr_16);
static const struct { int32_t len; char d[110]; } s_69 = { 109, { 10,35,35,32,80,114,111,102,105,108,101,115,10,10,96,98,97,115,101,108,105,110,101,96,32,40,110,111,32,72,68,82,32,112,111,115,116,41,44,32,96,104,100,114,96,32,40,72,68,82,44,32,98,108,111,111,109,44,32,70,88,65,65,59,32,119,101,98,32,100,101,102,97,117,108,116,41,44,32,96,102,117,108,108,96,32,40,97,100,100,115,32,116,104,101,32,115,99,114,101,101,110,45,115,112,97,99,101,32,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow(v0, 8);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow(v0, 4);
#endif
((tn_str * *)v0->p)[v0->len++] = ((tn_str *)&s_69);
static const struct { int32_t len; char d[110]; } s_70 = { 109, { 112,97,115,115,58,32,118,111,108,117,109,101,116,114,105,99,32,108,105,103,104,116,44,32,76,85,77,65,44,32,109,111,100,101,108,32,114,101,102,108,101,99,116,105,111,110,115,41,44,32,96,108,111,119,96,32,40,110,111,32,112,111,115,116,44,32,110,111,32,98,97,107,101,100,32,101,120,116,114,97,115,41,46,32,65,32,107,101,121,32,116,104,101,32,99,104,111,115,101,110,32,112,114,111,102,105,108,101,32,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow(v0, 8);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow(v0, 4);
#endif
((tn_str * *)v0->p)[v0->len++] = ((tn_str *)&s_70);
static const struct { int32_t len; char d[108]; } s_71 = { 107, { 115,119,105,116,99,104,101,115,32,111,102,102,32,105,115,32,112,114,105,110,116,101,100,32,97,115,32,96,91,114,101,99,105,112,101,93,32,60,107,101,121,62,32,46,46,46,59,32,105,103,110,111,114,101,100,96,32,97,110,100,32,108,105,115,116,101,100,32,117,110,100,101,114,32,96,105,103,110,111,114,101,100,83,101,116,116,105,110,103,115,96,32,105,110,32,116,104,101,32,114,101,112,111,114,116,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow(v0, 8);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow(v0, 4);
#endif
((tn_str * *)v0->p)[v0->len++] = ((tn_str *)&s_71);
static const struct { int32_t len; char d[1]; } s_72 = { 0, { 0 } };
tn_str * t_73 = tn_join(v0, ((tn_str *)&s_72));
return t_73;
}
static inline int32_t f_bar_bench_stats(double v0) {
int32_t v1;
v1 = 0;
for (;;) { 
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f27;
int32_t t_3 = t_2->len;
uint8_t t_4 = (v1 < t_3);
if (t_4) {
S_0globals * t_5 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_6 = t_5->f27;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 2684354573, t_7, t_6->len);
double t_8 = ((double *)t_6->p)[t_7];
t_4 = (v0 >= t_8);
}
if (!t_4) break;
v1 = (v1 + 1);
}


return v1;
}
static tn_str * f__bar_name(int32_t v0) {
if ((v0 == 0)) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 60,0 } };
S_0globals * t_2 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_3 = t_2->f27;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 2684354578, t_4, t_3->len);
double t_5 = ((double *)t_3->p)[t_4];
tn_str * t_6 = f_fixed_places(t_5, 1);
tn_str * t_7 = tn_concat(((tn_str *)&s_1), t_6);
return t_7;
}
S_0globals * t_8 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_9 = t_8->f27;
int32_t t_10 = t_9->len;
if ((v0 == t_10)) {
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 62,61,0 } };
S_0globals * t_12 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_13 = t_12->f27;
int64_t t_14 = ((int64_t)v0 - (int64_t)1);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 2684354579, t_14, t_13->len);
double t_15 = ((double *)t_13->p)[t_14];
tn_str * t_16 = f_fixed_places(t_15, 0);
tn_str * t_17 = tn_concat(((tn_str *)&s_11), t_16);
return t_17;
}
S_0globals * t_18 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_19 = t_18->f27;
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(v0, 1, &t_20), 0)) tn_panic(217, 2684354580, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_19->len, 0)) tn_panic(1, 2684354580, t_21, t_19->len);
double t_22 = ((double *)t_19->p)[t_21];
tn_str * t_23 = f_fixed_places(t_22, 1);
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 45,0 } };
S_0globals * t_25 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_26 = t_25->f27;
int64_t t_27 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 2684354580, t_27, t_26->len);
double t_28 = ((double *)t_26->p)[t_27];
tn_str * t_29 = f_fixed_places(t_28, 1);
tn_str * t_30 = tn_concat_n((tn_str *[]){ t_23, ((tn_str *)&s_24), t_29 }, 3);
return t_30;
}
static inline double f__share_bench_stats(tn_arr * v0, double v1) {
double t_1;
int32_t t_2 = v0->len;
uint8_t t_3 = (t_2 == 0);
switch (t_3) {
case INT64_C(1):
{
t_1 = (0.0);
break;
}
default: {
int32_t t_4 = v0->len;
int32_t t_5 = v0->len;
int32_t t_6 = tn_f2i32((v1 * ((double)t_5)));
int32_t t_7 = (t_4 - 1);
int32_t t_8 = t_6 < t_7 ? t_6 : t_7;
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 2684354584, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
t_1 = ((double)t_10);
break;
}
}
return t_1;
}
static inline tn_arr * f__sorted_bench_stats(tn_arr * v0) {
tn_arr * v1;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_arr_slice(v0, 0, (int64_t)t_1, 4, 2684354587);
v1 = t_2;
tn_sort(v1, 8);
return v1;
}
static inline double f__mean_bench_stats(tn_arr * v0) {
double v1;
float v2;
v1 = (0.0);
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v2 = ((float *)t_1->p)[it_1];
v1 = (v1 + ((double)v2));
}


double t_3;
int32_t t_4 = v0->len;
uint8_t t_5 = (t_4 == 0);
switch (t_5) {
case INT64_C(1):
{
t_3 = (0.0);
break;
}
default: {
int32_t t_6 = v0->len;
t_3 = (v1 / ((double)t_6));
break;
}
}
return t_3;
}
static inline S_game_data_Node * f__number_bench_stats(tn_str * v0) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 2684354598);
tn_arr * t_2 = tn_arr_new(0, 8, 2684354598);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 2684354598);
tn_arr * t_2 = tn_arr_new(0, 4, 2684354598);
#endif
S_game_data_Node * t_3 = tn_alloc(sizeof(S_game_data_Node));
t_3->f0 = 2;
t_3->f1 = v0;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static S_game_data_Node * f__ms_bench_stats(double v0) {
tn_str * t_1 = f_text_places(v0, 3);
S_game_data_Node * t_2 = f__number_bench_stats(t_1);
return t_2;
}
static inline S_game_data_Node * f__truth_bench_stats(uint8_t v0) {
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
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 102,97,108,115,101,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 2684354602);
tn_arr * t_6 = tn_arr_new(0, 8, 2684354602);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 2684354602);
tn_arr * t_6 = tn_arr_new(0, 4, 2684354602);
#endif
S_game_data_Node * t_7 = tn_alloc(sizeof(S_game_data_Node));
t_7->f0 = 1;
t_7->f1 = t_1;
t_7->f2 = t_5;
t_7->f3 = t_6;
return t_7;
}
static void f_merged_bench_stats(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
tn_map * v6;
int32_t v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_map * t_1 = tn_map_new(0);
v6 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter_ks(&sv0, ks, ksd);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v7 = 0; v7 < t_3; v7++) { tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
int64_t t_6 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 2684354620, t_6, v0->len);
tn_str * t_7 = ((tn_str * *)v0->p)[t_6];
int32_t *p_8 = tn_map_find(v6, (int64_t)t_7, 1);
int32_t t_9 = p_8 ? *p_8 : (-1);
v8 = t_9;
if ((v8 < 0)) {
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 2684354622, t_10, v0->len);
tn_str * t_11 = ((tn_str * *)v0->p)[t_10];
int32_t t_12 = v3->len;
*(int32_t *)tn_map_put_drop(v6, (int64_t)t_11, 1, &sv0, 0) = t_12;
int64_t t_13 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 2684354623, t_13, v0->len);
tn_str * t_14 = ((tn_str * *)v0->p)[t_13];
tn_str * t_15 = tn_keep_ks(t_14, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v3->p)[v3->len++] = t_15;
int64_t t_16 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 2684354624, t_16, v1->len);
tn_str * t_17 = ((tn_str * *)v1->p)[t_16];
tn_str * t_18 = tn_keep_ks(t_17, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v4->p)[v4->len++] = t_18;
int64_t t_19 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 2684354625, t_19, v2->len);
double t_20 = ((double *)v2->p)[t_19];
tn_del_alive(v5, 0, 2684354625);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, (ks ? ks : &sv0));
((double *)v5->p)[v5->len++] = t_20;
continue;
}
int64_t t_21 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v5->len, 0)) tn_panic(1, 2684354628, t_21, v5->len);
double t_22 = ((double *)v5->p)[t_21];
int64_t t_23 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 2684354628, t_23, v2->len);
double t_24 = ((double *)v2->p)[t_23];
((double *)v5->p)[t_21] = (t_22 + t_24);
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 2684354629, t_25, v1->len);
tn_str * t_26 = ((tn_str * *)v1->p)[t_25];
static const struct { int32_t len; char d[1]; } s_27 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_26, ((tn_str *)&s_27)))) {
int64_t t_28 = (int64_t)v8;
int64_t t_29 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v4->len, 0)) tn_panic(1, 2684354629, t_29, v4->len);
tn_str * t_30 = ((tn_str * *)v4->p)[t_29];
tn_str * t_31;
int64_t t_32 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v4->len, 0)) tn_panic(1, 2684354629, t_32, v4->len);
tn_str * t_33 = ((tn_str * *)v4->p)[t_32];
static const struct { int32_t len; char d[1]; } s_34 = { 0, { 0 } };
uint8_t t_35 = ((uint8_t)tn_streq(t_33, ((tn_str *)&s_34)));
switch (t_35) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_36 = { 0, { 0 } };
t_31 = ((tn_str *)&s_36);
break;
}
default: {
static const struct { int32_t len; char d[3]; } s_37 = { 2, { 59,32,0 } };
t_31 = ((tn_str *)&s_37);
break;
}
}
int64_t t_38 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 2684354629, t_38, v1->len);
tn_str * t_39 = ((tn_str * *)v1->p)[t_38];
tn_str * t_40 = tn_concat_n((tn_str *[]){ t_30, t_31, t_39 }, 3);
tn_str * t_41 = tn_keep_ks(t_40, (ks ? ks : &sv0));
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v4->len, 0)) tn_panic(1, 2684354629, t_28, v4->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_in((ks ? ks : &sv0), (void *)(((tn_str * *)v4->p)[t_28]), D); }
((tn_str * *)v4->p)[t_28] = t_41;
}
}
tn_release(m_4); tn_del_round(dr_5); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
}
static inline double f_streamed(tn_arr * v0, tn_arr * v1) {
double v2;
int32_t v3;
v2 = (0.0);
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) { 
tn_str * t_5 = ((tn_str * *)d_3)[(int64_t)v3];
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 115,116,114,101,97,109,0 } };
uint8_t t_7 = tn_starts(t_5, ((tn_str *)&s_6));
if (t_7) {
double t_8 = ((double *)d_4)[(int64_t)v3];
v2 = (v2 + t_8);
}
}
} else {
for (v3 = 0; v3 < t_2; v3++) { 
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 2684354637, t_9, l_3);
tn_str * t_10 = ((tn_str * *)d_3)[t_9];
static const struct { int32_t len; char d[7]; } s_11 = { 6, { 115,116,114,101,97,109,0 } };
uint8_t t_12 = tn_starts(t_10, ((tn_str *)&s_11));
if (t_12) {
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 2684354637, t_13, l_4);
double t_14 = ((double *)d_4)[t_13];
v2 = (v2 + t_14);
}
}

}

return v2;
}
static tn_str * f_trace_line(S_bench_stats_BenchFrame * v0) {
tn_str * v1;
int32_t v2;
uint8_t v3;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
v3 = 0;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
tn_arr *r_7 = v0->f0; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
tn_arr *r_8 = v0->f4; int64_t l_8 = r_8 ? r_8->len : 0; void *d_8 = r_8 ? r_8->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_4, l_7) && tn_fits(INT64_C(0), 0, t_4, l_8), 1, 1.0)) {
for (v2 = 0; v2 < t_4; v2++) { tn_release(m_5); tn_del_round(dr_6);
if (1) {
if (v3) {
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 44,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_9), &sv0); own1 = 1;
}
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 34,0 } };
tn_str * t_11 = ((tn_str * *)d_7)[(int64_t)v2];
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 34,58,0 } };
double t_13 = ((double *)d_8)[(int64_t)v2];
tn_str * t_14 = f_fixed_places(t_13, 3);
v1 = tn_append_in(v1, own1, ((tn_str *)&s_10), &sv0); own1 = 1;
v1 = tn_append_in(v1, own1, t_11, &sv0); own1 = 1;
v1 = tn_append_in(v1, own1, ((tn_str *)&s_12), &sv0); own1 = 1;
v1 = tn_append_in(v1, own1, t_14, &sv0); own1 = 1;
v3 = 1;
}
}
} else {
for (v2 = 0; v2 < t_4; v2++) { tn_release(m_5); tn_del_round(dr_6);
if (1) {
if (v3) {
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 44,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_15), &sv0); own1 = 1;
}
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 34,0 } };
tn_arr * t_17 = v0->f0;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 2684354645, t_18, t_17->len);
tn_str * t_19 = ((tn_str * *)t_17->p)[t_18];
static const struct { int32_t len; char d[3]; } s_20 = { 2, { 34,58,0 } };
tn_arr * t_21 = v0->f4;
int64_t t_22 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 2684354645, t_22, t_21->len);
double t_23 = ((double *)t_21->p)[t_22];
tn_str * t_24 = f_fixed_places(t_23, 3);
v1 = tn_append_in(v1, own1, ((tn_str *)&s_16), &sv0); own1 = 1;
v1 = tn_append_in(v1, own1, t_19, &sv0); own1 = 1;
v1 = tn_append_in(v1, own1, ((tn_str *)&s_20), &sv0); own1 = 1;
v1 = tn_append_in(v1, own1, t_24, &sv0); own1 = 1;
v3 = 1;
}
}
tn_release(m_5); tn_del_round(dr_6);
}
tn_side_exit(&sv0); tn_del_out(dr_6);
static const struct { int32_t len; char d[6]; } s_25 = { 5, { 123,34,102,34,58,0 } };
int64_t t_26 = v0->f5;
_Alignas(8) char b_27[72];
tn_str * t_28 = tn_str_int_at(b_27, t_26);
static const struct { int32_t len; char d[11]; } s_29 = { 10, { 44,34,115,101,114,105,97,108,34,58,0 } };
int64_t t_30 = v0->f6;
_Alignas(8) char b_31[72];
tn_str * t_32 = tn_str_int_at(b_31, t_30);
static const struct { int32_t len; char d[6]; } s_33 = { 5, { 44,34,116,34,58,0 } };
double t_34 = v0->f7;
tn_str * t_35 = f_fixed_places(t_34, 3);
static const struct { int32_t len; char d[7]; } s_36 = { 6, { 44,34,109,115,34,58,0 } };
double t_37 = v0->f8;
tn_str * t_38 = f_fixed_places(t_37, 3);
static const struct { int32_t len; char d[9]; } s_39 = { 8, { 44,34,98,111,100,121,34,58,0 } };
double t_40 = v0->f9;
tn_str * t_41 = f_fixed_places(t_40, 3);
static const struct { int32_t len; char d[12]; } s_42 = { 11, { 44,34,115,116,97,114,116,117,112,34,58,0 } };
tn_str * t_43;
uint8_t t_44 = v0->f10;
uint8_t t_45 = t_44;
switch (t_45) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_46 = { 4, { 116,114,117,101,0 } };
t_43 = ((tn_str *)&s_46);
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_47 = { 5, { 102,97,108,115,101,0 } };
t_43 = ((tn_str *)&s_47);
break;
}
}
tn_str * t_48;
tn_str * t_49 = v0->f11;
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
uint8_t t_51 = ((uint8_t)tn_streq(t_49, ((tn_str *)&s_50)));
switch (t_51) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_52 = { 0, { 0 } };
t_48 = ((tn_str *)&s_52);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_53 = { 7, { 44,34,99,116,120,34,58,0 } };
tn_str * t_54 = v0->f11;
tn_str * t_55 = tn_concat(((tn_str *)&s_53), t_54);
t_48 = t_55;
break;
}
}
static const struct { int32_t len; char d[7]; } s_56 = { 6, { 44,34,115,34,58,123,0 } };
static const struct { int32_t len; char d[3]; } s_57 = { 2, { 125,125,0 } };
tn_str * t_58 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_25), t_28, ((tn_str *)&s_29), t_32, ((tn_str *)&s_33), t_35, ((tn_str *)&s_36), t_38, ((tn_str *)&s_39), t_41, ((tn_str *)&s_42), t_43, t_48, ((tn_str *)&s_56), v1, ((tn_str *)&s_57) }, 16);
return t_58;
}
static tn_str * f_slow(S_bench_stats_BenchFrame * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
double v5;
int32_t v6;
double v7;
double v8;
double v9;
S_game_data_Node * v10;
S_game_data_Node * v11;
tn_arr * v12;
int32_t v13;
S_game_data_Node * v14;
S_game_data_Node * v15;
int32_t v16;
S_game_data_Node * v17;
int32_t v18;
S_game_data_Node * v19;
tn_str * v20;
S_game_data_Node * v21;
int32_t v22;
S_game_data_Node * v23;
tn_str * v24;
S_game_data_Node * v25;
int32_t v26;
S_game_data_Node * v27;
tn_str * v28;
S_game_data_Node * v29;
int32_t v30;
S_game_data_Node * v31;
tn_str * v32;
S_game_data_Node * v33;
int32_t v34;
S_game_data_Node * v35;
tn_str * v36;
S_game_data_Node * v37;
int32_t v38;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
tn_arr * t_3 = tn_arr_fill(t_2, &(int32_t){ 0 }, 4, 2684354652);
v2 = t_3;
int32_t t_4 = v2->len;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_5, l_6), 1, 1.0)) {
for (v3 = 0; v3 < t_5; v3++) { 
int64_t t_7 = (int64_t)v3;
((int32_t *)d_6)[t_7] = v3;
}
} else {
for (v3 = 0; v3 < t_5; v3++) { 
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 2684354653, t_8, l_6);
((int32_t *)d_6)[t_8] = v3;
}

}

tn_arr *x_9 = v2;
int64_t n_9 = x_9->len;
int32_t *p_9 = x_9->p;
tn_arr *t_9 = tn_arr_new(n_9, 8, 2684354654);
double *o_9 = t_9->p;
struct c_mesh_reduce_226 c_mesh_reduce_226 = { p_9, o_9, v0 };
if (tn_par(w_mesh_reduce_213, &c_mesh_reduce_226, sizeof c_mesh_reduce_226, n_9, 9, 0)) {
} else {
for (int64_t i_9 = 0; i_9 < n_9; i_9++) {
v4 = p_9[i_9];
tn_arr * t_10 = v0->f4;
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 2684354654, t_11, t_10->len);
double t_12 = ((double *)t_10->p)[t_11];
o_9[i_9] = (- t_12);
}
}
tn_sort_keys(x_9, 4, t_9, 9);
v5 = (0.0);
tn_arr * t_13 = v0->f0;
int32_t t_14 = t_13->len;
int32_t t_15 = t_14;
tn_arr *r_16 = v0->f0; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
tn_arr *r_17 = v0->f4; int64_t l_17 = r_17 ? r_17->len : 0; void *d_17 = r_17 ? r_17->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_15, l_16) && tn_fits(INT64_C(0), 0, t_15, l_17), 1, 1.0)) {
for (v6 = 0; v6 < t_15; v6++) { 
tn_str * t_18 = ((tn_str * *)d_16)[(int64_t)v6];
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 47,0 } };
uint8_t t_20 = tn_find(t_18, ((tn_str *)&s_19)) >= 0;
if ((!t_20)) {
double t_21 = ((double *)d_17)[(int64_t)v6];
v5 = (v5 + t_21);
}
}
} else {
for (v6 = 0; v6 < t_15; v6++) { 
tn_arr * t_22 = v0->f0;
int64_t t_23 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 2684354657, t_23, t_22->len);
tn_str * t_24 = ((tn_str * *)t_22->p)[t_23];
static const struct { int32_t len; char d[2]; } s_25 = { 1, { 47,0 } };
uint8_t t_26 = tn_find(t_24, ((tn_str *)&s_25)) >= 0;
if ((!t_26)) {
tn_arr * t_27 = v0->f4;
int64_t t_28 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 2684354657, t_28, t_27->len);
double t_29 = ((double *)t_27->p)[t_28];
v5 = (v5 + t_29);
}
}

}

double t_30 = v0->f8;
double t_31 = v0->f9;
double t_32 = tn_max_f64((0.0), (t_30 - t_31));
v7 = t_32;
double t_33 = v0->f9;
double t_34 = tn_max_f64((0.0), (t_33 - v5));
v8 = t_34;
tn_arr * t_35 = v0->f0;
tn_arr * t_36 = v0->f4;
double t_37 = f_streamed(t_35, t_36);
v9 = t_37;
S_game_data_Node * t_38 = f_new_object();
v10 = t_38;
static const struct { int32_t len; char d[6]; } s_39 = { 5, { 102,114,97,109,101,0 } };
int64_t t_40 = v0->f5;
tn_str * t_41 = tn_str_int(t_40);
S_game_data_Node * t_42 = f__number_bench_stats(t_41);
f_put_game_data(v10, ((tn_str *)&s_39), t_42);
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 116,0 } };
double t_44 = v0->f7;
S_game_data_Node * t_45 = f__ms_bench_stats(t_44);
f_put_game_data(v10, ((tn_str *)&s_43), t_45);
static const struct { int32_t len; char d[3]; } s_46 = { 2, { 109,115,0 } };
double t_47 = v0->f8;
S_game_data_Node * t_48 = f__ms_bench_stats(t_47);
f_put_game_data(v10, ((tn_str *)&s_46), t_48);
static const struct { int32_t len; char d[7]; } s_49 = { 6, { 98,111,100,121,77,115,0 } };
double t_50 = v0->f9;
S_game_data_Node * t_51 = f__ms_bench_stats(t_50);
f_put_game_data(v10, ((tn_str *)&s_49), t_51);
static const struct { int32_t len; char d[14]; } s_52 = { 13, { 111,117,116,115,105,100,101,68,114,97,119,77,115,0 } };
S_game_data_Node * t_53 = f__ms_bench_stats(v7);
f_put_game_data(v10, ((tn_str *)&s_52), t_53);
static const struct { int32_t len; char d[15]; } s_54 = { 14, { 117,110,97,116,116,114,105,98,117,116,101,100,77,115,0 } };
S_game_data_Node * t_55 = f__ms_bench_stats(v8);
f_put_game_data(v10, ((tn_str *)&s_54), t_55);
static const struct { int32_t len; char d[14]; } s_56 = { 13, { 111,119,110,101,114,83,116,114,101,97,109,77,115,0 } };
S_game_data_Node * t_57 = f__ms_bench_stats(v9);
f_put_game_data(v10, ((tn_str *)&s_56), t_57);
static const struct { int32_t len; char d[8]; } s_58 = { 7, { 115,116,97,114,116,117,112,0 } };
uint8_t t_59 = v0->f10;
S_game_data_Node * t_60 = f__truth_bench_stats(t_59);
f_put_game_data(v10, ((tn_str *)&s_58), t_60);
S_game_data_Node * t_61 = f_new_list();
v11 = t_61;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_62 = tn_arr_new(0, 8, 2684354672);
#else
tn_arr * t_62 = tn_arr_new(0, 4, 2684354672);
#endif
v12 = t_62;
tn_arr * t_63 = v2;
for (int64_t it_63 = 0; it_63 < t_63->len; it_63++) { 
v13 = ((int32_t *)t_63->p)[it_63];
S_game_data_Node * t_64 = f_new_object();
v14 = t_64;
v19 = v14;
tn_arr * t_65 = v0->f0;
int64_t t_66 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_65->len, 0)) tn_panic(1, 2684354675, t_66, t_65->len);
tn_str * t_67 = ((tn_str * *)t_65->p)[t_66];
S_game_data_Node * t_68 = f_text_of_game_data(t_67);
v21 = t_68;
static const struct { int32_t len; char d[5]; } s_69 = { 4, { 110,97,109,101,0 } };
int32_t t_70 = f_place_game_data(v19, ((tn_str *)&s_69));
v22 = t_70;
if ((v22 >= 0)) {
tn_arr * t_71 = v19->f3;
int64_t t_72 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 9378463821, t_72, t_71->len);
((S_game_data_Node * *)t_71->p)[t_72] = v21;
} else {
tn_arr * t_73 = v19->f2;
static const struct { int32_t len; char d[5]; } s_74 = { 4, { 110,97,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_73->len == t_73->cap, 0)) tn_grow(t_73, 8);
#else
if (__builtin_expect(t_73->len == t_73->cap, 0)) tn_grow(t_73, 4);
#endif
((tn_str * *)t_73->p)[t_73->len++] = ((tn_str *)&s_74);
tn_arr * t_75 = v19->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_75->len == t_75->cap, 0)) tn_grow(t_75, 8);
#else
if (__builtin_expect(t_75->len == t_75->cap, 0)) tn_grow(t_75, 4);
#endif
((S_game_data_Node * *)t_75->p)[t_75->len++] = v21;
}
v23 = v14;
tn_arr * t_76 = v0->f4;
int64_t t_77 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)t_76->len, 0)) tn_panic(1, 2684354676, t_77, t_76->len);
double t_78 = ((double *)t_76->p)[t_77];
S_game_data_Node * t_79 = f__ms_bench_stats(t_78);
v25 = t_79;
static const struct { int32_t len; char d[3]; } s_80 = { 2, { 109,115,0 } };
int32_t t_81 = f_place_game_data(v23, ((tn_str *)&s_80));
v26 = t_81;
if ((v26 >= 0)) {
tn_arr * t_82 = v23->f3;
int64_t t_83 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)t_82->len, 0)) tn_panic(1, 9378463821, t_83, t_82->len);
((S_game_data_Node * *)t_82->p)[t_83] = v25;
} else {
tn_arr * t_84 = v23->f2;
static const struct { int32_t len; char d[3]; } s_85 = { 2, { 109,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_84->len == t_84->cap, 0)) tn_grow(t_84, 8);
#else
if (__builtin_expect(t_84->len == t_84->cap, 0)) tn_grow(t_84, 4);
#endif
((tn_str * *)t_84->p)[t_84->len++] = ((tn_str *)&s_85);
tn_arr * t_86 = v23->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_86->len == t_86->cap, 0)) tn_grow(t_86, 8);
#else
if (__builtin_expect(t_86->len == t_86->cap, 0)) tn_grow(t_86, 4);
#endif
((S_game_data_Node * *)t_86->p)[t_86->len++] = v25;
}
tn_arr * t_87 = v0->f1;
int64_t t_88 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_87->len, 0)) tn_panic(1, 2684354677, t_88, t_87->len);
tn_str * t_89 = ((tn_str * *)t_87->p)[t_88];
static const struct { int32_t len; char d[1]; } s_90 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_89, ((tn_str *)&s_90)))) {
v27 = v14;
tn_arr * t_91 = v0->f1;
int64_t t_92 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)t_91->len, 0)) tn_panic(1, 2684354677, t_92, t_91->len);
tn_str * t_93 = ((tn_str * *)t_91->p)[t_92];
S_game_data_Node * t_94 = f_text_of_game_data(t_93);
v29 = t_94;
static const struct { int32_t len; char d[5]; } s_95 = { 4, { 110,111,116,101,0 } };
int32_t t_96 = f_place_game_data(v27, ((tn_str *)&s_95));
v30 = t_96;
if ((v30 >= 0)) {
tn_arr * t_97 = v27->f3;
int64_t t_98 = (int64_t)v30;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)t_97->len, 0)) tn_panic(1, 9378463821, t_98, t_97->len);
((S_game_data_Node * *)t_97->p)[t_98] = v29;
} else {
tn_arr * t_99 = v27->f2;
static const struct { int32_t len; char d[5]; } s_100 = { 4, { 110,111,116,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_99->len == t_99->cap, 0)) tn_grow(t_99, 8);
#else
if (__builtin_expect(t_99->len == t_99->cap, 0)) tn_grow(t_99, 4);
#endif
((tn_str * *)t_99->p)[t_99->len++] = ((tn_str *)&s_100);
tn_arr * t_101 = v27->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_101->len == t_101->cap, 0)) tn_grow(t_101, 8);
#else
if (__builtin_expect(t_101->len == t_101->cap, 0)) tn_grow(t_101, 4);
#endif
((S_game_data_Node * *)t_101->p)[t_101->len++] = v29;
}
}
tn_arr * t_102 = v11->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_102->len == t_102->cap, 0)) tn_grow(t_102, 8);
#else
if (__builtin_expect(t_102->len == t_102->cap, 0)) tn_grow(t_102, 4);
#endif
((S_game_data_Node * *)t_102->p)[t_102->len++] = v14;
tn_arr * t_103 = v0->f4;
int64_t t_104 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 2684354679, t_104, t_103->len);
double t_105 = ((double *)t_103->p)[t_104];
uint8_t t_106 = (t_105 >= (0.5));
if (!t_106) {
int32_t t_107 = v2->len;
t_106 = (t_107 <= 6);
}
if (t_106) {
tn_arr * t_108 = v0->f0;
int64_t t_109 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)t_108->len, 0)) tn_panic(1, 2684354679, t_109, t_108->len);
tn_str * t_110 = ((tn_str * *)t_108->p)[t_109];
static const struct { int32_t len; char d[2]; } s_111 = { 1, { 32,0 } };
tn_arr * t_112 = v0->f4;
int64_t t_113 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)t_112->len, 0)) tn_panic(1, 2684354679, t_113, t_112->len);
double t_114 = ((double *)t_112->p)[t_113];
tn_str * t_115 = f_fixed_places(t_114, 1);
tn_str * t_116;
tn_arr * t_117 = v0->f1;
int64_t t_118 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)t_117->len, 0)) tn_panic(1, 2684354679, t_118, t_117->len);
tn_str * t_119 = ((tn_str * *)t_117->p)[t_118];
static const struct { int32_t len; char d[1]; } s_120 = { 0, { 0 } };
uint8_t t_121 = ((uint8_t)tn_streq(t_119, ((tn_str *)&s_120)));
switch (t_121) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_122 = { 0, { 0 } };
t_116 = ((tn_str *)&s_122);
break;
}
default: {
static const struct { int32_t len; char d[3]; } s_123 = { 2, { 32,91,0 } };
tn_arr * t_124 = v0->f1;
int64_t t_125 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)t_124->len, 0)) tn_panic(1, 2684354679, t_125, t_124->len);
tn_str * t_126 = ((tn_str * *)t_124->p)[t_125];
static const struct { int32_t len; char d[2]; } s_127 = { 1, { 93,0 } };
tn_str * t_128 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_123), t_126, ((tn_str *)&s_127) }, 3);
t_116 = t_128;
break;
}
}
tn_str * t_129 = tn_concat_n((tn_str *[]){ t_110, ((tn_str *)&s_111), t_115, t_116 }, 4);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 8);
#else
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
#endif
((tn_str * *)v12->p)[v12->len++] = t_129;
}
}


static const struct { int32_t len; char d[6]; } s_130 = { 5, { 111,119,110,101,114,0 } };
f_put_game_data(v10, ((tn_str *)&s_130), v11);
tn_arr * t_131 = v0->f2;
int32_t t_132 = t_131->len;
if ((t_132 > 0)) {
S_game_data_Node * t_133 = f_new_list();
v15 = t_133;
tn_arr * t_134 = v0->f2;
int32_t t_135 = t_134->len;
int32_t t_136 = t_135;
{
for (v16 = 0; v16 < t_136; v16++) { 
S_game_data_Node * t_137 = f_new_object();
v17 = t_137;
v31 = v17;
tn_arr * t_138 = v0->f2;
int64_t t_139 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)t_138->len, 0)) tn_panic(1, 2684354686, t_139, t_138->len);
tn_str * t_140 = ((tn_str * *)t_138->p)[t_139];
S_game_data_Node * t_141 = f_text_of_game_data(t_140);
v33 = t_141;
static const struct { int32_t len; char d[5]; } s_142 = { 4, { 110,97,109,101,0 } };
int32_t t_143 = f_place_game_data(v31, ((tn_str *)&s_142));
v34 = t_143;
if ((v34 >= 0)) {
tn_arr * t_144 = v31->f3;
int64_t t_145 = (int64_t)v34;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)t_144->len, 0)) tn_panic(1, 9378463821, t_145, t_144->len);
((S_game_data_Node * *)t_144->p)[t_145] = v33;
} else {
tn_arr * t_146 = v31->f2;
static const struct { int32_t len; char d[5]; } s_147 = { 4, { 110,97,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_146->len == t_146->cap, 0)) tn_grow(t_146, 8);
#else
if (__builtin_expect(t_146->len == t_146->cap, 0)) tn_grow(t_146, 4);
#endif
((tn_str * *)t_146->p)[t_146->len++] = ((tn_str *)&s_147);
tn_arr * t_148 = v31->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_148->len == t_148->cap, 0)) tn_grow(t_148, 8);
#else
if (__builtin_expect(t_148->len == t_148->cap, 0)) tn_grow(t_148, 4);
#endif
((S_game_data_Node * *)t_148->p)[t_148->len++] = v33;
}
v35 = v17;
tn_arr * t_149 = v0->f3;
int64_t t_150 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)t_149->len, 0)) tn_panic(1, 2684354687, t_150, t_149->len);
tn_str * t_151 = ((tn_str * *)t_149->p)[t_150];
S_game_data_Node * t_152 = f_text_of_game_data(t_151);
v37 = t_152;
static const struct { int32_t len; char d[5]; } s_153 = { 4, { 110,111,116,101,0 } };
int32_t t_154 = f_place_game_data(v35, ((tn_str *)&s_153));
v38 = t_154;
if ((v38 >= 0)) {
tn_arr * t_155 = v35->f3;
int64_t t_156 = (int64_t)v38;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)t_155->len, 0)) tn_panic(1, 9378463821, t_156, t_155->len);
((S_game_data_Node * *)t_155->p)[t_156] = v37;
} else {
tn_arr * t_157 = v35->f2;
static const struct { int32_t len; char d[5]; } s_158 = { 4, { 110,111,116,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_157->len == t_157->cap, 0)) tn_grow(t_157, 8);
#else
if (__builtin_expect(t_157->len == t_157->cap, 0)) tn_grow(t_157, 4);
#endif
((tn_str * *)t_157->p)[t_157->len++] = ((tn_str *)&s_158);
tn_arr * t_159 = v35->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_159->len == t_159->cap, 0)) tn_grow(t_159, 8);
#else
if (__builtin_expect(t_159->len == t_159->cap, 0)) tn_grow(t_159, 4);
#endif
((S_game_data_Node * *)t_159->p)[t_159->len++] = v37;
}
tn_arr * t_160 = v15->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_160->len == t_160->cap, 0)) tn_grow(t_160, 8);
#else
if (__builtin_expect(t_160->len == t_160->cap, 0)) tn_grow(t_160, 4);
#endif
((S_game_data_Node * *)t_160->p)[t_160->len++] = v17;
}

}

static const struct { int32_t len; char d[8]; } s_161 = { 7, { 119,111,114,107,101,114,115,0 } };
f_put_game_data(v10, ((tn_str *)&s_161), v15);
}
static const struct { int32_t len; char d[14]; } s_162 = { 13, { 115,116,97,108,108,58,32,102,114,97,109,101,32,0 } };
int64_t t_163 = v0->f5;
_Alignas(8) char b_164[72];
tn_str * t_165 = tn_str_int_at(b_164, t_163);
static const struct { int32_t len; char d[4]; } s_166 = { 3, { 32,116,61,0 } };
double t_167 = v0->f7;
tn_str * t_168 = f_fixed_places(t_167, 2);
static const struct { int32_t len; char d[4]; } s_169 = { 3, { 32,115,32,0 } };
double t_170 = v0->f8;
tn_str * t_171 = f_fixed_places(t_170, 1);
static const struct { int32_t len; char d[4]; } s_172 = { 3, { 32,109,115,0 } };
tn_str * t_173;
uint8_t t_174 = v0->f10;
uint8_t t_175 = t_174;
switch (t_175) {
case INT64_C(1):
{
static const struct { int32_t len; char d[11]; } s_176 = { 10, { 32,91,115,116,97,114,116,117,112,93,0 } };
t_173 = ((tn_str *)&s_176);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_177 = { 0, { 0 } };
t_173 = ((tn_str *)&s_177);
break;
}
}
static const struct { int32_t len; char d[8]; } s_178 = { 7, { 32,40,98,111,100,121,32,0 } };
double t_179 = v0->f9;
tn_str * t_180 = f_fixed_places(t_179, 1);
static const struct { int32_t len; char d[16]; } s_181 = { 15, { 44,32,111,117,116,115,105,100,101,32,100,114,97,119,32,0 } };
tn_str * t_182 = f_fixed_places(v7, 1);
static const struct { int32_t len; char d[16]; } s_183 = { 15, { 44,32,117,110,97,116,116,114,105,98,117,116,101,100,32,0 } };
tn_str * t_184 = f_fixed_places(v8, 1);
static const struct { int32_t len; char d[19]; } s_185 = { 18, { 44,32,111,119,110,101,114,32,115,116,114,101,97,109,105,110,103,32,0 } };
tn_str * t_186 = f_fixed_places(v9, 1);
static const struct { int32_t len; char d[4]; } s_187 = { 3, { 41,58,32,0 } };
tn_str * t_188;
int32_t t_189 = v12->len;
uint8_t t_190 = (t_189 == 0);
switch (t_190) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_191 = { 1, { 45,0 } };
t_188 = ((tn_str *)&s_191);
break;
}
default: {
static const struct { int32_t len; char d[4]; } s_192 = { 3, { 32,124,32,0 } };
tn_str * t_193 = tn_join(v12, ((tn_str *)&s_192));
t_188 = t_193;
break;
}
}
tn_str * t_194 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_162), t_165, ((tn_str *)&s_166), t_168, ((tn_str *)&s_169), t_171, ((tn_str *)&s_172), t_173, ((tn_str *)&s_178), t_180, ((tn_str *)&s_181), t_182, ((tn_str *)&s_183), t_184, ((tn_str *)&s_185), t_186, ((tn_str *)&s_187), t_188 }, 18);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = t_194;
tn_arr * t_195 = v0->f2;
int32_t t_196 = t_195->len;
int32_t t_197 = t_196;
{
for (v18 = 0; v18 < t_197; v18++) { 
static const struct { int32_t len; char d[17]; } s_198 = { 16, { 115,116,97,108,108,58,32,32,32,119,111,114,107,101,114,32,0 } };
tn_arr * t_199 = v0->f2;
int64_t t_200 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_200 >= (uint64_t)t_199->len, 0)) tn_panic(1, 2684354695, t_200, t_199->len);
tn_str * t_201 = ((tn_str * *)t_199->p)[t_200];
static const struct { int32_t len; char d[3]; } s_202 = { 2, { 58,32,0 } };
tn_arr * t_203 = v0->f3;
int64_t t_204 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_204 >= (uint64_t)t_203->len, 0)) tn_panic(1, 2684354695, t_204, t_203->len);
tn_str * t_205 = ((tn_str * *)t_203->p)[t_204];
tn_str * t_206 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_198), t_201, ((tn_str *)&s_202), t_205 }, 4);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = t_206;
}

}

tn_str * t_207 = f_write_game_data(v10);
return t_207;
}
static S_game_data_Node * f__bars(tn_arr * v0) {
S_game_data_Node * v1;
int32_t v2;
S_game_data_Node * v3;
S_game_data_Node * v4;
tn_str * v5;
S_game_data_Node * v6;
int32_t v7;
S_game_data_Node * v8;
tn_str * v9;
S_game_data_Node * v10;
int32_t v11;
S_game_data_Node * t_1 = f_new_list();
v1 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) { 
S_game_data_Node * t_4 = f_new_object();
v3 = t_4;
v4 = v3;
tn_str * t_5 = f__bar_name(v2);
S_game_data_Node * t_6 = f_text_of_game_data(t_5);
v6 = t_6;
static const struct { int32_t len; char d[3]; } s_7 = { 2, { 109,115,0 } };
int32_t t_8 = f_place_game_data(v4, ((tn_str *)&s_7));
v7 = t_8;
if ((v7 >= 0)) {
tn_arr * t_9 = v4->f3;
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9378463821, t_10, t_9->len);
((S_game_data_Node * *)t_9->p)[t_10] = v6;
} else {
tn_arr * t_11 = v4->f2;
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 109,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow(t_11, 8);
#else
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow(t_11, 4);
#endif
((tn_str * *)t_11->p)[t_11->len++] = ((tn_str *)&s_12);
tn_arr * t_13 = v4->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 8);
#else
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
#endif
((S_game_data_Node * *)t_13->p)[t_13->len++] = v6;
}
v8 = v3;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 2684354718, t_14, v0->len);
int64_t t_15 = ((int64_t *)v0->p)[t_14];
tn_str * t_16 = tn_str_int(t_15);
S_game_data_Node * t_17 = f__number_bench_stats(t_16);
v10 = t_17;
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 102,114,97,109,101,115,0 } };
int32_t t_19 = f_place_game_data(v8, ((tn_str *)&s_18));
v11 = t_19;
if ((v11 >= 0)) {
tn_arr * t_20 = v8->f3;
int64_t t_21 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 9378463821, t_21, t_20->len);
((S_game_data_Node * *)t_20->p)[t_21] = v10;
} else {
tn_arr * t_22 = v8->f2;
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 102,114,97,109,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_22->len == t_22->cap, 0)) tn_grow(t_22, 8);
#else
if (__builtin_expect(t_22->len == t_22->cap, 0)) tn_grow(t_22, 4);
#endif
((tn_str * *)t_22->p)[t_22->len++] = ((tn_str *)&s_23);
tn_arr * t_24 = v8->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 8);
#else
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
#endif
((S_game_data_Node * *)t_24->p)[t_24->len++] = v10;
}
tn_arr * t_25 = v1->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_25->len == t_25->cap, 0)) tn_grow(t_25, 8);
#else
if (__builtin_expect(t_25->len == t_25->cap, 0)) tn_grow(t_25, 4);
#endif
((S_game_data_Node * *)t_25->p)[t_25->len++] = v3;
}

}

return v1;
}
static tn_str * f_report_bench_stats(S_bench_stats_BenchRun * v0) {
S_game_data_Node * v1;
tn_arr * v2;
S_game_data_Node * v3;
int32_t v4;
S_game_data_Node * v5;
S_game_data_Node * v6;
tn_str * v7;
S_game_data_Node * v8;
S_game_data_Node * v9;
tn_str * v10;
S_game_data_Node * v11;
int32_t v12;
S_game_data_Node * v13;
tn_str * v14;
S_game_data_Node * v15;
int32_t v16;
S_game_data_Node * v17;
tn_str * v18;
S_game_data_Node * v19;
int32_t v20;
S_game_data_Node * v21;
tn_str * v22;
S_game_data_Node * v23;
int32_t v24;
S_game_data_Node * v25;
tn_str * v26;
S_game_data_Node * v27;
int32_t v28;
S_game_data_Node * t_1 = f_new_object();
v1 = t_1;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 101,110,97,98,108,101,100,0 } };
S_game_data_Node * t_3 = f__truth_bench_stats(1);
f_put_game_data(v1, ((tn_str *)&s_2), t_3);
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 116,104,114,101,115,104,111,108,100,77,115,0 } };
double t_5 = v0->f0;
S_game_data_Node * t_6 = f__ms_bench_stats(t_5);
f_put_game_data(v1, ((tn_str *)&s_4), t_6);
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 102,114,97,109,101,115,0 } };
tn_arr * t_8 = v0->f3;
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 2684354728, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
tn_str * t_11 = tn_str_int(t_10);
S_game_data_Node * t_12 = f__number_bench_stats(t_11);
f_put_game_data(v1, ((tn_str *)&s_7), t_12);
static const struct { int32_t len; char d[12]; } s_13 = { 11, { 115,116,97,108,108,70,114,97,109,101,115,0 } };
tn_arr * t_14 = v0->f3;
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 2684354729, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
tn_str * t_17 = tn_str_int(t_16);
S_game_data_Node * t_18 = f__number_bench_stats(t_17);
f_put_game_data(v1, ((tn_str *)&s_13), t_18);
static const struct { int32_t len; char d[19]; } s_19 = { 18, { 115,116,97,114,116,117,112,83,116,97,108,108,70,114,97,109,101,115,0 } };
tn_arr * t_20 = v0->f3;
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 2684354730, t_21, t_20->len);
int64_t t_22 = ((int64_t *)t_20->p)[t_21];
tn_str * t_23 = tn_str_int(t_22);
S_game_data_Node * t_24 = f__number_bench_stats(t_23);
f_put_game_data(v1, ((tn_str *)&s_19), t_24);
static const struct { int32_t len; char d[6]; } s_25 = { 5, { 109,97,120,77,115,0 } };
double t_26 = v0->f1;
S_game_data_Node * t_27 = f__ms_bench_stats(t_26);
f_put_game_data(v1, ((tn_str *)&s_25), t_27);
static const struct { int32_t len; char d[17]; } s_28 = { 16, { 109,97,120,79,119,110,101,114,83,116,114,101,97,109,77,115,0 } };
double t_29 = v0->f2;
S_game_data_Node * t_30 = f__ms_bench_stats(t_29);
f_put_game_data(v1, ((tn_str *)&s_28), t_30);
static const struct { int32_t len; char d[10]; } s_31 = { 9, { 104,105,115,116,111,103,114,97,109,0 } };
tn_arr * t_32 = v0->f4;
S_game_data_Node * t_33 = f__bars(t_32);
f_put_game_data(v1, ((tn_str *)&s_31), t_33);
static const struct { int32_t len; char d[17]; } s_34 = { 16, { 115,116,97,114,116,117,112,72,105,115,116,111,103,114,97,109,0 } };
tn_arr * t_35 = v0->f5;
S_game_data_Node * t_36 = f__bars(t_35);
f_put_game_data(v1, ((tn_str *)&s_34), t_36);
tn_arr * t_37 = v0->f6;
int32_t t_38 = t_37->len;
if ((t_38 > 0)) {
tn_arr * t_39 = v0->f6;
tn_arr * t_40 = f__sorted_bench_stats(t_39);
v2 = t_40;
static const struct { int32_t len; char d[6]; } s_41 = { 5, { 112,53,48,77,115,0 } };
double t_42 = f__share_bench_stats(v2, (0.5));
S_game_data_Node * t_43 = f__ms_bench_stats(t_42);
f_put_game_data(v1, ((tn_str *)&s_41), t_43);
static const struct { int32_t len; char d[6]; } s_44 = { 5, { 112,57,53,77,115,0 } };
double t_45 = f__share_bench_stats(v2, (0.95));
S_game_data_Node * t_46 = f__ms_bench_stats(t_45);
f_put_game_data(v1, ((tn_str *)&s_44), t_46);
static const struct { int32_t len; char d[6]; } s_47 = { 5, { 112,57,57,77,115,0 } };
double t_48 = f__share_bench_stats(v2, (0.99));
S_game_data_Node * t_49 = f__ms_bench_stats(t_48);
f_put_game_data(v1, ((tn_str *)&s_47), t_49);
static const struct { int32_t len; char d[7]; } s_50 = { 6, { 112,57,57,57,77,115,0 } };
double t_51 = f__share_bench_stats(v2, (0.999));
S_game_data_Node * t_52 = f__ms_bench_stats(t_51);
f_put_game_data(v1, ((tn_str *)&s_50), t_52);
}
S_game_data_Node * t_53 = f_new_list();
v3 = t_53;
tn_arr * t_54 = v0->f7;
int32_t t_55 = t_54->len;
int32_t t_56 = t_55;
{
for (v4 = 0; v4 < t_56; v4++) { 
S_game_data_Node * t_57 = f_new_object();
v5 = t_57;
v9 = v5;
tn_arr * t_58 = v0->f7;
int64_t t_59 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 2684354745, t_59, t_58->len);
tn_str * t_60 = ((tn_str * *)t_58->p)[t_59];
S_game_data_Node * t_61 = f_text_of_game_data(t_60);
v11 = t_61;
static const struct { int32_t len; char d[5]; } s_62 = { 4, { 110,97,109,101,0 } };
int32_t t_63 = f_place_game_data(v9, ((tn_str *)&s_62));
v12 = t_63;
if ((v12 >= 0)) {
tn_arr * t_64 = v9->f3;
int64_t t_65 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 9378463821, t_65, t_64->len);
((S_game_data_Node * *)t_64->p)[t_65] = v11;
} else {
tn_arr * t_66 = v9->f2;
static const struct { int32_t len; char d[5]; } s_67 = { 4, { 110,97,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_66->len == t_66->cap, 0)) tn_grow(t_66, 8);
#else
if (__builtin_expect(t_66->len == t_66->cap, 0)) tn_grow(t_66, 4);
#endif
((tn_str * *)t_66->p)[t_66->len++] = ((tn_str *)&s_67);
tn_arr * t_68 = v9->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_68->len == t_68->cap, 0)) tn_grow(t_68, 8);
#else
if (__builtin_expect(t_68->len == t_68->cap, 0)) tn_grow(t_68, 4);
#endif
((S_game_data_Node * *)t_68->p)[t_68->len++] = v11;
}
v13 = v5;
tn_arr * t_69 = v0->f10;
int64_t t_70 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)t_69->len, 0)) tn_panic(1, 2684354746, t_70, t_69->len);
int64_t t_71 = ((int64_t *)t_69->p)[t_70];
tn_str * t_72 = tn_str_int(t_71);
S_game_data_Node * t_73 = f__number_bench_stats(t_72);
v15 = t_73;
static const struct { int32_t len; char d[7]; } s_74 = { 6, { 102,114,97,109,101,115,0 } };
int32_t t_75 = f_place_game_data(v13, ((tn_str *)&s_74));
v16 = t_75;
if ((v16 >= 0)) {
tn_arr * t_76 = v13->f3;
int64_t t_77 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)t_76->len, 0)) tn_panic(1, 9378463821, t_77, t_76->len);
((S_game_data_Node * *)t_76->p)[t_77] = v15;
} else {
tn_arr * t_78 = v13->f2;
static const struct { int32_t len; char d[7]; } s_79 = { 6, { 102,114,97,109,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_78->len == t_78->cap, 0)) tn_grow(t_78, 8);
#else
if (__builtin_expect(t_78->len == t_78->cap, 0)) tn_grow(t_78, 4);
#endif
((tn_str * *)t_78->p)[t_78->len++] = ((tn_str *)&s_79);
tn_arr * t_80 = v13->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_80->len == t_80->cap, 0)) tn_grow(t_80, 8);
#else
if (__builtin_expect(t_80->len == t_80->cap, 0)) tn_grow(t_80, 4);
#endif
((S_game_data_Node * *)t_80->p)[t_80->len++] = v15;
}
v17 = v5;
tn_arr * t_81 = v0->f8;
int64_t t_82 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)t_81->len, 0)) tn_panic(1, 2684354747, t_82, t_81->len);
double t_83 = ((double *)t_81->p)[t_82];
S_game_data_Node * t_84 = f__ms_bench_stats(t_83);
v19 = t_84;
static const struct { int32_t len; char d[8]; } s_85 = { 7, { 116,111,116,97,108,77,115,0 } };
int32_t t_86 = f_place_game_data(v17, ((tn_str *)&s_85));
v20 = t_86;
if ((v20 >= 0)) {
tn_arr * t_87 = v17->f3;
int64_t t_88 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_87->len, 0)) tn_panic(1, 9378463821, t_88, t_87->len);
((S_game_data_Node * *)t_87->p)[t_88] = v19;
} else {
tn_arr * t_89 = v17->f2;
static const struct { int32_t len; char d[8]; } s_90 = { 7, { 116,111,116,97,108,77,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_89->len == t_89->cap, 0)) tn_grow(t_89, 8);
#else
if (__builtin_expect(t_89->len == t_89->cap, 0)) tn_grow(t_89, 4);
#endif
((tn_str * *)t_89->p)[t_89->len++] = ((tn_str *)&s_90);
tn_arr * t_91 = v17->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_91->len == t_91->cap, 0)) tn_grow(t_91, 8);
#else
if (__builtin_expect(t_91->len == t_91->cap, 0)) tn_grow(t_91, 4);
#endif
((S_game_data_Node * *)t_91->p)[t_91->len++] = v19;
}
v21 = v5;
tn_arr * t_92 = v0->f9;
int64_t t_93 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)t_92->len, 0)) tn_panic(1, 2684354748, t_93, t_92->len);
double t_94 = ((double *)t_92->p)[t_93];
S_game_data_Node * t_95 = f__ms_bench_stats(t_94);
v23 = t_95;
static const struct { int32_t len; char d[6]; } s_96 = { 5, { 109,97,120,77,115,0 } };
int32_t t_97 = f_place_game_data(v21, ((tn_str *)&s_96));
v24 = t_97;
if ((v24 >= 0)) {
tn_arr * t_98 = v21->f3;
int64_t t_99 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)t_98->len, 0)) tn_panic(1, 9378463821, t_99, t_98->len);
((S_game_data_Node * *)t_98->p)[t_99] = v23;
} else {
tn_arr * t_100 = v21->f2;
static const struct { int32_t len; char d[6]; } s_101 = { 5, { 109,97,120,77,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_100->len == t_100->cap, 0)) tn_grow(t_100, 8);
#else
if (__builtin_expect(t_100->len == t_100->cap, 0)) tn_grow(t_100, 4);
#endif
((tn_str * *)t_100->p)[t_100->len++] = ((tn_str *)&s_101);
tn_arr * t_102 = v21->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_102->len == t_102->cap, 0)) tn_grow(t_102, 8);
#else
if (__builtin_expect(t_102->len == t_102->cap, 0)) tn_grow(t_102, 4);
#endif
((S_game_data_Node * *)t_102->p)[t_102->len++] = v23;
}
v25 = v5;
tn_arr * t_103 = v0->f11;
int64_t t_104 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 2684354749, t_104, t_103->len);
int64_t t_105 = ((int64_t *)t_103->p)[t_104];
tn_str * t_106 = tn_str_int(t_105);
S_game_data_Node * t_107 = f__number_bench_stats(t_106);
v27 = t_107;
static const struct { int32_t len; char d[14]; } s_108 = { 13, { 105,110,83,116,97,108,108,70,114,97,109,101,115,0 } };
int32_t t_109 = f_place_game_data(v25, ((tn_str *)&s_108));
v28 = t_109;
if ((v28 >= 0)) {
tn_arr * t_110 = v25->f3;
int64_t t_111 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)t_110->len, 0)) tn_panic(1, 9378463821, t_111, t_110->len);
((S_game_data_Node * *)t_110->p)[t_111] = v27;
} else {
tn_arr * t_112 = v25->f2;
static const struct { int32_t len; char d[14]; } s_113 = { 13, { 105,110,83,116,97,108,108,70,114,97,109,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_112->len == t_112->cap, 0)) tn_grow(t_112, 8);
#else
if (__builtin_expect(t_112->len == t_112->cap, 0)) tn_grow(t_112, 4);
#endif
((tn_str * *)t_112->p)[t_112->len++] = ((tn_str *)&s_113);
tn_arr * t_114 = v25->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_114->len == t_114->cap, 0)) tn_grow(t_114, 8);
#else
if (__builtin_expect(t_114->len == t_114->cap, 0)) tn_grow(t_114, 4);
#endif
((S_game_data_Node * *)t_114->p)[t_114->len++] = v27;
}
tn_arr * t_115 = v3->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_115->len == t_115->cap, 0)) tn_grow(t_115, 8);
#else
if (__builtin_expect(t_115->len == t_115->cap, 0)) tn_grow(t_115, 4);
#endif
((S_game_data_Node * *)t_115->p)[t_115->len++] = v5;
}

}

static const struct { int32_t len; char d[7]; } s_116 = { 6, { 115,99,111,112,101,115,0 } };
f_put_game_data(v1, ((tn_str *)&s_116), v3);
S_game_data_Node * t_117 = f_new_list();
v6 = t_117;
tn_arr * t_118 = v0->f12;
tn_arr * t_119 = t_118;
for (int64_t it_119 = 0; it_119 < t_119->len; it_119++) { 
v7 = ((tn_str * *)t_119->p)[it_119];
tn_arr * t_120 = v6->f3;
S_game_data_Node * t_121;
tn_enum * t_122 = f_parse_game_data(v7);
tn_enum * t_123 = t_122;
switch (t_123->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_f198052d *)t_123)->f0;
#else
v8 = ((V_f8039ef8 *)t_123)->f0;
#endif
t_121 = v8;
break;
}
case INT64_C(1):
{
S_game_data_Node * t_124 = f_nothing_game_data();
t_121 = t_124;
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_120->len == t_120->cap, 0)) tn_grow(t_120, 8);
#else
if (__builtin_expect(t_120->len == t_120->cap, 0)) tn_grow(t_120, 4);
#endif
((S_game_data_Node * *)t_120->p)[t_120->len++] = t_121;
}


static const struct { int32_t len; char d[6]; } s_125 = { 5, { 119,111,114,115,116,0 } };
f_put_game_data(v1, ((tn_str *)&s_125), v6);
tn_str * t_126 = f_write_game_data(v1);
return t_126;
}
static void f_card_shares(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
void * v8;
int32_t v9;
int32_t v10;
tn_arr * v11;
double v12;
int32_t v13;
double v14;
float v15;
int32_t v16;
int32_t v17;
int32_t t_1 = v0->len;
v4 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_2), 0)) tn_panic(217, 2684354765, 0, 0);
tn_arr * t_3 = tn_arr_fill(t_2, &(int32_t){ 0 }, 4, 2684354765);
v5 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_4), 0)) tn_panic(217, 2684354766, 0, 0);
int32_t t_5 = t_4;
int64_t l_6 = v5->len; void *d_6 = (void *)v5->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_5, l_6), 1, 1.0)) {
for (v6 = 0; v6 < t_5; v6++) { 
int64_t t_7 = (int64_t)v6;
((int32_t *)d_6)[t_7] = v6;
}
} else {
for (v6 = 0; v6 < t_5; v6++) { 
int64_t t_8 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_6, 0)) tn_panic(1, 2684354766, t_8, l_6);
((int32_t *)d_6)[t_8] = v6;
}

}

#if __SIZEOF_POINTER__ == 8
void * t_9 = tn_alloc(24);
#else
void * t_9 = tn_alloc(16);
#endif
*(void **)t_9 = (void *)f_card_shares_lambda;
*(tn_arr * *)((char *)t_9 + 8) = v0;
#if __SIZEOF_POINTER__ == 8
*(tn_arr * *)((char *)t_9 + 16) = v1;
#else
*(tn_arr * *)((char *)t_9 + 12) = v1;
#endif
v8 = t_9;
tn_arr *x_10 = v5;
int64_t n_10 = x_10->len;
int32_t *p_10 = x_10->p;
tn_arr *t_10 = tn_arr_new(n_10, 4, 2684354768);
int32_t *o_10 = t_10->p;
struct c_mesh_reduce_227 c_mesh_reduce_227 = { p_10, o_10 };
if (tn_par(w_mesh_reduce_214, &c_mesh_reduce_227, sizeof c_mesh_reduce_227, n_10, 8, 0)) {
} else {
for (int64_t i_10 = 0; i_10 < n_10; i_10++) {
v9 = p_10[i_10];
o_10[i_10] = (v9 % 2);
}
}
tn_sort_keys(x_10, 4, t_10, 4);
tn_arr *t_11 = tn_arr_new(v5->len, 8, 2684354769);
t_11->len = 0;
for (int64_t i_11 = 0; i_11 < v5->len; i_11++) {
v10 = ((int32_t *)v5->p)[i_11];
double t_12 = ((double (*)(void *, int32_t))*(void **)v8)(v8, v10);
if (__builtin_expect(t_11->len == t_11->cap, 0)) tn_grow(t_11, 8);
((double *)t_11->p)[t_11->len++] = t_12;

}
tn_sort_keys(v5, 4, t_11, 9);
tn_arr * t_13 = tn_del_arr_new(0, 0, 4, 4771, 2684354770);
v11 = t_13;
double t_14;
uint8_t t_15 = (v4 == 0);
switch (t_15) {
case INT64_C(1):
{
t_14 = (0.0);
break;
}
default: {
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v5->len, 0)) tn_panic(1, 2684354771, t_16, v5->len);
int32_t t_17 = ((int32_t *)v5->p)[t_16];
double t_18 = ((double (*)(void *, int32_t))*(void **)v8)(v8, t_17);
t_14 = t_18;
break;
}
}
v12 = t_14;
tn_arr * t_19 = v5;
for (int64_t it_19 = 0; it_19 < t_19->len; it_19++) { 
v13 = ((int32_t *)t_19->p)[it_19];
double t_20 = ((double (*)(void *, int32_t))*(void **)v8)(v8, v13);
v14 = t_20;
int32_t t_21 = v11->len;
uint8_t t_22 = (t_21 > 0);
if (t_22) {
t_22 = ((uint8_t)tn_lt_f64(v12, v14));
}
if (t_22) {
int32_t t_23 = v11->len;
v15 = ((float)((v14 - v12) / ((double)t_23)));
tn_arr * t_24 = v11;
int32_t t_25 = t_24->len;
int64_t l_26 = v2->len; void *d_26 = (void *)v2->p;
int64_t l_27 = v3->len; void *d_27 = (void *)v3->p;
for (int64_t it_24 = 0; it_24 < t_25; it_24++) { 
v16 = ((int32_t *)t_24->p)[it_24];
int64_t t_28 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_26, 0)) tn_panic(1, 2684354776, t_28, l_26);
int32_t t_29 = ((int32_t *)d_26)[t_28];
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_27, 0)) tn_panic(1, 2684354776, t_30, l_27);
float t_31 = ((float *)d_27)[t_30];
((float *)d_27)[t_30] = (t_31 + v15);
}


}
v12 = v14;
if (((v13 % 2) == 1)) {
tn_del_alive(v11, 0, 2684354779);
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, 4);
((int32_t *)v11->p)[v11->len++] = (v13 / 2);
} else {
int32_t t_32 = v11->len;
int32_t t_33 = t_32;
{
for (v17 = 0; v17 < t_33; v17++) { 
int64_t t_34 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v11->len, 0)) tn_panic(1, 2684354781, t_34, v11->len);
int32_t t_35 = ((int32_t *)v11->p)[t_34];
if ((t_35 == (v13 / 2))) {
int64_t t_36 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v11->len, 0)) tn_panic(1, 2684354782, t_36, v11->len);
int32_t t_37 = ((int32_t *)v11->p)[t_36];
tn_remove_at(v11, t_36, 4);
break;
}
}

}

}
}


}
static tn_str * f_card_line(int64_t v0, double v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
tn_str * v5;
int32_t v6;
uint8_t v7;
int own5 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v5 = ((tn_str *)&s_1);
own5 = 0;
v7 = 0;
int32_t t_2 = v3->len;
int32_t t_3 = t_2;
int64_t l_4 = v3->len; void *d_4 = (void *)v3->p;
int64_t l_5 = v4->len; void *d_5 = (void *)v4->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_fits(INT64_C(0), 0, t_3, l_5), 1, 1.0)) {
for (v6 = 0; v6 < t_3; v6++) { tn_release(m_6); tn_del_round(dr_7);
if (1) {
if (v7) {
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 44,0 } };
v5 = tn_append_in(v5, own5, ((tn_str *)&s_8), &sv0); own5 = 1;
}
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 34,0 } };
tn_str * t_10 = ((tn_str * *)d_4)[(int64_t)v6];
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 34,58,0 } };
float t_12 = ((float *)d_5)[(int64_t)v6];
tn_str * t_13 = f_fixed_places(((double)t_12), 3);
v5 = tn_append_in(v5, own5, ((tn_str *)&s_9), &sv0); own5 = 1;
v5 = tn_append_in(v5, own5, t_10, &sv0); own5 = 1;
v5 = tn_append_in(v5, own5, ((tn_str *)&s_11), &sv0); own5 = 1;
v5 = tn_append_in(v5, own5, t_13, &sv0); own5 = 1;
v7 = 1;
}
}
} else {
for (v6 = 0; v6 < t_3; v6++) { tn_release(m_6); tn_del_round(dr_7);
if (1) {
if (v7) {
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 44,0 } };
v5 = tn_append_in(v5, own5, ((tn_str *)&s_14), &sv0); own5 = 1;
}
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 34,0 } };
int64_t t_16 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_4, 0)) tn_panic(1, 2684354792, t_16, l_4);
tn_str * t_17 = ((tn_str * *)d_4)[t_16];
static const struct { int32_t len; char d[3]; } s_18 = { 2, { 34,58,0 } };
int64_t t_19 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_5, 0)) tn_panic(1, 2684354792, t_19, l_5);
float t_20 = ((float *)d_5)[t_19];
tn_str * t_21 = f_fixed_places(((double)t_20), 3);
v5 = tn_append_in(v5, own5, ((tn_str *)&s_15), &sv0); own5 = 1;
v5 = tn_append_in(v5, own5, t_17, &sv0); own5 = 1;
v5 = tn_append_in(v5, own5, ((tn_str *)&s_18), &sv0); own5 = 1;
v5 = tn_append_in(v5, own5, t_21, &sv0); own5 = 1;
v7 = 1;
}
}
tn_release(m_6); tn_del_round(dr_7);
}
tn_side_exit(&sv0); tn_del_out(dr_7);
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 123,34,103,112,117,34,58,0 } };
_Alignas(8) char b_23[72];
tn_str * t_24 = tn_str_int_at(b_23, v0);
static const struct { int32_t len; char d[7]; } s_25 = { 6, { 44,34,109,115,34,58,0 } };
tn_str * t_26 = f_fixed_places(v1, 3);
static const struct { int32_t len; char d[8]; } s_27 = { 7, { 44,34,101,110,99,34,58,0 } };
_Alignas(8) char b_28[72];
tn_str * t_29 = tn_str_int_at(b_28, v2);
static const struct { int32_t len; char d[7]; } s_30 = { 6, { 44,34,112,34,58,123,0 } };
static const struct { int32_t len; char d[3]; } s_31 = { 2, { 125,125,0 } };
tn_str * t_32 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_22), t_24, ((tn_str *)&s_25), t_26, ((tn_str *)&s_27), t_29, ((tn_str *)&s_30), v5, ((tn_str *)&s_31) }, 9);
return t_32;
}
static S_game_data_Node * f__summary_bench_stats(tn_arr * v0, int64_t v1) {
S_game_data_Node * v2;
tn_arr * v3;
double v4;
float v5;
S_game_data_Node * t_1 = f_new_object();
v2 = t_1;
int32_t t_2 = v0->len;
if ((t_2 == 0)) {
return v2;
}
tn_arr * t_3 = f__sorted_bench_stats(v0);
v3 = t_3;
v4 = (0.0);
tn_arr * t_4 = v3;
int32_t t_5 = t_4->len;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { 
v5 = ((float *)t_4->p)[it_4];
v4 = (v4 + ((double)v5));
}


static const struct { int32_t len; char d[7]; } s_6 = { 6, { 102,114,97,109,101,115,0 } };
int32_t t_7 = v3->len;
tn_str * t_8 = tn_str_int(t_7);
S_game_data_Node * t_9 = f__number_bench_stats(t_8);
f_put_game_data(v2, ((tn_str *)&s_6), t_9);
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 109,101,97,110,77,115,0 } };
int32_t t_11 = v3->len;
S_game_data_Node * t_12 = f__ms_bench_stats((v4 / ((double)t_11)));
f_put_game_data(v2, ((tn_str *)&s_10), t_12);
static const struct { int32_t len; char d[11]; } s_13 = { 10, { 112,101,114,70,114,97,109,101,77,115,0 } };
double t_14;
uint8_t t_15 = (v1 > INT64_C(0));
switch (t_15) {
case INT64_C(1):
{
t_14 = (v4 / ((double)v1));
break;
}
default: {
t_14 = (0.0);
break;
}
}
S_game_data_Node * t_16 = f__ms_bench_stats(t_14);
f_put_game_data(v2, ((tn_str *)&s_13), t_16);
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 112,53,48,77,115,0 } };
double t_18 = f__share_bench_stats(v3, (0.5));
S_game_data_Node * t_19 = f__ms_bench_stats(t_18);
f_put_game_data(v2, ((tn_str *)&s_17), t_19);
static const struct { int32_t len; char d[6]; } s_20 = { 5, { 112,57,53,77,115,0 } };
double t_21 = f__share_bench_stats(v3, (0.95));
S_game_data_Node * t_22 = f__ms_bench_stats(t_21);
f_put_game_data(v2, ((tn_str *)&s_20), t_22);
static const struct { int32_t len; char d[6]; } s_23 = { 5, { 109,97,120,77,115,0 } };
int32_t t_24 = v3->len;
int64_t t_25 = ((int64_t)t_24 - (int64_t)1);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 2684354807, t_25, v3->len);
float t_26 = ((float *)v3->p)[t_25];
S_game_data_Node * t_27 = f__ms_bench_stats(((double)t_26));
f_put_game_data(v2, ((tn_str *)&s_23), t_27);
return v2;
}
static tn_str * f_card_report(int64_t v0, int64_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
S_game_data_Node * v7;
S_game_data_Node * v8;
int32_t v9;
int32_t v10;
S_game_data_Node * v11;
S_game_data_Node * v12;
tn_str * v13;
S_game_data_Node * v14;
int32_t v15;
S_game_data_Node * v16;
tn_str * v17;
S_game_data_Node * v18;
int32_t v19;
S_game_data_Node * t_1 = f_new_object();
v7 = t_1;
static const struct { int32_t len; char d[10]; } s_2 = { 9, { 114,101,113,117,101,115,116,101,100,0 } };
S_game_data_Node * t_3 = f__truth_bench_stats(1);
f_put_game_data(v7, ((tn_str *)&s_2), t_3);
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 101,110,97,98,108,101,100,0 } };
S_game_data_Node * t_5 = f__truth_bench_stats(1);
f_put_game_data(v7, ((tn_str *)&s_4), t_5);
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 110,111,116,101,0 } };
static const struct { int32_t len; char d[157]; } s_7 = { 156, { 71,80,85,32,116,105,109,101,32,115,104,97,114,101,32,112,101,114,32,108,97,98,101,108,58,32,115,116,97,103,101,45,98,111,117,110,100,97,114,121,32,116,105,109,101,115,116,97,109,112,115,32,112,101,114,32,101,110,99,111,100,101,114,44,32,111,118,101,114,108,97,112,112,105,110,103,32,101,110,99,111,100,101,114,115,32,115,104,97,114,101,32,101,97,99,104,32,105,110,116,101,114,118,97,108,32,101,113,117,97,108,108,121,32,40,108,97,98,101,108,115,32,115,117,109,32,116,111,32,116,104,101,32,98,117,115,121,32,112,97,114,116,32,111,102,32,102,114,97,109,101,83,112,97,110,41,0 } };
S_game_data_Node * t_8 = f_text_of_game_data(((tn_str *)&s_7));
f_put_game_data(v7, ((tn_str *)&s_6), t_8);
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 102,114,97,109,101,115,0 } };
tn_str * t_10 = tn_str_int(v0);
S_game_data_Node * t_11 = f__number_bench_stats(t_10);
f_put_game_data(v7, ((tn_str *)&s_9), t_11);
static const struct { int32_t len; char d[16]; } s_12 = { 15, { 100,114,111,112,112,101,100,69,110,99,111,100,101,114,115,0 } };
tn_str * t_13 = tn_str_int(v1);
S_game_data_Node * t_14 = f__number_bench_stats(t_13);
f_put_game_data(v7, ((tn_str *)&s_12), t_14);
static const struct { int32_t len; char d[10]; } s_15 = { 9, { 102,114,97,109,101,83,112,97,110,0 } };
S_game_data_Node * t_16 = f__summary_bench_stats(v2, v0);
f_put_game_data(v7, ((tn_str *)&s_15), t_16);
S_game_data_Node * t_17 = f_new_object();
v8 = t_17;
v9 = 0;
int32_t t_18 = v3->len;
int32_t t_19 = t_18;
{
for (v10 = 0; v10 < t_19; v10++) { 
int64_t t_20 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v5->len, 0)) tn_panic(1, 2684354823, t_20, v5->len);
int32_t t_21 = ((int32_t *)v5->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v9, t_21, &t_22), 0)) tn_panic(217, 2684354823, 0, 0);
tn_arr * t_23 = tn_arr_slice(v6, v9, (int64_t)t_22, 4, 2684354823);
S_game_data_Node * t_24 = f__summary_bench_stats(t_23, v0);
v11 = t_24;
v12 = v11;
int64_t t_25 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v4->len, 0)) tn_panic(1, 2684354824, t_25, v4->len);
int64_t t_26 = ((int64_t *)v4->p)[t_25];
tn_str * t_27 = tn_str_int(t_26);
S_game_data_Node * t_28 = f__number_bench_stats(t_27);
v14 = t_28;
static const struct { int32_t len; char d[9]; } s_29 = { 8, { 101,110,99,111,100,101,114,115,0 } };
int32_t t_30 = f_place_game_data(v12, ((tn_str *)&s_29));
v15 = t_30;
if ((v15 >= 0)) {
tn_arr * t_31 = v12->f3;
int64_t t_32 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 9378463821, t_32, t_31->len);
((S_game_data_Node * *)t_31->p)[t_32] = v14;
} else {
tn_arr * t_33 = v12->f2;
static const struct { int32_t len; char d[9]; } s_34 = { 8, { 101,110,99,111,100,101,114,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_33->len == t_33->cap, 0)) tn_grow(t_33, 8);
#else
if (__builtin_expect(t_33->len == t_33->cap, 0)) tn_grow(t_33, 4);
#endif
((tn_str * *)t_33->p)[t_33->len++] = ((tn_str *)&s_34);
tn_arr * t_35 = v12->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow(t_35, 8);
#else
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow(t_35, 4);
#endif
((S_game_data_Node * *)t_35->p)[t_35->len++] = v14;
}
v16 = v8;
int64_t t_36 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v3->len, 0)) tn_panic(1, 2684354825, t_36, v3->len);
tn_str * t_37 = ((tn_str * *)v3->p)[t_36];
v17 = t_37;
int32_t t_38 = f_place_game_data(v16, v17);
v19 = t_38;
if ((v19 >= 0)) {
tn_arr * t_39 = v16->f3;
int64_t t_40 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 9378463821, t_40, t_39->len);
((S_game_data_Node * *)t_39->p)[t_40] = v11;
} else {
tn_arr * t_41 = v16->f2;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_41->len == t_41->cap, 0)) tn_grow(t_41, 8);
#else
if (__builtin_expect(t_41->len == t_41->cap, 0)) tn_grow(t_41, 4);
#endif
((tn_str * *)t_41->p)[t_41->len++] = v17;
tn_arr * t_42 = v16->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_42->len == t_42->cap, 0)) tn_grow(t_42, 8);
#else
if (__builtin_expect(t_42->len == t_42->cap, 0)) tn_grow(t_42, 4);
#endif
((S_game_data_Node * *)t_42->p)[t_42->len++] = v11;
}
int64_t t_43 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v5->len, 0)) tn_panic(1, 2684354826, t_43, v5->len);
int32_t t_44 = ((int32_t *)v5->p)[t_43];
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v9, t_44, &t_45), 0)) tn_panic(217, 2684354826, 0, 0);
v9 = t_45;
}

}

static const struct { int32_t len; char d[7]; } s_46 = { 6, { 108,97,98,101,108,115,0 } };
f_put_game_data(v7, ((tn_str *)&s_46), v8);
tn_str * t_47 = f_write_game_data(v7);
return t_47;
}
static tn_arr * f__rows_bench_stats(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
S_bench_stats__Row * v7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 2684354838);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 2684354838);
#endif
v3 = t_1;
v4 = 0;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v5 = 0; v5 < t_3; v5++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 2684354841, t_6, v1->len);
int32_t t_7 = ((int32_t *)v1->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, t_7, &t_8), 0)) tn_panic(217, 2684354841, 0, 0);
tn_arr * t_9 = tn_arr_slice(v2, v4, (int64_t)t_8, 4, 2684354841);
v6 = t_9;
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 2684354842, t_10, v1->len);
int32_t t_11 = ((int32_t *)v1->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, t_11, &t_12), 0)) tn_panic(217, 2684354842, 0, 0);
v4 = t_12;
int32_t t_13 = v6->len;
if ((t_13 > 0)) {
int64_t t_14 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 2684354843, t_14, v0->len);
tn_str * t_15 = ((tn_str * *)v0->p)[t_14];
tn_str * t_16 = tn_keep_str(t_15, &sv0);
double t_17 = f__mean_bench_stats(v6);
tn_arr * t_18 = f__sorted_bench_stats(v6);
double t_19 = f__share_bench_stats(t_18, (0.95));
S_bench_stats__Row * t_20 = tn_alloc_in(&sv0, sizeof(S_bench_stats__Row));
t_20->f0 = t_16;
t_20->f1 = t_17;
t_20->f2 = t_19;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((S_bench_stats__Row * *)v3->p)[v3->len++] = t_20;
}
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
tn_arr *x_21 = v3;
int64_t n_21 = x_21->len;
S_bench_stats__Row * *p_21 = x_21->p;
tn_arr *t_21 = tn_arr_new(n_21, 8, 2684354845);
double *o_21 = t_21->p;
struct c_mesh_reduce_228 c_mesh_reduce_228 = { p_21, o_21 };
if (tn_par(w_mesh_reduce_215, &c_mesh_reduce_228, sizeof c_mesh_reduce_228, n_21, 7, 0)) {
} else {
for (int64_t i_21 = 0; i_21 < n_21; i_21++) {
v7 = p_21[i_21];
double t_22 = v7->f1;
o_21[i_21] = (- t_22);
}
}
#if __SIZEOF_POINTER__ == 8
tn_sort_keys(x_21, 8, t_21, 9);
#else
tn_sort_keys(x_21, 4, t_21, 9);
#endif
return v3;
}
static void f__table_bench_stats(tn_arr * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
S_bench_stats__Row * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
int32_t t_2 = t_1 < v2 ? t_1 : v2;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v3 = 0; v3 < t_3; v3++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 2684354851, t_6, v1->len);
S_bench_stats__Row * t_7 = ((S_bench_stats__Row * *)v1->p)[t_6];
v4 = t_7;
static const struct { int32_t len; char d[3]; } s_8 = { 2, { 32,32,0 } };
tn_str * t_9 = v4->f0;
tn_str * t_10 = f_left_places(t_9, 18);
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 32,0 } };
double t_12 = v4->f1;
tn_str * t_13 = f_fixed_places(t_12, 2);
tn_str * t_14 = f_right(t_13, 6);
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 32,47,32,0 } };
double t_16 = v4->f2;
tn_str * t_17 = f_fixed_places(t_16, 2);
tn_str * t_18 = f_right(t_17, 6);
tn_str * t_19 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_8), t_10, ((tn_str *)&s_11), t_14, ((tn_str *)&s_15), t_18 }, 6);
tn_str * t_20 = tn_keep_ks(t_19, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_20;
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
}
static tn_arr * f_walk_lines(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, uint8_t v7, int32_t v8) {
tn_arr * v9;
tn_arr * v10;
double v11;
tn_arr * v12;
double v13;
S_bench_stats__Row * v14;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 2684354858);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 2684354858);
#endif
v9 = t_1;
tn_arr * t_2 = f__sorted_bench_stats(v0);
v10 = t_2;
double t_3 = f__share_bench_stats(v10, (0.5));
v11 = t_3;
static const struct { int32_t len; char d[11]; } s_4 = { 10, { 102,114,97,109,101,32,112,53,48,32,0 } };
tn_str * t_5 = f_fixed_places(v11, 1);
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 32,109,115,32,40,0 } };
double t_7;
uint8_t t_8 = ((uint8_t)tn_lt_f64((0.0), v11));
switch (t_8) {
case INT64_C(1):
{
t_7 = ((1000.0) / v11);
break;
}
default: {
t_7 = (0.0);
break;
}
}
tn_str * t_9 = f_fixed_places(t_7, 0);
static const struct { int32_t len; char d[12]; } s_10 = { 11, { 32,102,112,115,41,32,32,112,57,53,32,0 } };
double t_11 = f__share_bench_stats(v10, (0.95));
tn_str * t_12 = f_fixed_places(t_11, 1);
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 32,109,115,32,32,91,0 } };
int32_t t_14 = v10->len;
_Alignas(8) char b_15[72];
tn_str * t_16 = tn_str_int_at(b_15, t_14);
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 32,102,114,97,109,101,115,93,0 } };
tn_str * t_18 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), t_5, ((tn_str *)&s_6), t_9, ((tn_str *)&s_10), t_12, ((tn_str *)&s_13), t_16, ((tn_str *)&s_17) }, 9);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((tn_str * *)v9->p)[v9->len++] = t_18;
tn_arr * t_19 = f__rows_bench_stats(v1, v2, v3);
v12 = t_19;
v13 = (0.0);
tn_arr * t_20 = v12;
int32_t t_21 = t_20->len;
for (int64_t it_20 = 0; it_20 < t_21; it_20++) { 
v14 = ((S_bench_stats__Row * *)t_20->p)[it_20];
double t_22 = v14->f1;
v13 = (v13 + t_22);
}


static const struct { int32_t len; char d[35]; } s_23 = { 34, { 67,80,85,32,40,109,101,97,110,32,47,32,112,57,53,32,109,115,41,44,32,115,101,99,116,105,111,110,115,32,115,117,109,32,0 } };
tn_str * t_24 = f_fixed_places(v13, 1);
static const struct { int32_t len; char d[53]; } s_25 = { 52, { 32,109,115,59,32,116,104,101,32,114,101,115,116,32,111,102,32,116,104,101,32,102,114,97,109,101,32,105,115,32,71,80,85,44,32,98,114,111,119,115,101,114,32,111,114,32,118,115,121,110,99,58,0 } };
tn_str * t_26 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_23), t_24, ((tn_str *)&s_25) }, 3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((tn_str * *)v9->p)[v9->len++] = t_26;
f__table_bench_stats(v9, v12, v8);
if ((!v7)) {
static const struct { int32_t len; char d[70]; } s_27 = { 69, { 71,80,85,32,112,101,114,32,112,97,115,115,58,32,110,111,116,32,97,118,97,105,108,97,98,108,101,32,111,110,32,116,104,105,115,32,100,101,118,105,99,101,32,40,110,111,32,112,101,114,45,112,97,115,115,32,71,80,85,32,116,105,109,101,108,105,110,101,41,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((tn_str * *)v9->p)[v9->len++] = ((tn_str *)&s_27);
} else {
int32_t t_28 = v4->len;
if ((t_28 == 0)) {
static const struct { int32_t len; char d[34]; } s_29 = { 33, { 71,80,85,32,112,101,114,32,112,97,115,115,58,32,119,97,105,116,105,110,103,32,102,111,114,32,114,101,115,117,108,116,115,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((tn_str * *)v9->p)[v9->len++] = ((tn_str *)&s_29);
} else {
static const struct { int32_t len; char d[30]; } s_30 = { 29, { 71,80,85,32,112,101,114,32,112,97,115,115,32,40,109,101,97,110,32,47,32,112,57,53,32,109,115,41,58,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((tn_str * *)v9->p)[v9->len++] = ((tn_str *)&s_30);
tn_arr * t_31 = f__rows_bench_stats(v4, v5, v6);
f__table_bench_stats(v9, t_31, v8);
}
}
return v9;
}
static inline uint8_t f__is_letter_bench_walk(int32_t v0) {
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
static inline uint8_t f_is_pose_name(tn_str * v0) {
int32_t v1;
int32_t v2;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 52143587335, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = f__is_letter_bench_walk(t_4);
t_2 = (!t_5);
}
if (t_2) {
return 0;
}
int32_t t_6 = v0->len;
int32_t t_7 = t_6;
int64_t l_8 = v0->len; void *d_8 = (void *)v0->d;
{
for (v1 = 0; v1 < t_7; v1++) { 
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_8, 0)) tn_panic(1, 52143587337, t_9, l_8);
int32_t t_10 = (uint8_t)((char *)d_8)[t_9];
v2 = t_10;
uint8_t t_11 = f__is_letter_bench_walk(v2);
uint8_t t_12 = (!t_11);
if (t_12) {
uint8_t t_13 = (v2 >= 48);
if (t_13) {
t_13 = (v2 <= 57);
}
t_12 = (!t_13);
}
uint8_t t_14 = t_12;
if (t_14) {
t_14 = (v2 != 45);
}
if (t_14) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__finite_bench_walk(double v0) {
return ((v0 - v0) == (0.0));
}
static tn_enum * f_start_bench_walk(tn_str * v0) {
tn_arr * v1;
tn_str * v2;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 4776, 52143587347);
v1 = t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 44,0 } };
tn_str * t_4 = ((tn_str *)&s_3);
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
int64_t att_2 = 0;
for (;;) { tn_release(m_5); tn_del_round(dr_6);
tn_str *pt_2 = tn_split_next(t_2, t_4, &att_2, 52143587348);
if (!pt_2) break;
v2 = pt_2;
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
uint8_t t_8 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_7)));
if (!t_8) {
int32_t t_9 = v2->len;
int64_t t_10 = ((int64_t)t_9 - (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 52143587350, t_10, v2->len);
int32_t t_11 = (uint8_t)v2->d[t_10];
t_8 = (t_11 <= 32);
}
uint8_t t_12 = t_8;
if (!t_12) {
uint8_t t_13 = tn_is_float(v2, 52143587350);
t_12 = (!t_13);
}
uint8_t t_14 = t_12;
if (!t_14) {
double t_15 = tn_parse_float(v2, 52143587350);
uint8_t t_16 = f__finite_bench_walk(t_15);
t_14 = (!t_16);
}
if (t_14) {
static const struct { int32_t len; char d[65]; } s_17 = { 64, { 45,45,115,116,97,114,116,58,32,101,120,112,101,99,116,101,100,32,120,44,121,44,122,91,44,121,97,119,91,44,112,105,116,99,104,93,93,32,105,110,32,109,101,116,114,101,115,32,47,32,100,101,103,114,101,101,115,44,32,103,111,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_18 = { 1, { 39,0 } };
tn_str * t_19 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_17), v0, ((tn_str *)&s_18) }, 3);
tn_str * t_20 = tn_keep_str(t_19, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_21 = tn_alloc_in(&sv0, sizeof(V_93a359bc_23));
#else
tn_enum * t_21 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_23));
#endif
t_21->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_21)->f0 = t_20;
#else
((V_ea9277c9_23 *)t_21)->f0 = t_20;
#endif
tn_enum * t_22 = t_21;
tn_side_exit(&sv0);
tn_enum * t_23 = t_22;
tn_del_out(dr_6);
return t_23;
}
double t_24 = tn_parse_float(v2, 52143587351);
tn_del_alive(v1, 0, 52143587351);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, &sv0);
((double *)v1->p)[v1->len++] = t_24;
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
int32_t t_25 = v1->len;
uint8_t t_26 = (t_25 < 3);
if (!t_26) {
int32_t t_27 = v1->len;
t_26 = (t_27 > 5);
}
if (t_26) {
static const struct { int32_t len; char d[62]; } s_28 = { 61, { 45,45,115,116,97,114,116,58,32,101,120,112,101,99,116,101,100,32,51,32,116,111,32,53,32,110,117,109,98,101,114,115,32,40,120,44,121,44,122,91,44,121,97,119,91,44,112,105,116,99,104,93,93,41,44,32,103,111,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 39,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_28), v0, ((tn_str *)&s_29) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_93a359bc_23));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_23 *)t_31)->f0 = t_30;
#endif
return t_31;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_caa9cd69_14));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_9cbc26ad_14));
#endif
t_32->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_14 *)t_32)->f0 = v1;
#else
((V_9cbc26ad_14 *)t_32)->f0 = v1;
#endif
return t_32;
}
static tn_enum * f_start_at(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_str * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
tn_arr * v8;
double v9;
uint8_t t_1 = f_is_pose_name(v0);
if ((!t_1)) {
tn_enum * t_2;
tn_enum * t_3 = f_start_bench_walk(v0);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_caa9cd69_14 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_caa9cd69_14));
#else
v5 = ((V_9cbc26ad_14 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_9cbc26ad_14));
#endif
t_5->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_14 *)t_5)->f0 = v5;
#else
((V_9cbc26ad_14 *)t_5)->f0 = v5;
#endif
t_2 = t_5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_23 *)t_4)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_23));
#else
v4 = ((V_ea9277c9_23 *)t_4)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_6)->f0 = v4;
#else
((V_ea9277c9_23 *)t_6)->f0 = v4;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
return t_2;
}
v6 = 0;
int32_t t_7 = v1->len;
int32_t t_8 = t_7;
int64_t l_9 = v1->len; void *d_9 = (void *)v1->p;
int64_t l_10 = v2->len; void *d_10 = (void *)v2->p;
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
{
for (v7 = 0; v7 < t_8; v7++) { tn_release(m_11); tn_del_round(dr_12);
int64_t t_13 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_9, 0)) tn_panic(1, 52143587362, t_13, l_9);
tn_str * t_14 = ((tn_str * *)d_9)[t_13];
if (((uint8_t)!tn_streq(t_14, v0))) {
int64_t t_15 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_10, 0)) tn_panic(1, 52143587363, t_15, l_10);
int32_t t_16 = ((int32_t *)d_10)[t_15];
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v6, t_16, &t_17), 0)) tn_panic(217, 52143587363, 0, 0);
v6 = t_17;
continue;
}
int64_t t_18 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_10, 0)) tn_panic(1, 52143587366, t_18, l_10);
int32_t t_19 = ((int32_t *)d_10)[t_18];
uint8_t t_20 = (t_19 < 3);
if (!t_20) {
int64_t t_21 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_10, 0)) tn_panic(1, 52143587366, t_21, l_10);
int32_t t_22 = ((int32_t *)d_10)[t_21];
t_20 = (t_22 > 5);
}
if (t_20) {
static const struct { int32_t len; char d[12]; } s_23 = { 11, { 119,97,108,107,46,112,111,115,101,115,46,0 } };
static const struct { int32_t len; char d[31]; } s_24 = { 30, { 58,32,101,120,112,101,99,116,101,100,32,91,120,44,121,44,122,44,121,97,119,63,44,112,105,116,99,104,63,93,0 } };
tn_str * t_25 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_23), v0, ((tn_str *)&s_24) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_23));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_23 *)t_26)->f0 = t_25;
#endif
tn_enum * t_27 = t_26;
tn_del_out(dr_12);
return t_27;
}
int64_t t_28 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_10, 0)) tn_panic(1, 52143587367, t_28, l_10);
int32_t t_29 = ((int32_t *)d_10)[t_28];
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v6, t_29, &t_30), 0)) tn_panic(217, 52143587367, 0, 0);
tn_arr * t_31 = tn_arr_slice(v3, v6, (int64_t)t_30, 8, 52143587367);
v8 = t_31;
tn_arr *x_32 = v8;
int64_t n_32 = x_32->len;
double *p_32 = x_32->p;
uint8_t t_32 = 0;
struct c_mesh_reduce_229 c_mesh_reduce_229 = { p_32, 0 };
if (tn_par(w_mesh_reduce_216, &c_mesh_reduce_229, sizeof c_mesh_reduce_229, n_32, 12, 1)) {
t_32 = tn_par_any();
} else {
for (int64_t i_32 = 0; i_32 < n_32; i_32++) {
v9 = p_32[i_32];
uint8_t t_33 = f__finite_bench_walk(v9);
if ((!t_33)) { t_32 = 1; break; }
}
}
if (t_32) {
static const struct { int32_t len; char d[12]; } s_34 = { 11, { 119,97,108,107,46,112,111,115,101,115,46,0 } };
static const struct { int32_t len; char d[25]; } s_35 = { 24, { 58,32,110,117,109,98,101,114,115,32,109,117,115,116,32,98,101,32,102,105,110,105,116,101,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), v0, ((tn_str *)&s_35) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_37 = tn_alloc(sizeof(V_93a359bc_23));
#else
tn_enum * t_37 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_37->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_37)->f0 = t_36;
#else
((V_ea9277c9_23 *)t_37)->f0 = t_36;
#endif
tn_enum * t_38 = t_37;
tn_del_out(dr_12);
return t_38;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_39 = tn_alloc(sizeof(V_caa9cd69_14));
#else
tn_enum * t_39 = tn_alloc(sizeof(V_9cbc26ad_14));
#endif
t_39->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_14 *)t_39)->f0 = v8;
#else
((V_9cbc26ad_14 *)t_39)->f0 = v8;
#endif
tn_enum * t_40 = t_39;
tn_del_out(dr_12);
return t_40;
}
tn_release(m_11); tn_del_round(dr_12);
}
 tn_del_out(dr_12);
static const struct { int32_t len; char d[19]; } s_41 = { 18, { 45,45,115,116,97,114,116,58,32,110,111,32,112,111,115,101,32,39,0 } };
static const struct { int32_t len; char d[16]; } s_42 = { 15, { 39,32,105,110,32,119,97,108,107,46,112,111,115,101,115,0 } };
tn_str * t_43;
int32_t t_44 = v1->len;
uint8_t t_45 = (t_44 == 0);
switch (t_45) {
case INT64_C(1):
{
static const struct { int32_t len; char d[23]; } s_46 = { 22, { 32,40,116,104,101,32,114,101,99,105,112,101,32,104,97,115,32,110,111,110,101,41,0 } };
t_43 = ((tn_str *)&s_46);
break;
}
default: {
static const struct { int32_t len; char d[9]; } s_47 = { 8, { 32,40,104,97,118,101,58,32,0 } };
static const struct { int32_t len; char d[3]; } s_48 = { 2, { 44,32,0 } };
tn_str * t_49 = tn_join(v1, ((tn_str *)&s_48));
static const struct { int32_t len; char d[2]; } s_50 = { 1, { 41,0 } };
tn_str * t_51 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_47), t_49, ((tn_str *)&s_50) }, 3);
t_43 = t_51;
break;
}
}
tn_str * t_52 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), v0, ((tn_str *)&s_42), t_43 }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_93a359bc_23));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_53->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_53)->f0 = t_52;
#else
((V_ea9277c9_23 *)t_53)->f0 = t_52;
#endif
return t_53;
}
static inline S_json_Reader * f_reader_json(tn_str * v0) {
int32_t t_1 = v0->len;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_arr * t_5 = tn_del_arr_new(0, 1, 8, 4776, 27581743132);
((double *)t_5->p)[0] = (0.0);
tn_arr * t_6 = tn_del_arr_new(0, 1, 8, 4775, 27581743132);
((int64_t *)t_6->p)[0] = INT64_C(0);
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_fill(64, &(tn_str *){ ((tn_str *)&s_7) }, 8, 27581743132);
#else
tn_arr * t_8 = tn_arr_fill(64, &(tn_str *){ ((tn_str *)&s_7) }, 4, 27581743132);
#endif
S_json_Reader * t_9 = tn_alloc(sizeof(S_json_Reader));
t_9->f0 = v0;
t_9->f1 = 0;
t_9->f2 = t_1;
t_9->f3 = ((tn_str *)&s_2);
t_9->f4 = 0;
t_9->f5 = 0;
t_9->f6 = ((tn_str *)&s_3);
t_9->f7 = ((tn_str *)&s_4);
t_9->f8 = t_5;
t_9->f9 = t_6;
t_9->f10 = t_8;
return t_9;
}
static void f_space_json(S_json_Reader * v0) {
int32_t v1;
tn_str * v2;
int32_t v3;
int32_t t_1 = v0->f1;
v1 = t_1;
tn_str * t_2 = v0->f0;
v2 = t_2;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->d;
for (;;) { 
int32_t t_4 = v0->f2;
if (!(v1 < t_4)) break;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 27581743139, t_5, l_3);
int32_t t_6 = (uint8_t)((char *)d_3)[t_5];
v3 = t_6;
uint8_t t_7 = (v3 != 32);
if (t_7) {
t_7 = (v3 != 10);
}
uint8_t t_8 = t_7;
if (t_8) {
t_8 = (v3 != 13);
}
uint8_t t_9 = t_8;
if (t_9) {
t_9 = (v3 != 9);
}
if (t_9) {
break;
}
v1 = (v1 + 1);
}


v0->f1 = v1;
}
static void f_done_json(S_json_Reader * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 < t_2)) {
static const struct { int32_t len; char d[13]; } s_3 = { 12, { 117,110,101,120,112,101,99,116,101,100,32,96,0 } };
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743149, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
tn_str * t_8 = tn_chr(t_7, 27581743149);
static const struct { int32_t len; char d[18]; } s_9 = { 17, { 96,32,97,102,116,101,114,32,116,104,101,32,118,97,108,117,101,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), t_8, ((tn_str *)&s_9) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_10);
}
}
static inline uint8_t f_take_json(S_json_Reader * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
uint8_t t_3 = (t_1 < t_2);
if (t_3) {
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743155, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
t_3 = (t_7 == v1);
}
if (t_3) {
int32_t t_8 = v0->f1;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 27581743156, 0, 0);
v0->f1 = t_9;
return 1;
}
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 96,0 } };
tn_str * t_11 = tn_chr(v1, 27581743159);
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 96,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), t_11, ((tn_str *)&s_12) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, t_13);
return 0;
}
static inline uint8_t f_null_json(S_json_Reader * v0) {
tn_str * v1;
int32_t v2;
f_space_json(v0);
tn_str * t_1 = v0->f0;
v1 = t_1;
int32_t t_2 = v0->f1;
v2 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, 4, &t_3), 0)) tn_panic(217, 27581743168, 0, 0);
int32_t t_4 = v0->f2;
uint8_t t_5 = (t_3 <= t_4);
if (t_5) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743168, t_6, v1->len);
int32_t t_7 = (uint8_t)v1->d[t_6];
t_5 = (t_7 == 110);
}
uint8_t t_8 = t_5;
if (t_8) {
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_9), 0)) tn_panic(217, 27581743168, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743168, t_10, v1->len);
int32_t t_11 = (uint8_t)v1->d[t_10];
t_8 = (t_11 == 117);
}
uint8_t t_12 = t_8;
if (t_12) {
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_13), 0)) tn_panic(217, 27581743168, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743168, t_14, v1->len);
int32_t t_15 = (uint8_t)v1->d[t_14];
t_12 = (t_15 == 108);
}
uint8_t t_16 = t_12;
if (t_16) {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v2, 3, &t_17), 0)) tn_panic(217, 27581743168, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743168, t_18, v1->len);
int32_t t_19 = (uint8_t)v1->d[t_18];
t_16 = (t_19 == 108);
}
if (t_16) {
int32_t t_20 = v0->f1;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 4, &t_21), 0)) tn_panic(217, 27581743169, 0, 0);
v0->f1 = t_21;
return 1;
}
return 0;
}
static inline uint8_t f_open_json(S_json_Reader * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_take_json(v0, v1);
if ((!t_1)) {
return 0;
}
v0->f5 = 1;
int32_t t_2 = v0->f4;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 27581743179, 0, 0);
v0->f4 = t_3;
int32_t t_4 = v0->f4;
if ((t_4 > 500)) {
static const struct { int32_t len; char d[24]; } s_5 = { 23, { 110,101,115,116,105,110,103,32,100,101,101,112,101,114,32,116,104,97,110,32,53,48,48,0 } };
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, ((tn_str *)&s_5));
}
return 1;
}
static inline uint8_t f_next_item(S_json_Reader * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
uint8_t t_3 = (t_1 < t_2);
if (t_3) {
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743187, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
t_3 = (t_7 == 93);
}
if (t_3) {
uint8_t t_8 = f_close_core(v0);
return t_8;
}
uint8_t t_9 = v0->f5;
if ((!t_9)) {
int32_t t_10 = v0->f1;
int32_t t_11 = v0->f2;
uint8_t t_12 = (t_10 >= t_11);
if (!t_12) {
tn_str * t_13 = v0->f0;
int32_t t_14 = v0->f1;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 27581743189, t_15, t_13->len);
int32_t t_16 = (uint8_t)t_13->d[t_15];
t_12 = (t_16 != 44);
}
if (t_12) {
static const struct { int32_t len; char d[11]; } s_17 = { 10, { 96,44,96,32,111,114,32,96,93,96,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_17));
return 0;
}
int32_t t_18 = v0->f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 27581743193, 0, 0);
v0->f1 = t_19;
}
v0->f5 = 0;
tn_str * t_20 = v0->f3;
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
return ((uint8_t)tn_streq(t_20, ((tn_str *)&s_21)));
}
static inline uint8_t f_next_key(S_json_Reader * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
uint8_t t_3 = (t_1 < t_2);
if (t_3) {
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743202, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
t_3 = (t_7 == 125);
}
if (t_3) {
uint8_t t_8 = f_close_core(v0);
return t_8;
}
uint8_t t_9 = v0->f5;
if ((!t_9)) {
int32_t t_10 = v0->f1;
int32_t t_11 = v0->f2;
uint8_t t_12 = (t_10 >= t_11);
if (!t_12) {
tn_str * t_13 = v0->f0;
int32_t t_14 = v0->f1;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 27581743204, t_15, t_13->len);
int32_t t_16 = (uint8_t)t_13->d[t_15];
t_12 = (t_16 != 44);
}
if (t_12) {
static const struct { int32_t len; char d[11]; } s_17 = { 10, { 96,44,96,32,111,114,32,96,125,96,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_17));
return 0;
}
int32_t t_18 = v0->f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 27581743208, 0, 0);
v0->f1 = t_19;
f_space_json(v0);
}
v0->f5 = 0;
int32_t t_20 = v0->f1;
int32_t t_21 = v0->f2;
uint8_t t_22 = (t_20 >= t_21);
if (!t_22) {
tn_str * t_23 = v0->f0;
int32_t t_24 = v0->f1;
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_23->len, 0)) tn_panic(1, 27581743212, t_25, t_23->len);
int32_t t_26 = (uint8_t)t_23->d[t_25];
t_22 = (t_26 != 34);
}
if (t_22) {
static const struct { int32_t len; char d[16]; } s_27 = { 15, { 97,32,107,101,121,32,105,110,32,113,117,111,116,101,115,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_27));
return 0;
}
tn_str * t_28 = v0->f0;
v1 = t_28;
int32_t t_29 = v0->f1;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, 1, &t_30), 0)) tn_panic(217, 27581743217, 0, 0);
v2 = t_30;
int32_t t_31 = v1->len;
int64_t t_32 = f_plain_core(v1, ((int64_t)((int64_t)t_31)), ((int64_t)v2));
if (__builtin_expect((int32_t)t_32 != t_32, 0)) tn_panic(17, 27581743218, t_32, 4);
v3 = ((int32_t)t_32);
int32_t t_33 = v0->f2;
uint8_t t_34 = (v3 < t_33);
if (t_34) {
int64_t t_35 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743219, t_35, v1->len);
int32_t t_36 = (uint8_t)v1->d[t_35];
t_34 = (t_36 == 34);
}
if (t_34) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_37 = f_known_core(v0, v2, v3);
tn_str * t_38 = tn_keep_ks(t_37, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f6), D); }
v0->f6 = t_38;
v0->f1 = (v3 + 1);
} else {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_39 = f_string(v0);
tn_str * t_40 = tn_keep_ks(t_39, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f6), D); }
v0->f6 = t_40;
}
tn_ks = ks; tn_ksd = ksd;
uint8_t t_41 = f_take_json(v0, 58);
return t_41;
}
static tn_str * f_string(S_json_Reader * v0) {
tn_str * v1;
int64_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_str * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
uint8_t t_3 = (t_1 >= t_2);
if (!t_3) {
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743230, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
t_3 = (t_7 != 34);
}
if (t_3) {
static const struct { int32_t len; char d[9]; } s_8 = { 8, { 97,32,115,116,114,105,110,103,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_8));
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
return ((tn_str *)&s_9);
}
tn_str * t_10 = v0->f0;
v1 = t_10;
int32_t t_11 = v1->len;
v2 = ((int64_t)((int64_t)t_11));
int32_t t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 27581743236, 0, 0);
v3 = t_13;
int64_t t_14 = f_plain_core(v1, v2, ((int64_t)v3));
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 27581743237, t_14, 4);
v4 = ((int32_t)t_14);
int32_t t_15 = v0->f2;
uint8_t t_16 = (v4 < t_15);
if (t_16) {
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743238, t_17, v1->len);
int32_t t_18 = (uint8_t)v1->d[t_17];
t_16 = (t_18 == 34);
}
if (t_16) {
v0->f1 = (v4 + 1);
tn_str * t_19 = tn_slice(v1, v3, (int64_t)v4, 27581743240);
return t_19;
}
int64_t t_20 = f_closing_core(v1, v2, ((int64_t)v4));
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 27581743242, t_20, 4);
v5 = ((int32_t)t_20);
uint8_t t_21 = (v5 >= 0);
if (t_21) {
int32_t t_22 = v0->f2;
t_21 = (v5 < t_22);
}
if (t_21) {
tn_arr * t_23 = v0->f9;
tn_arr * t_24 = v0->f9;
int32_t t_25 = t_24->len;
tn_str * t_26 = f_unescape_core(v1, v2, ((int64_t)v3), ((int64_t)v5), t_23, ((int64_t)t_25));
v6 = t_26;
tn_arr * t_27 = v0->f9;
int32_t t_28 = t_27->len;
uint8_t t_29 = (t_28 > 0);
if (t_29) {
tn_arr * t_30 = v0->f9;
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 27581743245, t_31, t_30->len);
int64_t t_32 = ((int64_t *)t_30->p)[t_31];
t_29 = (t_32 == INT64_C(1));
}
if (t_29) {
v0->f1 = (v5 + 1);
return v6;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_33 = tn_arr_new(0, 8, 27581743251);
#else
tn_arr * t_33 = tn_arr_new(0, 4, 27581743251);
#endif
v7 = t_33;
if ((v3 < v4)) {
tn_str * t_34 = tn_slice(v1, v3, (int64_t)v4, 27581743252);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((tn_str * *)v7->p)[v7->len++] = t_34;
}
v8 = v4;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_35 = tn_mark();
int64_t dr_36 = tn_del_in();
for (;;) { tn_release(m_35); tn_del_round(dr_36); tn_side_round(&sv0);
int32_t t_37 = v0->f2;
if (!(v4 < t_37)) break;
int64_t t_38 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743255, t_38, v1->len);
int32_t t_39 = (uint8_t)v1->d[t_38];
v9 = t_39;
if ((v9 == 34)) {
if ((v8 < v4)) {
tn_str * t_40 = tn_slice(v1, v8, (int64_t)v4, 27581743257);
tn_str * t_41 = tn_keep_new(t_40, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_41;
}
v0->f1 = (v4 + 1);
static const struct { int32_t len; char d[1]; } s_42 = { 0, { 0 } };
tn_str * t_43 = tn_join(v7, ((tn_str *)&s_42));
tn_str * t_44 = tn_keep_str(t_43, &sv0);
tn_side_exit(&sv0);
tn_str * t_45 = t_44;
tn_del_out(dr_36);
return t_45;
}
if ((v9 < 32)) {
v0->f1 = v4;
static const struct { int32_t len; char d[30]; } s_46 = { 29, { 99,111,110,116,114,111,108,32,99,104,97,114,97,99,116,101,114,32,105,110,32,97,32,115,116,114,105,110,103,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f_fail(v0, ((tn_str *)&s_46));
static const struct { int32_t len; char d[1]; } s_47 = { 0, { 0 } };
tn_str * t_48 = tn_keep_str(((tn_str *)&s_47), &sv0);
tn_side_exit(&sv0);
tn_str * t_49 = t_48;
tn_del_out(dr_36);
return t_49;
}
if ((v9 == 92)) {
if ((v8 < v4)) {
tn_str * t_50 = tn_slice(v1, v8, (int64_t)v4, 27581743267);
tn_str * t_51 = tn_keep_new(t_50, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_51;
}
int32_t t_52 = v0->f2;
if (((v4 + 1) >= t_52)) {
break;
}
int64_t t_53 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743269, t_53, v1->len);
int32_t t_54 = (uint8_t)v1->d[t_53];
v10 = t_54;
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_55), 0)) tn_panic(217, 27581743270, 0, 0);
v4 = t_55;
if ((v10 == 110)) {
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 10,0 } };
tn_str * t_57 = tn_keep_str(((tn_str *)&s_56), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_57;
} else {
if ((v10 == 116)) {
static const struct { int32_t len; char d[2]; } s_58 = { 1, { 9,0 } };
tn_str * t_59 = tn_keep_str(((tn_str *)&s_58), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_59;
} else {
if ((v10 == 114)) {
static const struct { int32_t len; char d[2]; } s_60 = { 1, { 13,0 } };
tn_str * t_61 = tn_keep_str(((tn_str *)&s_60), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_61;
} else {
uint8_t t_62 = (v10 == 34);
if (!t_62) {
t_62 = (v10 == 92);
}
uint8_t t_63 = t_62;
if (!t_63) {
t_63 = (v10 == 47);
}
if (t_63) {
tn_str * t_64 = tn_chr(v10, 27581743278);
tn_str * t_65 = tn_keep_new(t_64, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_65;
} else {
if ((v10 == 98)) {
tn_str * t_66 = tn_chr(8, 27581743280);
tn_str * t_67 = tn_keep_new(t_66, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_67;
} else {
if ((v10 == 102)) {
tn_str * t_68 = tn_chr(12, 27581743282);
tn_str * t_69 = tn_keep_new(t_68, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_69;
} else {
if ((v10 == 117)) {
int32_t t_70 = v0->f2;
int32_t t_71 = f_hex4(v1, v4, t_70);
v11 = t_71;
if ((v11 >= 0)) {
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_72), 0)) tn_panic(217, 27581743286, 0, 0);
v4 = t_72;
uint8_t t_73 = (v11 >= 55296);
if (t_73) {
t_73 = (v11 < 56320);
}
uint8_t t_74 = t_73;
if (t_74) {
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_75), 0)) tn_panic(217, 27581743287, 0, 0);
int32_t t_76 = v0->f2;
t_74 = (t_75 <= t_76);
}
uint8_t t_77 = t_74;
if (t_77) {
int64_t t_78 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743287, t_78, v1->len);
int32_t t_79 = (uint8_t)v1->d[t_78];
t_77 = (t_79 == 92);
}
uint8_t t_80 = t_77;
if (t_80) {
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_81), 0)) tn_panic(217, 27581743287, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743287, t_82, v1->len);
int32_t t_83 = (uint8_t)v1->d[t_82];
t_80 = (t_83 == 117);
}
if (t_80) {
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_84), 0)) tn_panic(217, 27581743288, 0, 0);
int32_t t_85 = v0->f2;
int32_t t_86 = f_hex4(v1, t_84, t_85);
v12 = t_86;
uint8_t t_87 = (v12 >= 56320);
if (t_87) {
t_87 = (v12 < 57344);
}
if (t_87) {
v11 = ((65536 + ((int32_t)((uint32_t)(v11 - 55296) << (10 & 31)))) + (v12 - 56320));
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_88), 0)) tn_panic(217, 27581743291, 0, 0);
v4 = t_88;
}
}
tn_str * t_89 = f_utf8_json(v11);
tn_str * t_90 = tn_keep_new(t_89, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_90;
} else {
v0->f1 = v4;
static const struct { int32_t len; char d[14]; } s_91 = { 13, { 98,97,100,32,92,117,32,101,115,99,97,112,101,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f_fail(v0, ((tn_str *)&s_91));
static const struct { int32_t len; char d[1]; } s_92 = { 0, { 0 } };
tn_str * t_93 = tn_keep_str(((tn_str *)&s_92), &sv0);
tn_side_exit(&sv0);
tn_str * t_94 = t_93;
tn_del_out(dr_36);
return t_94;
}
} else {
v0->f1 = (v4 - 2);
static const struct { int32_t len; char d[14]; } s_95 = { 13, { 98,97,100,32,101,115,99,97,112,101,32,96,92,0 } };
tn_str * t_96 = tn_chr(v10, 27581743302);
static const struct { int32_t len; char d[2]; } s_97 = { 1, { 96,0 } };
tn_str * t_98 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_95), t_96, ((tn_str *)&s_97) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f_fail(v0, t_98);
static const struct { int32_t len; char d[1]; } s_99 = { 0, { 0 } };
tn_str * t_100 = tn_keep_str(((tn_str *)&s_99), &sv0);
tn_side_exit(&sv0);
tn_str * t_101 = t_100;
tn_del_out(dr_36);
return t_101;
}
}
}
}
}
}
}
v8 = v4;
} else {
v4 = (v4 + 1);
}
}
tn_release(m_35); tn_del_round(dr_36); tn_side_round(&sv0);
tn_side_exit(&sv0); tn_del_out(dr_36);
int32_t t_102 = v0->f2;
v0->f1 = t_102;
static const struct { int32_t len; char d[33]; } s_103 = { 32, { 115,116,114,105,110,103,32,119,105,116,104,111,117,116,32,105,116,115,32,99,108,111,115,105,110,103,32,113,117,111,116,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, ((tn_str *)&s_103));
static const struct { int32_t len; char d[1]; } s_104 = { 0, { 0 } };
return ((tn_str *)&s_104);
}
static inline tn_str * f_utf8_json(int32_t v0) {
if ((v0 < 128)) {
tn_str * t_1 = tn_chr(v0, 27581743317);
return t_1;
}
if ((v0 < 2048)) {
tn_str * t_2 = tn_chr((192 | (v0 >> (6 & 31))), 27581743318);
tn_str * t_3 = tn_chr((128 | (v0 & 63)), 27581743318);
tn_str * t_4 = tn_concat(t_2, t_3);
return t_4;
}
if ((v0 < 65536)) {
tn_str * t_5 = tn_chr((224 | (v0 >> (12 & 31))), 27581743319);
tn_str * t_6 = tn_chr((128 | ((v0 >> (6 & 31)) & 63)), 27581743319);
tn_str * t_7 = tn_chr((128 | (v0 & 63)), 27581743319);
tn_str * t_8 = tn_concat_n((tn_str *[]){ t_5, t_6, t_7 }, 3);
return t_8;
}
tn_str * t_9 = tn_chr((240 | (v0 >> (18 & 31))), 27581743320);
tn_str * t_10 = tn_chr((128 | ((v0 >> (12 & 31)) & 63)), 27581743320);
tn_str * t_11 = tn_chr((128 | ((v0 >> (6 & 31)) & 63)), 27581743320);
tn_str * t_12 = tn_chr((128 | (v0 & 63)), 27581743320);
tn_str * t_13 = tn_concat_n((tn_str *[]){ t_9, t_10, t_11, t_12 }, 4);
return t_13;
}
static tn_str * f_number_text(S_json_Reader * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
tn_str * t_1 = v0->f0;
v1 = t_1;
int32_t t_2 = v0->f1;
v2 = t_2;
v3 = v2;
int32_t t_3 = v0->f2;
uint8_t t_4 = (v3 < t_3);
if (t_4) {
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743329, t_5, v1->len);
int32_t t_6 = (uint8_t)v1->d[t_5];
t_4 = (t_6 == 45);
}
if (t_4) {
v3 = (v3 + 1);
}
v4 = v3;
for (;;) { 
int32_t t_7 = v0->f2;
uint8_t t_8 = (v3 < t_7);
if (t_8) {
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743331, t_9, v1->len);
int32_t t_10 = (uint8_t)v1->d[t_9];
t_8 = (t_10 >= 48);
}
uint8_t t_11 = t_8;
if (t_11) {
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743331, t_12, v1->len);
int32_t t_13 = (uint8_t)v1->d[t_12];
t_11 = (t_13 <= 57);
}
if (!t_11) break;
v3 = (v3 + 1);
}


uint8_t t_14 = (v3 == v4);
if (!t_14) {
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743332, t_15, v1->len);
int32_t t_16 = (uint8_t)v1->d[t_15];
uint8_t t_17 = (t_16 == 48);
if (t_17) {
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_18), 0)) tn_panic(217, 27581743332, 0, 0);
t_17 = (v3 > t_18);
}
t_14 = t_17;
}
if (t_14) {
v0->f1 = v2;
static const struct { int32_t len; char d[8]; } s_19 = { 7, { 97,32,118,97,108,117,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_19));
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 48,0 } };
return ((tn_str *)&s_20);
}
int32_t t_21 = v0->f2;
uint8_t t_22 = (v3 < t_21);
if (t_22) {
int64_t t_23 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743337, t_23, v1->len);
int32_t t_24 = (uint8_t)v1->d[t_23];
t_22 = (t_24 == 46);
}
if (t_22) {
v3 = (v3 + 1);
v5 = v3;
for (;;) { 
int32_t t_25 = v0->f2;
uint8_t t_26 = (v3 < t_25);
if (t_26) {
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743340, t_27, v1->len);
int32_t t_28 = (uint8_t)v1->d[t_27];
t_26 = (t_28 >= 48);
}
uint8_t t_29 = t_26;
if (t_29) {
int64_t t_30 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743340, t_30, v1->len);
int32_t t_31 = (uint8_t)v1->d[t_30];
t_29 = (t_31 <= 57);
}
if (!t_29) break;
v3 = (v3 + 1);
}


if ((v3 == v5)) {
v0->f1 = v3;
static const struct { int32_t len; char d[23]; } s_32 = { 22, { 100,105,103,105,116,115,32,109,117,115,116,32,102,111,108,108,111,119,32,96,46,96,0 } };
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, ((tn_str *)&s_32));
static const struct { int32_t len; char d[2]; } s_33 = { 1, { 48,0 } };
return ((tn_str *)&s_33);
}
}
int32_t t_34 = v0->f2;
uint8_t t_35 = (v3 < t_34);
if (t_35) {
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743347, t_36, v1->len);
int32_t t_37 = (uint8_t)v1->d[t_36];
uint8_t t_38 = (t_37 == 101);
if (!t_38) {
int64_t t_39 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743347, t_39, v1->len);
int32_t t_40 = (uint8_t)v1->d[t_39];
t_38 = (t_40 == 69);
}
t_35 = t_38;
}
if (t_35) {
v3 = (v3 + 1);
int32_t t_41 = v0->f2;
uint8_t t_42 = (v3 < t_41);
if (t_42) {
int64_t t_43 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743349, t_43, v1->len);
int32_t t_44 = (uint8_t)v1->d[t_43];
uint8_t t_45 = (t_44 == 43);
if (!t_45) {
int64_t t_46 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743349, t_46, v1->len);
int32_t t_47 = (uint8_t)v1->d[t_46];
t_45 = (t_47 == 45);
}
t_42 = t_45;
}
if (t_42) {
v3 = (v3 + 1);
}
v6 = v3;
for (;;) { 
int32_t t_48 = v0->f2;
uint8_t t_49 = (v3 < t_48);
if (t_49) {
int64_t t_50 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743351, t_50, v1->len);
int32_t t_51 = (uint8_t)v1->d[t_50];
t_49 = (t_51 >= 48);
}
uint8_t t_52 = t_49;
if (t_52) {
int64_t t_53 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743351, t_53, v1->len);
int32_t t_54 = (uint8_t)v1->d[t_53];
t_52 = (t_54 <= 57);
}
if (!t_52) break;
v3 = (v3 + 1);
}


if ((v3 == v6)) {
v0->f1 = v3;
static const struct { int32_t len; char d[32]; } s_55 = { 31, { 100,105,103,105,116,115,32,109,117,115,116,32,102,111,108,108,111,119,32,116,104,101,32,101,120,112,111,110,101,110,116,0 } };
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, ((tn_str *)&s_55));
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 48,0 } };
return ((tn_str *)&s_56);
}
}
v0->f1 = v3;
tn_str * t_57 = tn_slice(v1, v2, (int64_t)v3, 27581743359);
return t_57;
}
static inline uint8_t f_bool_of(S_json_Reader * v0) {
tn_str * v1;
tn_str * v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
tn_str * t_1 = v0->f7;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)!tn_streq(t_1, ((tn_str *)&s_2)));
if (t_3) {
int32_t t_4 = v0->f1;
int32_t t_5 = v0->f2;
t_3 = (t_4 < t_5);
}
uint8_t t_6 = t_3;
if (t_6) {
tn_str * t_7 = v0->f0;
int32_t t_8 = v0->f1;
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 27581743497, t_9, t_7->len);
int32_t t_10 = (uint8_t)t_7->d[t_9];
t_6 = (t_10 == 34);
}
if (t_6) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_11 = f_string(v0);
tn_str * t_12 = tn_strip(t_11);
tn_str * t_13 = tn_case(t_12, 0);
v1 = t_13;
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 116,114,117,101,0 } };
uint8_t t_15 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_14)));
if (!t_15) {
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 49,0 } };
t_15 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_16)));
}
uint8_t t_17 = t_15;
if (!t_17) {
static const struct { int32_t len; char d[4]; } s_18 = { 3, { 121,101,115,0 } };
t_17 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_18)));
}
if (t_17) {
return 1;
}
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 102,97,108,115,101,0 } };
uint8_t t_20 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_19)));
if (!t_20) {
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 48,0 } };
t_20 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_21)));
}
uint8_t t_22 = t_20;
if (!t_22) {
static const struct { int32_t len; char d[3]; } s_23 = { 2, { 110,111,0 } };
t_22 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_23)));
}
uint8_t t_24 = t_22;
if (!t_24) {
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
t_24 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_25)));
}
if (t_24) {
return 0;
}
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 96,0 } };
static const struct { int32_t len; char d[23]; } s_27 = { 22, { 96,32,105,115,32,110,111,116,32,116,114,117,101,32,111,114,32,102,97,108,115,101,0 } };
tn_str * t_28 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_26), v1, ((tn_str *)&s_27) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_28);
return 0;
}
tn_str * t_29 = v0->f0;
v2 = t_29;
int32_t t_30 = v0->f1;
v3 = t_30;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_31), 0)) tn_panic(217, 27581743506, 0, 0);
int32_t t_32 = v0->f2;
uint8_t t_33 = (t_31 <= t_32);
if (t_33) {
int64_t t_34 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743506, t_34, v2->len);
int32_t t_35 = (uint8_t)v2->d[t_34];
t_33 = (t_35 == 116);
}
uint8_t t_36 = t_33;
if (t_36) {
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_37), 0)) tn_panic(217, 27581743506, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743506, t_38, v2->len);
int32_t t_39 = (uint8_t)v2->d[t_38];
t_36 = (t_39 == 114);
}
uint8_t t_40 = t_36;
if (t_40) {
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_41), 0)) tn_panic(217, 27581743506, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743506, t_42, v2->len);
int32_t t_43 = (uint8_t)v2->d[t_42];
t_40 = (t_43 == 117);
}
uint8_t t_44 = t_40;
if (t_44) {
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_45), 0)) tn_panic(217, 27581743506, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743506, t_46, v2->len);
int32_t t_47 = (uint8_t)v2->d[t_46];
t_44 = (t_47 == 101);
}
if (t_44) {
int32_t t_48 = v0->f1;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(t_48, 4, &t_49), 0)) tn_panic(217, 27581743507, 0, 0);
v0->f1 = t_49;
return 1;
}
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v3, 5, &t_50), 0)) tn_panic(217, 27581743510, 0, 0);
int32_t t_51 = v0->f2;
uint8_t t_52 = (t_50 <= t_51);
if (t_52) {
int64_t t_53 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_53, v2->len);
int32_t t_54 = (uint8_t)v2->d[t_53];
t_52 = (t_54 == 102);
}
uint8_t t_55 = t_52;
if (t_55) {
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_56), 0)) tn_panic(217, 27581743510, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_57, v2->len);
int32_t t_58 = (uint8_t)v2->d[t_57];
t_55 = (t_58 == 97);
}
uint8_t t_59 = t_55;
if (t_59) {
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_60), 0)) tn_panic(217, 27581743510, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_61, v2->len);
int32_t t_62 = (uint8_t)v2->d[t_61];
t_59 = (t_62 == 108);
}
uint8_t t_63 = t_59;
if (t_63) {
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_64), 0)) tn_panic(217, 27581743510, 0, 0);
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_65, v2->len);
int32_t t_66 = (uint8_t)v2->d[t_65];
t_63 = (t_66 == 115);
}
uint8_t t_67 = t_63;
if (t_67) {
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_68), 0)) tn_panic(217, 27581743510, 0, 0);
int64_t t_69 = (int64_t)t_68;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_69, v2->len);
int32_t t_70 = (uint8_t)v2->d[t_69];
t_67 = (t_70 == 101);
}
if (t_67) {
int32_t t_71 = v0->f1;
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(t_71, 5, &t_72), 0)) tn_panic(217, 27581743511, 0, 0);
v0->f1 = t_72;
return 0;
}
static const struct { int32_t len; char d[14]; } s_73 = { 13, { 116,114,117,101,32,111,114,32,102,97,108,115,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_73));
return 0;
}
static inline S_json_tree_Tree * f_nothing_json_tree(void) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 122641448981);
tn_arr * t_3 = tn_arr_new(0, 8, 122641448981);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 122641448981);
tn_arr * t_3 = tn_arr_new(0, 4, 122641448981);
#endif
S_json_tree_Tree * t_4 = tn_alloc(sizeof(S_json_tree_Tree));
t_4->f0 = 0;
t_4->f1 = ((tn_str *)&s_1);
t_4->f2 = t_2;
t_4->f3 = t_3;
return t_4;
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
static __attribute__((always_inline)) inline S_json_tree_Tree * f__value_json_tree__2(S_json_Reader * v0) {
int32_t v1;
S_json_tree_Tree * v2;
S_json_tree_Tree * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_3 = f_number_text(v0);
S_json_tree_Tree * t_4 = f_literal_json_tree(t_3);
return t_4;
}
tn_str * t_5 = v0->f0;
int32_t t_6 = v0->f1;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 122641448996, t_7, t_5->len);
int32_t t_8 = (uint8_t)t_5->d[t_7];
v1 = t_8;
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_9 = f_string(v0);
S_json_tree_Tree * t_10 = f_text_json_tree(t_9);
return t_10;
}
if ((v1 == 123)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 8, 122641448999);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 4, 122641448999);
#endif
S_json_tree_Tree * t_13 = f_object_json_tree(t_11, t_12);
v2 = t_13;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_14 = f_open_json(v0, 123);
for (;;) { 
tn_ks = ks; tn_ksd = ksd;
uint8_t t_15 = f_next_key(v0);
if (!t_15) break;
tn_arr * t_16 = v2->f2;
tn_str * t_17 = v0->f6;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 8);
#else
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 4);
#endif
((tn_str * *)t_16->p)[t_16->len++] = t_17;
tn_arr * t_18 = v2->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_19 = f__value_json_tree(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 8);
#else
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 4);
#endif
((S_json_tree_Tree * *)t_18->p)[t_18->len++] = t_19;
}


return v2;
}
if ((v1 == 91)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(0, 8, 122641449008);
#else
tn_arr * t_20 = tn_arr_new(0, 4, 122641449008);
#endif
S_json_tree_Tree * t_21 = f_list_json_tree(t_20);
v3 = t_21;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_22 = f_open_json(v0, 91);
for (;;) { 
tn_ks = ks; tn_ksd = ksd;
uint8_t t_23 = f_next_item(v0);
if (!t_23) break;
tn_arr * t_24 = v3->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_25 = f__value_json_tree(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 8);
#else
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
#endif
((S_json_tree_Tree * *)t_24->p)[t_24->len++] = t_25;
}


return v3;
}
uint8_t t_26 = (v1 == 116);
if (!t_26) {
t_26 = (v1 == 102);
}
if (t_26) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_27 = f_bool_of(v0);
S_json_tree_Tree * t_28 = f_flag_json_tree(t_27);
return t_28;
}
uint8_t t_29 = (v1 == 110);
if (t_29) {
uint8_t t_30 = f_null_json(v0);
t_29 = t_30;
}
if (t_29) {
S_json_tree_Tree * t_31 = f_nothing_json_tree();
return t_31;
}
tn_ks = ks; tn_ksd = ksd;
tn_str * t_32 = f_number_text(v0);
S_json_tree_Tree * t_33 = f_literal_json_tree(t_32);
return t_33;
}
static __attribute__((always_inline)) inline S_json_tree_Tree * f__value_json_tree__1(S_json_Reader * v0) {
int32_t v1;
S_json_tree_Tree * v2;
S_json_tree_Tree * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_3 = f_number_text(v0);
S_json_tree_Tree * t_4 = f_literal_json_tree(t_3);
return t_4;
}
tn_str * t_5 = v0->f0;
int32_t t_6 = v0->f1;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 122641448996, t_7, t_5->len);
int32_t t_8 = (uint8_t)t_5->d[t_7];
v1 = t_8;
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_9 = f_string(v0);
S_json_tree_Tree * t_10 = f_text_json_tree(t_9);
return t_10;
}
if ((v1 == 123)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 8, 122641448999);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 4, 122641448999);
#endif
S_json_tree_Tree * t_13 = f_object_json_tree(t_11, t_12);
v2 = t_13;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_14 = f_open_json(v0, 123);
for (;;) { 
tn_ks = ks; tn_ksd = ksd;
uint8_t t_15 = f_next_key(v0);
if (!t_15) break;
tn_arr * t_16 = v2->f2;
tn_str * t_17 = v0->f6;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 8);
#else
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 4);
#endif
((tn_str * *)t_16->p)[t_16->len++] = t_17;
tn_arr * t_18 = v2->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_19 = f__value_json_tree__2(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 8);
#else
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 4);
#endif
((S_json_tree_Tree * *)t_18->p)[t_18->len++] = t_19;
}


return v2;
}
if ((v1 == 91)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(0, 8, 122641449008);
#else
tn_arr * t_20 = tn_arr_new(0, 4, 122641449008);
#endif
S_json_tree_Tree * t_21 = f_list_json_tree(t_20);
v3 = t_21;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_22 = f_open_json(v0, 91);
for (;;) { 
tn_ks = ks; tn_ksd = ksd;
uint8_t t_23 = f_next_item(v0);
if (!t_23) break;
tn_arr * t_24 = v3->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_25 = f__value_json_tree__2(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 8);
#else
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
#endif
((S_json_tree_Tree * *)t_24->p)[t_24->len++] = t_25;
}


return v3;
}
uint8_t t_26 = (v1 == 116);
if (!t_26) {
t_26 = (v1 == 102);
}
if (t_26) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_27 = f_bool_of(v0);
S_json_tree_Tree * t_28 = f_flag_json_tree(t_27);
return t_28;
}
uint8_t t_29 = (v1 == 110);
if (t_29) {
uint8_t t_30 = f_null_json(v0);
t_29 = t_30;
}
if (t_29) {
S_json_tree_Tree * t_31 = f_nothing_json_tree();
return t_31;
}
tn_ks = ks; tn_ksd = ksd;
tn_str * t_32 = f_number_text(v0);
S_json_tree_Tree * t_33 = f_literal_json_tree(t_32);
return t_33;
}
static S_json_tree_Tree * f__value_json_tree(S_json_Reader * v0) {
int32_t v1;
S_json_tree_Tree * v2;
S_json_tree_Tree * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_3 = f_number_text(v0);
S_json_tree_Tree * t_4 = f_literal_json_tree(t_3);
return t_4;
}
tn_str * t_5 = v0->f0;
int32_t t_6 = v0->f1;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 122641448996, t_7, t_5->len);
int32_t t_8 = (uint8_t)t_5->d[t_7];
v1 = t_8;
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_9 = f_string(v0);
S_json_tree_Tree * t_10 = f_text_json_tree(t_9);
return t_10;
}
if ((v1 == 123)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 8, 122641448999);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 4, 122641448999);
#endif
S_json_tree_Tree * t_13 = f_object_json_tree(t_11, t_12);
v2 = t_13;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_14 = f_open_json(v0, 123);
for (;;) { 
tn_ks = ks; tn_ksd = ksd;
uint8_t t_15 = f_next_key(v0);
if (!t_15) break;
tn_arr * t_16 = v2->f2;
tn_str * t_17 = v0->f6;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 8);
#else
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 4);
#endif
((tn_str * *)t_16->p)[t_16->len++] = t_17;
tn_arr * t_18 = v2->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_19 = f__value_json_tree__1(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 8);
#else
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 4);
#endif
((S_json_tree_Tree * *)t_18->p)[t_18->len++] = t_19;
}


return v2;
}
if ((v1 == 91)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(0, 8, 122641449008);
#else
tn_arr * t_20 = tn_arr_new(0, 4, 122641449008);
#endif
S_json_tree_Tree * t_21 = f_list_json_tree(t_20);
v3 = t_21;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_22 = f_open_json(v0, 91);
for (;;) { 
tn_ks = ks; tn_ksd = ksd;
uint8_t t_23 = f_next_item(v0);
if (!t_23) break;
tn_arr * t_24 = v3->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_25 = f__value_json_tree__1(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 8);
#else
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
#endif
((S_json_tree_Tree * *)t_24->p)[t_24->len++] = t_25;
}


return v3;
}
uint8_t t_26 = (v1 == 116);
if (!t_26) {
t_26 = (v1 == 102);
}
if (t_26) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_27 = f_bool_of(v0);
S_json_tree_Tree * t_28 = f_flag_json_tree(t_27);
return t_28;
}
uint8_t t_29 = (v1 == 110);
if (t_29) {
uint8_t t_30 = f_null_json(v0);
t_29 = t_30;
}
if (t_29) {
S_json_tree_Tree * t_31 = f_nothing_json_tree();
return t_31;
}
tn_ks = ks; tn_ksd = ksd;
tn_str * t_32 = f_number_text(v0);
S_json_tree_Tree * t_33 = f_literal_json_tree(t_32);
return t_33;
}
static tn_enum * f_read_json_tree(tn_str * v0) {
S_json_Reader * v1;
S_json_tree_Tree * v2;
S_json_Reader * t_1 = f_reader_json(v0);
v1 = t_1;
S_json_tree_Tree * t_2 = f__value_json_tree(v1);
v2 = t_2;
f_done_json(v1);
tn_str * t_3 = v1->f3;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_3, ((tn_str *)&s_4)))) {
tn_str * t_5 = v1->f3;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_49));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_49));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_49 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_49 *)t_6)->f0 = t_5;
#endif
return t_6;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_929f09d7));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_7)->f0 = v2;
#else
((V_929f09d7 *)t_7)->f0 = v2;
#endif
return t_7;
}
static inline int32_t f_place_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f2; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 122641449063, t_7, t_6->len);
tn_str * t_8 = ((tn_str * *)t_6->p)[t_7];
if (((uint8_t)tn_streq(t_8, v1))) {
return v2;
}
}

}

return (-1);
}
static inline uint8_t f_has_name_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
int32_t t_1 = f_place_json_tree(v0, v1);
return (t_1 >= 0);
}
static S_json_tree_Tree * f_part_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = f_place_json_tree(v0, v1);
v2 = t_1;
S_json_tree_Tree * t_2;
uint8_t t_3 = (v2 < 0);
switch (t_3) {
case INT64_C(1):
{
S_json_tree_Tree * t_4 = f_nothing_json_tree();
t_2 = t_4;
break;
}
default: {
tn_arr * t_5 = v0->f3;
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 122641449073, t_6, t_5->len);
S_json_tree_Tree * t_7 = ((S_json_tree_Tree * *)t_5->p)[t_6];
t_2 = t_7;
break;
}
}
return t_2;
}
static tn_str * f_text_of_json_tree(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2) {
S_json_tree_Tree * v3;
S_json_tree_Tree * t_1 = f_part_json_tree(v0, v1);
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
static inline uint8_t f_is_text_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_json_tree_Tree * t_2 = f_part_json_tree(v0, v1);
int32_t t_3 = t_2->f0;
uint8_t t_4 = (t_3 == 3);
tn_release(mark); tn_del_out(dr_1); return t_4;
}
static inline double f_number_of_json_tree(S_json_tree_Tree * v0) {
double t_1;
tn_str * t_2 = v0->f1;
uint8_t t_3 = tn_is_float(t_2, 122641449083);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
tn_str * t_5 = v0->f1;
double t_6 = tn_parse_float(t_5, 122641449083);
t_1 = t_6;
break;
}
default: {
t_1 = (0.0);
break;
}
}
return t_1;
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
tn_arr * t_21 = tn_del_arr_new(0, 2, 8, 4775, 122641449197);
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_24, l_25), 1, 1.0)) {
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
static inline float f__within_post_cost(float v0, float v1, float v2) {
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
static inline float f_lens_zoom(float v0) {
float v1;
int32_t v2;
if ((!((uint8_t)tn_lt_f32((0.0f), v0)))) {
return (1.0f);
}
v1 = (1.0f);
{
for (v2 = 0; v2 < 16; v2++) { 
v1 = (v1 - (((((v1 * v1) * v1) - (v1 * v1)) - v0) / ((((3.0f) * v1) * v1) - ((2.0f) * v1))));
}

}

float t_1 = f__within_post_cost(v1, (1.0f), (2.0f));
return t_1;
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
tn_arr * t_7 = t_6->f244;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 17146314768, t_8, t_7->len);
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
if (__builtin_expect(t_18 > INT32_MAX, 0)) tn_panic(117, 17146314777, t_18, 4);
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
if (__builtin_expect(t_23 == 0, 0)) tn_panic(2, 17146314780, 0, 0);
uint64_t t_24 = (v3 % t_23);
if (__builtin_expect(t_24 > INT32_MAX, 0)) tn_panic(117, 17146314780, t_24, 4);
t_21 = ((int32_t)t_24);
break;
}
}
t_20 = (t_21 == 1);
}
t_19 = t_20;
}
if (t_19) {
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_25), 0)) tn_panic(217, 17146314780, 0, 0);
v7 = t_25;
}
} else {
if ((v8 > (0.5))) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_26), 0)) tn_panic(217, 17146314781, 0, 0);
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
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, t_4, &t_5), 0)) tn_panic(217, 17146314791, 0, 0);
tn_str * t_6 = tn_slice(((tn_str *)&s_3), 0, (int64_t)t_5, 17146314791);
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_6, v2 }, 3);
return t_7;
}
static tn_str * f_text_places(double v0, int32_t v1) {
S_places__Split v2;
tn_str * v3;
int32_t v4;
int32_t v5;
S_places__Split t_1 = f__split_places(v0, v1);
v2 = t_1;
tn_str * t_2;
uint8_t t_3 = v2.f2;
uint8_t t_4 = t_3;
if (t_4) {
uint64_t t_5 = v2.f0;
uint8_t t_6 = (t_5 > UINT64_C(0));
if (!t_6) {
int32_t t_7 = v2.f1;
t_6 = (t_7 > 0);
}
t_4 = t_6;
}
uint8_t t_8 = t_4;
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 45,0 } };
t_2 = ((tn_str *)&s_9);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
t_2 = ((tn_str *)&s_10);
break;
}
}
v3 = t_2;
int32_t t_11 = v2.f1;
if ((t_11 == 0)) {
uint64_t t_12 = v2.f0;
tn_str * t_13 = tn_str_u64(t_12);
tn_str * t_14 = tn_concat(v3, t_13);
return t_14;
}
int32_t t_15 = v2.f1;
v4 = t_15;
v5 = v1;
for (;;) { 
if (!((v4 % 10) == 0)) break;
v4 = (v4 / 10);
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(v5, 1, &t_16), 0)) tn_panic(217, 17146314803, 0, 0);
v5 = t_16;
}


uint64_t t_17 = v2.f0;
tn_str * t_18 = tn_str_u64(t_17);
tn_str * t_19 = f__tail_places(v4, v5);
tn_str * t_20 = tn_concat_n((tn_str *[]){ v3, t_18, t_19 }, 3);
return t_20;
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
static tn_str * f_right(tn_str * v0, int32_t v1) {
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v1, t_1, &t_2), 0)) tn_panic(217, 17146314815, 0, 0);
tn_str * t_3 = f__gap_places(t_2);
tn_str * t_4 = tn_concat(t_3, v0);
return t_4;
}
static tn_str * f_left_places(tn_str * v0, int32_t v1) {
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v1, t_1, &t_2), 0)) tn_panic(217, 17146314816, 0, 0);
tn_str * t_3 = f__gap_places(t_2);
tn_str * t_4 = tn_concat(v0, t_3);
return t_4;
}
static tn_str * f__gap_places(int32_t v0) {
tn_str * v1;
int32_t v2;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
int32_t t_2 = v0;
{
for (v2 = 0; v2 < t_2; v2++) { 
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 32,0 } };
v1 = tn_append(v1, own1, ((tn_str *)&s_3)); own1 = 1;
}

}

own1 = 0;
return v1;
}
static inline int64_t f_plain_core(tn_str * v0, int64_t v1, int64_t v2) { return x_fdg_json_plain((const char *)v0->d, v1, v2); }
static inline uint8_t f_same_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_str * v4, int64_t v5) { return x_fdg_json_same((const char *)v0->d, v1, v2, v3, (const char *)v4->d, v5) != 0; }
static inline int64_t f_slot_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3) { return x_fdg_json_slot((const char *)v0->d, v1, v2, v3); }
static inline int64_t f_closing_core(tn_str * v0, int64_t v1, int64_t v2) { return x_fdg_json_closing((const char *)v0->d, v1, v2); }
static inline tn_str * f_unescape_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return tn_from_cstr(x_fdg_json_unescape((const char *)v0->d, v1, v2, v3, v4->p, v5)); }
static void f_fail(S_json_Reader * v0, tn_str * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f3;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_1, ((tn_str *)&s_2)))) {
return;
}
tn_str * t_3 = v0->f7;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_3, ((tn_str *)&s_4)))) {
tn_str * t_5 = v0->f7;
static const struct { int32_t len; char d[3]; } s_6 = { 2, { 58,32,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ t_5, ((tn_str *)&s_6), v1 }, 3);
tn_str * t_8 = tn_keep_ks(t_7, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t_8;
int32_t t_9 = v0->f2;
v0->f1 = t_9;
return;
}
v2 = 1;
v3 = 1;
int32_t t_10 = v0->f1;
int32_t t_11 = v0->f2;
int32_t t_12 = t_11 < t_10 ? t_11 : t_10;
int32_t t_13 = t_12;
if (tn_counts_in(v2, INT64_C(1), 0, t_13)) {
for (v4 = 0; v4 < t_13; v4++) { 
tn_str * t_14 = v0->f0;
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 17867735074, t_15, t_14->len);
int32_t t_16 = (uint8_t)t_14->d[t_15];
if ((t_16 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_17), 0)) tn_panic(217, 17867735078, 0, 0);
v3 = t_17;
}
}
} else {
for (v4 = 0; v4 < t_13; v4++) { 
tn_str * t_18 = v0->f0;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 17867735074, t_19, t_18->len);
int32_t t_20 = (uint8_t)t_18->d[t_19];
if ((t_20 == 10)) {
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_21), 0)) tn_panic(217, 17867735075, 0, 0);
v2 = t_21;
v3 = 1;
} else {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_22), 0)) tn_panic(217, 17867735078, 0, 0);
v3 = t_22;
}
}

}

static const struct { int32_t len; char d[7]; } s_23 = { 6, { 106,115,111,110,58,32,0 } };
static const struct { int32_t len; char d[10]; } s_24 = { 9, { 32,97,116,32,108,105,110,101,32,0 } };
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v2);
static const struct { int32_t len; char d[10]; } s_27 = { 9, { 44,32,99,111,108,117,109,110,32,0 } };
_Alignas(8) char b_28[72];
tn_str * t_29 = tn_str_int_at(b_28, v3);
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_23), v1, ((tn_str *)&s_24), t_26, ((tn_str *)&s_27), t_29 }, 6);
tn_str * t_31 = tn_keep_ks(t_30, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t_31;
int32_t t_32 = v0->f2;
v0->f1 = t_32;
}
static void f_expected(S_json_Reader * v0, tn_str * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 101,120,112,101,99,116,101,100,32,0 } };
static const struct { int32_t len; char d[16]; } s_4 = { 15, { 44,32,102,111,117,110,100,32,116,104,101,32,101,110,100,0 } };
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), v1, ((tn_str *)&s_4) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_5);
} else {
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 101,120,112,101,99,116,101,100,32,0 } };
static const struct { int32_t len; char d[10]; } s_7 = { 9, { 44,32,102,111,117,110,100,32,96,0 } };
tn_str * t_8 = v0->f0;
int32_t t_9 = v0->f1;
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 17867735089, t_10, t_8->len);
int32_t t_11 = (uint8_t)t_8->d[t_10];
tn_str * t_12 = tn_chr(t_11, 17867735089);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 96,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), v1, ((tn_str *)&s_7), t_12, ((tn_str *)&s_13) }, 5);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_14);
}
}
static inline uint8_t f_close_core(S_json_Reader * v0) {
int32_t t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 17867735094, 0, 0);
v0->f1 = t_2;
int32_t t_3 = v0->f4;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 17867735095, 0, 0);
v0->f4 = t_4;
v0->f5 = 0;
return 0;
}
static tn_str * f_known_core(S_json_Reader * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
tn_str * v4;
int64_t v5;
int32_t v6;
tn_str * v7;
tn_str * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f10;
v3 = t_1;
tn_str * t_2 = v0->f0;
v4 = t_2;
int32_t t_3 = v4->len;
v5 = ((int64_t)((int64_t)t_3));
int64_t t_4 = f_slot_core(v4, v5, ((int64_t)((int64_t)v1)), ((int64_t)(((int64_t)v2) - ((int64_t)v1))));
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 17867735106, t_4, 4);
v6 = ((int32_t)t_4);
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 17867735107, t_5, v3->len);
tn_str * t_6 = ((tn_str * *)v3->p)[t_5];
v7 = t_6;
int32_t t_7 = v7->len;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_8), 0)) tn_panic(217, 17867735108, 0, 0);
uint8_t t_9 = (t_7 == t_8);
if (t_9) {
int32_t t_10 = v7->len;
uint8_t t_11 = f_same_core(v4, v5, ((int64_t)((int64_t)v1)), ((int64_t)(((int64_t)v2) - ((int64_t)v1))), v7, ((int64_t)((int64_t)t_10)));
t_9 = t_11;
}
if (t_9) {
return v7;
}
tn_str * t_12 = tn_slice(v4, v1, (int64_t)v2, 17867735109);
v8 = t_12;
int32_t t_13 = v7->len;
if ((t_13 == 0)) {
int64_t t_14 = (int64_t)v6;
tn_str * t_15 = tn_keep_ks(v8, ks);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 17867735110, t_14, v3->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(((tn_str * *)v3->p)[t_14]), D); }
((tn_str * *)v3->p)[t_14] = t_15;
}
return v8;
}
static inline int32_t f_hex4(tn_str * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_1), 0)) tn_panic(217, 17867735115, 0, 0);
if ((t_1 > v2)) {
return (-1);
}
v3 = 0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_2), 0)) tn_panic(217, 17867735117, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
{
for (v4 = v1; v4 < t_3; v4++) { 
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 17867735118, t_5, l_4);
int32_t t_6 = (uint8_t)((char *)d_4)[t_5];
v5 = t_6;
v6 = (-1);
uint8_t t_7 = (v5 >= 48);
if (t_7) {
t_7 = (v5 <= 57);
}
if (t_7) {
v6 = (v5 - 48);
} else {
uint8_t t_8 = (v5 >= 97);
if (t_8) {
t_8 = (v5 <= 102);
}
if (t_8) {
v6 = ((v5 - 97) + 10);
} else {
uint8_t t_9 = (v5 >= 65);
if (t_9) {
t_9 = (v5 <= 70);
}
if (t_9) {
v6 = ((v5 - 65) + 10);
}
}
}
if ((v6 < 0)) {
return (-1);
}
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v3, 16, &t_10), 0)) tn_panic(217, 17867735128, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v6, &t_11), 0)) tn_panic(217, 17867735128, 0, 0);
v3 = t_11;
}

}

return v3;
}
static void f_write_lambda_game_data(void * v0, S_game_data__Out * v1) {
S_game_data_Node * t_1 = *(S_game_data_Node * *)((char *)v0 + 8);
f__write_game_data(v1, t_1);
}
static inline double f_card_shares_lambda(void * v0, int32_t v1) {
double t_1;
uint8_t t_2 = ((v1 % 2) == 1);
switch (t_2) {
case INT64_C(1):
{
tn_arr * t_3 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_4 = (int64_t)(v1 / 2);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 2684354767, t_4, t_3->len);
double t_5 = ((double *)t_3->p)[t_4];
t_1 = t_5;
break;
}
default: {
tn_arr * t_6 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_7 = (int64_t)(v1 / 2);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 2684354767, t_7, t_6->len);
double t_8 = ((double *)t_6->p)[t_7];
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = *(tn_arr * *)((char *)v0 + 16);
#else
tn_arr * t_9 = *(tn_arr * *)((char *)v0 + 12);
#endif
int64_t t_10 = (int64_t)(v1 / 2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 2684354767, t_10, t_9->len);
double t_11 = ((double *)t_9->p)[t_10];
t_1 = (t_8 + t_11);
break;
}
}
return t_1;
}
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
#ifndef FL_TYPE_fl_arr_bool
#define FL_TYPE_fl_arr_bool
typedef struct { bool *ptr; int64_t len; } fl_arr_bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_bool) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u64
#define FL_TYPE_fl_arr_u64
typedef struct { uint64_t *ptr; int64_t len; } fl_arr_u64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u64) == FL_ALIGNOF(int64_t));
#endif
fl_arr_str nemi_fdg_bench_recipe(fl_str recipe, fl_str profile, fl_arr_str rooms, fl_arr_str said, fl_arr_str sky);
fl_str nemi_fdg_bench_recipe_page(void);
bool nemi_fdg_bench_pose_name(fl_str s);
uint64_t nemi_fdg_bench_hash_start(void);
uint64_t nemi_fdg_bench_hash_end(uint64_t state, uint64_t size);
int32_t nemi_fdg_bench_inputs_known(fl_str memo, fl_arr_str names, fl_arr_long sizes, fl_arr_str times, fl_arr_u64 hashes, fl_arr_bool known);
fl_str nemi_fdg_bench_inputs_text(fl_arr_str names, fl_arr_long sizes, fl_arr_str times, fl_arr_u64 hashes);
fl_arr_str nemi_fdg_bench_inputs_changed(fl_str baked, fl_arr_str names, fl_arr_long sizes, fl_arr_u64 hashes);
fl_arr_str nemi_fdg_bench_merged(fl_arr_str names, fl_arr_str notes, fl_arr_f64 ms, fl_arr_f64 sums);
fl_str nemi_fdg_bench_trace_line(fl_arr_str names, fl_arr_f64 ms, int64_t number, int64_t serial, double at, double interval, double body, bool startup, fl_str context);
fl_arr_str nemi_fdg_bench_slow(fl_arr_str names, fl_arr_str notes, fl_arr_str workers, fl_arr_str told, fl_arr_f64 ms, int64_t number, double at, double interval, double body, bool startup);
fl_str nemi_fdg_bench_report(double threshold, double longest, double longest_stream, fl_arr_long counts, fl_arr_long bars, fl_arr_long startup_bars, fl_arr_f32 intervals, fl_arr_str names, fl_arr_f64 totals, fl_arr_f64 longests, fl_arr_long frames, fl_arr_long slow_frames, fl_arr_str worst);
void nemi_fdg_bench_card_shares(fl_arr_f64 starts, fl_arr_f64 ms, fl_arr_int row, fl_arr_f32 a3);
fl_str nemi_fdg_bench_card_line(int64_t frame, double ms, int32_t encoders, fl_arr_str names, fl_arr_f32 shares);
fl_str nemi_fdg_bench_card_report(int64_t frames, int64_t dropped, fl_arr_f32 frame_ms, fl_arr_str names, fl_arr_long encoders, fl_arr_int counts, fl_arr_f32 ms);
fl_arr_str nemi_fdg_bench_walk_lines(fl_arr_f32 intervals, fl_arr_str names, fl_arr_int counts, fl_arr_f32 ms, fl_arr_str card_names, fl_arr_int card_counts, fl_arr_f32 card_ms, bool timed, int32_t top);
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_bench_recipe(fl_str fl_a0, fl_str fl_a1, fl_arr_str fl_a2, fl_arr_str fl_a3, fl_arr_str fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		tn_arr * q4 = tn_lib_strs((fl_a4).ptr, (fl_a4).len);
		tn_arr * x = f_bench_recipe_check(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_bench_recipe_page(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * x = f_bench_recipe_page();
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
__attribute__((visibility("default"))) bool nemi_fdg_bench_pose_name(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_bench_pose_name(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_start(fl_str fl_a0, fl_arr_str fl_a1, fl_arr_int fl_a2, fl_arr_f64 fl_a3, fl_arr_f64 *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		int32_t r;
		tn_enum * x = f_bench_start(q0, q1, q2, q3);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f64){ (double *)(((V_caa9cd69_14 *)x)->f0)->p, (((V_caa9cd69_14 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_23 *)x)->f0)->d, (((V_93a359bc_23 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f64){ (double *)(((V_9cbc26ad_14 *)x)->f0)->p, (((V_9cbc26ad_14 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_23 *)x)->f0)->d, (((V_ea9277c9_23 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_start_numbers(fl_str fl_a0, fl_arr_f64 *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t r;
		tn_enum * x = f_bench_start_numbers(q0);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f64){ (double *)(((V_caa9cd69_14 *)x)->f0)->p, (((V_caa9cd69_14 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_23 *)x)->f0)->d, (((V_93a359bc_23 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f64){ (double *)(((V_9cbc26ad_14 *)x)->f0)->p, (((V_9cbc26ad_14 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_23 *)x)->f0)->d, (((V_ea9277c9_23 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) uint64_t nemi_fdg_bench_hash(uint64_t fl_a0, fl_arr_u8 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q0 = (uint64_t)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		uint64_t x = f_bench_hash(q0, q1);
		tn_lib_ok();
		uint64_t r = (uint64_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	uint64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) uint64_t nemi_fdg_bench_hash_start(void) {
	tn_lib_ok();
	uint64_t x = f_bench_hash_start();
	return (uint64_t)(x);
}
__attribute__((visibility("default"))) uint64_t nemi_fdg_bench_hash_end(uint64_t fl_a0, uint64_t fl_a1) {
	tn_lib_ok();
	uint64_t x = f_bench_hash_end((uint64_t)(fl_a0), (uint64_t)(fl_a1));
	return (uint64_t)(x);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_inputs_known(fl_str fl_a0, fl_arr_str fl_a1, fl_arr_long fl_a2, fl_arr_str fl_a3, fl_arr_u64 fl_a4, fl_arr_bool fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(bool));
		int32_t x = f_bench_inputs_known(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_bench_inputs_text(fl_arr_str fl_a0, fl_arr_long fl_a1, fl_arr_str fl_a2, fl_arr_u64 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint64_t));
		tn_str * x = f_bench_inputs_text(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_bench_inputs_changed(fl_str fl_a0, fl_arr_str fl_a1, fl_arr_long fl_a2, fl_arr_u64 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint64_t));
		tn_arr * x = f_bench_inputs_changed(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_light_recipe(fl_str fl_a0, fl_str *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t r;
		tn_enum * x = f_bench_light_recipe(q0);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_str){ tn_lib_cstr(((V_93a359bc_20 *)x)->f0), (((V_93a359bc_20 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_21 *)x)->f0)->d, (((V_93a359bc_21 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_str){ tn_lib_cstr(((V_ea9277c9_20 *)x)->f0), (((V_ea9277c9_20 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_21 *)x)->f0)->d, (((V_ea9277c9_21 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_bar(double fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		int32_t x = f_bench_bar(q0);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_bench_merged(fl_arr_str fl_a0, fl_arr_str fl_a1, fl_arr_f64 fl_a2, fl_arr_f64 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		tn_arr * x = f_bench_merged(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_bench_trace_line(fl_arr_str fl_a0, fl_arr_f64 fl_a1, int64_t fl_a2, int64_t fl_a3, double fl_a4, double fl_a5, double fl_a6, bool fl_a7, fl_str fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		double q4 = (double)(fl_a4);
		double q5 = (double)(fl_a5);
		double q6 = (double)(fl_a6);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		tn_str * q8 = tn_lib_str((fl_a8).ptr, (fl_a8).len);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(double));
		tn_str * x = f_bench_trace_line(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_bench_slow(fl_arr_str fl_a0, fl_arr_str fl_a1, fl_arr_str fl_a2, fl_arr_str fl_a3, fl_arr_f64 fl_a4, int64_t fl_a5, double fl_a6, double fl_a7, double fl_a8, bool fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		int64_t q5 = (int64_t)(fl_a5);
		double q6 = (double)(fl_a6);
		double q7 = (double)(fl_a7);
		double q8 = (double)(fl_a8);
		uint8_t q9 = (uint8_t)((fl_a9) != 0);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(double));
		tn_arr * x = f_bench_slow(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_bench_report(double fl_a0, double fl_a1, double fl_a2, fl_arr_long fl_a3, fl_arr_long fl_a4, fl_arr_long fl_a5, fl_arr_f32 fl_a6, fl_arr_str fl_a7, fl_arr_f64 fl_a8, fl_arr_f64 fl_a9, fl_arr_long fl_a10, fl_arr_long fl_a11, fl_arr_str fl_a12) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		double q1 = (double)(fl_a1);
		double q2 = (double)(fl_a2);
		tn_arr * q7 = tn_lib_strs((fl_a7).ptr, (fl_a7).len);
		tn_arr * q12 = tn_lib_strs((fl_a12).ptr, (fl_a12).len);
		int room = tn_lib_room(8);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int64_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(double));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(double));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(int64_t));
		tn_arr * q11 = tn_lib_view_in(&room, (fl_a11).ptr, (fl_a11).len, sizeof(int64_t));
		tn_str * x = f_bench_report(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12);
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
__attribute__((visibility("default"))) void nemi_fdg_bench_card_shares(fl_arr_f64 fl_a0, fl_arr_f64 fl_a1, fl_arr_int fl_a2, fl_arr_f32 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(double));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		f_bench_card_shares(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_bench_card_line(int64_t fl_a0, double fl_a1, int32_t fl_a2, fl_arr_str fl_a3, fl_arr_f32 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		double q1 = (double)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_str * x = f_bench_card_line(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_bench_card_report(int64_t fl_a0, int64_t fl_a1, fl_arr_f32 fl_a2, fl_arr_str fl_a3, fl_arr_long fl_a4, fl_arr_int fl_a5, fl_arr_f32 fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		int room = tn_lib_room(4);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_str * x = f_bench_card_report(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_bench_walk_lines(fl_arr_f32 fl_a0, fl_arr_str fl_a1, fl_arr_int fl_a2, fl_arr_f32 fl_a3, fl_arr_str fl_a4, fl_arr_int fl_a5, fl_arr_f32 fl_a6, bool fl_a7, int32_t fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		tn_arr * q4 = tn_lib_strs((fl_a4).ptr, (fl_a4).len);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		int32_t q8 = (int32_t)(fl_a8);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_arr * x = f_bench_walk_lines(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
