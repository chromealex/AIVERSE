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
typedef struct S_bench_body_BodyWay S_bench_body_BodyWay;
typedef struct S_bench_body_BodyState S_bench_body_BodyState;
typedef struct S_bench_body_WornMove S_bench_body_WornMove;
typedef struct S_bench_body_BodyStep S_bench_body_BodyStep;
typedef struct S_bench_recipe__Check S_bench_recipe__Check;
typedef struct S_bench_stats_BenchFrame S_bench_stats_BenchFrame;
typedef struct S_bench_stats_BenchRun S_bench_stats_BenchRun;
typedef struct S_bench_stats__Row S_bench_stats__Row;
typedef struct S_bench_sun_SunView S_bench_sun_SunView;
typedef struct S_bench_sun__Spot S_bench_sun__Spot;
typedef struct S_bench_sun__Sun S_bench_sun__Sun;
typedef struct S_bench_tour_TourPlace S_bench_tour_TourPlace;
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
typedef struct S_gi_bounce_GiSky S_gi_bounce_GiSky;
typedef struct S_trees_Spot S_trees_Spot;
typedef struct S_places__Split S_places__Split;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
typedef struct S_0globals S_0globals;
typedef struct { int32_t tag; } tn_enum;
struct S_vec4 { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_vec4) == 16, "layout");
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
struct S_bench_body_BodyWay { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_body_BodyWay) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyWay, f11) == 44, "layout");
_Static_assert(sizeof(struct S_bench_body_BodyWay) == 48, "layout");
#endif
struct S_bench_body_BodyState { double f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; uint8_t f10; uint8_t f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_body_BodyState) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f8) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f9) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f10) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyState, f11) == 45, "layout");
_Static_assert(sizeof(struct S_bench_body_BodyState) == 48, "layout");
#endif
struct S_bench_body_WornMove { double f0; S_vec3 f1; S_vec3 f2; float f3; float f4; float f5; uint8_t f6; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_body_WornMove) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_WornMove, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_WornMove, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_WornMove, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_WornMove, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_WornMove, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_WornMove, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_WornMove, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_WornMove, f7) == 45, "layout");
_Static_assert(sizeof(struct S_bench_body_WornMove) == 48, "layout");
#endif
struct S_bench_sun_SunView { S_vec3 f0; S_vec3 f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_sun_SunView) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun_SunView, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun_SunView, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun_SunView, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun_SunView, f3) == 28, "layout");
_Static_assert(sizeof(struct S_bench_sun_SunView) == 32, "layout");
#endif
struct S_bench_sun__Spot { S_vec3 f0; S_vec3 f1; float f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_sun__Spot) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun__Spot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun__Spot, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun__Spot, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun__Spot, f3) == 28, "layout");
_Static_assert(sizeof(struct S_bench_sun__Spot) == 32, "layout");
#endif
struct S_bench_sun__Sun { S_vec3 f0; float f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_sun__Sun) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun__Sun, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun__Sun, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_sun__Sun, f2) == 16, "layout");
_Static_assert(sizeof(struct S_bench_sun__Sun) == 20, "layout");
#endif
struct S_bench_tour_TourPlace { S_vec3 f0; float f1; float f2; float f3; float f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_tour_TourPlace) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_tour_TourPlace, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_tour_TourPlace, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_tour_TourPlace, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_tour_TourPlace, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_tour_TourPlace, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_tour_TourPlace, f5) == 28, "layout");
_Static_assert(sizeof(struct S_bench_tour_TourPlace) == 32, "layout");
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
struct S_gi_bounce_GiSky { S_vec3 f0; S_vec3 f1; S_vec3 f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_bounce_GiSky) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f3) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f4) == 40, "layout");
_Static_assert(sizeof(struct S_gi_bounce_GiSky) == 44, "layout");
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
struct S_bench_body_BodyStep { S_bench_body_BodyState f0; S_vec3 f1; S_vec4 f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_bench_body_BodyStep) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyStep, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyStep, f1) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_bench_body_BodyStep, f2) == 60, "layout");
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
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_21;
_Static_assert((sizeof(V_93a359bc_21) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_21, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_22;
_Static_assert((sizeof(V_93a359bc_22) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_22, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_15;
_Static_assert((sizeof(V_caa9cd69_15) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_15, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_24;
_Static_assert((sizeof(V_93a359bc_24) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_24, f0) == 8, "layout");
#else
struct S_bench_stats__Row { double f1; double f2; tn_str * f0; };
struct S_json_Reader { tn_str * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; uint8_t f5; };
struct S_json_tree_Tree { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_10;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_10;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_21;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_22;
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
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_25;
#endif
typedef struct { int32_t tag; S_bench_body_BodyWay f0; } V_5fe46d81;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_5fe46d81) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(V_5fe46d81, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_26;
_Static_assert((sizeof(V_93a359bc_26) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_26, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_26;
#endif
typedef struct { int32_t tag; float f0; } V_78cd1142;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_78cd1142) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_78cd1142, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_40;
_Static_assert((sizeof(V_93a359bc_40) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_40, f0) == 8, "layout");
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_d67427f5;
_Static_assert((sizeof(V_d67427f5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_d67427f5, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_50;
_Static_assert((sizeof(V_93a359bc_50) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_50, f0) == 8, "layout");
typedef struct { int32_t tag; S_game_data_Node * f0; } V_f198052d;
_Static_assert((sizeof(V_f198052d) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_f198052d, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_78;
_Static_assert((sizeof(V_93a359bc_78) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_78, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_40;
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_929f09d7;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_50;
typedef struct { int32_t tag; S_game_data_Node * f0; } V_f8039ef8;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_78;
#endif
typedef struct { int32_t tag; S_vec3 f0; } V_81f28ee5;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_81f28ee5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_81f28ee5, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_95;
_Static_assert((sizeof(V_93a359bc_95) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_95, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_95;
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern double x_sin(double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sin") __attribute__((const));
#define x_exp exp
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
extern float x_cosf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cosf") __attribute__((const));
#define x_tanf tanf
#define x_asinf asinf
#define x_atan2f atan2f
#define x_powf powf
#define x_expf expf
#define x_fmodf fmodf
extern float x_remainderf(float, float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "remainderf");
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
#define x_fdg_json_out fdg_json_out
#define x_fdg_json_text fdg_json_text
#define x_fdg_json_take fdg_json_take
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
static void f__tell_all_bench(tn_arr * v0, void * v1);
static tn_enum * f_bench_day_load(tn_str * v0, tn_arr * v1, void * v2);
static void f_bench_day_mixed(tn_arr * v0, tn_arr * v1, float v2, tn_arr * v3);
static tn_enum * f_bench_tour_load(tn_str * v0);
static inline uint8_t f_bench_tour_joins(tn_arr * v0, uint8_t v1, int32_t v2);
static inline S_bench_tour_TourPlace f_bench_tour_sample(tn_arr * v0, tn_arr * v1, double v2, uint8_t v3, double v4);
static tn_enum * f_bench_body_wanted(tn_str * v0);
static tn_enum * f_bench_body_load(tn_str * v0, S_bench_body_BodyWay v1, float v2);
static S_bench_body_BodyStep * f_bench_body_step(S_bench_body_BodyState v0, S_bench_body_BodyWay v1, S_bench_body_WornMove v2);
static inline float f_bench_fly_faster(float v0, float v1);
static inline float f_bench_fly_first(float v0);
static inline float f_bench_fly_nearest(float v0, float v1);
static inline S_vec3 f_bench_fly_step(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, uint8_t v4, uint8_t v5, double v6);
static inline float f_bench_fly_above(float v0, float v1, float v2, float v3, float v4);
static tn_enum * f_bench_sun_study(S_bench_sun_SunView v0, tn_str * v1, void * v2);
static tn_enum * f_bench_switches_load(tn_str * v0, tn_str * v1, int32_t v2, int32_t v3, float v4, float v5, void * v6, void * v7);
static inline int32_t f_bench_switch_pick(tn_arr * v0, S_vec3 v1, S_vec3 v2, float v3);
static inline uint8_t f_bench_switch_fade(tn_arr * v0, tn_arr * v1, float v2, double v3);
static inline uint8_t f_bench_switch_means(tn_str * v0, tn_str * v1, tn_str * v2);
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
static tn_str * f_quoted(tn_str * v0);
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
static inline double f_sin(double v0);
static inline double f_exp(double v0);
static inline S_vec3 f_unit_model_draft(S_vec3 v0);
static inline S_vec4 f_turned_by(S_vec4 v0, S_vec4 v1);
static inline S_vec4 f_turn_model_draft(S_vec3 v0, float v1);
static inline float f_fmodf_bench_body(float v0, float v1);
static inline float f_powf_bench_body(float v0, float v1);
static inline float f__held_bench_body(float v0, float v1, float v2);
static inline float f__number_bench_body(S_json_tree_Tree * v0, tn_str * v1, float v2);
static tn_enum * f_wanted_bench_body(tn_str * v0);
static tn_enum * f_load_bench_body(tn_str * v0, S_bench_body_BodyWay v1, float v2);
static inline float f__wobble_bench_body(double v0, float v1);
static inline float f__near_bench_body(double v0, double v1);
static S_bench_body_BodyStep * f_step_bench_body(S_bench_body_BodyState v0, S_bench_body_BodyWay v1, S_bench_body_WornMove v2);
static tn_str * f__wrong_bench_day(tn_str * v0);
static inline S_vec3 f__at_bench_day(tn_arr * v0, int32_t v1);
static void f__set_bench_day(tn_arr * v0, int32_t v1, S_vec3 v2);
static tn_enum * f__three_bench_day(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2, tn_arr * v3, int32_t v4);
static tn_enum * f__one_bench_day(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2, float v3, float v4, float v5);
static tn_enum * f_load_bench_day(tn_str * v0, tn_arr * v1, tn_arr * v2);
static void f_mixed_bench_day(tn_arr * v0, tn_arr * v1, float v2, tn_arr * v3);
static inline float f_held_bench_fly(float v0);
static inline float f_faster(float v0, float v1);
static inline float f_first_bench_fly(float v0);
static inline float f_nearest_bench_fly(float v0, float v1);
static inline S_vec3 f__unit_bench_fly(S_vec3 v0);
static inline S_vec3 f_step_bench_fly(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, uint8_t v4, uint8_t v5, double v6);
static inline float f_above_bench_fly(float v0, float v1, float v2, float v3, float v4);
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
static inline float f__number_bench_sun(S_json_tree_Tree * v0, double v1);
static inline uint8_t f__finite_bench_sun(float v0);
static inline S_vec3 f__unit_bench_sun(S_vec3 v0);
static inline S_vec3 f__ray_bench_sun(S_bench_sun_SunView v0, float v1, float v2);
static inline S_bench_sun__Spot f__spot_bench_sun(S_vec3 v0, S_vec3 v1, S_vec4 v2, uint8_t v3, float v4);
static inline uint8_t f__missed_bench_sun(S_vec4 v0);
static inline S_vec3 f__way_bench_sun(int32_t v0, int32_t v1);
static inline float f__light_bench_sun(S_bench_sun__Spot v0, S_vec3 v1, void * v2);
static tn_str * f__row_bench_sun(S_vec3 v0, int32_t v1);
static tn_enum * f_study(S_bench_sun_SunView v0, tn_str * v1, void * v2);
static S_json_tree_Tree * f__first_bench_switches(S_json_tree_Tree * v0, tn_arr * v1);
static inline float f__number_bench_switches(S_json_tree_Tree * v0, tn_str * v1, double v2);
static tn_arr * f__three_bench_switches(S_json_tree_Tree * v0);
static inline uint8_t f__flag_bench_switches(S_json_tree_Tree * v0);
static tn_arr * f__items_bench_switches(S_json_tree_Tree * v0);
static tn_enum * f__written_bench_switches(S_json_tree_Tree * v0);
static inline S_vec3 f__facing_bench_switches(tn_arr * v0);
static tn_enum * f_load_bench_switches(tn_str * v0, tn_str * v1, int32_t v2, int32_t v3, float v4, float v5, tn_arr * v6, tn_arr * v7);
static inline float f__score_bench_switches(S_vec3 v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, float v4);
static inline int32_t f_pick_bench_switches(tn_arr * v0, S_vec3 v1, S_vec3 v2, float v3);
static inline uint8_t f_fade_bench_switches(tn_arr * v0, tn_arr * v1, float v2, double v3);
static tn_str * f__file_bench_switches(tn_str * v0);
static inline uint8_t f_means(tn_str * v0, tn_str * v1, tn_str * v2);
static inline float f_asinf_bench_tour(float v0);
static inline float f_atan2f_bench_tour(float v0, float v1);
static inline float f_remainderf_bench_tour(float v0, float v1);
static inline uint8_t f__finite_bench_tour(float v0);
static inline double f__number_bench_tour(S_json_tree_Tree * v0, double v1);
static tn_enum * f__three_bench_tour(S_json_tree_Tree * v0, tn_str * v1);
static inline S_vec3 f__between_bench_tour(S_vec3 v0, S_vec3 v1);
static inline float f__size_bench_tour(S_vec3 v0);
static tn_enum * f__camera_bench_tour(S_json_tree_Tree * v0, tn_str * v1, float v2, tn_arr * v3);
static tn_enum * f_load_bench_tour(tn_str * v0);
static inline S_vec3 f__target_bench_tour(tn_arr * v0, int32_t v1);
static inline S_vec3 f__arm_bench_tour(float v0, float v1, float v2);
static inline S_vec3 f__eye_bench_tour(tn_arr * v0, int32_t v1);
static inline float f__far_bench_tour(S_vec3 v0, S_vec3 v1);
static inline uint8_t f_joins(tn_arr * v0, uint8_t v1, int32_t v2);
static inline float f__part_bench_tour(tn_arr * v0, int32_t v1, int32_t v2);
static inline float f__change_bench_tour(tn_arr * v0, int32_t v1, int32_t v2);
static inline float f__shared_bench_tour(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, float v4);
static inline float f__curved_bench_tour(tn_arr * v0, tn_arr * v1, int32_t v2, float v3, int32_t v4, uint8_t v5, uint8_t v6);
static inline S_bench_tour_TourPlace f_sample_bench_tour(tn_arr * v0, tn_arr * v1, double v2, uint8_t v3, double v4);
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
static tn_str * f_quote_json(tn_str * v0);
static void * f_writer(void);
static tn_str * f_written_json(void * v0);
static void f_put_str_json(void * v0, tn_str * v1);
static S_json_tree_Tree * f_nothing_json_tree(void);
static S_json_tree_Tree * f_flag_json_tree(uint8_t v0);
static S_json_tree_Tree * f_text_json_tree(tn_str * v0);
static S_json_tree_Tree * f_literal_json_tree(tn_str * v0);
static S_json_tree_Tree * f_list_json_tree(tn_arr * v0);
static S_json_tree_Tree * f_object_json_tree(tn_arr * v0, tn_arr * v1);
static S_json_tree_Tree * f__value_json_tree(S_json_Reader * v0);
static tn_enum * f_read_json_tree(tn_str * v0);
static void f__put_json_tree(tn_arr * v0, S_json_tree_Tree * v1);
static tn_str * f_write_json_tree(S_json_tree_Tree * v0);
static inline int32_t f_place_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static inline uint8_t f_has_name_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static S_json_tree_Tree * f_part_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static tn_str * f_text_of_json_tree(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2);
static inline uint8_t f_is_text_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static inline double f_number_of_json_tree(S_json_tree_Tree * v0);
static tn_str * f_places_json_tree(double v0, int32_t v1);
static tn_str * f__large_json_tree(double v0, int32_t v1);
static inline uint8_t f__colour_gi_bounce(S_vec3 v0);
static inline uint8_t f__power_gi_bounce(float v0);
static inline uint8_t f_good_sky_gi_bounce(S_gi_bounce_GiSky v0);
static inline uint8_t f__unit_gi_bounce(S_vec3 v0);
static inline uint8_t f_finite_gi_lattice(float v0);
static inline uint8_t f_finite3_gi_lattice(S_vec3 v0);
static inline float f__within_post_cost(float v0, float v1, float v2);
static inline float f_lens_zoom(float v0);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static inline S_places__Split f__split_places(double v0, int32_t v1);
static tn_str * f__tail_places(int32_t v0, int32_t v1);
static tn_str * f_text_places(double v0, int32_t v1);
static tn_str * f_fixed_places(double v0, int32_t v1);
static tn_str * f_right(tn_str * v0, int32_t v1);
static tn_str * f_left_places(tn_str * v0, int32_t v1);
static tn_str * f__gap_places(int32_t v0);
static void * f_out_core(void);
static void f_text_core(void * v0, tn_str * v1, int64_t v2);
static tn_str * f_take_core(void * v0);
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
static inline S_vec3 f_shader_swz_vec4_xyz(S_vec4 v0);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_new_vec3_float(float v0);
static inline S_vec3 f_shader_neg_vec3(S_vec3 v0);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline float f_shader_fn_tan_float(float v0);
static inline float f_shader_fn_sin_float(float v0);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline float f_shader_fn_exp_float(float v0);
static inline S_vec3 f_shader_fn_cross_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline float f_shader_fn_cos_float(float v0);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static void f_quoted_lambda(void * v0, S_game_data__Out * v1);
static void f_write_lambda_game_data(void * v0, S_game_data__Out * v1);
static inline double f_card_shares_lambda(void * v0, int32_t v1);
struct c_mesh_reduce_232 { S_json_tree_Tree * * p_22; tn_u8 *o_22; };
static void w_mesh_reduce_216(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_232 *c = c_;
S_json_tree_Tree * * p_22 = c->p_22; tn_u8 *o_22 = c->o_22;
S_json_tree_Tree * v6;
for (int64_t i_22 = lo; i_22 < hi; i_22++) {
v6 = p_22[i_22];
uint8_t t_23 = f__within_bench_recipe(v6, (0.0), (1.0));
if ((!t_23)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_233 { S_json_tree_Tree * * p_24; tn_u8 *o_24; };
static void w_mesh_reduce_217(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_233 *c = c_;
S_json_tree_Tree * * p_24 = c->p_24; tn_u8 *o_24 = c->o_24;
S_json_tree_Tree * v4;
for (int64_t i_24 = lo; i_24 < hi; i_24++) {
v4 = p_24[i_24];
uint8_t t_25 = f__whole_within(v4, (1.0), (256.0));
if ((!t_25)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_234 { S_json_tree_Tree * * p_26; tn_u8 *o_26; };
static void w_mesh_reduce_218(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_234 *c = c_;
S_json_tree_Tree * * p_26 = c->p_26; tn_u8 *o_26 = c->o_26;
S_json_tree_Tree * v4;
for (int64_t i_26 = lo; i_26 < hi; i_26++) {
v4 = p_26[i_26];
double t_27 = f_number_of_json_tree(v4);
if (((uint8_t)tn_lt_f64(t_27, (0.0)))) { *acc = 1; return; }
}
}
struct c_mesh_reduce_235 { int32_t * p_28; double *o_28; S_bench_stats_BenchFrame * v0; };
static void w_mesh_reduce_219(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_235 *c = c_;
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
struct c_mesh_reduce_236 { int32_t * p_32; int32_t *o_32; };
static void w_mesh_reduce_220(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_236 *c = c_;
int32_t * p_32 = c->p_32; int32_t *o_32 = c->o_32;
int32_t v9;
for (int64_t i_32 = lo; i_32 < hi; i_32++) {
v9 = p_32[i_32];
o_32[i_32] = (v9 % 2);
}
}
struct c_mesh_reduce_237 { S_bench_stats__Row * * p_33; double *o_33; };
static void w_mesh_reduce_221(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_237 *c = c_;
S_bench_stats__Row * * p_33 = c->p_33; double *o_33 = c->o_33;
S_bench_stats__Row * v7;
for (int64_t i_33 = lo; i_33 < hi; i_33++) {
v7 = p_33[i_33];
double t_34 = v7->f1;
o_33[i_33] = (- t_34);
}
}
struct c_mesh_reduce_238 { S_bench_sun__Sun * p_35; float *o_35; };
static void w_mesh_reduce_222(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_238 *c = c_;
S_bench_sun__Sun * p_35 = c->p_35; float *o_35 = c->o_35;
S_bench_sun__Sun v27;
for (int64_t i_35 = lo; i_35 < hi; i_35++) {
v27 = p_35[i_35];
float t_36 = v27.f1;
o_35[i_35] = (- t_36);
}
}
struct c_mesh_reduce_239 { double * p_37; tn_u8 *o_37; };
static void w_mesh_reduce_223(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_239 *c = c_;
double * p_37 = c->p_37; tn_u8 *o_37 = c->o_37;
double v9;
for (int64_t i_37 = lo; i_37 < hi; i_37++) {
v9 = p_37[i_37];
uint8_t t_38 = f__finite_bench_walk(v9);
if ((!t_38)) { *acc = 1; return; }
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
tn_arr * t_1 = tn_arr_new(0, 8, 66538438698);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 66538438698);
#endif
v4 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 66538438699);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 66538438699);
#endif
v5 = t_2;
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 5182, 66538438700);
v6 = t_3;
f_merged_bench_stats(v0, v1, v2, v4, v5, v6);
int32_t t_4 = v6->len;
int32_t t_5 = t_4;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
int64_t l_7 = v6->len; void *d_7 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6) && tn_fits(INT64_C(0), 0, t_5, l_7), 1), 1, 1.0)) {
for (v7 = 0; v7 < t_5; v7++) {
int64_t t_8 = (int64_t)v7;
double t_9 = ((double *)d_7)[(int64_t)v7];
((double *)d_6)[t_8] = t_9;
}
} else {
for (v7 = 0; v7 < t_5; v7++) {
int64_t t_10 = (int64_t)v7;
int64_t t_11 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_7, 0)) tn_panic(1, 66538438702, t_11, l_7);
double t_12 = ((double *)d_7)[t_11];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 66538438702, t_10, l_6);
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
tn_arr * t_1 = tn_arr_new(0, 8, 66538438711);
tn_arr * t_2 = tn_arr_new(0, 8, 66538438711);
tn_arr * t_3 = tn_arr_new(0, 8, 66538438711);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 66538438711);
tn_arr * t_2 = tn_arr_new(0, 4, 66538438711);
tn_arr * t_3 = tn_arr_new(0, 4, 66538438711);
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
tn_arr * t_1 = tn_arr_new(0, 8, 66538438715);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 66538438715);
#endif
v10 = t_1;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
S_bench_stats_BenchFrame * t_3 = f__frame_bench(v0, v1, v2, v3, v4, v5, INT64_C(0), v6, v7, v8, v9, ((tn_str *)&s_2));
tn_str * t_4 = f_slow(t_3, v10);
v11 = t_4;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(1, 8, 66538438717);
#else
tn_arr * t_5 = tn_arr_new(1, 4, 66538438717);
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
static void f__tell_all_bench(tn_arr * v0, void * v1) {
tn_str * v2;
tn_arr * t_1 = v0;
for (int64_t it_1 = 0; it_1 < t_1->len; it_1++) {
v2 = ((tn_str * *)t_1->p)[it_1];
((void (*)(void *, tn_str *))*(void **)v1)(v1, v2);
}


}
static tn_enum * f_bench_day_load(tn_str * v0, tn_arr * v1, void * v2) {
tn_arr * v3;
tn_str * v4;
tn_arr * v5;
tn_arr * v6;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 66538438742);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 66538438742);
#endif
v3 = t_1;
tn_arr * t_2;
tn_enum * t_3 = f_load_bench_day(v0, v1, v3);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_caa9cd69_10 *)t_4)->f0;
#else
v5 = ((V_9cbc26ad_10 *)t_4)->f0;
#endif
t_2 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_10 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_10));
#else
v4 = ((V_ea9277c9_10 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_5)->f0 = v4;
#else
((V_ea9277c9_10 *)t_5)->f0 = v4;
#endif
return t_5;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t_2;
f__tell_all_bench(v3, v2);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_caa9cd69_10));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_9cbc26ad_10));
#endif
t_6->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_10 *)t_6)->f0 = v6;
#else
((V_9cbc26ad_10 *)t_6)->f0 = v6;
#endif
return t_6;
}
static void f_bench_day_mixed(tn_arr * v0, tn_arr * v1, float v2, tn_arr * v3) {
f_mixed_bench_day(v0, v1, v2, v3);
}
static tn_enum * f_bench_tour_load(tn_str * v0) {
tn_enum * t_1 = f_load_bench_tour(v0);
return t_1;
}
static inline uint8_t f_bench_tour_joins(tn_arr * v0, uint8_t v1, int32_t v2) {
uint8_t t_1 = f_joins(v0, v1, v2);
return t_1;
}
static inline S_bench_tour_TourPlace f_bench_tour_sample(tn_arr * v0, tn_arr * v1, double v2, uint8_t v3, double v4) {
S_bench_tour_TourPlace t_1 = f_sample_bench_tour(v0, v1, v2, v3, v4);
return t_1;
}
static tn_enum * f_bench_body_wanted(tn_str * v0) {
tn_enum * t_1 = f_wanted_bench_body(v0);
return t_1;
}
static tn_enum * f_bench_body_load(tn_str * v0, S_bench_body_BodyWay v1, float v2) {
tn_enum * t_1 = f_load_bench_body(v0, v1, v2);
return t_1;
}
static S_bench_body_BodyStep * f_bench_body_step(S_bench_body_BodyState v0, S_bench_body_BodyWay v1, S_bench_body_WornMove v2) {
S_bench_body_BodyStep * t_1 = f_step_bench_body(v0, v1, v2);
return t_1;
}
static inline float f_bench_fly_faster(float v0, float v1) {
float t_1 = f_faster(v0, v1);
return t_1;
}
static inline float f_bench_fly_first(float v0) {
float t_1 = f_first_bench_fly(v0);
return t_1;
}
static inline float f_bench_fly_nearest(float v0, float v1) {
float t_1 = f_nearest_bench_fly(v0, v1);
return t_1;
}
static inline S_vec3 f_bench_fly_step(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, uint8_t v4, uint8_t v5, double v6) {
S_vec3 t_1 = f_step_bench_fly(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline float f_bench_fly_above(float v0, float v1, float v2, float v3, float v4) {
float t_1 = f_above_bench_fly(v0, v1, v2, v3, v4);
return t_1;
}
static tn_enum * f_bench_sun_study(S_bench_sun_SunView v0, tn_str * v1, void * v2) {
tn_enum * t_1 = f_study(v0, v1, v2);
return t_1;
}
static tn_enum * f_bench_switches_load(tn_str * v0, tn_str * v1, int32_t v2, int32_t v3, float v4, float v5, void * v6, void * v7) {
tn_arr * v8;
tn_arr * v9;
tn_str * v10;
tn_arr * v11;
tn_arr * v12;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 66538438775);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 66538438775);
#endif
v8 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 66538438776);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 66538438776);
#endif
v9 = t_2;
tn_arr * t_3;
tn_enum * t_4 = f_load_bench_switches(v0, v1, v2, v3, v4, v5, v8, v9);
tn_enum * t_5 = t_4;
switch (t_5->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_caa9cd69_15 *)t_5)->f0;
#else
v11 = ((V_9cbc26ad_15 *)t_5)->f0;
#endif
t_3 = v11;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_24 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_24));
#else
v10 = ((V_ea9277c9_24 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_6)->f0 = v10;
#else
((V_ea9277c9_24 *)t_6)->f0 = v10;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v12 = t_3;
f__tell_all_bench(v8, v6);
f__tell_all_bench(v9, v7);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_caa9cd69_15));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_7)->f0 = v12;
#else
((V_9cbc26ad_15 *)t_7)->f0 = v12;
#endif
return t_7;
}
static inline int32_t f_bench_switch_pick(tn_arr * v0, S_vec3 v1, S_vec3 v2, float v3) {
int32_t t_1 = f_pick_bench_switches(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_bench_switch_fade(tn_arr * v0, tn_arr * v1, float v2, double v3) {
uint8_t t_1 = f_fade_bench_switches(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_bench_switch_means(tn_str * v0, tn_str * v1, tn_str * v2) {
uint8_t t_1 = f_means(v0, v1, v2);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 9395241037, t_3, t_2->len);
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
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 9395241060, t_8, t_7->len);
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
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9395241061, t_13, t_12->len);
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
tn_arr * t_14 = tn_arr_slice(t_7, t_12, (int64_t)t_13, 1, 5172, 9395241303);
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
static tn_enum * f_parse_game_data(tn_str * v0) {
tn_arr * v1;
tn_arr * v2;
tn_arr * v3;
tn_str * v4;
int32_t t_1 = v0->len;
int32_t t_2 = f_most_rows(t_1);
tn_arr * t_3 = tn_arr_fill(t_2, (S_game_data_TextSpot[]){ ((S_game_data_TextSpot){ .f0 = 0, .f1 = 0, .f2 = 0, .f3 = 0 }) }, sizeof(S_game_data_TextSpot), 9395241327);
v1 = t_3;
tn_arr * t_4 = f_bytes_of_game_data(v0);
v2 = t_4;
int32_t t_5 = v2->len;
tn_arr * t_6 = tn_del_arr_fill(t_5, &(uint8_t){ 0 }, 1, 5172, 9395241329);
v3 = t_6;
tn_str * t_7 = f_scan_game_data(v2, v1, v3);
v4 = t_7;
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v4, ((tn_str *)&s_8)))) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_78));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_78));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_78 *)t_9)->f0 = v4;
#else
((V_ea9277c9_78 *)t_9)->f0 = v4;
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
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, t_3, &t_4), 0)) tn_panic(217, 9395241343, 0, 0);
int32_t t_5 = v2->len;
if ((t_4 <= t_5)) {
int32_t t_6 = v1->len;
int32_t t_7 = t_6;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
int64_t l_9 = v1->len; void *d_9 = (void *)v1->d;
int64_t t_10 = v3;
int64_t t_11 = INT64_C(0) + t_10;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_11, 0, t_7) && tn_fits(t_11, 0, t_7, l_8), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_7; v4++) {
int64_t t_12 = ((int64_t)v3 + (int64_t)v4);
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_9, 0)) tn_panic(1, 9395241344, t_13, l_9);
int32_t t_14 = (uint8_t)((char *)d_9)[t_13];
((tn_u8 *)d_8)[t_12] = t_14;
}
} else {
for (v4 = 0; v4 < t_7; v4++) {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t_15), 0)) tn_panic(217, 9395241344, 0, 0);
int64_t t_16 = (int64_t)t_15;
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_9, 0)) tn_panic(1, 9395241344, t_17, l_9);
int32_t t_18 = (uint8_t)((char *)d_9)[t_17];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_8, 0)) tn_panic(1, 9395241344, t_16, l_8);
((tn_u8 *)d_8)[t_16] = t_18;
}

}

}
int32_t t_19 = v1->len;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v3, t_19, &t_20), 0)) tn_panic(217, 9395241346, 0, 0);
v0->f1 = t_20;
}
static void f__say_part(S_game_data__Out * v0, tn_arr * v1, int32_t v2, int32_t v3) {
tn_arr * v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = v0->f0;
v4 = t_1;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(t_2, v2, &t_3), 0)) tn_panic(217, 9395241351, 0, 0);
v5 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t_4), 0)) tn_panic(217, 9395241352, 0, 0);
int32_t t_5 = v4->len;
if ((t_4 <= t_5)) {
int32_t t_6 = v3;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
int64_t t_9 = v5;
int64_t t_10 = INT64_C(0) + t_9;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_10, v2, t_6) && tn_fits(t_10, v2, t_6, l_7) && tn_fits(INT64_C(0), v2, t_6, l_8), 1), 1, 1.0)) {
for (v6 = v2; v6 < t_6; v6++) {
int64_t t_11 = ((int64_t)v6 + (int64_t)v5);
int32_t t_12 = ((tn_u8 *)d_8)[(int64_t)v6];
((tn_u8 *)d_7)[t_11] = t_12;
}
} else {
for (v6 = v2; v6 < t_6; v6++) {
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v6, v5, &t_13), 0)) tn_panic(217, 9395241353, 0, 0);
int64_t t_14 = (int64_t)t_13;
int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_8, 0)) tn_panic(1, 9395241353, t_15, l_8);
int32_t t_16 = ((tn_u8 *)d_8)[t_15];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 9395241353, t_14, l_7);
((tn_u8 *)d_7)[t_14] = t_16;
}

}

}
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, v5, &t_17), 0)) tn_panic(217, 9395241355, 0, 0);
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
if (__builtin_expect((uint8_t)v1 != v1, 0)) tn_panic(17, 9395241359, v1, 1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 9395241359, t_6, t_4->len);
((tn_u8 *)t_4->p)[t_6] = v1;
}
int32_t t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 9395241360, 0, 0);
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
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)((tn_str *)&s_12)->len, 0)) tn_panic(1, 9395241371, t_13, ((tn_str *)&s_12)->len);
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
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v1, v3, &t_1), 0)) tn_panic(217, 9395241379, 0, 0);
v5 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v4, v3, &t_2), 0)) tn_panic(217, 9395241380, 0, 0);
if ((t_2 < 24)) {
int32_t t_3 = v4;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
int64_t t_6 = v5;
int64_t t_7 = INT64_C(0) + t_6;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v3, t_3, l_4) && tn_fits_int(t_7, v3, t_3) && tn_fits(t_7, v3, t_3, l_5), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 9395241382, t_11, l_4);
int32_t t_12 = ((tn_u8 *)d_4)[t_11];
v7 = t_12;
uint8_t t_13 = f__is_marked(v7);
if (t_13) {
return 0;
}
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, v5, &t_14), 0)) tn_panic(217, 9395241384, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_5, 0)) tn_panic(1, 9395241384, t_15, l_5);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v3, t_16, l_17) && tn_fits_int(t_20, v3, t_16) && tn_fits(t_20, v3, t_16, l_18), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_17, 0)) tn_panic(1, 9395241390, t_27, l_17);
int32_t t_28 = ((tn_u8 *)d_17)[t_27];
v10 = t_28;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v9, v5, &t_29), 0)) tn_panic(217, 9395241391, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_18, 0)) tn_panic(1, 9395241391, t_30, l_18);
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
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_3), 0)) tn_panic(217, 9395241401, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, v3, &t_4), 0)) tn_panic(217, 9395241401, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_4, v2, &t_5), 0)) tn_panic(217, 9395241401, 0, 0);
v6 = t_5;
int32_t t_6 = v4->len;
uint8_t t_7 = (v6 < t_6);
if (t_7) {
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_8), 0)) tn_panic(217, 9395241402, 0, 0);
uint8_t t_9 = f__copy_plain(v4, t_8, v1, v2, v3);
t_7 = t_9;
}
if (t_7) {
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v4->len, 0)) tn_panic(1, 9395241403, t_10, v4->len);
((tn_u8 *)v4->p)[t_10] = 34;
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 9395241404, t_11, v4->len);
((tn_u8 *)v4->p)[t_11] = 34;
v0->f1 = (v6 + 1);
return;
}
f__say_byte(v0, 34);
int32_t t_12 = v3;
int64_t l_13 = v1->len; void *d_13 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v2, t_12, l_13), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_13, 0)) tn_panic(1, 9395241410, t_16, l_13);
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
static tn_str * f__written_game_data(void * v0) {
S_game_data__Out * v1;
S_game_data__Out * v2;
int32_t v3;
int32_t v4;
tn_arr * t_1 = tn_del_arr_fill(4096, &(uint8_t){ 0 }, 1, 5172, 9395241418);
S_game_data__Out * t_2 = tn_alloc(sizeof(S_game_data__Out));
t_2->f0 = t_1;
t_2->f1 = 0;
v1 = t_2;
{
for (v3 = 0; v3 < 1; v3++) {
((void (*)(void *, S_game_data__Out *))*(void **)v0)(v0, v1);
}

}

int32_t t_3 = v1->f1;
tn_arr * t_4 = v1->f0;
int32_t t_5 = t_4->len;
if ((t_3 <= t_5)) {
tn_arr * t_6 = v1->f0;
int32_t t_7 = v1->f1;
tn_arr * t_8 = tn_arr_slice(t_6, 0, (int64_t)t_7, 1, 5172, 9395241420);
tn_str * t_9 = tn_str_bytes(t_8);
return t_9;
}
int32_t t_10 = v1->f1;
tn_arr * t_11 = tn_del_arr_fill(t_10, &(uint8_t){ 0 }, 1, 5172, 9395241421);
S_game_data__Out * t_12 = tn_alloc(sizeof(S_game_data__Out));
t_12->f0 = t_11;
t_12->f1 = 0;
v2 = t_12;
{
for (v4 = 0; v4 < 1; v4++) {
((void (*)(void *, S_game_data__Out *))*(void **)v0)(v0, v2);
}

}

tn_arr * t_13 = v2->f0;
tn_str * t_14 = tn_str_bytes(t_13);
return t_14;
}
static tn_str * f_quoted(tn_str * v0) {
S_game_data__Out * v1;
#if __SIZEOF_POINTER__ == 8
void * t_1 = tn_alloc(16);
#else
void * t_1 = tn_alloc(12);
#endif
*(void **)t_1 = (void *)f_quoted_lambda;
*(tn_str * *)((char *)t_1 + 8) = v0;
tn_str * t_2 = f__written_game_data(t_1);
return t_2;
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9395241444, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9395241447, t_18, t_17->len);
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9395241444, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9395241447, t_18, t_17->len);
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9395241444, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9395241447, t_18, t_17->len);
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9395241444, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9395241447, t_18, t_17->len);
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9395241444, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9395241447, t_18, t_17->len);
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9395241444, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9395241447, t_18, t_17->len);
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 9395241444, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
f__quote_all(v0, t_16);
f__say_byte(v0, 58);
}
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 9395241447, t_18, t_17->len);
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
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_5), 0)) tn_panic(217, 9395241468, 0, 0);
int32_t t_6 = v0->f3;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v1, t_6, &t_7), 0)) tn_panic(217, 9395241468, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_5, t_7, &t_8), 0)) tn_panic(217, 9395241468, 0, 0);
v4 = t_8;
int32_t t_9 = v2->len;
if ((v4 <= t_9)) {
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 9395241470, t_10, v2->len);
((tn_u8 *)v2->p)[t_10] = 10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 9395241471, 0, 0);
int32_t t_12 = v4;
int64_t l_13 = v2->len; void *d_13 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_11, t_12, l_13), 1), 1, 1.0)) {
for (v5 = t_11; v5 < t_12; v5++) {
int64_t t_14 = (int64_t)v5;
((tn_u8 *)d_13)[t_14] = 32;
}
} else {
for (v5 = t_11; v5 < t_12; v5++) {
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_13, 0)) tn_panic(1, 9395241471, t_15, l_13);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9395241479, t_3, v3->len);
int32_t t_4 = ((S_game_data_ShortRow *)v3->p)[t_3].f0;
t_2 = (t_4 == 3);
}
if (t_2) {
v4 = 0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_5), 0)) tn_panic(217, 9395241481, 0, 0);
int32_t t_6 = t_5;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_6, l_7), 1), 1, 1.0)) {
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
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_9, 2, &t_13), 0)) tn_panic(217, 9395241483, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v4, t_13, &t_14), 0)) tn_panic(217, 9395241483, 0, 0);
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
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_7, 0)) tn_panic(1, 9395241482, t_17, l_7);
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
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_19, 2, &t_23), 0)) tn_panic(217, 9395241483, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v4, t_23, &t_24), 0)) tn_panic(217, 9395241483, 0, 0);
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
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_27), 0)) tn_panic(217, 9395241488, 0, 0);
int32_t t_28 = t_27;
int64_t l_29 = v3->len; void *d_29 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_28, l_29), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_29, 0)) tn_panic(1, 9395241489, t_32, l_29);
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
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_4), 0)) tn_panic(217, 9395241501, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241501, t_5, l_3);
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
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241503, t_12, l_3);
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
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_13, t_14, &t_20), 0)) tn_panic(217, 9395241503, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 6, &t_21), 0)) tn_panic(217, 9395241503, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v4, t_21, &t_22), 0)) tn_panic(217, 9395241503, 0, 0);
v4 = t_22;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_23), 0)) tn_panic(217, 9395241504, 0, 0);
v5 = t_23;
int32_t t_24 = v7.f0;
if ((t_24 == 4)) {
int32_t t_25 = v7.f1;
int32_t t_26 = t_25;
if (__builtin_expect(tn_counts_in(v5, INT64_C(1), 0, t_26), 1)) {
for (v8 = 0; v8 < t_26; v8++) {
int64_t t_27 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241507, t_27, l_3);
int32_t t_28 = ((S_game_data_ShortRow *)d_3)[t_27].f0;
if ((t_28 >= 4)) {
return 0;
}
v5 = (v5 + 1);
}
} else {
for (v8 = 0; v8 < t_26; v8++) {
int64_t t_29 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_3, 0)) tn_panic(1, 9395241507, t_29, l_3);
int32_t t_30 = ((S_game_data_ShortRow *)d_3)[t_29].f0;
if ((t_30 >= 4)) {
return 0;
}
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_31), 0)) tn_panic(217, 9395241508, 0, 0);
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
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 9395241517, 0, 0);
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
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v2, t_7, &t_8), 0)) tn_panic(217, 9395241520, 0, 0);
v0->f5 = t_8;
int32_t t_9 = v1.f0;
if ((t_9 == 3)) {
S_game_data__Out * t_10 = v0->f0;
tn_arr * t_11 = v0->f2;
int32_t t_12 = v1.f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, t_12, &t_13), 0)) tn_panic(217, 9395241521, 0, 0);
f__quote(t_10, t_11, v2, t_13);
} else {
S_game_data__Out * t_14 = v0->f0;
tn_arr * t_15 = v0->f2;
int32_t t_16 = v1.f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v2, t_16, &t_17), 0)) tn_panic(217, 9395241521, 0, 0);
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
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v6, v9, &t_12), 0)) tn_panic(217, 9395241537, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_9, 0)) tn_panic(1, 9395241537, t_13, l_9);
S_game_data_ShortRow t_14 = ((S_game_data_ShortRow *)d_9)[t_13];
v10 = t_14;
int32_t t_15 = v10.f0;
uint8_t t_16 = (t_15 != 2);
if (!t_16) {
int32_t t_17 = v10.f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v7, t_17, &t_18), 0)) tn_panic(217, 9395241538, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 10, &t_19), 0)) tn_panic(217, 9395241538, 0, 0);
int32_t t_20 = v5->len;
t_16 = (t_19 > t_20);
}
uint8_t t_21 = t_16;
if (!t_21) {
int32_t t_22 = v10.f1;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v8, t_22, &t_23), 0)) tn_panic(217, 9395241538, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(t_23, 8, &t_24), 0)) tn_panic(217, 9395241538, 0, 0);
int32_t t_25 = v4->len;
t_21 = (t_24 > t_25);
}
if (t_21) {
break;
}
if ((v9 > 0)) {
int64_t t_26 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_10, 0)) tn_panic(1, 9395241540, t_26, l_10);
((tn_u8 *)d_10)[t_26] = 44;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_27), 0)) tn_panic(217, 9395241541, 0, 0);
v7 = t_27;
if (v2) {
int64_t t_28 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_10, 0)) tn_panic(1, 9395241543, t_28, l_10);
((tn_u8 *)d_10)[t_28] = 32;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_29), 0)) tn_panic(217, 9395241544, 0, 0);
v7 = t_29;
}
}
int32_t t_30 = v10.f1;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, 7, &t_31), 0)) tn_panic(217, 9395241548, 0, 0);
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
if (__builtin_expect_with_probability(__builtin_expect(t_37 == (int32_t)t_37 && tn_fits_int(t_38, 0, 8) && tn_fits(t_38, 0, 8, l_10) && t_43 == (int32_t)t_43 && tn_fits_int(t_44, 0, 8) && tn_fits(t_44, 0, 8, l_11), 1), 1, 1.0)) {
for (v12 = 0; v12 < 8; v12++) {
int64_t t_45 = (((int64_t)v7 + ((int64_t)8 * (int64_t)v11)) + (int64_t)v12);
int32_t t_46 = ((tn_u8 *)d_11)[(((int64_t)v8 + ((int64_t)8 * (int64_t)v11)) + (int64_t)v12)];
((tn_u8 *)d_10)[t_45] = t_46;
}
} else {
for (v12 = 0; v12 < 8; v12++) {
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v7, (8 * v11), &t_47), 0)) tn_panic(217, 9395241549, 0, 0);
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(t_47, v12, &t_48), 0)) tn_panic(217, 9395241549, 0, 0);
int64_t t_49 = (int64_t)t_48;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v8, (8 * v11), &t_50), 0)) tn_panic(217, 9395241549, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(t_50, v12, &t_51), 0)) tn_panic(217, 9395241549, 0, 0);
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_11, 0)) tn_panic(1, 9395241549, t_52, l_11);
int32_t t_53 = ((tn_u8 *)d_11)[t_52];
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_10, 0)) tn_panic(1, 9395241549, t_49, l_10);
((tn_u8 *)d_10)[t_49] = t_53;
}

}

}

}

int32_t t_54 = v10.f1;
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v7, t_54, &t_55), 0)) tn_panic(217, 9395241551, 0, 0);
v7 = t_55;
int32_t t_56 = v10.f1;
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(v8, t_56, &t_57), 0)) tn_panic(217, 9395241552, 0, 0);
v8 = t_57;
v9 = (v9 + 1);
}


int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v6, v9, &t_58), 0)) tn_panic(217, 9395241555, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9395241564, t_3, v3->len);
S_game_data_ShortRow t_4 = ((S_game_data_ShortRow *)v3->p)[t_3];
v4 = t_4;
int32_t t_5 = v4.f0;
if ((t_5 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t_6 = v0->f4;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 9395241569, 0, 0);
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
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_32), 0)) tn_panic(217, 9395241580, 0, 0);
f__line_game_data(v0, t_32);
}
if (v6) {
int32_t t_33 = v0->f5;
v10 = t_33;
int32_t t_34 = v0->f4;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 9395241583, t_35, l_31);
int32_t t_36 = ((S_game_data_ShortRow *)d_31)[t_35].f1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v10, t_36, &t_37), 0)) tn_panic(217, 9395241583, 0, 0);
v0->f5 = t_37;
int32_t t_38 = v0->f4;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 9395241584, 0, 0);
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
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_31, 0)) tn_panic(1, 9395241589, t_43, l_31);
S_game_data_ShortRow t_44 = ((S_game_data_ShortRow *)d_31)[t_43];
v11 = t_44;
int32_t t_45 = v11.f0;
if ((t_45 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_46), 0)) tn_panic(217, 9395241590, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9395241564, t_3, v3->len);
S_game_data_ShortRow t_4 = ((S_game_data_ShortRow *)v3->p)[t_3];
v4 = t_4;
int32_t t_5 = v4.f0;
if ((t_5 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t_6 = v0->f4;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 9395241569, 0, 0);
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
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_32), 0)) tn_panic(217, 9395241580, 0, 0);
f__line_game_data(v0, t_32);
}
if (v6) {
int32_t t_33 = v0->f5;
v10 = t_33;
int32_t t_34 = v0->f4;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 9395241583, t_35, l_31);
int32_t t_36 = ((S_game_data_ShortRow *)d_31)[t_35].f1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v10, t_36, &t_37), 0)) tn_panic(217, 9395241583, 0, 0);
v0->f5 = t_37;
int32_t t_38 = v0->f4;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 9395241584, 0, 0);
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
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_31, 0)) tn_panic(1, 9395241589, t_43, l_31);
S_game_data_ShortRow t_44 = ((S_game_data_ShortRow *)d_31)[t_43];
v11 = t_44;
int32_t t_45 = v11.f0;
if ((t_45 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_46), 0)) tn_panic(217, 9395241590, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9395241564, t_3, v3->len);
S_game_data_ShortRow t_4 = ((S_game_data_ShortRow *)v3->p)[t_3];
v4 = t_4;
int32_t t_5 = v4.f0;
if ((t_5 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t_6 = v0->f4;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 9395241569, 0, 0);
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
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_32), 0)) tn_panic(217, 9395241580, 0, 0);
f__line_game_data(v0, t_32);
}
if (v6) {
int32_t t_33 = v0->f5;
v10 = t_33;
int32_t t_34 = v0->f4;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 9395241583, t_35, l_31);
int32_t t_36 = ((S_game_data_ShortRow *)d_31)[t_35].f1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v10, t_36, &t_37), 0)) tn_panic(217, 9395241583, 0, 0);
v0->f5 = t_37;
int32_t t_38 = v0->f4;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 9395241584, 0, 0);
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
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_31, 0)) tn_panic(1, 9395241589, t_43, l_31);
S_game_data_ShortRow t_44 = ((S_game_data_ShortRow *)d_31)[t_43];
v11 = t_44;
int32_t t_45 = v11.f0;
if ((t_45 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_46), 0)) tn_panic(217, 9395241590, 0, 0);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 9395241564, t_3, v3->len);
S_game_data_ShortRow t_4 = ((S_game_data_ShortRow *)v3->p)[t_3];
v4 = t_4;
int32_t t_5 = v4.f0;
if ((t_5 < 4)) {
f__dump_simple(v0, v4);
return;
}
int32_t t_6 = v0->f4;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 9395241569, 0, 0);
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
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_32), 0)) tn_panic(217, 9395241580, 0, 0);
f__line_game_data(v0, t_32);
}
if (v6) {
int32_t t_33 = v0->f5;
v10 = t_33;
int32_t t_34 = v0->f4;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 9395241583, t_35, l_31);
int32_t t_36 = ((S_game_data_ShortRow *)d_31)[t_35].f1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v10, t_36, &t_37), 0)) tn_panic(217, 9395241583, 0, 0);
v0->f5 = t_37;
int32_t t_38 = v0->f4;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 9395241584, 0, 0);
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
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_31, 0)) tn_panic(1, 9395241589, t_43, l_31);
S_game_data_ShortRow t_44 = ((S_game_data_ShortRow *)d_31)[t_43];
v11 = t_44;
int32_t t_45 = v11.f0;
if ((t_45 < 4)) {
f__dump_simple(v0, v11);
} else {
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_46), 0)) tn_panic(217, 9395241590, 0, 0);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 9395241608, t_6, t_4->len);
((S_game_data_ShortRow *)t_4->p)[t_6] = ((S_game_data_ShortRow){ .f0 = v1, .f1 = v2 });
}
int32_t t_7 = v0->f2;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 9395241609, 0, 0);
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
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v4, t_4, &t_5), 0)) tn_panic(217, 9395241616, 0, 0);
int32_t t_6 = v3->len;
if ((t_5 <= t_6)) {
int32_t t_7 = v2->len;
int32_t t_8 = t_7;
int64_t l_9 = v3->len; void *d_9 = (void *)v3->p;
int64_t l_10 = v2->len; void *d_10 = (void *)v2->d;
int64_t t_11 = v4;
int64_t t_12 = INT64_C(0) + t_11;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_12, 0, t_8) && tn_fits(t_12, 0, t_8, l_9), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_8; v5++) {
int64_t t_13 = ((int64_t)v4 + (int64_t)v5);
int64_t t_14 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_10, 0)) tn_panic(1, 9395241617, t_14, l_10);
int32_t t_15 = (uint8_t)((char *)d_10)[t_14];
((tn_u8 *)d_9)[t_13] = t_15;
}
} else {
for (v5 = 0; v5 < t_8; v5++) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v4, v5, &t_16), 0)) tn_panic(217, 9395241617, 0, 0);
int64_t t_17 = (int64_t)t_16;
int64_t t_18 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_10, 0)) tn_panic(1, 9395241617, t_18, l_10);
int32_t t_19 = (uint8_t)((char *)d_10)[t_18];
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_9, 0)) tn_panic(1, 9395241617, t_17, l_9);
((tn_u8 *)d_9)[t_17] = t_19;
}

}

}
int32_t t_20 = v2->len;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v4, t_20, &t_21), 0)) tn_panic(217, 9395241619, 0, 0);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241626, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9395241627, t_13, t_12->len);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241626, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9395241627, t_13, t_12->len);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241626, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9395241627, t_13, t_12->len);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241626, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9395241627, t_13, t_12->len);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241626, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9395241627, t_13, t_12->len);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241626, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9395241627, t_13, t_12->len);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241626, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
tn_ks = ks; tn_ksd = 0;
f__list_text(v0, 6, t_11);
}
tn_arr * t_12 = v1->f3;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 9395241627, t_13, t_12->len);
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
tn_arr * t_1 = tn_arr_new(0, sizeof(S_game_data_ShortRow), 9395241638);
tn_arr * t_2 = tn_del_arr_new(0, 0, 1, 5172, 9395241638);
S_game_data__Listing * t_3 = tn_alloc(sizeof(S_game_data__Listing));
t_3->f0 = t_1;
t_3->f1 = t_2;
t_3->f2 = 0;
t_3->f3 = 0;
v2 = t_3;
f__list_game_data(v2, v0);
int32_t t_4 = v2->f2;
tn_arr * t_5 = tn_arr_fill(t_4, (S_game_data_ShortRow[]){ ((S_game_data_ShortRow){ .f0 = 0, .f1 = 0 }) }, sizeof(S_game_data_ShortRow), 9395241640);
v3 = t_5;
int32_t t_6 = v2->f3;
tn_arr * t_7 = tn_del_arr_fill(t_6, &(uint8_t){ 0 }, 1, 5172, 9395241641);
v4 = t_7;
S_game_data__Listing * t_8 = tn_alloc(sizeof(S_game_data__Listing));
t_8->f0 = v3;
t_8->f1 = v4;
t_8->f2 = 0;
t_8->f3 = 0;
f__list_game_data(t_8, v0);
int32_t t_9 = v4->len;
int32_t t_10 = v4->len;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_9, (t_10 / 8), &t_11), 0)) tn_panic(217, 9395241644, 0, 0);
int32_t t_12 = v3->len;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(3, v1, &t_13), 0)) tn_panic(217, 9395241644, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(8, t_13, &t_14), 0)) tn_panic(217, 9395241644, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(t_12, t_14, &t_15), 0)) tn_panic(217, 9395241644, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_11, t_15, &t_16), 0)) tn_panic(217, 9395241644, 0, 0);
tn_arr * t_17 = tn_del_arr_fill(t_16, &(uint8_t){ 0 }, 1, 5172, 9395241644);
v5 = t_17;
int32_t t_18 = f_dump(v3, v4, v1, v5);
v6 = t_18;
int32_t t_19 = v5->len;
if ((v6 <= t_19)) {
tn_arr * t_20 = tn_arr_slice(v5, 0, (int64_t)v6, 1, 5172, 9395241646);
tn_str * t_21 = tn_str_bytes(t_20);
return t_21;
}
tn_arr * t_22 = tn_del_arr_fill(v6, &(uint8_t){ 0 }, 1, 5172, 9395241647);
v7 = t_22;
int32_t t_23 = f_dump(v3, v4, v1, v7);
tn_str * t_24 = tn_str_bytes(v7);
return t_24;
}
static inline double f_sin(double v0) { return x_sin(v0); }
static inline double f_exp(double v0) { return x_exp(v0); }
static inline S_vec3 f_unit_model_draft(S_vec3 v0) {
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
static inline S_vec4 f_turned_by(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f3;
float t_2 = v1.f0;
float t_3 = v0.f0;
float t_4 = v1.f3;
float t_5 = v0.f1;
float t_6 = v1.f2;
float t_7 = v0.f2;
float t_8 = v1.f1;
float t_9 = v0.f3;
float t_10 = v1.f1;
float t_11 = v0.f0;
float t_12 = v1.f2;
float t_13 = v0.f1;
float t_14 = v1.f3;
float t_15 = v0.f2;
float t_16 = v1.f0;
float t_17 = v0.f3;
float t_18 = v1.f2;
float t_19 = v0.f0;
float t_20 = v1.f1;
float t_21 = v0.f1;
float t_22 = v1.f0;
float t_23 = v0.f2;
float t_24 = v1.f3;
float t_25 = v0.f3;
float t_26 = v1.f3;
float t_27 = v0.f0;
float t_28 = v1.f0;
float t_29 = v0.f1;
float t_30 = v1.f1;
float t_31 = v0.f2;
float t_32 = v1.f2;
S_vec4 t_33 = f_shader_new_vec4_float_float_float_float(((((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6)) - (t_7 * t_8)), ((((t_9 * t_10) - (t_11 * t_12)) + (t_13 * t_14)) + (t_15 * t_16)), ((((t_17 * t_18) + (t_19 * t_20)) - (t_21 * t_22)) + (t_23 * t_24)), ((((t_25 * t_26) - (t_27 * t_28)) - (t_29 * t_30)) - (t_31 * t_32)));
return t_33;
}
static inline S_vec4 f_turn_model_draft(S_vec3 v0, float v1) {
S_vec3 v2;
float v3;
float v4;
S_vec3 t_1 = f_unit_model_draft(v0);
v2 = t_1;
v3 = (f_sin2f((v1 * (0.5f))));
v4 = (f_cos2f((v1 * (0.5f))));
float t_2 = v2.f0;
float t_3 = v2.f1;
float t_4 = v2.f2;
S_vec4 t_5 = f_shader_new_vec4_float_float_float_float((t_2 * v3), (t_3 * v3), (t_4 * v3), v4);
return t_5;
}
static inline float f_fmodf_bench_body(float v0, float v1) { return x_fmodf(v0, v1); }
static inline float f_powf_bench_body(float v0, float v1) { return x_powf(v0, v1); }
static inline float f__held_bench_body(float v0, float v1, float v2) {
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
static inline float f__number_bench_body(S_json_tree_Tree * v0, tn_str * v1, float v2) {
S_json_tree_Tree * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_json_tree_Tree * t_2 = f_part_json_tree(v0, v1);
v3 = t_2;
float t_3;
int32_t t_4 = v3->f0;
uint8_t t_5 = (t_4 == 2);
switch (t_5) {
case INT64_C(1):
{
double t_6 = f_number_of_json_tree(v3);
t_3 = ((float)t_6);
break;
}
default: {
t_3 = v2;
break;
}
}
float t_7 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_7;
}
static tn_enum * f_wanted_bench_body(tn_str * v0) {
tn_str * v1;
S_json_tree_Tree * v2;
S_json_tree_Tree * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * t_1;
tn_enum * t_2 = f_read_json_tree(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_d67427f5 *)t_3)->f0;
#else
v2 = ((V_929f09d7 *)t_3)->f0;
#endif
t_1 = v2;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_93a359bc_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_25));
#else
v1 = ((V_ea9277c9_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_25));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_25 *)t_4)->f0 = v1;
#else
((V_ea9277c9_25 *)t_4)->f0 = v1;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v3 = t_1;
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 101,110,97,98,108,101,100,0 } };
S_json_tree_Tree * t_6 = f_part_json_tree(v3, ((tn_str *)&s_5));
v4 = t_6;
int32_t t_7 = v3->f0;
uint8_t t_8 = (t_7 == 5);
if (t_8) {
int32_t t_9 = v4->f0;
uint8_t t_10 = (t_9 != 1);
if (!t_10) {
tn_str * t_11 = v4->f1;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
t_10 = ((uint8_t)!tn_streq(t_11, ((tn_str *)&s_12)));
}
t_8 = t_10;
}
tn_enum * t_13 = tn_alloc(sizeof(V_a7381ed0_2));
t_13->tag = 0;
((V_a7381ed0_2 *)t_13)->f0 = t_8;
return t_13;
}
static tn_enum * f_load_bench_body(tn_str * v0, S_bench_body_BodyWay v1, float v2) {
tn_str * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * v5;
float v6;
float v7;
S_json_tree_Tree * t_1;
tn_enum * t_2 = f_read_json_tree(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_d67427f5 *)t_3)->f0;
#else
v4 = ((V_929f09d7 *)t_3)->f0;
#endif
t_1 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_26));
#else
v3 = ((V_ea9277c9_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_26));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_26 *)t_4)->f0 = v3;
#else
((V_ea9277c9_26 *)t_4)->f0 = v3;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_1;
static const struct { int32_t len; char d[13]; } s_5 = { 12, { 115,116,114,105,100,101,76,101,110,103,116,104,0 } };
float t_6 = v1.f0;
float t_7 = f__number_bench_body(v5, ((tn_str *)&s_5), t_6);
v6 = t_7;
static const struct { int32_t len; char d[11]; } s_8 = { 10, { 108,97,103,83,101,99,111,110,100,115,0 } };
float t_9 = v1.f8;
float t_10 = f__number_bench_body(v5, ((tn_str *)&s_8), t_9);
v7 = t_10;
float t_11;
uint8_t t_12 = ((0.2f) < v6);
switch (t_12) {
case INT64_C(1):
{
t_11 = v6;
break;
}
default: {
t_11 = (0.2f);
break;
}
}
static const struct { int32_t len; char d[4]; } s_13 = { 3, { 98,111,98,0 } };
float t_14 = v1.f1;
float t_15 = f__number_bench_body(v5, ((tn_str *)&s_13), t_14);
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 114,117,110,66,111,98,0 } };
float t_17 = v1.f2;
float t_18 = f__number_bench_body(v5, ((tn_str *)&s_16), t_17);
static const struct { int32_t len; char d[5]; } s_19 = { 4, { 115,119,97,121,0 } };
float t_20 = v1.f3;
float t_21 = f__number_bench_body(v5, ((tn_str *)&s_19), t_20);
static const struct { int32_t len; char d[12]; } s_22 = { 11, { 114,111,108,108,68,101,103,114,101,101,115,0 } };
float t_23 = v1.f4;
float t_24 = f__number_bench_body(v5, ((tn_str *)&s_22), t_23);
static const struct { int32_t len; char d[12]; } s_25 = { 11, { 106,111,108,116,68,101,103,114,101,101,115,0 } };
float t_26 = v1.f5;
float t_27 = f__number_bench_body(v5, ((tn_str *)&s_25), t_26);
static const struct { int32_t len; char d[14]; } s_28 = { 13, { 98,114,101,97,116,104,68,101,103,114,101,101,115,0 } };
float t_29 = v1.f6;
float t_30 = f__number_bench_body(v5, ((tn_str *)&s_28), t_29);
static const struct { int32_t len; char d[14]; } s_31 = { 13, { 116,114,101,109,111,114,68,101,103,114,101,101,115,0 } };
float t_32 = v1.f7;
float t_33 = f__number_bench_body(v5, ((tn_str *)&s_31), t_32);
float t_34;
uint8_t t_35 = ((uint8_t)tn_lt_f32((0.0f), v7));
switch (t_35) {
case INT64_C(1):
{
t_34 = v7;
break;
}
default: {
t_34 = (0.0f);
break;
}
}
static const struct { int32_t len; char d[8]; } s_36 = { 7, { 108,97,110,100,68,105,112,0 } };
float t_37 = v1.f9;
float t_38 = f__number_bench_body(v5, ((tn_str *)&s_36), t_37);
static const struct { int32_t len; char d[12]; } s_39 = { 11, { 108,101,97,110,68,101,103,114,101,101,115,0 } };
float t_40 = v1.f10;
float t_41 = f__number_bench_body(v5, ((tn_str *)&s_39), t_40);
float t_42;
uint8_t t_43 = ((0.1f) < v2);
switch (t_43) {
case INT64_C(1):
{
t_42 = v2;
break;
}
default: {
t_42 = (0.1f);
break;
}
}
S_bench_body_BodyWay t_44 = (S_bench_body_BodyWay){ .f0 = t_11, .f1 = t_15, .f2 = t_18, .f3 = t_21, .f4 = t_24, .f5 = t_27, .f6 = t_30, .f7 = t_33, .f8 = t_34, .f9 = t_38, .f10 = t_41, .f11 = t_42 };
tn_enum * t_45 = tn_alloc(sizeof(V_5fe46d81));
t_45->tag = 0;
((V_5fe46d81 *)t_45)->f0 = t_44;
return t_45;
}
static inline float f__wobble_bench_body(double v0, float v1) {
double t_1 = (((0.5) * (f_sin(((v0 * (1.37)) + ((double)v1))))) + ((0.3) * (f_sin(((v0 * (2.71)) + (((double)v1) * (1.9))))))) + ((0.2) * (f_sin(((v0 * (5.13)) + (((double)v1) * (3.7))))));
return ((float)t_1);
}
static inline float f__near_bench_body(double v0, double v1) {
return ((float)((1.0) - (f_exp(((- v0) / v1)))));
}
static S_bench_body_BodyStep * f_step_bench_body(S_bench_body_BodyState v0, S_bench_body_BodyWay v1, S_bench_body_WornMove v2) {
double v3;
double v4;
float v5;
float v6;
float v7;
float v8;
float v9;
float v10;
float v11;
float v12;
float v13;
float v14;
float v15;
float v16;
float v17;
float v18;
float v19;
float v20;
float v21;
float v22;
float v23;
float v24;
float v25;
float v26;
float v27;
float v28;
float v29;
float v30;
float v31;
float v32;
float v33;
float v34;
float v35;
float v36;
S_vec3 v37;
S_vec4 v38;
double t_1;
double t_2 = v2.f0;
uint8_t t_3 = ((uint8_t)tn_lt_f64(t_2, (0.0)));
switch (t_3) {
case INT64_C(1):
{
t_1 = (0.0);
break;
}
default: {
double t_4;
double t_5 = v2.f0;
uint8_t t_6 = ((0.1) < t_5);
switch (t_6) {
case INT64_C(1):
{
t_4 = (0.1);
break;
}
default: {
double t_7 = v2.f0;
t_4 = t_7;
break;
}
}
t_1 = t_4;
break;
}
}
v3 = t_1;
double t_8 = v0.f0;
v4 = (t_8 + v3);
float t_9;
uint8_t t_10 = v0.f10;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
float t_12 = v0.f1;
t_9 = t_12;
break;
}
default: {
float t_13 = v2.f3;
t_9 = t_13;
break;
}
}
v5 = t_9;
float t_14;
uint8_t t_15 = v0.f10;
uint8_t t_16 = t_15;
switch (t_16) {
case INT64_C(1):
{
float t_17 = v0.f2;
t_14 = t_17;
break;
}
default: {
float t_18 = v2.f4;
t_14 = t_18;
break;
}
}
v6 = t_14;
float t_19;
float t_20 = v1.f8;
uint8_t t_21 = ((uint8_t)tn_lt_f32((0.0f), t_20));
switch (t_21) {
case INT64_C(1):
{
float t_22 = v1.f8;
float t_23 = f__near_bench_body(v3, ((double)t_22));
t_19 = t_23;
break;
}
default: {
t_19 = (1.0f);
break;
}
}
v7 = t_19;
float t_24 = v2.f3;
float t_25 = f_fmodf_bench_body(((t_24 - v5) + (1.5f)), (1.0f));
v8 = (t_25 - (0.5f));
float t_26 = f_fmodf_bench_body(((v5 + (v8 * v7)) + (1.0f)), (1.0f));
v9 = t_26;
float t_27 = v2.f4;
v10 = (v6 + ((t_27 - v6) * v7));
float t_28;
uint8_t t_29 = ((uint8_t)tn_lt_f64((0.0), v3));
switch (t_29) {
case INT64_C(1):
{
t_28 = ((float)(((double)(v8 * v7)) / v3));
break;
}
default: {
t_28 = (0.0f);
break;
}
}
v11 = t_28;
float t_30 = v0.f6;
float t_31 = v0.f6;
float t_32 = f__near_bench_body(v3, (0.18));
v12 = (t_30 + ((v11 - t_31) * t_32));
float t_33;
uint8_t t_34 = v2.f7;
uint8_t t_35 = t_34;
switch (t_35) {
case INT64_C(1):
{
t_33 = (0.0f);
break;
}
default: {
float t_36 = v2.f2.f0;
float t_37 = v2.f2.f0;
float t_38 = v2.f2.f2;
float t_39 = v2.f2.f2;
float t_40 = sqrtf(((t_36 * t_37) + (t_38 * t_39)));
t_33 = t_40;
break;
}
}
v13 = t_33;
float t_41 = v0.f4;
float t_42 = v0.f4;
float t_43 = f__near_bench_body(v3, (0.12));
v14 = (t_41 + ((v13 - t_42) * t_43));
float t_44 = v0.f5;
float t_45 = v2.f5;
float t_46 = v0.f5;
float t_47 = f__near_bench_body(v3, (0.25));
v15 = (t_44 + ((t_45 - t_46) * t_47));
float t_48;
uint8_t t_49 = v2.f6;
uint8_t t_50 = t_49;
switch (t_50) {
case INT64_C(1):
{
float t_51 = v0.f3;
float t_52 = v1.f0;
t_48 = (t_51 + (((float)((((double)v14) * v3) / ((double)t_52))) * ((6.2831855f) * (0.5f))));
break;
}
default: {
float t_53 = v0.f3;
t_48 = t_53;
break;
}
}
v16 = t_48;
float t_54 = v1.f11;
float t_55 = f__held_bench_body((v14 / t_54), (0.0f), (2.2f));
v17 = t_55;
float t_56;
uint8_t t_57 = (v17 < (1.0f));
switch (t_57) {
case INT64_C(1):
{
t_56 = v17;
break;
}
default: {
t_56 = (1.0f);
break;
}
}
v18 = t_56;
float t_58 = v1.f2;
float t_59 = f__held_bench_body((v17 - (1.0f)), (0.0f), (1.0f));
v19 = ((1.0f) + ((t_58 - (1.0f)) * t_59));
float t_60 = v0.f9;
v20 = t_60;
float t_61 = v0.f8;
v21 = t_61;
uint8_t t_62 = v2.f6;
uint8_t t_63 = (!t_62);
if (t_63) {
float t_64 = v2.f2.f1;
t_63 = ((uint8_t)tn_lt_f32(v20, (- t_64)));
}
if (t_63) {
float t_65 = v2.f2.f1;
v20 = (- t_65);
}
uint8_t t_66 = v2.f6;
uint8_t t_67 = t_66;
if (t_67) {
uint8_t t_68 = v0.f11;
t_67 = (!t_68);
}
uint8_t t_69 = t_67;
if (t_69) {
t_69 = (v20 > (1.5f));
}
if (t_69) {
float t_70 = tn_min_f32((v20 * (0.35f)), (3.0f));
v21 = (v21 - t_70);
}
uint8_t t_71 = v2.f6;
if (t_71) {
v20 = (0.0f);
}
v22 = (14.0f);
v23 = (0.55f);
float t_72 = v0.f7;
v21 = (v21 + (((((- v22) * v22) * t_72) - ((((2.0f) * v23) * v22) * v21)) * ((float)v3)));
float t_73 = v0.f7;
float t_74 = v1.f9;
float t_75 = v1.f9;
float t_76 = f__held_bench_body((t_73 + (v21 * ((float)v3))), (- t_74), t_75);
v24 = t_76;
float t_77 = f_shader_fn_cos_float(((2.0f) * v16));
v25 = ((0.5f) + ((0.5f) * t_77));
float t_78 = f_shader_fn_sin_float(v16);
v26 = t_78;
float t_79 = v1.f1;
float t_80 = f_powf_bench_body(v25, (1.6f));
v27 = ((((- t_79) * v19) * v18) * t_80);
float t_81 = v1.f3;
v28 = (((v26 * t_81) * v19) * v18);
float t_82 = f_shader_fn_sin_float(((((float)v4) * (6.2831855f)) * (0.23f)));
v29 = t_82;
float t_83 = v1.f7;
v30 = (t_83 * ((0.45f) + ((0.9f) * v18)));
v31 = ((6.2831855f) / (360.0f));
float t_84 = f__wobble_bench_body((v4 * (0.9)), (1.3f));
v32 = ((((t_84 * v30) * (0.6f)) + ((v26 * (0.35f)) * v18)) * v31);
float t_85 = v1.f6;
float t_86 = f__wobble_bench_body((v4 * (1.1)), (4.1f));
float t_87 = v1.f5;
float t_88 = f_powf_bench_body(v25, (6.0f));
v33 = (((((v29 * t_85) + (t_86 * v30)) - ((t_87 * v18) * t_88)) + (v24 * (12.0f))) * v31);
float t_89 = v1.f4;
float t_90 = f__wobble_bench_body((v4 * (0.8)), (7.7f));
float t_91 = v1.f10;
float t_92 = f__held_bench_body((v12 * (6.0f)), (-1.0f), (1.0f));
float t_93 = v1.f10;
v34 = (((((((v26 * t_89) * v19) * v18) + (t_90 * v30)) - (v15 * t_91)) - ((t_92 * t_93) * (0.6f))) * v31);
v35 = (v9 * (6.2831855f));
v36 = (v10 * (6.2831855f));
float t_94 = f_shader_fn_cos_float(v35);
float t_95 = f_shader_fn_sin_float(v35);
S_vec3 t_96 = f_shader_new_vec3_float_float_float((- t_94), (0.0f), t_95);
v37 = t_96;
S_vec3 t_97 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec4 t_98 = f_turn_model_draft(t_97, ((v35 + v32) + ((6.2831855f) * (0.5f))));
S_vec3 t_99 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_vec4 t_100 = f_turn_model_draft(t_99, (v36 + v33));
S_vec4 t_101 = f_turned_by(t_98, t_100);
S_vec3 t_102 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
S_vec4 t_103 = f_turn_model_draft(t_102, v34);
S_vec4 t_104 = f_turned_by(t_101, t_103);
v38 = t_104;
uint8_t t_105 = v2.f6;
S_bench_body_BodyState t_106 = (S_bench_body_BodyState){ .f0 = v4, .f1 = v9, .f2 = v10, .f3 = v16, .f4 = v14, .f5 = v15, .f6 = v12, .f7 = v24, .f8 = v21, .f9 = v20, .f10 = 1, .f11 = t_105 };
S_vec3 t_107 = v2.f1;
S_vec3 t_108 = f_shader_mul_vec3_float(v37, v28);
S_vec3 t_109 = f_shader_add_vec3_vec3(t_107, t_108);
S_vec3 t_110 = f_shader_new_vec3_float_float_float((0.0f), ((v27 + v24) + (v29 * (0.004f))), (0.0f));
S_vec3 t_111 = f_shader_add_vec3_vec3(t_109, t_110);
S_bench_body_BodyStep * t_112 = tn_alloc(sizeof(S_bench_body_BodyStep));
t_112->f0 = t_106;
t_112->f1 = t_111;
t_112->f2 = v38;
return t_112;
}
static inline tn_str * f__wrong_bench_day(tn_str * v0) {
static const struct { int32_t len; char d[17]; } s_1 = { 16, { 119,97,108,107,46,116,105,109,101,79,102,68,97,121,58,32,0 } };
tn_str * t_2 = tn_concat(((tn_str *)&s_1), v0);
return t_2;
}
static inline S_vec3 f__at_bench_day(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 74054631451, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 74054631451, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 74054631451, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 74054631451, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 74054631451, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
S_vec3 t_9 = f_shader_new_vec3_float_float_float(t_2, t_5, t_8);
return t_9;
}
static inline void f__set_bench_day(tn_arr * v0, int32_t v1, S_vec3 v2) {
int64_t t_1 = (int64_t)v1;
float t_2 = v2.f0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 74054631454, t_1, v0->len);
((float *)v0->p)[t_1] = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 74054631455, 0, 0);
int64_t t_4 = (int64_t)t_3;
float t_5 = v2.f1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 74054631455, t_4, v0->len);
((float *)v0->p)[t_4] = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 74054631456, 0, 0);
int64_t t_7 = (int64_t)t_6;
float t_8 = v2.f2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 74054631456, t_7, v0->len);
((float *)v0->p)[t_7] = t_8;
}
static tn_enum * f__three_bench_day(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2, tn_arr * v3, int32_t v4) {
S_json_tree_Tree * v5;
int32_t v6;
int32_t v7;
S_json_tree_Tree * t_1 = f_part_json_tree(v0, v1);
v5 = t_1;
int32_t t_2 = v5->f0;
if ((t_2 == 0)) {
tn_enum * t_3 = tn_alloc(sizeof(V_a7381ed0_2));
t_3->tag = 0;
((V_a7381ed0_2 *)t_3)->f0 = 1;
return t_3;
}
int32_t t_4 = v5->f0;
uint8_t t_5 = (t_4 != 4);
if (!t_5) {
tn_arr * t_6 = v5->f3;
int32_t t_7 = t_6->len;
t_5 = (t_7 != 3);
}
if (t_5) {
static const struct { int32_t len; char d[19]; } s_8 = { 18, { 32,109,117,115,116,32,98,101,32,91,120,44,32,121,44,32,122,93,0 } };
tn_str * t_9 = tn_concat(v2, ((tn_str *)&s_8));
tn_str * t_10 = f__wrong_bench_day(t_9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_25));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_25));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_25 *)t_11)->f0 = t_10;
#else
((V_ea9277c9_25 *)t_11)->f0 = t_10;
#endif
return t_11;
}
int64_t l_12 = v3->len; void *d_12 = (void *)v3->p;
int64_t t_13 = v4;
int64_t t_14 = INT64_C(0) + t_13;
tn_arr *r_15 = v5->f3; int64_t l_15 = r_15 ? r_15->len : 0; void *d_15 = r_15 ? r_15->p : 0;
tn_arr *r_16 = v5->f3; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_14, 0, 3) && tn_fits(t_14, 0, 3, l_12) && tn_fits(INT64_C(0), 0, 3, l_15) && tn_fits(INT64_C(0), 0, 3, l_16), 1), 1, 1.0)) {
for (v6 = 0; v6 < 3; v6++) {
int64_t t_17 = ((int64_t)v4 + (int64_t)v6);
float t_18;
S_json_tree_Tree * t_19 = ((S_json_tree_Tree * *)d_15)[(int64_t)v6];
int32_t t_20 = t_19->f0;
uint8_t t_21 = (t_20 == 2);
switch (t_21) {
case INT64_C(1):
{
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)d_16)[(int64_t)v6];
double t_23 = f_number_of_json_tree(t_22);
t_18 = ((float)t_23);
break;
}
default: {
t_18 = (0.0f);
break;
}
}
((float *)d_12)[t_17] = t_18;
}
} else {
for (v6 = 0; v6 < 3; v6++) {
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v4, v6, &t_24), 0)) tn_panic(217, 74054631464, 0, 0);
int64_t t_25 = (int64_t)t_24;
float t_26;
tn_arr * t_27 = v5->f3;
int64_t t_28 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 74054631464, t_28, t_27->len);
S_json_tree_Tree * t_29 = ((S_json_tree_Tree * *)t_27->p)[t_28];
int32_t t_30 = t_29->f0;
uint8_t t_31 = (t_30 == 2);
switch (t_31) {
case INT64_C(1):
{
tn_arr * t_32 = v5->f3;
int64_t t_33 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 74054631464, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
double t_35 = f_number_of_json_tree(t_34);
t_26 = ((float)t_35);
break;
}
default: {
t_26 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_12, 0)) tn_panic(1, 74054631464, t_25, l_12);
((float *)d_12)[t_25] = t_26;
}

}

int64_t l_36 = v3->len; void *d_36 = (void *)v3->p;
char *m_37 = tn_mark();
int64_t dr_38 = tn_del_in();
int64_t t_39 = v4;
int64_t t_40 = INT64_C(0) + t_39;
int64_t t_41 = v4;
int64_t t_42 = INT64_C(0) + t_41;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_40, 0, 3) && tn_fits(t_40, 0, 3, l_36) && tn_fits_int(t_42, 0, 3) && tn_fits(t_42, 0, 3, l_36), 1), 1, 1.0)) {
for (v7 = 0; v7 < 3; v7++) { tn_release(m_37); tn_del_round(dr_38);
float t_43 = ((float *)d_36)[((int64_t)v4 + (int64_t)v7)];
float t_44 = ((float *)d_36)[((int64_t)v4 + (int64_t)v7)];
if (((t_43 - t_44) != (0.0f))) {
static const struct { int32_t len; char d[15]; } s_45 = { 14, { 32,105,115,32,110,111,116,32,102,105,110,105,116,101,0 } };
tn_str * t_46 = tn_concat(v2, ((tn_str *)&s_45));
tn_str * t_47 = f__wrong_bench_day(t_46);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_48 = tn_alloc(sizeof(V_93a359bc_25));
#else
tn_enum * t_48 = tn_alloc(sizeof(V_ea9277c9_25));
#endif
t_48->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_25 *)t_48)->f0 = t_47;
#else
((V_ea9277c9_25 *)t_48)->f0 = t_47;
#endif
tn_enum * t_49 = t_48;
tn_del_out(dr_38);
return t_49;
}
}
} else {
for (v7 = 0; v7 < 3; v7++) { tn_release(m_37); tn_del_round(dr_38);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v4, v7, &t_50), 0)) tn_panic(217, 74054631467, 0, 0);
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_36, 0)) tn_panic(1, 74054631467, t_51, l_36);
float t_52 = ((float *)d_36)[t_51];
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v4, v7, &t_53), 0)) tn_panic(217, 74054631467, 0, 0);
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_36, 0)) tn_panic(1, 74054631467, t_54, l_36);
float t_55 = ((float *)d_36)[t_54];
if (((t_52 - t_55) != (0.0f))) {
static const struct { int32_t len; char d[15]; } s_56 = { 14, { 32,105,115,32,110,111,116,32,102,105,110,105,116,101,0 } };
tn_str * t_57 = tn_concat(v2, ((tn_str *)&s_56));
tn_str * t_58 = f__wrong_bench_day(t_57);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc(sizeof(V_93a359bc_25));
#else
tn_enum * t_59 = tn_alloc(sizeof(V_ea9277c9_25));
#endif
t_59->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_25 *)t_59)->f0 = t_58;
#else
((V_ea9277c9_25 *)t_59)->f0 = t_58;
#endif
tn_enum * t_60 = t_59;
tn_del_out(dr_38);
return t_60;
}
}
tn_release(m_37); tn_del_round(dr_38);
}
 tn_del_out(dr_38);
tn_enum * t_61 = tn_alloc(sizeof(V_a7381ed0_2));
t_61->tag = 0;
((V_a7381ed0_2 *)t_61)->f0 = 1;
return t_61;
}
static tn_enum * f__one_bench_day(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2, float v3, float v4, float v5) {
S_json_tree_Tree * v6;
float v7;
S_json_tree_Tree * t_1 = f_part_json_tree(v0, v1);
v6 = t_1;
int32_t t_2 = v6->f0;
if ((t_2 == 0)) {
tn_enum * t_3 = tn_alloc(sizeof(V_78cd1142));
t_3->tag = 0;
((V_78cd1142 *)t_3)->f0 = v3;
return t_3;
}
float t_4;
int32_t t_5 = v6->f0;
uint8_t t_6 = (t_5 == 2);
switch (t_6) {
case INT64_C(1):
{
double t_7 = f_number_of_json_tree(v6);
t_4 = ((float)t_7);
break;
}
default: {
t_4 = v3;
break;
}
}
v7 = t_4;
uint8_t t_8 = ((v7 - v7) != (0.0f));
if (!t_8) {
t_8 = ((uint8_t)tn_lt_f32(v7, v4));
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = ((uint8_t)tn_lt_f32(v5, v7));
}
if (t_9) {
static const struct { int32_t len; char d[14]; } s_10 = { 13, { 32,111,117,116,32,111,102,32,114,97,110,103,101,0 } };
tn_str * t_11 = tn_concat(v2, ((tn_str *)&s_10));
tn_str * t_12 = f__wrong_bench_day(t_11);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_40));
#else
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_40));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_40 *)t_13)->f0 = t_12;
#else
((V_ea9277c9_40 *)t_13)->f0 = t_12;
#endif
return t_13;
}
tn_enum * t_14 = tn_alloc(sizeof(V_78cd1142));
t_14->tag = 0;
((V_78cd1142 *)t_14)->f0 = v7;
return t_14;
}
static tn_enum * f_load_bench_day(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * v5;
tn_str * v6;
float v7;
tn_arr * v8;
S_json_tree_Tree * v9;
tn_str * v10;
int32_t v11;
S_json_tree_Tree * v12;
tn_str * v13;
float v14;
tn_str * v15;
float v16;
float v17;
tn_arr * v18;
tn_str * v19;
uint8_t v20;
S_vec3 v21;
tn_str * v22;
uint8_t v23;
tn_str * v24;
float v25;
tn_str * v26;
uint8_t v27;
tn_str * v28;
uint8_t v29;
tn_str * v30;
uint8_t v31;
tn_str * v32;
uint8_t v33;
tn_str * v34;
float v35;
S_json_tree_Tree * v36;
tn_str * v37;
float v38;
tn_str * v39;
float v40;
tn_str * v41;
float v42;
S_json_tree_Tree * v43;
tn_str * v44;
float v45;
tn_str * v46;
uint8_t v47;
tn_str * v48;
uint8_t v49;
S_json_tree_Tree * v50;
tn_str * v51;
uint8_t v52;
tn_str * v53;
float v54;
tn_str * v55;
uint8_t v56;
tn_str * v57;
float v58;
float v59;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_json_tree_Tree * t_1;
tn_enum * t_2 = f_read_json_tree(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_d67427f5 *)t_3)->f0;
#else
v4 = ((V_929f09d7 *)t_3)->f0;
#endif
t_1 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_10));
#else
v3 = ((V_ea9277c9_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_4)->f0 = v3;
#else
((V_ea9277c9_10 *)t_4)->f0 = v3;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_1;
int32_t t_5 = v5->f0;
if ((t_5 != 5)) {
static const struct { int32_t len; char d[48]; } s_6 = { 47, { 119,97,108,107,46,116,105,109,101,79,102,68,97,121,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,32,111,114,32,97,32,102,105,108,101,32,110,97,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_10));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_7)->f0 = ((tn_str *)&s_6);
#else
((V_ea9277c9_10 *)t_7)->f0 = ((tn_str *)&s_6);
#endif
return t_7;
}
float t_8;
static const struct { int32_t len; char d[13]; } s_9 = { 12, { 98,108,101,110,100,83,101,99,111,110,100,115,0 } };
static const struct { int32_t len; char d[13]; } s_10 = { 12, { 98,108,101,110,100,83,101,99,111,110,100,115,0 } };
tn_enum * t_11 = f__one_bench_day(v5, ((tn_str *)&s_9), ((tn_str *)&s_10), (1.5f), (0.0f), (30.0f));
tn_enum * t_12 = t_11;
switch (t_12->tag) {
case INT64_C(0):
{
v7 = ((V_78cd1142 *)t_12)->f0;
t_8 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_40 *)t_12)->f0;
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_10));
#else
v6 = ((V_ea9277c9_40 *)t_12)->f0;
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_13)->f0 = v6;
#else
((V_ea9277c9_10 *)t_13)->f0 = v6;
#endif
return t_13;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_14 = tn_del_arr_new(0, 2, 4, 5180, 74054631485);
((float *)t_14->p)[0] = t_8;
((float *)t_14->p)[1] = (-1.0f);
v8 = t_14;
static const struct { int32_t len; char d[8]; } s_15 = { 7, { 112,114,101,115,101,116,115,0 } };
S_json_tree_Tree * t_16 = f_part_json_tree(v5, ((tn_str *)&s_15));
v9 = t_16;
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 115,116,97,114,116,0 } };
static const struct { int32_t len; char d[1]; } s_18 = { 0, { 0 } };
tn_str * t_19 = f_text_of_json_tree(v5, ((tn_str *)&s_17), ((tn_str *)&s_18));
v10 = t_19;
int32_t t_20 = v9->f0;
if ((t_20 != 4)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_21 = tn_alloc(sizeof(V_caa9cd69_10));
#else
tn_enum * t_21 = tn_alloc(sizeof(V_9cbc26ad_10));
#endif
t_21->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_10 *)t_21)->f0 = v8;
#else
((V_9cbc26ad_10 *)t_21)->f0 = v8;
#endif
return t_21;
}
tn_arr * t_22 = v9->f3;
int32_t t_23 = t_22->len;
int32_t t_24 = t_23;
tn_side sv0; tn_side_enter(&sv0);
char *m_25 = tn_mark();
int64_t dr_26 = tn_del_in();
{
for (v11 = 0; v11 < t_24; v11++) { tn_release(m_25); tn_del_round(dr_26);
tn_arr * t_27 = v9->f3;
int64_t t_28 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 74054631490, t_28, t_27->len);
S_json_tree_Tree * t_29 = ((S_json_tree_Tree * *)t_27->p)[t_28];
v12 = t_29;
static const struct { int32_t len; char d[3]; } s_30 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_31 = { 0, { 0 } };
tn_str * t_32 = f_text_of_json_tree(v12, ((tn_str *)&s_30), ((tn_str *)&s_31));
v13 = t_32;
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
if (((uint8_t)tn_streq(v13, ((tn_str *)&s_33)))) {
static const struct { int32_t len; char d[25]; } s_34 = { 24, { 101,118,101,114,121,32,112,114,101,115,101,116,32,110,101,101,100,115,32,97,110,32,105,100,0 } };
tn_str * t_35 = f__wrong_bench_day(((tn_str *)&s_34));
tn_str * t_36 = tn_keep_str(t_35, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_37 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_37 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_37->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_37)->f0 = t_36;
#else
((V_ea9277c9_10 *)t_37)->f0 = t_36;
#endif
tn_enum * t_38 = t_37;
tn_side_exit(&sv0);
tn_enum * t_39 = t_38;
tn_del_out(dr_26);
return t_39;
}
tn_str * t_40 = tn_keep_ks(v13, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_40;
static const struct { int32_t len; char d[6]; } s_41 = { 5, { 108,97,98,101,108,0 } };
tn_str * t_42 = f_text_of_json_tree(v12, ((tn_str *)&s_41), v13);
tn_str * t_43 = tn_keep_ks(t_42, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_43;
v14 = ((float)(v11 + 1));
float t_44;
static const struct { int32_t len; char d[4]; } s_45 = { 3, { 107,101,121,0 } };
static const struct { int32_t len; char d[4]; } s_46 = { 3, { 107,101,121,0 } };
tn_enum * t_47 = f__one_bench_day(v12, ((tn_str *)&s_45), ((tn_str *)&s_46), v14, (0.0f), (9.0f));
tn_enum * t_48 = t_47;
switch (t_48->tag) {
case INT64_C(0):
{
v16 = ((V_78cd1142 *)t_48)->f0;
t_44 = v16;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_93a359bc_40 *)t_48)->f0;
#else
v15 = ((V_ea9277c9_40 *)t_48)->f0;
#endif
tn_str * t_49 = tn_keep_str(v15, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_50 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_50 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_50->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_50)->f0 = t_49;
#else
((V_ea9277c9_10 *)t_50)->f0 = t_49;
#endif
tn_enum * t_51 = t_50;
tn_side_exit(&sv0);
tn_enum * t_52 = t_51;
tn_del_out(dr_26);
return t_52;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v17 = t_44;
tn_arr * t_53 = tn_arr_slice(v1, 0, (int64_t)41, 4, 5180, 74054631497);
v18 = t_53;
static const struct { int32_t len; char d[13]; } s_54 = { 12, { 115,117,110,68,105,114,101,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[13]; } s_55 = { 12, { 115,117,110,68,105,114,101,99,116,105,111,110,0 } };
tn_enum * t_56 = f__three_bench_day(v12, ((tn_str *)&s_54), ((tn_str *)&s_55), v18, 0);
tn_enum * t_57 = t_56;
switch (t_57->tag) {
case INT64_C(0):
{
v20 = ((V_a7381ed0_2 *)t_57)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v19 = ((V_93a359bc_25 *)t_57)->f0;
#else
v19 = ((V_ea9277c9_25 *)t_57)->f0;
#endif
tn_str * t_58 = tn_keep_str(v19, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_59 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_59->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_59)->f0 = t_58;
#else
((V_ea9277c9_10 *)t_59)->f0 = t_58;
#endif
tn_enum * t_60 = t_59;
tn_side_exit(&sv0);
tn_enum * t_61 = t_60;
tn_del_out(dr_26);
return t_61;
break;
}
default: __builtin_unreachable();
}
S_vec3 t_62 = f__at_bench_day(v18, 0);
v21 = t_62;
float t_63 = f_shader_fn_dot_vec3_vec3(v21, v21);
if ((t_63 < (1e-8f))) {
static const struct { int32_t len; char d[18]; } s_64 = { 17, { 122,101,114,111,32,115,117,110,68,105,114,101,99,116,105,111,110,0 } };
tn_str * t_65 = f__wrong_bench_day(((tn_str *)&s_64));
tn_str * t_66 = tn_keep_str(t_65, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_67 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_67 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_67->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_67)->f0 = t_66;
#else
((V_ea9277c9_10 *)t_67)->f0 = t_66;
#endif
tn_enum * t_68 = t_67;
tn_side_exit(&sv0);
tn_enum * t_69 = t_68;
tn_del_out(dr_26);
return t_69;
}
S_vec3 t_70 = f_unit_model_draft(v21);
f__set_bench_day(v18, 0, t_70);
static const struct { int32_t len; char d[9]; } s_71 = { 8, { 115,117,110,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[9]; } s_72 = { 8, { 115,117,110,67,111,108,111,114,0 } };
tn_enum * t_73 = f__three_bench_day(v12, ((tn_str *)&s_71), ((tn_str *)&s_72), v18, 3);
tn_enum * t_74 = t_73;
switch (t_74->tag) {
case INT64_C(0):
{
v23 = ((V_a7381ed0_2 *)t_74)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v22 = ((V_93a359bc_25 *)t_74)->f0;
#else
v22 = ((V_ea9277c9_25 *)t_74)->f0;
#endif
tn_str * t_75 = tn_keep_str(v22, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_76 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_76 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_76->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_76)->f0 = t_75;
#else
((V_ea9277c9_10 *)t_76)->f0 = t_75;
#endif
tn_enum * t_77 = t_76;
tn_side_exit(&sv0);
tn_enum * t_78 = t_77;
tn_del_out(dr_26);
return t_78;
break;
}
default: __builtin_unreachable();
}
int64_t t_79 = (int64_t)18;
float t_80;
static const struct { int32_t len; char d[13]; } s_81 = { 12, { 115,117,110,73,110,116,101,110,115,105,116,121,0 } };
static const struct { int32_t len; char d[13]; } s_82 = { 12, { 115,117,110,73,110,116,101,110,115,105,116,121,0 } };
int64_t t_83 = (int64_t)18;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v1->len, 0)) tn_panic(1, 74054631503, t_83, v1->len);
float t_84 = ((float *)v1->p)[t_83];
tn_enum * t_85 = f__one_bench_day(v12, ((tn_str *)&s_81), ((tn_str *)&s_82), t_84, (0.0f), (100.0f));
tn_enum * t_86 = t_85;
switch (t_86->tag) {
case INT64_C(0):
{
v25 = ((V_78cd1142 *)t_86)->f0;
t_80 = v25;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v24 = ((V_93a359bc_40 *)t_86)->f0;
#else
v24 = ((V_ea9277c9_40 *)t_86)->f0;
#endif
tn_str * t_87 = tn_keep_str(v24, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_88 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_88 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_88->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_88)->f0 = t_87;
#else
((V_ea9277c9_10 *)t_88)->f0 = t_87;
#endif
tn_enum * t_89 = t_88;
tn_side_exit(&sv0);
tn_enum * t_90 = t_89;
tn_del_out(dr_26);
return t_90;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631503, t_79, v18->len);
((float *)v18->p)[t_79] = t_80;
static const struct { int32_t len; char d[9]; } s_91 = { 8, { 115,107,121,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[9]; } s_92 = { 8, { 115,107,121,67,111,108,111,114,0 } };
tn_enum * t_93 = f__three_bench_day(v12, ((tn_str *)&s_91), ((tn_str *)&s_92), v18, 6);
tn_enum * t_94 = t_93;
switch (t_94->tag) {
case INT64_C(0):
{
v27 = ((V_a7381ed0_2 *)t_94)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v26 = ((V_93a359bc_25 *)t_94)->f0;
#else
v26 = ((V_ea9277c9_25 *)t_94)->f0;
#endif
tn_str * t_95 = tn_keep_str(v26, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_96 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_96 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_96->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_96)->f0 = t_95;
#else
((V_ea9277c9_10 *)t_96)->f0 = t_95;
#endif
tn_enum * t_97 = t_96;
tn_side_exit(&sv0);
tn_enum * t_98 = t_97;
tn_del_out(dr_26);
return t_98;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[12]; } s_99 = { 11, { 103,114,111,117,110,100,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[12]; } s_100 = { 11, { 103,114,111,117,110,100,67,111,108,111,114,0 } };
tn_enum * t_101 = f__three_bench_day(v12, ((tn_str *)&s_99), ((tn_str *)&s_100), v18, 9);
tn_enum * t_102 = t_101;
switch (t_102->tag) {
case INT64_C(0):
{
v29 = ((V_a7381ed0_2 *)t_102)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v28 = ((V_93a359bc_25 *)t_102)->f0;
#else
v28 = ((V_ea9277c9_25 *)t_102)->f0;
#endif
tn_str * t_103 = tn_keep_str(v28, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_104 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_104 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_104->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_104)->f0 = t_103;
#else
((V_ea9277c9_10 *)t_104)->f0 = t_103;
#endif
tn_enum * t_105 = t_104;
tn_side_exit(&sv0);
tn_enum * t_106 = t_105;
tn_del_out(dr_26);
return t_106;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[9]; } s_107 = { 8, { 102,111,103,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[9]; } s_108 = { 8, { 102,111,103,67,111,108,111,114,0 } };
tn_enum * t_109 = f__three_bench_day(v12, ((tn_str *)&s_107), ((tn_str *)&s_108), v18, 12);
tn_enum * t_110 = t_109;
switch (t_110->tag) {
case INT64_C(0):
{
v31 = ((V_a7381ed0_2 *)t_110)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v30 = ((V_93a359bc_25 *)t_110)->f0;
#else
v30 = ((V_ea9277c9_25 *)t_110)->f0;
#endif
tn_str * t_111 = tn_keep_str(v30, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_112 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_112 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_112->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_112)->f0 = t_111;
#else
((V_ea9277c9_10 *)t_112)->f0 = t_111;
#endif
tn_enum * t_113 = t_112;
tn_side_exit(&sv0);
tn_enum * t_114 = t_113;
tn_del_out(dr_26);
return t_114;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[11]; } s_115 = { 10, { 99,108,101,97,114,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[11]; } s_116 = { 10, { 99,108,101,97,114,67,111,108,111,114,0 } };
tn_enum * t_117 = f__three_bench_day(v12, ((tn_str *)&s_115), ((tn_str *)&s_116), v18, 15);
tn_enum * t_118 = t_117;
switch (t_118->tag) {
case INT64_C(0):
{
v33 = ((V_a7381ed0_2 *)t_118)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v32 = ((V_93a359bc_25 *)t_118)->f0;
#else
v32 = ((V_ea9277c9_25 *)t_118)->f0;
#endif
tn_str * t_119 = tn_keep_str(v32, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_120 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_120 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_120->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_120)->f0 = t_119;
#else
((V_ea9277c9_10 *)t_120)->f0 = t_119;
#endif
tn_enum * t_121 = t_120;
tn_side_exit(&sv0);
tn_enum * t_122 = t_121;
tn_del_out(dr_26);
return t_122;
break;
}
default: __builtin_unreachable();
}
int64_t t_123 = (int64_t)19;
float t_124;
static const struct { int32_t len; char d[10]; } s_125 = { 9, { 110,105,103,104,116,71,108,111,119,0 } };
static const struct { int32_t len; char d[10]; } s_126 = { 9, { 110,105,103,104,116,71,108,111,119,0 } };
int64_t t_127 = (int64_t)19;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)v1->len, 0)) tn_panic(1, 74054631508, t_127, v1->len);
float t_128 = ((float *)v1->p)[t_127];
tn_enum * t_129 = f__one_bench_day(v12, ((tn_str *)&s_125), ((tn_str *)&s_126), t_128, (0.0f), (10.0f));
tn_enum * t_130 = t_129;
switch (t_130->tag) {
case INT64_C(0):
{
v35 = ((V_78cd1142 *)t_130)->f0;
t_124 = v35;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v34 = ((V_93a359bc_40 *)t_130)->f0;
#else
v34 = ((V_ea9277c9_40 *)t_130)->f0;
#endif
tn_str * t_131 = tn_keep_str(v34, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_132 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_132 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_132->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_132)->f0 = t_131;
#else
((V_ea9277c9_10 *)t_132)->f0 = t_131;
#endif
tn_enum * t_133 = t_132;
tn_side_exit(&sv0);
tn_enum * t_134 = t_133;
tn_del_out(dr_26);
return t_134;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631508, t_123, v18->len);
((float *)v18->p)[t_123] = t_124;
static const struct { int32_t len; char d[12]; } s_135 = { 11, { 112,104,121,115,105,99,97,108,83,107,121,0 } };
S_json_tree_Tree * t_136 = f_part_json_tree(v12, ((tn_str *)&s_135));
v36 = t_136;
int64_t t_137 = (int64_t)20;
float t_138;
static const struct { int32_t len; char d[12]; } s_139 = { 11, { 115,117,110,82,97,100,105,97,110,99,101,0 } };
static const struct { int32_t len; char d[24]; } s_140 = { 23, { 112,104,121,115,105,99,97,108,83,107,121,46,115,117,110,82,97,100,105,97,110,99,101,0 } };
int64_t t_141 = (int64_t)20;
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)v1->len, 0)) tn_panic(1, 74054631510, t_141, v1->len);
float t_142 = ((float *)v1->p)[t_141];
tn_enum * t_143 = f__one_bench_day(v36, ((tn_str *)&s_139), ((tn_str *)&s_140), t_142, (0.0f), (100.0f));
tn_enum * t_144 = t_143;
switch (t_144->tag) {
case INT64_C(0):
{
v38 = ((V_78cd1142 *)t_144)->f0;
t_138 = v38;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v37 = ((V_93a359bc_40 *)t_144)->f0;
#else
v37 = ((V_ea9277c9_40 *)t_144)->f0;
#endif
tn_str * t_145 = tn_keep_str(v37, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_146 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_146 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_146->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_146)->f0 = t_145;
#else
((V_ea9277c9_10 *)t_146)->f0 = t_145;
#endif
tn_enum * t_147 = t_146;
tn_side_exit(&sv0);
tn_enum * t_148 = t_147;
tn_del_out(dr_26);
return t_148;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_137 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631510, t_137, v18->len);
((float *)v18->p)[t_137] = t_138;
int64_t t_149 = (int64_t)21;
float t_150;
static const struct { int32_t len; char d[9]; } s_151 = { 8, { 99,111,118,101,114,97,103,101,0 } };
static const struct { int32_t len; char d[21]; } s_152 = { 20, { 112,104,121,115,105,99,97,108,83,107,121,46,99,111,118,101,114,97,103,101,0 } };
int64_t t_153 = (int64_t)21;
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)v1->len, 0)) tn_panic(1, 74054631511, t_153, v1->len);
float t_154 = ((float *)v1->p)[t_153];
tn_enum * t_155 = f__one_bench_day(v36, ((tn_str *)&s_151), ((tn_str *)&s_152), t_154, (0.0f), (1.0f));
tn_enum * t_156 = t_155;
switch (t_156->tag) {
case INT64_C(0):
{
v40 = ((V_78cd1142 *)t_156)->f0;
t_150 = v40;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v39 = ((V_93a359bc_40 *)t_156)->f0;
#else
v39 = ((V_ea9277c9_40 *)t_156)->f0;
#endif
tn_str * t_157 = tn_keep_str(v39, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_158 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_158 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_158->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_158)->f0 = t_157;
#else
((V_ea9277c9_10 *)t_158)->f0 = t_157;
#endif
tn_enum * t_159 = t_158;
tn_side_exit(&sv0);
tn_enum * t_160 = t_159;
tn_del_out(dr_26);
return t_160;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631511, t_149, v18->len);
((float *)v18->p)[t_149] = t_150;
int64_t t_161 = (int64_t)22;
float t_162;
static const struct { int32_t len; char d[5]; } s_163 = { 4, { 104,97,122,101,0 } };
static const struct { int32_t len; char d[17]; } s_164 = { 16, { 112,104,121,115,105,99,97,108,83,107,121,46,104,97,122,101,0 } };
int64_t t_165 = (int64_t)22;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)v1->len, 0)) tn_panic(1, 74054631512, t_165, v1->len);
float t_166 = ((float *)v1->p)[t_165];
tn_enum * t_167 = f__one_bench_day(v36, ((tn_str *)&s_163), ((tn_str *)&s_164), t_166, (0.0f), (0.002f));
tn_enum * t_168 = t_167;
switch (t_168->tag) {
case INT64_C(0):
{
v42 = ((V_78cd1142 *)t_168)->f0;
t_162 = v42;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v41 = ((V_93a359bc_40 *)t_168)->f0;
#else
v41 = ((V_ea9277c9_40 *)t_168)->f0;
#endif
tn_str * t_169 = tn_keep_str(v41, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_170 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_170 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_170->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_170)->f0 = t_169;
#else
((V_ea9277c9_10 *)t_170)->f0 = t_169;
#endif
tn_enum * t_171 = t_170;
tn_side_exit(&sv0);
tn_enum * t_172 = t_171;
tn_del_out(dr_26);
return t_172;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631512, t_161, v18->len);
((float *)v18->p)[t_161] = t_162;
static const struct { int32_t len; char d[16]; } s_173 = { 15, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,0 } };
S_json_tree_Tree * t_174 = f_part_json_tree(v12, ((tn_str *)&s_173));
v43 = t_174;
int64_t t_175 = (int64_t)23;
float t_176;
static const struct { int32_t len; char d[8]; } s_177 = { 7, { 100,101,110,115,105,116,121,0 } };
static const struct { int32_t len; char d[24]; } s_178 = { 23, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,46,100,101,110,115,105,116,121,0 } };
int64_t t_179 = (int64_t)23;
if (__builtin_expect((uint64_t)t_179 >= (uint64_t)v1->len, 0)) tn_panic(1, 74054631514, t_179, v1->len);
float t_180 = ((float *)v1->p)[t_179];
tn_enum * t_181 = f__one_bench_day(v43, ((tn_str *)&s_177), ((tn_str *)&s_178), t_180, (0.0f), (1.0f));
tn_enum * t_182 = t_181;
switch (t_182->tag) {
case INT64_C(0):
{
v45 = ((V_78cd1142 *)t_182)->f0;
t_176 = v45;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v44 = ((V_93a359bc_40 *)t_182)->f0;
#else
v44 = ((V_ea9277c9_40 *)t_182)->f0;
#endif
tn_str * t_183 = tn_keep_str(v44, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_184 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_184 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_184->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_184)->f0 = t_183;
#else
((V_ea9277c9_10 *)t_184)->f0 = t_183;
#endif
tn_enum * t_185 = t_184;
tn_side_exit(&sv0);
tn_enum * t_186 = t_185;
tn_del_out(dr_26);
return t_186;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_175 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631514, t_175, v18->len);
((float *)v18->p)[t_175] = t_176;
static const struct { int32_t len; char d[5]; } s_187 = { 4, { 116,105,110,116,0 } };
static const struct { int32_t len; char d[21]; } s_188 = { 20, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,46,116,105,110,116,0 } };
tn_enum * t_189 = f__three_bench_day(v43, ((tn_str *)&s_187), ((tn_str *)&s_188), v18, 24);
tn_enum * t_190 = t_189;
switch (t_190->tag) {
case INT64_C(0):
{
v47 = ((V_a7381ed0_2 *)t_190)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v46 = ((V_93a359bc_25 *)t_190)->f0;
#else
v46 = ((V_ea9277c9_25 *)t_190)->f0;
#endif
tn_str * t_191 = tn_keep_str(v46, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_192 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_192 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_192->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_192)->f0 = t_191;
#else
((V_ea9277c9_10 *)t_192)->f0 = t_191;
#endif
tn_enum * t_193 = t_192;
tn_side_exit(&sv0);
tn_enum * t_194 = t_193;
tn_del_out(dr_26);
return t_194;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[8]; } s_195 = { 7, { 97,109,98,105,101,110,116,0 } };
static const struct { int32_t len; char d[24]; } s_196 = { 23, { 118,111,108,117,109,101,116,114,105,99,76,105,103,104,116,46,97,109,98,105,101,110,116,0 } };
tn_enum * t_197 = f__three_bench_day(v43, ((tn_str *)&s_195), ((tn_str *)&s_196), v18, 27);
tn_enum * t_198 = t_197;
switch (t_198->tag) {
case INT64_C(0):
{
v49 = ((V_a7381ed0_2 *)t_198)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v48 = ((V_93a359bc_25 *)t_198)->f0;
#else
v48 = ((V_ea9277c9_25 *)t_198)->f0;
#endif
tn_str * t_199 = tn_keep_str(v48, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_200 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_200 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_200->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_200)->f0 = t_199;
#else
((V_ea9277c9_10 *)t_200)->f0 = t_199;
#endif
tn_enum * t_201 = t_200;
tn_side_exit(&sv0);
tn_enum * t_202 = t_201;
tn_del_out(dr_26);
return t_202;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[10]; } s_203 = { 9, { 100,121,110,97,109,105,99,71,73,0 } };
S_json_tree_Tree * t_204 = f_part_json_tree(v12, ((tn_str *)&s_203));
v50 = t_204;
S_vec3 t_205 = f__at_bench_day(v18, 0);
f__set_bench_day(v18, 30, t_205);
static const struct { int32_t len; char d[9]; } s_206 = { 8, { 115,117,110,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[19]; } s_207 = { 18, { 100,121,110,97,109,105,99,71,73,46,115,117,110,67,111,108,111,114,0 } };
tn_enum * t_208 = f__three_bench_day(v50, ((tn_str *)&s_206), ((tn_str *)&s_207), v18, (30 + 3));
tn_enum * t_209 = t_208;
switch (t_209->tag) {
case INT64_C(0):
{
v52 = ((V_a7381ed0_2 *)t_209)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v51 = ((V_93a359bc_25 *)t_209)->f0;
#else
v51 = ((V_ea9277c9_25 *)t_209)->f0;
#endif
tn_str * t_210 = tn_keep_str(v51, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_211 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_211 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_211->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_211)->f0 = t_210;
#else
((V_ea9277c9_10 *)t_211)->f0 = t_210;
#endif
tn_enum * t_212 = t_211;
tn_side_exit(&sv0);
tn_enum * t_213 = t_212;
tn_del_out(dr_26);
return t_213;
break;
}
default: __builtin_unreachable();
}
int64_t t_214 = ((int64_t)30 + (int64_t)6);
float t_215;
static const struct { int32_t len; char d[13]; } s_216 = { 12, { 115,117,110,73,110,116,101,110,115,105,116,121,0 } };
static const struct { int32_t len; char d[23]; } s_217 = { 22, { 100,121,110,97,109,105,99,71,73,46,115,117,110,73,110,116,101,110,115,105,116,121,0 } };
int64_t t_218 = ((int64_t)30 + (int64_t)6);
if (__builtin_expect((uint64_t)t_218 >= (uint64_t)v1->len, 0)) tn_panic(1, 74054631520, t_218, v1->len);
float t_219 = ((float *)v1->p)[t_218];
tn_enum * t_220 = f__one_bench_day(v50, ((tn_str *)&s_216), ((tn_str *)&s_217), t_219, (0.0f), (100.0f));
tn_enum * t_221 = t_220;
switch (t_221->tag) {
case INT64_C(0):
{
v54 = ((V_78cd1142 *)t_221)->f0;
t_215 = v54;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v53 = ((V_93a359bc_40 *)t_221)->f0;
#else
v53 = ((V_ea9277c9_40 *)t_221)->f0;
#endif
tn_str * t_222 = tn_keep_str(v53, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_223 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_223 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_223->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_223)->f0 = t_222;
#else
((V_ea9277c9_10 *)t_223)->f0 = t_222;
#endif
tn_enum * t_224 = t_223;
tn_side_exit(&sv0);
tn_enum * t_225 = t_224;
tn_del_out(dr_26);
return t_225;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_214 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631520, t_214, v18->len);
((float *)v18->p)[t_214] = t_215;
static const struct { int32_t len; char d[9]; } s_226 = { 8, { 115,107,121,67,111,108,111,114,0 } };
static const struct { int32_t len; char d[19]; } s_227 = { 18, { 100,121,110,97,109,105,99,71,73,46,115,107,121,67,111,108,111,114,0 } };
tn_enum * t_228 = f__three_bench_day(v50, ((tn_str *)&s_226), ((tn_str *)&s_227), v18, (30 + 7));
tn_enum * t_229 = t_228;
switch (t_229->tag) {
case INT64_C(0):
{
v56 = ((V_a7381ed0_2 *)t_229)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v55 = ((V_93a359bc_25 *)t_229)->f0;
#else
v55 = ((V_ea9277c9_25 *)t_229)->f0;
#endif
tn_str * t_230 = tn_keep_str(v55, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_231 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_231 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_231->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_231)->f0 = t_230;
#else
((V_ea9277c9_10 *)t_231)->f0 = t_230;
#endif
tn_enum * t_232 = t_231;
tn_side_exit(&sv0);
tn_enum * t_233 = t_232;
tn_del_out(dr_26);
return t_233;
break;
}
default: __builtin_unreachable();
}
int64_t t_234 = ((int64_t)30 + (int64_t)10);
float t_235;
static const struct { int32_t len; char d[13]; } s_236 = { 12, { 115,107,121,73,110,116,101,110,115,105,116,121,0 } };
static const struct { int32_t len; char d[23]; } s_237 = { 22, { 100,121,110,97,109,105,99,71,73,46,115,107,121,73,110,116,101,110,115,105,116,121,0 } };
int64_t t_238 = ((int64_t)30 + (int64_t)10);
if (__builtin_expect((uint64_t)t_238 >= (uint64_t)v1->len, 0)) tn_panic(1, 74054631522, t_238, v1->len);
float t_239 = ((float *)v1->p)[t_238];
tn_enum * t_240 = f__one_bench_day(v50, ((tn_str *)&s_236), ((tn_str *)&s_237), t_239, (0.0f), (100.0f));
tn_enum * t_241 = t_240;
switch (t_241->tag) {
case INT64_C(0):
{
v58 = ((V_78cd1142 *)t_241)->f0;
t_235 = v58;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v57 = ((V_93a359bc_40 *)t_241)->f0;
#else
v57 = ((V_ea9277c9_40 *)t_241)->f0;
#endif
tn_str * t_242 = tn_keep_str(v57, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_243 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_243 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_243->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_243)->f0 = t_242;
#else
((V_ea9277c9_10 *)t_243)->f0 = t_242;
#endif
tn_enum * t_244 = t_243;
tn_side_exit(&sv0);
tn_enum * t_245 = t_244;
tn_del_out(dr_26);
return t_245;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_234 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631522, t_234, v18->len);
((float *)v18->p)[t_234] = t_235;
S_vec3 t_246 = f__at_bench_day(v18, 30);
S_vec3 t_247 = f__at_bench_day(v18, (30 + 3));
S_vec3 t_248 = f__at_bench_day(v18, (30 + 7));
int64_t t_249 = ((int64_t)30 + (int64_t)6);
if (__builtin_expect((uint64_t)t_249 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631523, t_249, v18->len);
float t_250 = ((float *)v18->p)[t_249];
int64_t t_251 = ((int64_t)30 + (int64_t)10);
if (__builtin_expect((uint64_t)t_251 >= (uint64_t)v18->len, 0)) tn_panic(1, 74054631523, t_251, v18->len);
float t_252 = ((float *)v18->p)[t_251];
uint8_t t_253 = f_good_sky_gi_bounce(((S_gi_bounce_GiSky){ .f0 = t_246, .f1 = t_247, .f2 = t_248, .f3 = t_250, .f4 = t_252 }));
if ((!t_253)) {
static const struct { int32_t len; char d[29]; } s_254 = { 28, { 105,110,118,97,108,105,100,32,100,121,110,97,109,105,99,71,73,32,118,97,108,117,101,115,32,105,110,32,0 } };
tn_str * t_255 = tn_concat(((tn_str *)&s_254), v13);
tn_str * t_256 = f__wrong_bench_day(t_255);
tn_str * t_257 = tn_keep_str(t_256, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_258 = tn_alloc_in(&sv0, sizeof(V_93a359bc_10));
#else
tn_enum * t_258 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_10));
#endif
t_258->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_258)->f0 = t_257;
#else
((V_ea9277c9_10 *)t_258)->f0 = t_257;
#endif
tn_enum * t_259 = t_258;
tn_side_exit(&sv0);
tn_enum * t_260 = t_259;
tn_del_out(dr_26);
return t_260;
}
if (((uint8_t)tn_streq(v13, v10))) {
int64_t t_261 = (int64_t)1;
if (__builtin_expect((uint64_t)t_261 >= (uint64_t)v8->len, 0)) tn_panic(1, 74054631524, t_261, v8->len);
((float *)v8->p)[t_261] = ((float)v11);
}
float t_262 = floorf(v17);
tn_del_alive(v8, 0, 74054631525);
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
((float *)v8->p)[v8->len++] = t_262;
tn_arr * t_263 = v18;
for (int64_t it_263 = 0; it_263 < t_263->len; it_263++) {
v59 = ((float *)t_263->p)[it_263];
tn_del_alive(v8, 0, 74054631526);
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
((float *)v8->p)[v8->len++] = v59;
}


}
tn_release(m_25); tn_del_round(dr_26);
}
tn_side_exit(&sv0); tn_del_out(dr_26);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_264 = tn_alloc(sizeof(V_caa9cd69_10));
#else
tn_enum * t_264 = tn_alloc(sizeof(V_9cbc26ad_10));
#endif
t_264->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_10 *)t_264)->f0 = v8;
#else
((V_9cbc26ad_10 *)t_264)->f0 = v8;
#endif
return t_264;
}
static void f_mixed_bench_day(tn_arr * v0, tn_arr * v1, float v2, tn_arr * v3) {
float v4;
int32_t v5;
int32_t v6;
S_vec3 v7;
v4 = ((v2 * v2) * ((3.0f) - ((2.0f) * v2)));
int64_t l_1 = v3->len; void *d_1 = (void *)v3->p;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 30, l_1) && tn_fits(INT64_C(0), 0, 30, l_2) && tn_fits(INT64_C(0), 0, 30, l_3), 1), 1, 1.0)) {
for (v5 = 0; v5 < 30; v5++) {
int64_t t_4 = (int64_t)v5;
float t_5 = ((float *)d_2)[(int64_t)v5];
float t_6 = ((float *)d_3)[(int64_t)v5];
float t_7 = ((float *)d_2)[(int64_t)v5];
((float *)d_1)[t_4] = (t_5 + ((t_6 - t_7) * v4));
}
} else {
for (v5 = 0; v5 < 30; v5++) {
int64_t t_8 = (int64_t)v5;
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_2, 0)) tn_panic(1, 74054631534, t_9, l_2);
float t_10 = ((float *)d_2)[t_9];
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 74054631534, t_11, l_3);
float t_12 = ((float *)d_3)[t_11];
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_2, 0)) tn_panic(1, 74054631534, t_13, l_2);
float t_14 = ((float *)d_2)[t_13];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_1, 0)) tn_panic(1, 74054631534, t_8, l_1);
((float *)d_1)[t_8] = (t_10 + ((t_12 - t_14) * v4));
}

}

int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
int64_t l_16 = v1->len; void *d_16 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 30, 41, l_15) && tn_fits(INT64_C(0), 30, 41, l_16), 1), 1, 1.0)) {
for (v6 = 30; v6 < 41; v6++) {
int64_t t_17 = (int64_t)v6;
float t_18 = ((float *)d_16)[(int64_t)v6];
((float *)d_15)[t_17] = t_18;
}
} else {
for (v6 = 30; v6 < 41; v6++) {
int64_t t_19 = (int64_t)v6;
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_16, 0)) tn_panic(1, 74054631535, t_20, l_16);
float t_21 = ((float *)d_16)[t_20];
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 74054631535, t_19, l_15);
((float *)d_15)[t_19] = t_21;
}

}

S_vec3 t_22 = f__at_bench_day(v3, 0);
v7 = t_22;
S_vec3 t_23;
float t_24 = f_shader_fn_dot_vec3_vec3(v7, v7);
uint8_t t_25 = (t_24 > (1e-6f));
switch (t_25) {
case INT64_C(1):
{
S_vec3 t_26 = f_unit_model_draft(v7);
t_23 = t_26;
break;
}
default: {
S_vec3 t_27 = f__at_bench_day(v1, 0);
t_23 = t_27;
break;
}
}
f__set_bench_day(v3, 0, t_23);
}
static inline float f_held_bench_fly(float v0) {
float t_1;
uint8_t t_2 = (v0 < (0.0001f));
switch (t_2) {
case INT64_C(1):
{
t_1 = (0.0001f);
break;
}
default: {
float t_3;
uint8_t t_4 = (v0 > (12.0f));
switch (t_4) {
case INT64_C(1):
{
t_3 = (12.0f);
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
static inline float f_faster(float v0, float v1) {
float v2;
if (((v1 - v1) != (0.0f))) {
return v0;
}
float t_1;
uint8_t t_2 = (v1 < (-20.0f));
switch (t_2) {
case INT64_C(1):
{
t_1 = (-20.0f);
break;
}
default: {
float t_3;
uint8_t t_4 = (v1 > (20.0f));
switch (t_4) {
case INT64_C(1):
{
t_3 = (20.0f);
break;
}
default: {
t_3 = v1;
break;
}
}
t_1 = t_3;
break;
}
}
v2 = t_1;
float t_5 = f_shader_fn_exp_float(((0.23f) * v2));
float t_6 = f_held_bench_fly((v0 * t_5));
return t_6;
}
static inline float f_first_bench_fly(float v0) {
float v1;
v1 = (v0 * (0.35f));
float t_1;
uint8_t t_2 = (v1 < (0.0001f));
switch (t_2) {
case INT64_C(1):
{
t_1 = (0.0001f);
break;
}
default: {
float t_3;
uint8_t t_4 = (v1 > (3.0f));
switch (t_4) {
case INT64_C(1):
{
t_3 = (3.0f);
break;
}
default: {
t_3 = v1;
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static inline float f_nearest_bench_fly(float v0, float v1) {
float v2;
float v3;
v2 = (v1 * (0.08f));
float t_1;
uint8_t t_2 = (v2 < (2.5e-5f));
switch (t_2) {
case INT64_C(1):
{
t_1 = (2.5e-5f);
break;
}
default: {
float t_3;
uint8_t t_4 = (v2 > (0.0007f));
switch (t_4) {
case INT64_C(1):
{
t_3 = (0.0007f);
break;
}
default: {
t_3 = v2;
break;
}
}
t_1 = t_3;
break;
}
}
v3 = t_1;
float t_5;
uint8_t t_6 = ((uint8_t)tn_lt_f32(v3, v0));
switch (t_6) {
case INT64_C(1):
{
t_5 = v3;
break;
}
default: {
t_5 = v0;
break;
}
}
return t_5;
}
static inline S_vec3 f__unit_bench_fly(S_vec3 v0) {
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
static inline S_vec3 f_step_bench_fly(S_vec3 v0, S_vec3 v1, S_vec3 v2, float v3, uint8_t v4, uint8_t v5, double v6) {
S_vec3 v7;
S_vec3 v8;
S_vec3 v9;
float v10;
float v11;
float v12;
float v13;
float v14;
uint8_t t_1 = ((v6 - v6) != (0.0));
if (!t_1) {
t_1 = (v6 <= (0.0));
}
if (t_1) {
return v0;
}
S_vec3 t_2 = f__unit_bench_fly(v1);
v7 = t_2;
S_vec3 t_3 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec3 t_4 = f_shader_fn_cross_vec3_vec3(v7, t_3);
S_vec3 t_5 = f__unit_bench_fly(t_4);
v8 = t_5;
float t_6 = v2.f0;
S_vec3 t_7 = f_shader_mul_vec3_float(v8, t_6);
float t_8 = v2.f2;
S_vec3 t_9 = f_shader_mul_vec3_float(v7, t_8);
S_vec3 t_10 = f_shader_add_vec3_vec3(t_7, t_9);
float t_11 = v2.f1;
S_vec3 t_12 = f_shader_new_vec3_float_float_float((0.0f), t_11, (0.0f));
S_vec3 t_13 = f_shader_add_vec3_vec3(t_10, t_12);
v9 = t_13;
float t_14 = f_shader_fn_dot_vec3_vec3(v9, v9);
float t_15 = sqrtf(t_14);
v10 = t_15;
if ((v10 <= (1e-6f))) {
return v0;
}
double t_16;
uint8_t t_17 = (v6 < (0.05));
switch (t_17) {
case INT64_C(1):
{
t_16 = v6;
break;
}
default: {
t_16 = (0.05);
break;
}
}
v11 = ((float)t_16);
float t_18;
uint8_t t_19 = v4;
switch (t_19) {
case INT64_C(1):
{
t_18 = (4.0f);
break;
}
default: {
t_18 = (1.0f);
break;
}
}
v12 = t_18;
float t_20;
uint8_t t_21 = v5;
switch (t_21) {
case INT64_C(1):
{
t_20 = (0.1f);
break;
}
default: {
t_20 = (1.0f);
break;
}
}
v13 = t_20;
float t_22;
uint8_t t_23 = (v10 > (1.0f));
switch (t_23) {
case INT64_C(1):
{
t_22 = v10;
break;
}
default: {
t_22 = (1.0f);
break;
}
}
v14 = ((((v3 * v12) * v13) * v11) / t_22);
S_vec3 t_24 = f_shader_mul_vec3_float(v9, v14);
S_vec3 t_25 = f_shader_add_vec3_vec3(v0, t_24);
return t_25;
}
static inline float f_above_bench_fly(float v0, float v1, float v2, float v3, float v4) {
float v5;
v5 = (((v1 - v2) + v3) + ((1.6f) * v4));
float t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32(v0, v5));
switch (t_2) {
case INT64_C(1):
{
t_1 = v5;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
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
if (__builtin_expect((uint64_t)i_4 >= (uint64_t)(l_1 > 3 ? l_1 - 3 : 0), 0)) { static const int64_t L[] = { 3003121678, 3003121678, 3003121678, 3003121678 }; int64_t k = i_4 < 0 || i_4 >= l_1 ? 0 : l_1 - i_4; tn_panic(1, L[k], i_4 + k, l_1); }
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
tn_arr * t_1 = tn_del_arr_fill(16, &(uint8_t){ 0 }, 1, 5172, 26960986143);
v1 = t_1;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 16, l_2), 1), 1, 1.0)) {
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6) && tn_fits(INT64_C(0), 0, t_4, l_7) && tn_fits(INT64_C(0), 0, t_4, l_8) && tn_fits(INT64_C(0), 0, t_4, l_9), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 9395241037, t_12, t_11->len);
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
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 9395241037, t_23, t_22->len);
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
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 9395241037, t_34, t_33->len);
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
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 9395241037, t_42, t_41->len);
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
v1 = ((V_93a359bc_78 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_22));
#else
v1 = ((V_ea9277c9_78 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_4)->f0 = v1;
#else
((V_ea9277c9_22 *)t_4)->f0 = v1;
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
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 9395241037, t_52, t_51->len);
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
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 9395241037, t_62, t_61->len);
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
tn_enum * t_83 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_83 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_83->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_83)->f0 = t_82;
#else
((V_ea9277c9_21 *)t_83)->f0 = t_82;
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
tn_arr * t_4 = tn_del_arr_fill(t_3, &(int32_t){ 0 }, 4, 5177, 82376130689);
v2 = t_4;
int32_t t_5 = v1->len;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 82376130690, 0, 0);
int32_t t_7 = t_6;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_7, l_8), 1), 1, 1.0)) {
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, t_22, l_14) && tn_fits(t_24, 1, t_22, l_14), 1), 1, 1.0)) {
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
tn_arr * t_10 = t_9->f24;
int32_t t_11 = t_10->len;
int32_t t_12 = (t_11 / 4);
int64_t t_13 = INT64_C(0) * 4;
{
for (v5 = 0; v5 < t_12; v5++) {
S_0globals * t_14 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_15 = t_14->f24;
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
tn_arr * t_19 = t_18->f24;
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
tn_arr * t_28 = t_27->f24;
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
tn_arr * t_35 = t_34->f24;
int32_t t_36 = t_35->len;
int32_t t_37 = (t_36 / 4);
int64_t t_38 = INT64_C(0) * 4;
int64_t t_39 = INT64_C(0) * 4;
{
for (v8 = 0; v8 < t_37; v8++) {
S_0globals * t_40 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_41 = t_40->f24;
int64_t t_42 = ((int64_t)v8 * (int64_t)4);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 82376130761, t_42, t_41->len);
tn_str * t_43 = ((tn_str * *)t_41->p)[t_42];
int32_t t_44 = f__apart_bench_recipe(v3, t_43);
v9 = t_44;
if ((v9 < v7)) {
v7 = v9;
S_0globals * t_45 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_46 = t_45->f24;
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
struct c_mesh_reduce_232 c_mesh_reduce_232 = { p_28, 0 };
if (tn_par(w_mesh_reduce_216, &c_mesh_reduce_232, sizeof c_mesh_reduce_232, n_28, 413, 1)) {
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
struct c_mesh_reduce_233 c_mesh_reduce_233 = { p_8, 0 };
if (tn_par(w_mesh_reduce_217, &c_mesh_reduce_233, sizeof c_mesh_reduce_233, n_8, 655, 1)) {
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
struct c_mesh_reduce_234 c_mesh_reduce_234 = { p_26, 0 };
if (tn_par(w_mesh_reduce_218, &c_mesh_reduce_234, sizeof c_mesh_reduce_234, n_26, 117, 1)) {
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
tn_arr * t_44 = t_43->f25;
int32_t t_45 = t_44->len;
int32_t t_46 = (t_45 / 3);
tn_side sv1; tn_side_enter(&sv1);
char *m_47 = tn_mark();
int64_t dr_48 = tn_del_in();
{
for (v12 = 0; v12 < t_46; v12++) { tn_release(m_47); tn_del_round(dr_48);
S_0globals * t_49 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_50 = t_49->f25;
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
tn_arr * t_60 = t_59->f25;
int64_t t_61 = (((int64_t)v12 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 82376130945, t_61, t_60->len);
tn_str * t_62 = ((tn_str * *)t_60->p)[t_61];
static const struct { int32_t len; char d[2]; } s_63 = { 1, { 32,0 } };
tn_arr * t_64 = tn_split(t_62, ((tn_str *)&s_63), 82376130945);
uint8_t t_65 = tn_index_str(t_64, (int64_t)v1) >= 0;
if (t_65) {
S_0globals * t_66 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_67 = t_66->f25;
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
tn_arr * t_12 = t_11->f24;
int32_t t_13 = t_12->len;
int32_t t_14 = (t_13 / 4);
tn_side sv0; tn_side_enter(&sv0);
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
{
for (v2 = 0; v2 < t_14; v2++) { tn_release(m_15); tn_del_round(dr_16);
v3 = (v2 * 4);
S_0globals * t_17 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_18 = t_17->f24;
int64_t t_19 = ((int64_t)v3 + (int64_t)2);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 82376130965, t_19, t_18->len);
tn_str * t_20 = ((tn_str * *)t_18->p)[t_19];
if (((uint8_t)!tn_streq(v1, t_20))) {
S_0globals * t_21 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_22 = t_21->f24;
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
tn_arr * t_30 = t_29->f24;
int64_t t_31 = ((int64_t)v3 + (int64_t)3);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 82376130969, t_31, t_30->len);
tn_str * t_32 = ((tn_str * *)t_30->p)[t_31];
v4 = t_32;
own4 = 0;
S_0globals * t_33 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_34 = t_33->f25;
int32_t t_35 = t_34->len;
int32_t t_36 = (t_35 / 3);
int64_t t_37 = INT64_C(0) * 3;
{
for (v5 = 0; v5 < t_36; v5++) {
S_0globals * t_38 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_39 = t_38->f25;
int64_t t_40 = ((int64_t)v5 * (int64_t)3);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 82376130971, t_40, t_39->len);
tn_str * t_41 = ((tn_str * *)t_39->p)[t_40];
S_0globals * t_42 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_43 = t_42->f24;
int64_t t_44 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 82376130971, t_44, t_43->len);
tn_str * t_45 = ((tn_str * *)t_43->p)[t_44];
if (((uint8_t)tn_streq(t_41, t_45))) {
static const struct { int32_t len; char d[21]; } s_46 = { 20, { 32,73,103,110,111,114,101,100,32,105,110,32,112,114,111,102,105,108,101,32,0 } };
S_0globals * t_47 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_48 = t_47->f25;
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
tn_arr * t_54 = t_53->f24;
int64_t t_55 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 82376130973, t_55, t_54->len);
tn_str * t_56 = ((tn_str * *)t_54->p)[t_55];
static const struct { int32_t len; char d[5]; } s_57 = { 4, { 96,32,124,32,0 } };
S_0globals * t_58 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_59 = t_58->f24;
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
tn_arr * t_2 = t_1->f26;
int32_t t_3 = t_2->len;
uint8_t t_4 = (v1 < t_3);
if (t_4) {
S_0globals * t_5 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_6 = t_5->f26;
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
tn_arr * t_3 = t_2->f26;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 2684354578, t_4, t_3->len);
double t_5 = ((double *)t_3->p)[t_4];
tn_str * t_6 = f_fixed_places(t_5, 1);
tn_str * t_7 = tn_concat(((tn_str *)&s_1), t_6);
return t_7;
}
S_0globals * t_8 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_9 = t_8->f26;
int32_t t_10 = t_9->len;
if ((v0 == t_10)) {
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 62,61,0 } };
S_0globals * t_12 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_13 = t_12->f26;
int64_t t_14 = ((int64_t)v0 - (int64_t)1);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 2684354579, t_14, t_13->len);
double t_15 = ((double *)t_13->p)[t_14];
tn_str * t_16 = f_fixed_places(t_15, 0);
tn_str * t_17 = tn_concat(((tn_str *)&s_11), t_16);
return t_17;
}
S_0globals * t_18 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_19 = t_18->f26;
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(v0, 1, &t_20), 0)) tn_panic(217, 2684354580, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_19->len, 0)) tn_panic(1, 2684354580, t_21, t_19->len);
double t_22 = ((double *)t_19->p)[t_21];
tn_str * t_23 = f_fixed_places(t_22, 1);
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 45,0 } };
S_0globals * t_25 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_26 = t_25->f26;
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
tn_arr * t_2 = tn_arr_slice(v0, 0, (int64_t)t_1, 4, 5180, 2684354587);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_7) && tn_fits(INT64_C(0), 0, t_4, l_8), 1), 1, 1.0)) {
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
tn_arr * t_3 = tn_del_arr_fill(t_2, &(int32_t){ 0 }, 4, 5177, 2684354652);
v2 = t_3;
int32_t t_4 = v2->len;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6), 1), 1, 1.0)) {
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
struct c_mesh_reduce_235 c_mesh_reduce_235 = { p_9, o_9, v0 };
if (tn_par(w_mesh_reduce_219, &c_mesh_reduce_235, sizeof c_mesh_reduce_235, n_9, 9, 0)) {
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_15, l_16) && tn_fits(INT64_C(0), 0, t_15, l_17), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 9395241037, t_72, t_71->len);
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
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)t_82->len, 0)) tn_panic(1, 9395241037, t_83, t_82->len);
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
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)t_97->len, 0)) tn_panic(1, 9395241037, t_98, t_97->len);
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
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)t_144->len, 0)) tn_panic(1, 9395241037, t_145, t_144->len);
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
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)t_155->len, 0)) tn_panic(1, 9395241037, t_156, t_155->len);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 9395241037, t_10, t_9->len);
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
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 9395241037, t_21, t_20->len);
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
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 9395241037, t_65, t_64->len);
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
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)t_76->len, 0)) tn_panic(1, 9395241037, t_77, t_76->len);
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
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_87->len, 0)) tn_panic(1, 9395241037, t_88, t_87->len);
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
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)t_98->len, 0)) tn_panic(1, 9395241037, t_99, t_98->len);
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
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)t_110->len, 0)) tn_panic(1, 9395241037, t_111, t_110->len);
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
tn_arr * t_3 = tn_del_arr_fill(t_2, &(int32_t){ 0 }, 4, 5177, 2684354765);
v5 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_4), 0)) tn_panic(217, 2684354766, 0, 0);
int32_t t_5 = t_4;
int64_t l_6 = v5->len; void *d_6 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6), 1), 1, 1.0)) {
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
struct c_mesh_reduce_236 c_mesh_reduce_236 = { p_10, o_10 };
if (tn_par(w_mesh_reduce_220, &c_mesh_reduce_236, sizeof c_mesh_reduce_236, n_10, 8, 0)) {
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
tn_arr * t_13 = tn_del_arr_new(0, 0, 4, 5177, 2684354770);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_fits(INT64_C(0), 0, t_3, l_5), 1), 1, 1.0)) {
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
tn_arr * t_23 = tn_arr_slice(v6, v9, (int64_t)t_22, 4, 5180, 2684354823);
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
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 9395241037, t_32, t_31->len);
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
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 9395241037, t_40, t_39->len);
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
tn_arr * t_9 = tn_arr_slice(v2, v4, (int64_t)t_8, 4, 5180, 2684354841);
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
struct c_mesh_reduce_237 c_mesh_reduce_237 = { p_21, o_21 };
if (tn_par(w_mesh_reduce_221, &c_mesh_reduce_237, sizeof c_mesh_reduce_237, n_21, 7, 0)) {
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
static inline float f__number_bench_sun(S_json_tree_Tree * v0, double v1) {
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
return ((float)t_1);
}
static inline uint8_t f__finite_bench_sun(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline S_vec3 f__unit_bench_sun(S_vec3 v0) {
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
static inline S_vec3 f__ray_bench_sun(S_bench_sun_SunView v0, float v1, float v2) {
S_vec3 v3;
S_vec3 v4;
S_vec3 v5;
float v6;
S_vec3 t_1 = v0.f1;
S_vec3 t_2 = v0.f0;
S_vec3 t_3 = f_shader_sub_vec3_vec3(t_1, t_2);
S_vec3 t_4 = f__unit_bench_sun(t_3);
v3 = t_4;
S_vec3 t_5 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec3 t_6 = f_shader_fn_cross_vec3_vec3(v3, t_5);
S_vec3 t_7 = f__unit_bench_sun(t_6);
v4 = t_7;
S_vec3 t_8 = f_shader_fn_cross_vec3_vec3(v4, v3);
v5 = t_8;
float t_9 = v0.f2;
float t_10 = f_shader_fn_tan_float((t_9 * (0.5f)));
v6 = t_10;
float t_11 = v0.f3;
S_vec3 t_12 = f_shader_mul_vec3_float(v4, (((((2.0f) * v1) - (1.0f)) * v6) * t_11));
S_vec3 t_13 = f_shader_add_vec3_vec3(v3, t_12);
S_vec3 t_14 = f_shader_mul_vec3_float(v5, (((1.0f) - ((2.0f) * v2)) * v6));
S_vec3 t_15 = f_shader_add_vec3_vec3(t_13, t_14);
S_vec3 t_16 = f__unit_bench_sun(t_15);
return t_16;
}
static inline S_bench_sun__Spot f__spot_bench_sun(S_vec3 v0, S_vec3 v1, S_vec4 v2, uint8_t v3, float v4) {
S_vec3 v5;
S_vec3 t_1;
S_vec3 t_2 = f_shader_swz_vec4_xyz(v2);
float t_3 = f_shader_fn_dot_vec3_vec3(t_2, v1);
uint8_t t_4 = ((uint8_t)tn_lt_f32((0.0f), t_3));
switch (t_4) {
case INT64_C(1):
{
S_vec3 t_5 = f_shader_swz_vec4_xyz(v2);
S_vec3 t_6 = f_shader_neg_vec3(t_5);
t_1 = t_6;
break;
}
default: {
S_vec3 t_7 = f_shader_swz_vec4_xyz(v2);
t_1 = t_7;
break;
}
}
v5 = t_1;
float t_8 = v2.f3;
S_vec3 t_9 = f_shader_mul_vec3_float(v1, t_8);
S_vec3 t_10 = f_shader_add_vec3_vec3(v0, t_9);
return ((S_bench_sun__Spot){ .f0 = t_10, .f1 = v5, .f2 = v4, .f3 = v3 });
}
static inline uint8_t f__missed_bench_sun(S_vec4 v0) {
float t_1 = v0.f3;
uint8_t t_2 = (t_1 >= (500.0f));
if (!t_2) {
S_vec3 t_3 = f_shader_swz_vec4_xyz(v0);
S_vec3 t_4 = f_shader_swz_vec4_xyz(v0);
float t_5 = f_shader_fn_dot_vec3_vec3(t_3, t_4);
t_2 = (t_5 < (0.5f));
}
return t_2;
}
static inline S_vec3 f__way_bench_sun(int32_t v0, int32_t v1) {
float v2;
float v3;
v2 = (((float)v0) * (0.017453292f));
v3 = (((float)v1) * (0.017453292f));
float t_1 = f_shader_fn_cos_float(v2);
float t_2 = f_shader_fn_cos_float(v3);
float t_3 = f_shader_fn_sin_float(v2);
float t_4 = f_shader_fn_cos_float(v2);
float t_5 = f_shader_fn_sin_float(v3);
S_vec3 t_6 = f_shader_new_vec3_float_float_float((t_1 * t_2), t_3, (t_4 * t_5));
return t_6;
}
static inline float f__light_bench_sun(S_bench_sun__Spot v0, S_vec3 v1, void * v2) {
float v3;
S_vec3 t_1 = v0.f1;
float t_2 = f_shader_fn_dot_vec3_vec3(t_1, v1);
v3 = t_2;
if ((!((uint8_t)tn_lt_f32((0.0f), v3)))) {
return (0.0f);
}
float t_3;
S_vec3 t_4 = v0.f0;
S_vec3 t_5 = v0.f1;
S_vec3 t_6 = f_shader_mul_vec3_float(t_5, (0.02f));
S_vec3 t_7 = f_shader_add_vec3_vec3(t_4, t_6);
S_vec4 t_8 = ((S_vec4 (*)(void *, S_vec3, S_vec3))*(void **)v2)(v2, t_7, v1);
float t_9 = t_8.f3;
uint8_t t_10 = (t_9 >= (500.0f));
switch (t_10) {
case INT64_C(1):
{
t_3 = v3;
break;
}
default: {
t_3 = (0.0f);
break;
}
}
return t_3;
}
static tn_str * f__row_bench_sun(S_vec3 v0, int32_t v1) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 91,0 } };
float t_2 = v0.f0;
tn_str * t_3 = f_places_json_tree(((double)t_2), v1);
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 44,0 } };
float t_5 = v0.f1;
tn_str * t_6 = f_places_json_tree(((double)t_5), v1);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 44,0 } };
float t_8 = v0.f2;
tn_str * t_9 = f_places_json_tree(((double)t_8), v1);
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 93,0 } };
tn_str * t_11 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_3, ((tn_str *)&s_4), t_6, ((tn_str *)&s_7), t_9, ((tn_str *)&s_10) }, 7);
return t_11;
}
static tn_enum * f_study(S_bench_sun_SunView v0, tn_str * v1, void * v2) {
tn_str * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * v5;
tn_arr * v6;
tn_str * v7;
S_json_tree_Tree * v8;
S_json_tree_Tree * v9;
uint8_t v10;
float v11;
float v12;
float v13;
S_vec3 v14;
S_vec4 v15;
S_json_tree_Tree * v16;
S_bench_sun__Spot v17;
tn_arr * v18;
tn_arr * v19;
int32_t v20;
int32_t v21;
S_vec3 v22;
float v23;
S_bench_sun__Spot v24;
float v25;
float v26;
S_bench_sun__Sun v27;
tn_str * v28;
int32_t v29;
S_bench_sun__Sun v30;
tn_str * v31;
int32_t v32;
uint8_t v33;
uint8_t v34;
uint8_t v35;
int own7 = 0;
int own28 = 0;
int own31 = 0;
S_json_tree_Tree * t_1;
tn_enum * t_2 = f_read_json_tree(v1);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_d67427f5 *)t_3)->f0;
#else
v4 = ((V_929f09d7 *)t_3)->f0;
#endif
t_1 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_22));
#else
v3 = ((V_ea9277c9_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_4)->f0 = v3;
#else
((V_ea9277c9_22 *)t_4)->f0 = v3;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_1;
int32_t t_5 = v5->f0;
uint8_t t_6 = (t_5 != 4);
if (!t_6) {
tn_arr * t_7 = v5->f3;
int32_t t_8 = t_7->len;
t_6 = (t_8 < 1);
}
uint8_t t_9 = t_6;
if (!t_9) {
tn_arr * t_10 = v5->f3;
int32_t t_11 = t_10->len;
t_9 = (t_11 > 32);
}
if (t_9) {
static const struct { int32_t len; char d[32]; } s_12 = { 31, { 115,117,110,83,116,117,100,121,32,114,101,113,117,105,114,101,115,32,49,46,46,51,50,32,116,97,114,103,101,116,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_13)->f0 = ((tn_str *)&s_12);
#else
((V_ea9277c9_22 *)t_13)->f0 = ((tn_str *)&s_12);
#endif
return t_13;
}
tn_arr * t_14 = tn_arr_new(0, sizeof(S_bench_sun__Spot), 88818581571);
v6 = t_14;
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
v7 = ((tn_str *)&s_15);
own7 = 0;
v33 = 0;
tn_arr * t_16 = v5->f3;
tn_arr * t_17 = t_16;
for (int64_t it_17 = 0; it_17 < t_17->len; it_17++) {
v8 = ((S_json_tree_Tree * *)t_17->p)[it_17];
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 115,99,114,101,101,110,0 } };
S_json_tree_Tree * t_19 = f_part_json_tree(v8, ((tn_str *)&s_18));
v9 = t_19;
int32_t t_20 = v9->f0;
uint8_t t_21 = (t_20 == 4);
if (t_21) {
tn_arr * t_22 = v9->f3;
int32_t t_23 = t_22->len;
t_21 = (t_23 == 2);
}
v10 = t_21;
float t_24;
uint8_t t_25 = v10;
switch (t_25) {
case INT64_C(1):
{
tn_arr * t_26 = v9->f3;
int64_t t_27 = (int64_t)0;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 88818581576, t_27, t_26->len);
S_json_tree_Tree * t_28 = ((S_json_tree_Tree * *)t_26->p)[t_27];
float t_29 = f__number_bench_sun(t_28, (-1.0));
t_24 = t_29;
break;
}
default: {
t_24 = (-1.0f);
break;
}
}
v11 = t_24;
float t_30;
uint8_t t_31 = v10;
switch (t_31) {
case INT64_C(1):
{
tn_arr * t_32 = v9->f3;
int64_t t_33 = (int64_t)1;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 88818581577, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
float t_35 = f__number_bench_sun(t_34, (-1.0));
t_30 = t_35;
break;
}
default: {
t_30 = (-1.0f);
break;
}
}
v12 = t_30;
static const struct { int32_t len; char d[7]; } s_36 = { 6, { 119,101,105,103,104,116,0 } };
S_json_tree_Tree * t_37 = f_part_json_tree(v8, ((tn_str *)&s_36));
float t_38 = f__number_bench_sun(t_37, (1.0));
v13 = t_38;
uint8_t t_39 = f__finite_bench_sun(v11);
uint8_t t_40 = (!t_39);
if (!t_40) {
uint8_t t_41 = f__finite_bench_sun(v12);
t_40 = (!t_41);
}
uint8_t t_42 = t_40;
if (!t_42) {
t_42 = ((uint8_t)tn_lt_f32(v11, (0.0f)));
}
uint8_t t_43 = t_42;
if (!t_43) {
t_43 = (v11 > (1.0f));
}
uint8_t t_44 = t_43;
if (!t_44) {
t_44 = ((uint8_t)tn_lt_f32(v12, (0.0f)));
}
uint8_t t_45 = t_44;
if (!t_45) {
t_45 = (v12 > (1.0f));
}
uint8_t t_46 = t_45;
if (!t_46) {
uint8_t t_47 = f__finite_bench_sun(v13);
t_46 = (!t_47);
}
uint8_t t_48 = t_46;
if (!t_48) {
t_48 = (v13 <= (0.0f));
}
uint8_t t_49 = t_48;
if (!t_49) {
t_49 = (v13 > (10.0f));
}
if (t_49) {
static const struct { int32_t len; char d[24]; } s_50 = { 23, { 105,110,118,97,108,105,100,32,115,117,110,83,116,117,100,121,32,116,97,114,103,101,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_51 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_51 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_51->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_51)->f0 = ((tn_str *)&s_50);
#else
((V_ea9277c9_22 *)t_51)->f0 = ((tn_str *)&s_50);
#endif
return t_51;
}
S_vec3 t_52 = f__ray_bench_sun(v0, v11, v12);
v14 = t_52;
S_vec3 t_53 = v0.f0;
S_vec4 t_54 = ((S_vec4 (*)(void *, S_vec3, S_vec3))*(void **)v2)(v2, t_53, v14);
v15 = t_54;
uint8_t t_55 = f__missed_bench_sun(v15);
if (t_55) {
static const struct { int32_t len; char d[39]; } s_56 = { 38, { 115,117,110,83,116,117,100,121,32,116,97,114,103,101,116,32,109,105,115,115,101,115,32,111,112,97,113,117,101,32,103,101,111,109,101,116,114,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_57 = tn_alloc(sizeof(V_93a359bc_22));
#else
tn_enum * t_57 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_57->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_57)->f0 = ((tn_str *)&s_56);
#else
((V_ea9277c9_22 *)t_57)->f0 = ((tn_str *)&s_56);
#endif
return t_57;
}
static const struct { int32_t len; char d[4]; } s_58 = { 3, { 108,105,116,0 } };
S_json_tree_Tree * t_59 = f_part_json_tree(v8, ((tn_str *)&s_58));
v16 = t_59;
S_vec3 t_60 = v0.f0;
int32_t t_61 = v16->f0;
uint8_t t_62 = (t_61 == 1);
if (t_62) {
tn_str * t_63 = v16->f1;
static const struct { int32_t len; char d[1]; } s_64 = { 0, { 0 } };
t_62 = ((uint8_t)!tn_streq(t_63, ((tn_str *)&s_64)));
}
S_bench_sun__Spot t_65 = f__spot_bench_sun(t_60, v14, v15, t_62, v13);
v17 = t_65;
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_bench_sun__Spot));
((S_bench_sun__Spot *)v6->p)[v6->len++] = v17;
if (1) {
if (v33) {
static const struct { int32_t len; char d[2]; } s_66 = { 1, { 44,0 } };
v7 = tn_append(v7, own7, ((tn_str *)&s_66)); own7 = 1;
}
static const struct { int32_t len; char d[9]; } s_67 = { 8, { 123,34,110,97,109,101,34,58,0 } };
static const struct { int32_t len; char d[5]; } s_68 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[1]; } s_69 = { 0, { 0 } };
tn_str * t_70 = f_text_of_json_tree(v8, ((tn_str *)&s_68), ((tn_str *)&s_69));
tn_str * t_71 = f_quoted(t_70);
static const struct { int32_t len; char d[13]; } s_72 = { 12, { 44,34,112,111,115,105,116,105,111,110,34,58,0 } };
S_vec3 t_73 = v17.f0;
tn_str * t_74 = f__row_bench_sun(t_73, 3);
static const struct { int32_t len; char d[2]; } s_75 = { 1, { 125,0 } };
v7 = tn_append(v7, own7, ((tn_str *)&s_67)); own7 = 1;
v7 = tn_append(v7, own7, t_71); own7 = 1;
v7 = tn_append(v7, own7, ((tn_str *)&s_72)); own7 = 1;
v7 = tn_append(v7, own7, t_74); own7 = 1;
v7 = tn_append(v7, own7, ((tn_str *)&s_75)); own7 = 1;
v33 = 1;
}
}


tn_arr * t_76 = tn_arr_new(0, sizeof(S_bench_sun__Sun), 88818581588);
v18 = t_76;
tn_arr * t_77 = tn_del_arr_new(0, 0, 4, 5180, 88818581589);
v19 = t_77;
{
for (v20 = 2; v20 < 18; v20++) {
{
for (v21 = 0; v21 < 72; v21++) {
S_vec3 t_78 = f__way_bench_sun((v20 * 5), (v21 * 5));
v22 = t_78;
v23 = (0.0f);
tn_arr * t_79 = v6;
for (int64_t it_79 = 0; it_79 < t_79->len; it_79++) {
v24 = ((S_bench_sun__Spot *)t_79->p)[it_79];
float t_80 = f__light_bench_sun(v24, v22, v2);
v25 = t_80;
tn_del_alive(v19, 0, 88818581596);
if (__builtin_expect(v19->len == v19->cap, 0)) tn_grow(v19, 4);
((float *)v19->p)[v19->len++] = v25;
v26 = (v25 / (0.35f));
float t_81 = v24.f2;
float t_82;
uint8_t t_83 = v24.f3;
uint8_t t_84 = t_83;
switch (t_84) {
case INT64_C(1):
{
float t_85;
uint8_t t_86 = (v26 < (1.0f));
switch (t_86) {
case INT64_C(1):
{
t_85 = v26;
break;
}
default: {
t_85 = (1.0f);
break;
}
}
t_82 = t_85;
break;
}
default: {
float t_87;
uint8_t t_88 = (v25 < (0.01f));
switch (t_88) {
case INT64_C(1):
{
t_87 = (1.0f);
break;
}
default: {
t_87 = (-2.0f);
break;
}
}
t_82 = t_87;
break;
}
}
v23 = (v23 + (t_81 * t_82));
}


int32_t t_89 = v18->len;
if (__builtin_expect(v18->len == v18->cap, 0)) tn_grow(v18, sizeof(S_bench_sun__Sun));
((S_bench_sun__Sun *)v18->p)[v18->len++] = ((S_bench_sun__Sun){ .f0 = v22, .f1 = v23, .f2 = t_89 });
}

}

}

}

tn_arr *x_90 = v18;
int64_t n_90 = x_90->len;
S_bench_sun__Sun *p_90 = x_90->p;
tn_arr *t_90 = tn_arr_new(n_90, 4, 88818581603);
float *o_90 = t_90->p;
struct c_mesh_reduce_238 c_mesh_reduce_238 = { p_90, o_90 };
if (tn_par(w_mesh_reduce_222, &c_mesh_reduce_238, sizeof c_mesh_reduce_238, n_90, 7, 0)) {
} else {
for (int64_t i_90 = 0; i_90 < n_90; i_90++) {
v27 = p_90[i_90];
float t_91 = v27.f1;
o_90[i_90] = (- t_91);
}
}
tn_sort_keys(x_90, sizeof(S_bench_sun__Sun), t_90, 8);
static const struct { int32_t len; char d[1]; } s_92 = { 0, { 0 } };
v28 = ((tn_str *)&s_92);
own28 = 0;
v34 = 0;
int32_t t_93 = v18->len;
int32_t t_94 = t_93 < 12 ? t_93 : 12;
int32_t t_95 = t_94;
int64_t l_96 = v18->len; void *d_96 = (void *)v18->p;
int64_t l_97 = v19->len; void *d_97 = (void *)v19->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_98 = tn_mark();
int64_t dr_99 = tn_del_in();
{
for (v29 = 0; v29 < t_95; v29++) { tn_release(m_98); tn_del_round(dr_99);
int64_t t_100 = (int64_t)v29;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)l_96, 0)) tn_panic(1, 88818581606, t_100, l_96);
S_bench_sun__Sun t_101 = ((S_bench_sun__Sun *)d_96)[t_100];
v30 = t_101;
static const struct { int32_t len; char d[1]; } s_102 = { 0, { 0 } };
v31 = ((tn_str *)&s_102);
own31 = 0;
v35 = 0;
int32_t t_103 = v6->len;
int32_t t_104 = t_103;
tn_side sv1; tn_side_enter(&sv1);
char *m_105 = tn_mark();
int64_t dr_106 = tn_del_in();
{
for (v32 = 0; v32 < t_104; v32++) { tn_release(m_105); tn_del_round(dr_106);
if (1) {
if (v35) {
static const struct { int32_t len; char d[2]; } s_107 = { 1, { 44,0 } };
v31 = tn_append_in(v31, own31, ((tn_str *)&s_107), &sv1); own31 = 1;
}
int32_t t_108 = v30.f2;
int32_t t_109 = v6->len;
int32_t t_110; if (__builtin_expect(__builtin_mul_overflow(t_108, t_109, &t_110), 0)) tn_panic(217, 88818581608, 0, 0);
int32_t t_111; if (__builtin_expect(__builtin_add_overflow(t_110, v32, &t_111), 0)) tn_panic(217, 88818581608, 0, 0);
int64_t t_112 = (int64_t)t_111;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)l_97, 0)) tn_panic(1, 88818581608, t_112, l_97);
float t_113 = ((float *)d_97)[t_112];
tn_str * t_114 = f_places_json_tree(((double)t_113), 6);
v31 = tn_append_in(v31, own31, t_114, &sv1); own31 = 1;
v35 = 1;
}
}
tn_release(m_105); tn_del_round(dr_106);
}
tn_side_exit(&sv1); tn_del_out(dr_106);
if (1) {
if (v34) {
static const struct { int32_t len; char d[2]; } s_115 = { 1, { 44,0 } };
v28 = tn_append_in(v28, own28, ((tn_str *)&s_115), &sv0); own28 = 1;
}
static const struct { int32_t len; char d[14]; } s_116 = { 13, { 123,34,100,105,114,101,99,116,105,111,110,34,58,0 } };
S_vec3 t_117 = v30.f0;
tn_str * t_118 = f__row_bench_sun(t_117, 6);
static const struct { int32_t len; char d[10]; } s_119 = { 9, { 44,34,115,99,111,114,101,34,58,0 } };
float t_120 = v30.f1;
tn_str * t_121 = f_places_json_tree(((double)t_120), 3);
static const struct { int32_t len; char d[18]; } s_122 = { 17, { 44,34,118,105,115,105,98,108,101,78,100,111,116,76,34,58,91,0 } };
static const struct { int32_t len; char d[3]; } s_123 = { 2, { 93,125,0 } };
v28 = tn_append_in(v28, own28, ((tn_str *)&s_116), &sv0); own28 = 1;
v28 = tn_append_in(v28, own28, t_118, &sv0); own28 = 1;
v28 = tn_append_in(v28, own28, ((tn_str *)&s_119), &sv0); own28 = 1;
v28 = tn_append_in(v28, own28, t_121, &sv0); own28 = 1;
v28 = tn_append_in(v28, own28, ((tn_str *)&s_122), &sv0); own28 = 1;
v28 = tn_append_in(v28, own28, v31, &sv0); own28 = 1;
v28 = tn_append_in(v28, own28, ((tn_str *)&s_123), &sv0); own28 = 1;
v34 = 1;
}
}
tn_release(m_98); tn_del_round(dr_99);
}
tn_side_exit(&sv0); tn_del_out(dr_99);
static const struct { int32_t len; char d[15]; } s_124 = { 14, { 123,34,114,101,99,101,105,118,101,114,115,34,58,91,0 } };
static const struct { int32_t len; char d[17]; } s_125 = { 16, { 93,44,34,99,97,110,100,105,100,97,116,101,115,34,58,91,0 } };
static const struct { int32_t len; char d[3]; } s_126 = { 2, { 93,125,0 } };
tn_str * t_127 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_124), v7, ((tn_str *)&s_125), v28, ((tn_str *)&s_126) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_128 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_128 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_128->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_128)->f0 = t_127;
#else
((V_ea9277c9_21 *)t_128)->f0 = t_127;
#endif
return t_128;
}
static S_json_tree_Tree * f__first_bench_switches(S_json_tree_Tree * v0, tn_arr * v1) {
tn_str * v2;
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { tn_release(m_3); tn_del_round(dr_4);
v2 = ((tn_str * *)t_1->p)[it_1];
uint8_t t_5 = f_has_name_json_tree(v0, v2);
if (t_5) {
S_json_tree_Tree * t_6 = f_part_json_tree(v0, v2);
S_json_tree_Tree * t_7 = t_6;
tn_del_out(dr_4);
return t_7;
}
}
tn_release(m_3); tn_del_round(dr_4);
 tn_del_out(dr_4);
S_json_tree_Tree * t_8 = f_nothing_json_tree();
return t_8;
}
static inline float f__number_bench_switches(S_json_tree_Tree * v0, tn_str * v1, double v2) {
S_json_tree_Tree * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_json_tree_Tree * t_2 = f_part_json_tree(v0, v1);
v3 = t_2;
double t_3;
int32_t t_4 = v3->f0;
uint8_t t_5 = (t_4 == 2);
switch (t_5) {
case INT64_C(1):
{
double t_6 = f_number_of_json_tree(v3);
t_3 = t_6;
break;
}
default: {
t_3 = v2;
break;
}
}
float t_7 = ((float)t_3);
tn_release(mark); tn_del_out(dr_1); return t_7;
}
static tn_arr * f__three_bench_switches(S_json_tree_Tree * v0) {
tn_arr * v1;
S_json_tree_Tree * v2;
float v3;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5180, 121483821075);
v1 = t_1;
int32_t t_2 = v0->f0;
uint8_t t_3 = (t_2 != 4);
if (!t_3) {
tn_arr * t_4 = v0->f3;
int32_t t_5 = t_4->len;
t_3 = (t_5 != 3);
}
if (t_3) {
return v1;
}
tn_arr * t_6 = v0->f3;
tn_arr * t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_7 = 0; it_7 < t_7->len; it_7++) { tn_release(m_8); tn_del_round(dr_9);
v2 = ((S_json_tree_Tree * *)t_7->p)[it_7];
float t_10;
int32_t t_11 = v2->f0;
uint8_t t_12 = (t_11 == 2);
switch (t_12) {
case INT64_C(1):
{
double t_13 = f_number_of_json_tree(v2);
t_10 = ((float)t_13);
break;
}
default: {
t_10 = (0.0f);
break;
}
}
v3 = t_10;
if (((v3 - v3) != (0.0f))) {
tn_arr * t_14 = tn_del_arr_new(&sv0, 0, 4, 5180, 121483821079);
tn_arr * t_15 = t_14;
tn_side_exit(&sv0);
tn_arr * t_16 = t_15;
tn_del_out(dr_9);
return t_16;
}
tn_del_alive(v1, 0, 121483821080);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
((float *)v1->p)[v1->len++] = v3;
}
tn_release(m_8); tn_del_round(dr_9);
tn_side_exit(&sv0); tn_del_out(dr_9);
return v1;
}
static inline uint8_t f__flag_bench_switches(S_json_tree_Tree * v0) {
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 != 1);
if (!t_2) {
tn_str * t_3 = v0->f1;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
t_2 = ((uint8_t)!tn_streq(t_3, ((tn_str *)&s_4)));
}
return t_2;
}
static inline tn_arr * f__items_bench_switches(S_json_tree_Tree * v0) {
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
tn_arr * t_5 = tn_arr_new(0, 8, 121483821087);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 121483821087);
#endif
t_1 = t_5;
break;
}
}
return t_1;
}
static tn_enum * f__written_bench_switches(S_json_tree_Tree * v0) {
tn_str * v1;
S_game_data_Node * v2;
S_game_data_Node * t_1;
tn_str * t_2 = f_write_json_tree(v0);
tn_enum * t_3 = f_parse_game_data(t_2);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_f198052d *)t_4)->f0;
#else
v2 = ((V_f8039ef8 *)t_4)->f0;
#endif
t_1 = v2;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_93a359bc_78 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_22));
#else
v1 = ((V_ea9277c9_78 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_5)->f0 = v1;
#else
((V_ea9277c9_22 *)t_5)->f0 = v1;
#endif
return t_5;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_str * t_6 = f_indented(t_1, 2);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_7)->f0 = t_6;
#else
((V_ea9277c9_21 *)t_7)->f0 = t_6;
#endif
return t_7;
}
static inline S_vec3 f__facing_bench_switches(tn_arr * v0) {
S_vec3 v1;
float v2;
int32_t t_1 = v0->len;
if ((t_1 != 3)) {
S_vec3 t_2 = f_shader_new_vec3_float((0.0f));
return t_2;
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 121483821093, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 121483821093, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 121483821093, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
S_vec3 t_9 = f_shader_new_vec3_float_float_float(t_4, t_6, t_8);
v1 = t_9;
float t_10 = f_shader_fn_dot_vec3_vec3(v1, v1);
v2 = t_10;
S_vec3 t_11;
uint8_t t_12 = (v2 > (1e-8f));
switch (t_12) {
case INT64_C(1):
{
float t_13 = sqrtf(v2);
S_vec3 t_14 = f_shader_mul_vec3_float(v1, ((1.0f) / t_13));
t_11 = t_14;
break;
}
default: {
S_vec3 t_15 = f_shader_new_vec3_float((0.0f));
t_11 = t_15;
break;
}
}
return t_11;
}
static tn_enum * f_load_bench_switches(tn_str * v0, tn_str * v1, int32_t v2, int32_t v3, float v4, float v5, tn_arr * v6, tn_arr * v7) {
tn_str * v8;
S_json_tree_Tree * v9;
S_json_tree_Tree * v10;
tn_str * v11;
S_json_tree_Tree * v12;
tn_arr * v13;
float v14;
float v15;
tn_arr * v16;
int32_t v17;
S_json_tree_Tree * v18;
tn_str * v19;
tn_arr * v20;
tn_arr * v21;
S_json_tree_Tree * v22;
double v23;
int32_t v24;
tn_str * v25;
tn_str * v26;
int32_t v27;
S_json_tree_Tree * v28;
uint8_t v29;
float v30;
S_vec3 v31;
float v32;
float v33;
int32_t v34;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_json_tree_Tree * t_1;
tn_enum * t_2 = f_read_json_tree(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_d67427f5 *)t_3)->f0;
#else
v9 = ((V_929f09d7 *)t_3)->f0;
#endif
t_1 = v9;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_24));
#else
v8 = ((V_ea9277c9_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_4)->f0 = v8;
#else
((V_ea9277c9_24 *)t_4)->f0 = v8;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t_1;
S_json_tree_Tree * t_5;
tn_enum * t_6 = f_read_json_tree(v1);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_d67427f5 *)t_7)->f0;
#else
v12 = ((V_929f09d7 *)t_7)->f0;
#endif
t_5 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_50 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_24));
#else
v11 = ((V_ea9277c9_50 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_8)->f0 = v11;
#else
((V_ea9277c9_24 *)t_8)->f0 = v11;
#endif
return t_8;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_9 = f__items_bench_switches(t_5);
v13 = t_9;
static const struct { int32_t len; char d[12]; } s_10 = { 11, { 115,119,105,116,99,104,82,101,97,99,104,0 } };
float t_11 = f__number_bench_switches(v10, ((tn_str *)&s_10), (1.5));
v14 = t_11;
static const struct { int32_t len; char d[18]; } s_12 = { 17, { 115,119,105,116,99,104,70,97,100,101,83,101,99,111,110,100,115,0 } };
float t_13 = f__number_bench_switches(v10, ((tn_str *)&s_12), (0.3));
v15 = t_13;
float t_14;
uint8_t t_15 = (v14 > (0.2f));
if (t_15) {
t_15 = (v14 < (10.0f));
}
uint8_t t_16 = t_15;
switch (t_16) {
case INT64_C(1):
{
t_14 = v14;
break;
}
default: {
t_14 = v4;
break;
}
}
float t_17;
uint8_t t_18 = (v15 >= (0.0f));
if (t_18) {
t_18 = (v15 < (10.0f));
}
uint8_t t_19 = t_18;
switch (t_19) {
case INT64_C(1):
{
t_17 = v15;
break;
}
default: {
t_17 = v5;
break;
}
}
tn_arr * t_20 = tn_del_arr_new(0, 2, 8, 5182, 121483821107);
((double *)t_20->p)[0] = ((double)t_14);
((double *)t_20->p)[1] = ((double)t_17);
v16 = t_20;
v17 = 0;
static const struct { int32_t len; char d[9]; } s_21 = { 8, { 115,119,105,116,99,104,101,115,0 } };
S_json_tree_Tree * t_22 = f_part_json_tree(v10, ((tn_str *)&s_21));
tn_arr * t_23 = f__items_bench_switches(t_22);
tn_arr * t_24 = t_23;
tn_side sv0; tn_side_enter(&sv0);
char *m_25 = tn_mark();
int64_t dr_26 = tn_del_in();
for (int64_t it_24 = 0; it_24 < t_24->len; it_24++) { tn_release(m_25); tn_del_round(dr_26);
v18 = ((S_json_tree_Tree * *)t_24->p)[it_24];
int32_t t_27 = v18->f0;
if ((t_27 != 5)) {
continue;
}
static const struct { int32_t len; char d[3]; } s_28 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[7]; } s_29 = { 6, { 115,119,105,116,99,104,0 } };
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v17, 1, &t_30), 0)) tn_panic(217, 121483821111, 0, 0);
_Alignas(8) char b_31[72];
tn_str * t_32 = tn_str_int_at(b_31, t_30);
tn_str * t_33 = tn_concat(((tn_str *)&s_29), t_32);
tn_str * t_34 = f_text_of_json_tree(v18, ((tn_str *)&s_28), t_33);
v19 = t_34;
static const struct { int32_t len; char d[9]; } s_35 = { 8, { 112,111,115,105,116,105,111,110,0 } };
static const struct { int32_t len; char d[4]; } s_36 = { 3, { 112,111,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_37 = tn_arr_new(2, 8, 121483821112);
#else
tn_arr * t_37 = tn_arr_new(2, 4, 121483821112);
#endif
((tn_str * *)t_37->p)[0] = ((tn_str *)&s_35);
((tn_str * *)t_37->p)[1] = ((tn_str *)&s_36);
S_json_tree_Tree * t_38 = f__first_bench_switches(v18, t_37);
tn_arr * t_39 = f__three_bench_switches(t_38);
v20 = t_39;
int32_t t_40 = v20->len;
if ((t_40 == 0)) {
static const struct { int32_t len; char d[8]; } s_41 = { 7, { 115,119,105,116,99,104,32,0 } };
static const struct { int32_t len; char d[23]; } s_42 = { 22, { 58,32,110,111,32,112,111,115,105,116,105,111,110,44,32,115,107,105,112,112,101,100,0 } };
tn_str * t_43 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), v19, ((tn_str *)&s_42) }, 3);
tn_str * t_44 = tn_keep_ks(t_43, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v7->p)[v7->len++] = t_44;
continue;
}
tn_arr * t_45 = tn_del_arr_new(0, 0, 4, 5177, 121483821117);
v21 = t_45;
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 108,105,103,104,116,115,0 } };
static const struct { int32_t len; char d[12]; } s_47 = { 11, { 112,111,105,110,116,76,105,103,104,116,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_48 = tn_arr_new(2, 8, 121483821118);
#else
tn_arr * t_48 = tn_arr_new(2, 4, 121483821118);
#endif
((tn_str * *)t_48->p)[0] = ((tn_str *)&s_46);
((tn_str * *)t_48->p)[1] = ((tn_str *)&s_47);
S_json_tree_Tree * t_49 = f__first_bench_switches(v18, t_48);
tn_arr * t_50 = f__items_bench_switches(t_49);
tn_arr * t_51 = t_50;
tn_side sv1; tn_side_enter(&sv1);
char *m_52 = tn_mark();
int64_t dr_53 = tn_del_in();
for (int64_t it_51 = 0; it_51 < t_51->len; it_51++) { tn_release(m_52); tn_del_round(dr_53);
v22 = ((S_json_tree_Tree * *)t_51->p)[it_51];
v23 = (-1.0);
int32_t t_54 = v22->f0;
if ((t_54 == 2)) {
double t_55 = f_number_of_json_tree(v22);
v23 = t_55;
}
int32_t t_56 = v22->f0;
if ((t_56 == 3)) {
int32_t t_57 = v13->len;
int32_t t_58 = t_57;
int64_t l_59 = v13->len; void *d_59 = (void *)v13->p;
char *m_60 = tn_mark();
int64_t dr_61 = tn_del_in();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_58, l_59), 1), 1, 1.0)) {
for (v24 = 0; v24 < t_58; v24++) { tn_release(m_60); tn_del_round(dr_61);
S_json_tree_Tree * t_62 = ((S_json_tree_Tree * *)d_59)[(int64_t)v24];
static const struct { int32_t len; char d[3]; } s_63 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_64 = { 0, { 0 } };
tn_str * t_65 = f_text_of_json_tree(t_62, ((tn_str *)&s_63), ((tn_str *)&s_64));
tn_str * t_66 = v22->f1;
uint8_t t_67 = ((uint8_t)tn_streq(t_65, t_66));
if (!t_67) {
S_json_tree_Tree * t_68 = ((S_json_tree_Tree * *)d_59)[(int64_t)v24];
static const struct { int32_t len; char d[5]; } s_69 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[1]; } s_70 = { 0, { 0 } };
tn_str * t_71 = f_text_of_json_tree(t_68, ((tn_str *)&s_69), ((tn_str *)&s_70));
tn_str * t_72 = v22->f1;
t_67 = ((uint8_t)tn_streq(t_71, t_72));
}
if (t_67) {
v23 = ((double)v24);
break;
}
}
} else {
for (v24 = 0; v24 < t_58; v24++) { tn_release(m_60); tn_del_round(dr_61);
int64_t t_73 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_59, 0)) tn_panic(1, 121483821123, t_73, l_59);
S_json_tree_Tree * t_74 = ((S_json_tree_Tree * *)d_59)[t_73];
static const struct { int32_t len; char d[3]; } s_75 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_76 = { 0, { 0 } };
tn_str * t_77 = f_text_of_json_tree(t_74, ((tn_str *)&s_75), ((tn_str *)&s_76));
tn_str * t_78 = v22->f1;
uint8_t t_79 = ((uint8_t)tn_streq(t_77, t_78));
if (!t_79) {
int64_t t_80 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_59, 0)) tn_panic(1, 121483821123, t_80, l_59);
S_json_tree_Tree * t_81 = ((S_json_tree_Tree * *)d_59)[t_80];
static const struct { int32_t len; char d[5]; } s_82 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[1]; } s_83 = { 0, { 0 } };
tn_str * t_84 = f_text_of_json_tree(t_81, ((tn_str *)&s_82), ((tn_str *)&s_83));
tn_str * t_85 = v22->f1;
t_79 = ((uint8_t)tn_streq(t_84, t_85));
}
if (t_79) {
v23 = ((double)v24);
break;
}
}
tn_release(m_60); tn_del_round(dr_61);
}
 tn_del_out(dr_61);
}
uint8_t t_86 = (!(v23 > (-1.0)));
if (!t_86) {
t_86 = (v23 >= (2000000000.0));
}
uint8_t t_87 = t_86;
if (!t_87) {
int32_t t_88 = tn_f2i32(v23);
int32_t t_89 = v13->len;
t_87 = (t_88 >= t_89);
}
uint8_t t_90 = t_87;
if (!t_90) {
int32_t t_91 = tn_f2i32(v23);
int32_t t_92; if (__builtin_expect(__builtin_add_overflow(v2, t_91, &t_92), 0)) tn_panic(217, 121483821130, 0, 0);
t_90 = (t_92 >= v3);
}
if (t_90) {
static const struct { int32_t len; char d[8]; } s_93 = { 7, { 115,119,105,116,99,104,32,0 } };
static const struct { int32_t len; char d[9]; } s_94 = { 8, { 58,32,108,105,103,104,116,32,0 } };
tn_str * t_95;
tn_enum * t_96 = f__written_bench_switches(v22);
tn_enum * t_97 = t_96;
switch (t_97->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v26 = ((V_93a359bc_21 *)t_97)->f0;
#else
v26 = ((V_ea9277c9_21 *)t_97)->f0;
#endif
t_95 = v26;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v25 = ((V_93a359bc_22 *)t_97)->f0;
tn_enum * t_98 = tn_alloc(sizeof(V_93a359bc_24));
#else
v25 = ((V_ea9277c9_22 *)t_97)->f0;
tn_enum * t_98 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_98->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_98)->f0 = v25;
#else
((V_ea9277c9_24 *)t_98)->f0 = v25;
#endif
tn_enum * t_99 = t_98;
tn_side_drop(&sv0);
tn_enum * t_100 = t_99;
tn_del_out(dr_26);
return t_100;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[11]; } s_101 = { 10, { 32,110,111,116,32,102,111,117,110,100,0 } };
tn_str * t_102 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_93), v19, ((tn_str *)&s_94), t_95, ((tn_str *)&s_101) }, 5);
tn_str * t_103 = tn_keep_ks(t_102, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v7->p)[v7->len++] = t_103;
continue;
}
int32_t t_104 = tn_f2i32(v23);
int32_t t_105; if (__builtin_expect(__builtin_add_overflow(v2, t_104, &t_105), 0)) tn_panic(217, 121483821134, 0, 0);
tn_del_alive(v21, 0, 121483821134);
if (__builtin_expect(v21->len == v21->cap, 0)) tn_grow_in(v21, 4, &sv1);
((int32_t *)v21->p)[v21->len++] = t_105;
}
tn_release(m_52); tn_del_round(dr_53);
tn_side_exit(&sv1); tn_del_out(dr_53);
tn_str * t_106 = tn_keep_ks(v19, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v6->p)[v6->len++] = t_106;
static const struct { int32_t len; char d[6]; } s_107 = { 5, { 108,97,98,101,108,0 } };
static const struct { int32_t len; char d[1]; } s_108 = { 0, { 0 } };
tn_str * t_109 = f_text_of_json_tree(v18, ((tn_str *)&s_107), ((tn_str *)&s_108));
tn_str * t_110 = tn_keep_ks(t_109, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v6->p)[v6->len++] = t_110;
static const struct { int32_t len; char d[7]; } s_111 = { 6, { 114,111,99,107,101,114,0 } };
static const struct { int32_t len; char d[14]; } s_112 = { 13, { 83,119,105,116,99,104,82,111,99,107,101,114,95,0 } };
tn_str * t_113 = tn_concat(((tn_str *)&s_112), v19);
tn_str * t_114 = f_text_of_json_tree(v18, ((tn_str *)&s_111), t_113);
tn_str * t_115 = tn_keep_ks(t_114, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v6->p)[v6->len++] = t_115;
v27 = 0;
static const struct { int32_t len; char d[9]; } s_116 = { 8, { 101,109,105,115,115,105,118,101,0 } };
static const struct { int32_t len; char d[18]; } s_117 = { 17, { 101,109,105,115,115,105,118,101,77,97,116,101,114,105,97,108,115,0 } };
static const struct { int32_t len; char d[10]; } s_118 = { 9, { 109,97,116,101,114,105,97,108,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_119 = tn_arr_new(3, 8, 121483821140);
#else
tn_arr * t_119 = tn_arr_new(3, 4, 121483821140);
#endif
((tn_str * *)t_119->p)[0] = ((tn_str *)&s_116);
((tn_str * *)t_119->p)[1] = ((tn_str *)&s_117);
((tn_str * *)t_119->p)[2] = ((tn_str *)&s_118);
S_json_tree_Tree * t_120 = f__first_bench_switches(v18, t_119);
tn_arr * t_121 = f__items_bench_switches(t_120);
tn_arr * t_122 = t_121;
tn_side sv2; tn_side_enter(&sv2);
char *m_123 = tn_mark();
int64_t dr_124 = tn_del_in();
for (int64_t it_122 = 0; it_122 < t_122->len; it_122++) { tn_release(m_123); tn_del_round(dr_124);
v28 = ((S_json_tree_Tree * *)t_122->p)[it_122];
int32_t t_125 = v28->f0;
uint8_t t_126 = (t_125 == 5);
if (t_126) {
static const struct { int32_t len; char d[5]; } s_127 = { 4, { 110,111,100,101,0 } };
uint8_t t_128 = f_has_name_json_tree(v28, ((tn_str *)&s_127));
uint8_t t_129 = t_128;
if (!t_129) {
static const struct { int32_t len; char d[9]; } s_130 = { 8, { 109,97,116,101,114,105,97,108,0 } };
uint8_t t_131 = f_has_name_json_tree(v28, ((tn_str *)&s_130));
t_129 = t_131;
}
t_126 = t_129;
}
v29 = t_126;
int32_t t_132 = v28->f0;
uint8_t t_133 = (t_132 != 3);
if (t_133) {
t_133 = (!v29);
}
if (t_133) {
continue;
}
tn_str * t_134;
uint8_t t_135 = v29;
switch (t_135) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_136 = { 5, { 109,111,100,101,108,0 } };
static const struct { int32_t len; char d[1]; } s_137 = { 0, { 0 } };
tn_str * t_138 = f_text_of_json_tree(v28, ((tn_str *)&s_136), ((tn_str *)&s_137));
t_134 = t_138;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_139 = { 0, { 0 } };
t_134 = ((tn_str *)&s_139);
break;
}
}
tn_str * t_140 = tn_keep_ks(t_134, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v6->p)[v6->len++] = t_140;
tn_str * t_141;
uint8_t t_142 = v29;
switch (t_142) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_143 = { 4, { 110,111,100,101,0 } };
static const struct { int32_t len; char d[1]; } s_144 = { 0, { 0 } };
tn_str * t_145 = f_text_of_json_tree(v28, ((tn_str *)&s_143), ((tn_str *)&s_144));
t_141 = t_145;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_146 = { 0, { 0 } };
t_141 = ((tn_str *)&s_146);
break;
}
}
tn_str * t_147 = tn_keep_ks(t_141, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v6->p)[v6->len++] = t_147;
tn_str * t_148;
uint8_t t_149 = v29;
switch (t_149) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s_150 = { 8, { 109,97,116,101,114,105,97,108,0 } };
static const struct { int32_t len; char d[1]; } s_151 = { 0, { 0 } };
tn_str * t_152 = f_text_of_json_tree(v28, ((tn_str *)&s_150), ((tn_str *)&s_151));
t_148 = t_152;
break;
}
default: {
tn_str * t_153 = v28->f1;
t_148 = t_153;
break;
}
}
tn_str * t_154 = tn_keep_ks(t_148, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v6->p)[v6->len++] = t_154;
int32_t t_155; if (__builtin_expect(__builtin_add_overflow(v27, 1, &t_155), 0)) tn_panic(217, 121483821146, 0, 0);
v27 = t_155;
}
tn_release(m_123); tn_del_round(dr_124);
tn_side_exit(&sv2); tn_del_out(dr_124);
tn_arr * t_156 = v20;
for (int64_t it_156 = 0; it_156 < t_156->len; it_156++) {
v30 = ((float *)t_156->p)[it_156];
tn_del_alive(v16, 0, 121483821148);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = ((double)v30);
}


static const struct { int32_t len; char d[7]; } s_157 = { 6, { 110,111,114,109,97,108,0 } };
S_json_tree_Tree * t_158 = f_part_json_tree(v18, ((tn_str *)&s_157));
tn_arr * t_159 = f__three_bench_switches(t_158);
S_vec3 t_160 = f__facing_bench_switches(t_159);
v31 = t_160;
float t_161 = v31.f0;
tn_del_alive(v16, 0, 121483821150);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = ((double)t_161);
float t_162 = v31.f1;
tn_del_alive(v16, 0, 121483821151);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = ((double)t_162);
float t_163 = v31.f2;
tn_del_alive(v16, 0, 121483821152);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = ((double)t_163);
static const struct { int32_t len; char d[12]; } s_164 = { 11, { 101,109,105,115,115,105,118,101,79,102,102,0 } };
float t_165 = f__number_bench_switches(v18, ((tn_str *)&s_164), (0.0));
v32 = t_165;
float t_166;
uint8_t t_167 = ((uint8_t)tn_lt_f32(v32, (0.0f)));
switch (t_167) {
case INT64_C(1):
{
t_166 = (0.0f);
break;
}
default: {
float t_168;
uint8_t t_169 = (v32 > (1.0f));
switch (t_169) {
case INT64_C(1):
{
t_168 = (1.0f);
break;
}
default: {
t_168 = v32;
break;
}
}
t_166 = t_168;
break;
}
}
tn_del_alive(v16, 0, 121483821154);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = ((double)t_166);
static const struct { int32_t len; char d[14]; } s_170 = { 13, { 114,111,99,107,101,114,68,101,103,114,101,101,115,0 } };
float t_171 = f__number_bench_switches(v18, ((tn_str *)&s_170), (12.0));
v33 = t_171;
float t_172;
float t_173 = fabsf(v33);
uint8_t t_174 = (t_173 <= (90.0f));
switch (t_174) {
case INT64_C(1):
{
t_172 = v33;
break;
}
default: {
t_172 = (12.0f);
break;
}
}
tn_del_alive(v16, 0, 121483821156);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = ((double)t_172);
double t_175;
S_json_tree_Tree * t_176;
static const struct { int32_t len; char d[3]; } s_177 = { 2, { 111,110,0 } };
uint8_t t_178 = f_has_name_json_tree(v18, ((tn_str *)&s_177));
uint8_t t_179 = t_178;
switch (t_179) {
case INT64_C(1):
{
static const struct { int32_t len; char d[3]; } s_180 = { 2, { 111,110,0 } };
S_json_tree_Tree * t_181 = f_part_json_tree(v18, ((tn_str *)&s_180));
t_176 = t_181;
break;
}
default: {
static const struct { int32_t len; char d[12]; } s_182 = { 11, { 105,110,105,116,105,97,108,108,121,79,110,0 } };
S_json_tree_Tree * t_183 = f_part_json_tree(v18, ((tn_str *)&s_182));
t_176 = t_183;
break;
}
}
uint8_t t_184 = f__flag_bench_switches(t_176);
uint8_t t_185 = t_184;
switch (t_185) {
case INT64_C(1):
{
t_175 = (1.0);
break;
}
default: {
t_175 = (0.0);
break;
}
}
tn_del_alive(v16, 0, 121483821157);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = t_175;
int32_t t_186 = v21->len;
tn_del_alive(v16, 0, 121483821158);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = ((double)t_186);
tn_del_alive(v16, 0, 121483821159);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = ((double)v27);
tn_arr * t_187 = v21;
for (int64_t it_187 = 0; it_187 < t_187->len; it_187++) {
v34 = ((int32_t *)t_187->p)[it_187];
tn_del_alive(v16, 0, 121483821160);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 8, &sv0);
((double *)v16->p)[v16->len++] = ((double)v34);
}


int32_t t_188; if (__builtin_expect(__builtin_add_overflow(v17, 1, &t_188), 0)) tn_panic(217, 121483821161, 0, 0);
v17 = t_188;
}
tn_release(m_25); tn_del_round(dr_26);
tn_side_exit(&sv0); tn_del_out(dr_26);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_189 = tn_alloc(sizeof(V_caa9cd69_15));
#else
tn_enum * t_189 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_189->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_189)->f0 = v16;
#else
((V_9cbc26ad_15 *)t_189)->f0 = v16;
#endif
return t_189;
}
static inline float f__score_bench_switches(S_vec3 v0, S_vec3 v1, S_vec3 v2, S_vec3 v3, float v4) {
S_vec3 v5;
float v6;
float v7;
S_vec3 t_1 = f_shader_sub_vec3_vec3(v2, v0);
v5 = t_1;
float t_2 = f_shader_fn_dot_vec3_vec3(v5, v5);
float t_3 = sqrtf(t_2);
v6 = t_3;
uint8_t t_4 = ((uint8_t)tn_lt_f32(v4, v6));
if (!t_4) {
t_4 = (v6 < (0.0001f));
}
if (t_4) {
return (-1.0f);
}
S_vec3 t_5 = f_shader_mul_vec3_float(v5, ((1.0f) / v6));
float t_6 = f_shader_fn_dot_vec3_vec3(t_5, v1);
v7 = t_6;
if ((v7 < (0.94f))) {
return (-1.0f);
}
float t_7 = f_shader_fn_dot_vec3_vec3(v3, v3);
uint8_t t_8 = ((uint8_t)tn_lt_f32((0.0f), t_7));
if (t_8) {
float t_9 = f_shader_fn_dot_vec3_vec3(v3, v5);
t_8 = ((uint8_t)tn_lt_f32((0.0f), t_9));
}
if (t_8) {
return (-1.0f);
}
return (v6 * ((2.0f) - v7));
}
static inline int32_t f_pick_bench_switches(tn_arr * v0, S_vec3 v1, S_vec3 v2, float v3) {
float v4;
int32_t v5;
int32_t v6;
int32_t v7;
float v8;
v4 = (1000000000.0f);
v5 = (-1);
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 6);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
{
for (v6 = 0; v6 < t_2; v6++) {
v7 = (6 * v6);
int64_t t_4 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 121483821182, t_4, l_3);
float t_5 = ((float *)d_3)[t_4];
int64_t t_6 = ((int64_t)v7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 121483821182, t_6, l_3);
float t_7 = ((float *)d_3)[t_6];
int64_t t_8 = ((int64_t)v7 + (int64_t)2);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 121483821182, t_8, l_3);
float t_9 = ((float *)d_3)[t_8];
S_vec3 t_10 = f_shader_new_vec3_float_float_float(t_5, t_7, t_9);
int64_t t_11 = ((int64_t)v7 + (int64_t)3);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 121483821182, t_11, l_3);
float t_12 = ((float *)d_3)[t_11];
int64_t t_13 = ((int64_t)v7 + (int64_t)4);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 121483821182, t_13, l_3);
float t_14 = ((float *)d_3)[t_13];
int64_t t_15 = ((int64_t)v7 + (int64_t)5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_3, 0)) tn_panic(1, 121483821182, t_15, l_3);
float t_16 = ((float *)d_3)[t_15];
S_vec3 t_17 = f_shader_new_vec3_float_float_float(t_12, t_14, t_16);
float t_18 = f__score_bench_switches(v1, v2, t_10, t_17, v3);
v8 = t_18;
uint8_t t_19 = (v8 >= (0.0f));
if (t_19) {
t_19 = ((uint8_t)tn_lt_f32(v8, v4));
}
if (t_19) {
v4 = v8;
v5 = v6;
}
}

}

return v5;
}
static inline uint8_t f_fade_bench_switches(tn_arr * v0, tn_arr * v1, float v2, double v3) {
float v4;
uint8_t v5;
int32_t v6;
float v7;
float t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32((0.0f), v2));
switch (t_2) {
case INT64_C(1):
{
double t_3;
uint8_t t_4 = ((uint8_t)tn_lt_f64((0.0), v3));
switch (t_4) {
case INT64_C(1):
{
t_3 = v3;
break;
}
default: {
t_3 = (0.0);
break;
}
}
t_1 = (((float)t_3) / v2);
break;
}
default: {
t_1 = (1.0f);
break;
}
}
v4 = t_1;
v5 = 0;
int32_t t_5 = v0->len;
int32_t t_6 = t_5;
int64_t l_7 = v1->len; void *d_7 = (void *)v1->p;
int64_t l_8 = v0->len; void *d_8 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7) && tn_fits(INT64_C(0), 0, t_6, l_8), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_6; v6++) {
float t_9;
uint8_t t_10 = ((tn_u8 *)d_7)[(int64_t)v6];
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = (1.0f);
break;
}
default: {
t_9 = (0.0f);
break;
}
}
v7 = t_9;
float t_12 = ((float *)d_8)[(int64_t)v6];
if ((t_12 == v7)) {
continue;
}
int64_t t_13 = (int64_t)v6;
float t_14;
float t_15 = ((float *)d_8)[(int64_t)v6];
uint8_t t_16 = ((uint8_t)tn_lt_f32(t_15, v7));
switch (t_16) {
case INT64_C(1):
{
float t_17 = ((float *)d_8)[(int64_t)v6];
float t_18 = tn_min_f32(v7, (t_17 + v4));
t_14 = t_18;
break;
}
default: {
float t_19 = ((float *)d_8)[(int64_t)v6];
float t_20 = tn_max_f32(v7, (t_19 - v4));
t_14 = t_20;
break;
}
}
((float *)d_8)[t_13] = t_14;
v5 = 1;
}
} else {
for (v6 = 0; v6 < t_6; v6++) {
float t_21;
int64_t t_22 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_7, 0)) tn_panic(1, 121483821196, t_22, l_7);
uint8_t t_23 = ((tn_u8 *)d_7)[t_22];
uint8_t t_24 = t_23;
switch (t_24) {
case INT64_C(1):
{
t_21 = (1.0f);
break;
}
default: {
t_21 = (0.0f);
break;
}
}
v7 = t_21;
int64_t t_25 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_8, 0)) tn_panic(1, 121483821197, t_25, l_8);
float t_26 = ((float *)d_8)[t_25];
if ((t_26 == v7)) {
continue;
}
int64_t t_27 = (int64_t)v6;
float t_28;
int64_t t_29 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_8, 0)) tn_panic(1, 121483821198, t_29, l_8);
float t_30 = ((float *)d_8)[t_29];
uint8_t t_31 = ((uint8_t)tn_lt_f32(t_30, v7));
switch (t_31) {
case INT64_C(1):
{
int64_t t_32 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_8, 0)) tn_panic(1, 121483821198, t_32, l_8);
float t_33 = ((float *)d_8)[t_32];
float t_34 = tn_min_f32(v7, (t_33 + v4));
t_28 = t_34;
break;
}
default: {
int64_t t_35 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_8, 0)) tn_panic(1, 121483821198, t_35, l_8);
float t_36 = ((float *)d_8)[t_35];
float t_37 = tn_max_f32(v7, (t_36 - v4));
t_28 = t_37;
break;
}
}
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_8, 0)) tn_panic(1, 121483821198, t_27, l_8);
((float *)d_8)[t_27] = t_28;
v5 = 1;
}

}

return v5;
}
static tn_str * f__file_bench_switches(tn_str * v0) {
int32_t v1;
int32_t v2;
v1 = 0;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->d;
{
for (v2 = 0; v2 < t_2; v2++) {
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 121483821207, t_4, l_3);
int32_t t_5 = (uint8_t)((char *)d_3)[t_4];
uint8_t t_6 = (t_5 == 47);
if (!t_6) {
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 121483821207, t_7, l_3);
int32_t t_8 = (uint8_t)((char *)d_3)[t_7];
t_6 = (t_8 == 92);
}
if (t_6) {
v1 = (v2 + 1);
}
}

}

int32_t t_9 = v0->len;
tn_str * t_10 = tn_slice(v0, v1, (int64_t)t_9, 121483821209);
return t_10;
}
static inline uint8_t f_means(tn_str * v0, tn_str * v1, tn_str * v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_2)));
if (!t_3) {
t_3 = ((uint8_t)tn_streq(v2, v0));
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = ((uint8_t)tn_streq(v2, v1));
}
uint8_t t_5 = t_4;
if (!t_5) {
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
uint8_t t_7 = ((uint8_t)!tn_streq(v1, ((tn_str *)&s_6)));
if (t_7) {
tn_str * t_8 = f__file_bench_switches(v2);
tn_str * t_9 = f__file_bench_switches(v1);
t_7 = ((uint8_t)tn_streq(t_8, t_9));
}
t_5 = t_7;
}
uint8_t t_10 = t_5;
tn_release(mark); tn_del_out(dr_1); return t_10;
}
static inline float f_asinf_bench_tour(float v0) { return x_asinf(v0); }
static inline float f_atan2f_bench_tour(float v0, float v1) { return x_atan2f(v0, v1); }
static inline float f_remainderf_bench_tour(float v0, float v1) { return x_remainderf(v0, v1); }
static inline uint8_t f__finite_bench_tour(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline double f__number_bench_tour(S_json_tree_Tree * v0, double v1) {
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
static tn_enum * f__three_bench_tour(S_json_tree_Tree * v0, tn_str * v1) {
S_json_tree_Tree * v2;
tn_arr * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * t_1 = f_part_json_tree(v0, v1);
v2 = t_1;
int32_t t_2 = v2->f0;
uint8_t t_3 = (t_2 != 4);
if (!t_3) {
tn_arr * t_4 = v2->f3;
int32_t t_5 = t_4->len;
t_3 = (t_5 != 3);
}
if (t_3) {
static const struct { int32_t len; char d[19]; } s_6 = { 18, { 116,111,117,114,58,32,101,120,112,101,99,116,101,100,32,120,121,122,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_95));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_95));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_95 *)t_7)->f0 = ((tn_str *)&s_6);
#else
((V_ea9277c9_95 *)t_7)->f0 = ((tn_str *)&s_6);
#endif
return t_7;
}
tn_arr * t_8 = tn_del_arr_new(0, 0, 4, 5180, 47815065626);
v3 = t_8;
tn_arr * t_9 = v2->f3;
tn_arr * t_10 = t_9;
for (int64_t it_10 = 0; it_10 < t_10->len; it_10++) {
v4 = ((S_json_tree_Tree * *)t_10->p)[it_10];
double t_11 = f__number_bench_tour(v4, (0.0));
tn_del_alive(v3, 0, 47815065628);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((float *)v3->p)[v3->len++] = ((float)t_11);
}


int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 47815065630, t_12, v3->len);
float t_13 = ((float *)v3->p)[t_12];
uint8_t t_14 = f__finite_bench_tour(t_13);
uint8_t t_15 = (!t_14);
if (!t_15) {
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 47815065630, t_16, v3->len);
float t_17 = ((float *)v3->p)[t_16];
uint8_t t_18 = f__finite_bench_tour(t_17);
t_15 = (!t_18);
}
uint8_t t_19 = t_15;
if (!t_19) {
int64_t t_20 = (int64_t)2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v3->len, 0)) tn_panic(1, 47815065630, t_20, v3->len);
float t_21 = ((float *)v3->p)[t_20];
uint8_t t_22 = f__finite_bench_tour(t_21);
t_19 = (!t_22);
}
if (t_19) {
static const struct { int32_t len; char d[25]; } s_23 = { 24, { 116,111,117,114,58,32,110,111,110,102,105,110,105,116,101,32,112,111,115,105,116,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_24 = tn_alloc(sizeof(V_93a359bc_95));
#else
tn_enum * t_24 = tn_alloc(sizeof(V_ea9277c9_95));
#endif
t_24->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_95 *)t_24)->f0 = ((tn_str *)&s_23);
#else
((V_ea9277c9_95 *)t_24)->f0 = ((tn_str *)&s_23);
#endif
return t_24;
}
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 47815065631, t_25, v3->len);
float t_26 = ((float *)v3->p)[t_25];
int64_t t_27 = (int64_t)1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 47815065631, t_27, v3->len);
float t_28 = ((float *)v3->p)[t_27];
int64_t t_29 = (int64_t)2;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v3->len, 0)) tn_panic(1, 47815065631, t_29, v3->len);
float t_30 = ((float *)v3->p)[t_29];
S_vec3 t_31 = f_shader_new_vec3_float_float_float(t_26, t_28, t_30);
tn_enum * t_32 = tn_alloc(sizeof(V_81f28ee5));
t_32->tag = 0;
((V_81f28ee5 *)t_32)->f0 = t_31;
return t_32;
}
static inline S_vec3 f__between_bench_tour(S_vec3 v0, S_vec3 v1) {
S_vec3 t_1 = f_shader_sub_vec3_vec3(v0, v1);
return t_1;
}
static inline float f__size_bench_tour(S_vec3 v0) {
float t_1 = f_shader_fn_dot_vec3_vec3(v0, v0);
float t_2 = sqrtf(t_1);
return t_2;
}
static tn_enum * f__camera_bench_tour(S_json_tree_Tree * v0, tn_str * v1, float v2, tn_arr * v3) {
S_json_tree_Tree * v4;
tn_str * v5;
S_vec3 v6;
S_vec3 v7;
tn_str * v8;
S_vec3 v9;
S_vec3 v10;
S_vec3 v11;
float v12;
float v13;
float v14;
float v15;
float v16;
float v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_json_tree_Tree * t_1 = f_part_json_tree(v0, v1);
v4 = t_1;
S_vec3 t_2;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 116,97,114,103,101,116,0 } };
tn_enum * t_4 = f__three_bench_tour(v4, ((tn_str *)&s_3));
tn_enum * t_5 = t_4;
switch (t_5->tag) {
case INT64_C(0):
{
v6 = ((V_81f28ee5 *)t_5)->f0;
t_2 = v6;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_95 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_25));
#else
v5 = ((V_ea9277c9_95 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_25));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_25 *)t_6)->f0 = v5;
#else
((V_ea9277c9_25 *)t_6)->f0 = v5;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t_2;
S_vec3 t_7;
static const struct { int32_t len; char d[4]; } s_8 = { 3, { 101,121,101,0 } };
tn_enum * t_9 = f__three_bench_tour(v4, ((tn_str *)&s_8));
tn_enum * t_10 = t_9;
switch (t_10->tag) {
case INT64_C(0):
{
v9 = ((V_81f28ee5 *)t_10)->f0;
t_7 = v9;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_95 *)t_10)->f0;
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_25));
#else
v8 = ((V_ea9277c9_95 *)t_10)->f0;
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_25));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_25 *)t_11)->f0 = v8;
#else
((V_ea9277c9_25 *)t_11)->f0 = v8;
#endif
return t_11;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t_7;
S_vec3 t_12 = f__between_bench_tour(v10, v7);
v11 = t_12;
float t_13 = f__size_bench_tour(v11);
v12 = t_13;
static const struct { int32_t len; char d[12]; } s_14 = { 11, { 102,111,118,89,68,101,103,114,101,101,115,0 } };
S_json_tree_Tree * t_15 = f_part_json_tree(v4, ((tn_str *)&s_14));
double t_16 = f__number_bench_tour(t_15, (58.5));
v13 = ((float)t_16);
uint8_t t_17 = ((uint8_t)tn_lt_f32(v12, v2));
if (!t_17) {
uint8_t t_18 = f__finite_bench_tour(v12);
t_17 = (!t_18);
}
uint8_t t_19 = t_17;
if (!t_19) {
uint8_t t_20 = f__finite_bench_tour(v13);
t_19 = (!t_20);
}
uint8_t t_21 = t_19;
if (!t_21) {
t_21 = (v13 < (5.0f));
}
uint8_t t_22 = t_21;
if (!t_22) {
t_22 = (v13 > (150.0f));
}
if (t_22) {
static const struct { int32_t len; char d[21]; } s_23 = { 20, { 116,111,117,114,58,32,105,110,118,97,108,105,100,32,99,97,109,101,114,97,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_24 = tn_alloc(sizeof(V_93a359bc_25));
#else
tn_enum * t_24 = tn_alloc(sizeof(V_ea9277c9_25));
#endif
t_24->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_25 *)t_24)->f0 = ((tn_str *)&s_23);
#else
((V_ea9277c9_25 *)t_24)->f0 = ((tn_str *)&s_23);
#endif
return t_24;
}
float t_25 = v11.f1;
float t_26 = f_asinf_bench_tour((t_25 / v12));
v14 = t_26;
float t_27 = v11.f0;
float t_28 = v11.f2;
float t_29 = f_atan2f_bench_tour(t_27, t_28);
v15 = t_29;
v16 = ((v13 * (3.1415927f)) / (180.0f));
float t_30 = fabsf(v14);
if ((t_30 > (1.55f))) {
static const struct { int32_t len; char d[37]; } s_31 = { 36, { 116,111,117,114,58,32,118,101,114,116,105,99,97,108,32,99,97,109,101,114,97,32,105,115,32,117,110,115,117,112,112,111,114,116,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_25));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_25));
#endif
t_32->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_25 *)t_32)->f0 = ((tn_str *)&s_31);
#else
((V_ea9277c9_25 *)t_32)->f0 = ((tn_str *)&s_31);
#endif
return t_32;
}
float t_33 = v7.f0;
float t_34 = v7.f1;
float t_35 = v7.f2;
tn_arr * t_36 = tn_del_arr_new(0, 7, 4, 5180, 47815065650);
((float *)t_36->p)[0] = t_33;
((float *)t_36->p)[1] = t_34;
((float *)t_36->p)[2] = t_35;
((float *)t_36->p)[3] = v12;
((float *)t_36->p)[4] = v15;
((float *)t_36->p)[5] = v14;
((float *)t_36->p)[6] = v16;
tn_arr * t_37 = t_36;
for (int64_t it_37 = 0; it_37 < t_37->len; it_37++) {
v17 = ((float *)t_37->p)[it_37];
tn_del_alive(v3, 0, 47815065650);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
((double *)v3->p)[v3->len++] = ((double)v17);
}


tn_enum * t_38 = tn_alloc(sizeof(V_a7381ed0_2));
t_38->tag = 0;
((V_a7381ed0_2 *)t_38)->f0 = 1;
return t_38;
}
static tn_enum * f_load_bench_tour(tn_str * v0) {
tn_str * v1;
S_json_tree_Tree * v2;
S_json_tree_Tree * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * v5;
S_json_tree_Tree * v6;
double v7;
float v8;
tn_arr * v9;
double v10;
S_json_tree_Tree * v11;
double v12;
tn_str * v13;
uint8_t v14;
tn_str * v15;
uint8_t v16;
S_json_tree_Tree * t_1;
tn_enum * t_2 = f_read_json_tree(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_d67427f5 *)t_3)->f0;
#else
v2 = ((V_929f09d7 *)t_3)->f0;
#endif
t_1 = v2;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_93a359bc_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_24));
#else
v1 = ((V_ea9277c9_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_4)->f0 = v1;
#else
((V_ea9277c9_24 *)t_4)->f0 = v1;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v3 = t_1;
static const struct { int32_t len; char d[17]; } s_5 = { 16, { 99,111,110,116,105,110,117,111,117,115,77,111,116,105,111,110,0 } };
S_json_tree_Tree * t_6 = f_part_json_tree(v3, ((tn_str *)&s_5));
v4 = t_6;
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 115,104,111,116,115,0 } };
S_json_tree_Tree * t_8 = f_part_json_tree(v3, ((tn_str *)&s_7));
v5 = t_8;
int32_t t_9 = v5->f0;
uint8_t t_10 = (t_9 != 4);
if (!t_10) {
tn_arr * t_11 = v5->f3;
int32_t t_12 = t_11->len;
t_10 = (t_12 == 0);
}
if (t_10) {
static const struct { int32_t len; char d[21]; } s_13 = { 20, { 116,111,117,114,58,32,115,104,111,116,115,32,114,101,113,117,105,114,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_14)->f0 = ((tn_str *)&s_13);
#else
((V_ea9277c9_24 *)t_14)->f0 = ((tn_str *)&s_13);
#endif
return t_14;
}
static const struct { int32_t len; char d[18]; } s_15 = { 17, { 109,105,110,68,105,115,116,97,110,99,101,77,101,116,114,101,115,0 } };
S_json_tree_Tree * t_16 = f_part_json_tree(v3, ((tn_str *)&s_15));
v6 = t_16;
double t_17 = f__number_bench_tour(v6, (0.01));
v7 = t_17;
static const struct { int32_t len; char d[18]; } s_18 = { 17, { 109,105,110,68,105,115,116,97,110,99,101,77,101,116,114,101,115,0 } };
uint8_t t_19 = f_has_name_json_tree(v3, ((tn_str *)&s_18));
uint8_t t_20 = t_19;
if (t_20) {
int32_t t_21 = v6->f0;
t_20 = (t_21 != 2);
}
uint8_t t_22 = t_20;
if (!t_22) {
t_22 = ((v7 - v7) != (0.0));
}
uint8_t t_23 = t_22;
if (!t_23) {
t_23 = (v7 < (0.001));
}
uint8_t t_24 = t_23;
if (!t_24) {
t_24 = (v7 > (0.01));
}
if (t_24) {
static const struct { int32_t len; char d[48]; } s_25 = { 47, { 116,111,117,114,58,32,109,105,110,68,105,115,116,97,110,99,101,77,101,116,114,101,115,32,109,117,115,116,32,98,101,32,105,110,32,91,48,46,48,48,49,44,48,46,48,49,93,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_26)->f0 = ((tn_str *)&s_25);
#else
((V_ea9277c9_24 *)t_26)->f0 = ((tn_str *)&s_25);
#endif
return t_26;
}
v8 = ((float)v7);
double t_27;
int32_t t_28 = v4->f0;
uint8_t t_29 = (t_28 == 1);
if (t_29) {
tn_str * t_30 = v4->f1;
static const struct { int32_t len; char d[1]; } s_31 = { 0, { 0 } };
t_29 = ((uint8_t)!tn_streq(t_30, ((tn_str *)&s_31)));
}
uint8_t t_32 = t_29;
switch (t_32) {
case INT64_C(1):
{
t_27 = (1.0);
break;
}
default: {
t_27 = (0.0);
break;
}
}
tn_arr * t_33 = tn_del_arr_new(0, 1, 8, 5182, 47815065665);
((double *)t_33->p)[0] = t_27;
v9 = t_33;
v10 = (0.0);
tn_arr * t_34 = v5->f3;
tn_arr * t_35 = t_34;
tn_side sv0; tn_side_enter(&sv0);
char *m_36 = tn_mark();
int64_t dr_37 = tn_del_in();
for (int64_t it_35 = 0; it_35 < t_35->len; it_35++) { tn_release(m_36); tn_del_round(dr_37);
v11 = ((S_json_tree_Tree * *)t_35->p)[it_35];
static const struct { int32_t len; char d[9]; } s_38 = { 8, { 100,117,114,97,116,105,111,110,0 } };
S_json_tree_Tree * t_39 = f_part_json_tree(v11, ((tn_str *)&s_38));
double t_40 = f__number_bench_tour(t_39, (0.0));
v12 = t_40;
uint8_t t_41 = ((v12 - v12) != (0.0));
if (!t_41) {
t_41 = (v12 < (0.1));
}
uint8_t t_42 = t_41;
if (!t_42) {
t_42 = (v12 > (3600.0));
}
if (t_42) {
static const struct { int32_t len; char d[23]; } s_43 = { 22, { 116,111,117,114,58,32,105,110,118,97,108,105,100,32,100,117,114,97,116,105,111,110,0 } };
tn_str * t_44 = tn_keep_str(((tn_str *)&s_43), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_45 = tn_alloc_in(&sv0, sizeof(V_93a359bc_24));
#else
tn_enum * t_45 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_24));
#endif
t_45->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_45)->f0 = t_44;
#else
((V_ea9277c9_24 *)t_45)->f0 = t_44;
#endif
tn_enum * t_46 = t_45;
tn_side_exit(&sv0);
tn_enum * t_47 = t_46;
tn_del_out(dr_37);
return t_47;
}
tn_del_alive(v9, 0, 47815065670);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow_in(v9, 8, &sv0);
((double *)v9->p)[v9->len++] = v12;
static const struct { int32_t len; char d[5]; } s_48 = { 4, { 102,114,111,109,0 } };
tn_ks = &sv0; tn_ksd = 0;
tn_enum * t_49 = f__camera_bench_tour(v11, ((tn_str *)&s_48), v8, v9);
tn_enum * t_50 = t_49;
switch (t_50->tag) {
case INT64_C(0):
{
v14 = ((V_a7381ed0_2 *)t_50)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_93a359bc_25 *)t_50)->f0;
#else
v13 = ((V_ea9277c9_25 *)t_50)->f0;
#endif
tn_str * t_51 = tn_keep_str(v13, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_52 = tn_alloc_in(&sv0, sizeof(V_93a359bc_24));
#else
tn_enum * t_52 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_24));
#endif
t_52->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_52)->f0 = t_51;
#else
((V_ea9277c9_24 *)t_52)->f0 = t_51;
#endif
tn_enum * t_53 = t_52;
tn_side_exit(&sv0);
tn_enum * t_54 = t_53;
tn_del_out(dr_37);
return t_54;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[3]; } s_55 = { 2, { 116,111,0 } };
tn_ks = &sv0; tn_ksd = 0;
tn_enum * t_56 = f__camera_bench_tour(v11, ((tn_str *)&s_55), v8, v9);
tn_enum * t_57 = t_56;
switch (t_57->tag) {
case INT64_C(0):
{
v16 = ((V_a7381ed0_2 *)t_57)->f0;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_93a359bc_25 *)t_57)->f0;
#else
v15 = ((V_ea9277c9_25 *)t_57)->f0;
#endif
tn_str * t_58 = tn_keep_str(v15, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc_in(&sv0, sizeof(V_93a359bc_24));
#else
tn_enum * t_59 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_24));
#endif
t_59->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_59)->f0 = t_58;
#else
((V_ea9277c9_24 *)t_59)->f0 = t_58;
#endif
tn_enum * t_60 = t_59;
tn_side_exit(&sv0);
tn_enum * t_61 = t_60;
tn_del_out(dr_37);
return t_61;
break;
}
default: __builtin_unreachable();
}
v10 = (v10 + v12);
}
tn_release(m_36); tn_del_round(dr_37);
tn_side_exit(&sv0); tn_del_out(dr_37);
if ((v10 > (3600.0))) {
static const struct { int32_t len; char d[32]; } s_62 = { 31, { 116,111,117,114,58,32,100,117,114,97,116,105,111,110,32,101,120,99,101,101,100,115,32,111,110,101,32,104,111,117,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_63 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_63 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_63->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_63)->f0 = ((tn_str *)&s_62);
#else
((V_ea9277c9_24 *)t_63)->f0 = ((tn_str *)&s_62);
#endif
return t_63;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_64 = tn_alloc(sizeof(V_caa9cd69_15));
#else
tn_enum * t_64 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_64->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_64)->f0 = v9;
#else
((V_9cbc26ad_15 *)t_64)->f0 = v9;
#endif
return t_64;
}
static inline S_vec3 f__target_bench_tour(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065679, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 47815065679, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065679, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 47815065679, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065679, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
S_vec3 t_9 = f_shader_new_vec3_float_float_float(t_2, t_5, t_8);
return t_9;
}
static inline S_vec3 f__arm_bench_tour(float v0, float v1, float v2) {
float v3;
float t_1 = f_shader_fn_cos_float(v1);
v3 = t_1;
float t_2 = f_shader_fn_sin_float(v0);
float t_3 = f_shader_fn_sin_float(v1);
float t_4 = f_shader_fn_cos_float(v0);
S_vec3 t_5 = f_shader_new_vec3_float_float_float((t_2 * v3), t_3, (t_4 * v3));
S_vec3 t_6 = f_shader_mul_vec3_float(t_5, v2);
return t_6;
}
static inline S_vec3 f__eye_bench_tour(tn_arr * v0, int32_t v1) {
S_vec3 t_1 = f__target_bench_tour(v0, v1);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_2), 0)) tn_panic(217, 47815065686, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065686, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 5, &t_5), 0)) tn_panic(217, 47815065686, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065686, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_8), 0)) tn_panic(217, 47815065686, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065686, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
S_vec3 t_11 = f__arm_bench_tour(t_4, t_7, t_10);
S_vec3 t_12 = f_shader_add_vec3_vec3(t_1, t_11);
return t_12;
}
static inline float f__far_bench_tour(S_vec3 v0, S_vec3 v1) {
S_vec3 t_1 = f_shader_sub_vec3_vec3(v0, v1);
float t_2 = f__size_bench_tour(t_1);
return t_2;
}
static inline uint8_t f_joins(tn_arr * v0, uint8_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
uint8_t t_1 = (!v1);
if (!t_1) {
t_1 = (v2 < 1);
}
uint8_t t_2 = t_1;
if (!t_2) {
int32_t t_3 = v0->len;
int32_t t_4 = (2 * 7);
t_2 = (v2 >= (t_3 / t_4));
}
if (t_2) {
return 0;
}
v3 = (((2 * v2) - 1) * 7);
v4 = ((2 * v2) * 7);
S_vec3 t_5 = f__eye_bench_tour(v0, v3);
S_vec3 t_6 = f__eye_bench_tour(v0, v4);
float t_7 = f__far_bench_tour(t_5, t_6);
uint8_t t_8 = (t_7 < (1e-5f));
if (t_8) {
S_vec3 t_9 = f__target_bench_tour(v0, v3);
S_vec3 t_10 = f__target_bench_tour(v0, v4);
float t_11 = f__far_bench_tour(t_9, t_10);
t_8 = (t_11 < (1e-5f));
}
uint8_t t_12 = t_8;
if (t_12) {
int64_t t_13 = ((int64_t)v3 + (int64_t)6);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065695, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
int64_t t_15 = ((int64_t)v4 + (int64_t)6);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065695, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
float t_17 = (t_14 - t_16);
float t_18 = fabsf(t_17);
t_12 = (t_18 < (1e-6f));
}
return t_12;
}
static inline float f__part_bench_tour(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
S_vec3 v4;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 7, &t_1), 0)) tn_panic(217, 47815065700, 0, 0);
v3 = t_1;
if ((v2 > 2)) {
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v3, v2, &t_2), 0)) tn_panic(217, 47815065701, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065701, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
return t_4;
}
S_vec3 t_5 = f__eye_bench_tour(v0, v3);
v4 = t_5;
float t_6;
uint8_t t_7 = (v2 == 0);
switch (t_7) {
case INT64_C(1):
{
float t_8 = v4.f0;
t_6 = t_8;
break;
}
default: {
float t_9;
uint8_t t_10 = (v2 == 1);
switch (t_10) {
case INT64_C(1):
{
float t_11 = v4.f1;
t_9 = t_11;
break;
}
default: {
float t_12 = v4.f2;
t_9 = t_12;
break;
}
}
t_6 = t_9;
break;
}
}
return t_6;
}
static inline float f__change_bench_tour(tn_arr * v0, int32_t v1, int32_t v2) {
float v3;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_1), 0)) tn_panic(217, 47815065707, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 47815065707, 0, 0);
float t_3 = f__part_bench_tour(v0, t_2, v2);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(2, v1, &t_4), 0)) tn_panic(217, 47815065707, 0, 0);
float t_5 = f__part_bench_tour(v0, t_4, v2);
v3 = (t_3 - t_5);
float t_6;
uint8_t t_7 = (v2 == 4);
switch (t_7) {
case INT64_C(1):
{
float t_8 = f_remainderf_bench_tour(v3, (6.2831855f));
t_6 = t_8;
break;
}
default: {
t_6 = v3;
break;
}
}
return t_6;
}
static inline float f__shared_bench_tour(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, float v4) {
float v5;
float v6;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 47815065712, t_1, v1->len);
double t_2 = ((double *)v1->p)[t_1];
v5 = ((float)t_2);
float t_3 = f__change_bench_tour(v0, v2, v3);
v6 = (t_3 / v5);
float t_4;
uint8_t t_5 = ((uint8_t)tn_lt_f32((0.0f), (v4 * v6)));
switch (t_5) {
case INT64_C(1):
{
t_4 = ((((2.0f) * v4) * v6) / (v4 + v6));
break;
}
default: {
t_4 = (0.0f);
break;
}
}
return t_4;
}
static inline float f__curved_bench_tour(tn_arr * v0, tn_arr * v1, int32_t v2, float v3, int32_t v4, uint8_t v5, uint8_t v6) {
float v7;
float v8;
float v9;
float v10;
float v11;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 47815065719, t_1, v1->len);
double t_2 = ((double *)v1->p)[t_1];
v7 = ((float)t_2);
float t_3 = f__change_bench_tour(v0, v2, v4);
v8 = t_3;
v9 = (v8 / v7);
float t_4;
uint8_t t_5 = v5;
switch (t_5) {
case INT64_C(1):
{
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_6), 0)) tn_panic(217, 47815065722, 0, 0);
float t_7 = f__shared_bench_tour(v0, v1, t_6, v4, v9);
t_4 = t_7;
break;
}
default: {
t_4 = v9;
break;
}
}
v10 = t_4;
float t_8;
uint8_t t_9 = v6;
switch (t_9) {
case INT64_C(1):
{
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_10), 0)) tn_panic(217, 47815065723, 0, 0);
float t_11 = f__shared_bench_tour(v0, v1, t_10, v4, v9);
t_8 = t_11;
break;
}
default: {
t_8 = v9;
break;
}
}
v11 = t_8;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(2, v2, &t_12), 0)) tn_panic(217, 47815065724, 0, 0);
float t_13 = f__part_bench_tour(v0, t_12, v4);
float t_14 = (t_13 + (((v8 * v3) * v3) * ((3.0f) - ((2.0f) * v3)))) + (((v7 * v3) * ((1.0f) - v3)) * ((((1.0f) - v3) * v10) - (v3 * v11)));
return t_14;
}
static inline S_bench_tour_TourPlace f_sample_bench_tour(tn_arr * v0, tn_arr * v1, double v2, uint8_t v3, double v4) {
double v5;
int32_t v6;
float v7;
int32_t v8;
int32_t v9;
uint8_t v10;
uint8_t v11;
tn_arr * v12;
int32_t v13;
S_vec3 v14;
float v15;
float v16;
float v17;
float v18;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
double t_2;
uint8_t t_3 = ((uint8_t)tn_lt_f64(v4, (0.0)));
switch (t_3) {
case INT64_C(1):
{
t_2 = (0.0);
break;
}
default: {
double t_4;
uint8_t t_5 = ((uint8_t)tn_lt_f64(v2, v4));
switch (t_5) {
case INT64_C(1):
{
t_4 = v2;
break;
}
default: {
t_4 = v4;
break;
}
}
t_2 = t_4;
break;
}
}
v5 = t_2;
v6 = 0;
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
for (;;) {
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_7), 0)) tn_panic(217, 47815065730, 0, 0);
int32_t t_8 = v1->len;
uint8_t t_9 = (t_7 < t_8);
if (t_9) {
int64_t t_10 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 47815065730, t_10, l_6);
double t_11 = ((double *)d_6)[t_10];
t_9 = (v5 >= t_11);
}
if (!t_9) break;
int64_t t_12 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_6, 0)) tn_panic(1, 47815065731, t_12, l_6);
double t_13 = ((double *)d_6)[t_12];
v5 = (v5 - t_13);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_14), 0)) tn_panic(217, 47815065732, 0, 0);
v6 = t_14;
}


int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 47815065734, t_15, v1->len);
double t_16 = ((double *)v1->p)[t_15];
v7 = ((float)(v5 / t_16));
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(2, v6, &t_17), 0)) tn_panic(217, 47815065735, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(t_17, 7, &t_18), 0)) tn_panic(217, 47815065735, 0, 0);
v8 = t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v8, 7, &t_19), 0)) tn_panic(217, 47815065736, 0, 0);
v9 = t_19;
if (v3) {
uint8_t t_20 = f_joins(v0, v3, v6);
v10 = t_20;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_21), 0)) tn_panic(217, 47815065739, 0, 0);
uint8_t t_22 = f_joins(v0, v3, t_21);
v11 = t_22;
tn_arr * t_23 = tn_del_arr_new(0, 0, 4, 5180, 47815065740);
v12 = t_23;
{
for (v13 = 0; v13 < 7; v13++) {
float t_24 = f__curved_bench_tour(v0, v1, v6, v7, v13, v10, v11);
tn_del_alive(v12, 0, 47815065741);
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
((float *)v12->p)[v12->len++] = t_24;
}

}

int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_25, v12->len);
float t_26 = ((float *)v12->p)[t_25];
int64_t t_27 = (int64_t)1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_27, v12->len);
float t_28 = ((float *)v12->p)[t_27];
int64_t t_29 = (int64_t)2;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_29, v12->len);
float t_30 = ((float *)v12->p)[t_29];
S_vec3 t_31 = f_shader_new_vec3_float_float_float(t_26, t_28, t_30);
int64_t t_32 = (int64_t)4;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_32, v12->len);
float t_33 = ((float *)v12->p)[t_32];
int64_t t_34 = (int64_t)5;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_34, v12->len);
float t_35 = ((float *)v12->p)[t_34];
int64_t t_36 = (int64_t)3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_36, v12->len);
float t_37 = ((float *)v12->p)[t_36];
S_vec3 t_38 = f__arm_bench_tour(t_33, t_35, t_37);
S_vec3 t_39 = f_shader_sub_vec3_vec3(t_31, t_38);
int64_t t_40 = (int64_t)3;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_40, v12->len);
float t_41 = ((float *)v12->p)[t_40];
int64_t t_42 = (int64_t)4;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_42, v12->len);
float t_43 = ((float *)v12->p)[t_42];
int64_t t_44 = (int64_t)5;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_44, v12->len);
float t_45 = ((float *)v12->p)[t_44];
int64_t t_46 = (int64_t)6;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v12->len, 0)) tn_panic(1, 47815065742, t_46, v12->len);
float t_47 = ((float *)v12->p)[t_46];
S_bench_tour_TourPlace t_48 = ((S_bench_tour_TourPlace){ .f0 = t_39, .f1 = t_41, .f2 = t_43, .f3 = t_45, .f4 = t_47, .f5 = v6 });
tn_release(mark); tn_del_out(dr_1); return t_48;
}
v7 = (((v7 * v7) * v7) * ((v7 * ((v7 * (6.0f)) - (15.0f))) + (10.0f)));
S_vec3 t_49 = f__eye_bench_tour(v0, v8);
S_vec3 t_50 = f_shader_mul_vec3_float(t_49, ((1.0f) - v7));
S_vec3 t_51 = f__eye_bench_tour(v0, v9);
S_vec3 t_52 = f_shader_mul_vec3_float(t_51, v7);
S_vec3 t_53 = f_shader_add_vec3_vec3(t_50, t_52);
v14 = t_53;
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v8, 4, &t_54), 0)) tn_panic(217, 47815065747, 0, 0);
int64_t t_55 = (int64_t)t_54;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065747, t_55, v0->len);
float t_56 = ((float *)v0->p)[t_55];
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_57), 0)) tn_panic(217, 47815065747, 0, 0);
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065747, t_58, v0->len);
float t_59 = ((float *)v0->p)[t_58];
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v8, 4, &t_60), 0)) tn_panic(217, 47815065747, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065747, t_61, v0->len);
float t_62 = ((float *)v0->p)[t_61];
float t_63 = f_remainderf_bench_tour((t_59 - t_62), (6.2831855f));
v15 = (t_56 + (t_63 * v7));
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v8, 5, &t_64), 0)) tn_panic(217, 47815065748, 0, 0);
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065748, t_65, v0->len);
float t_66 = ((float *)v0->p)[t_65];
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(v9, 5, &t_67), 0)) tn_panic(217, 47815065748, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065748, t_68, v0->len);
float t_69 = ((float *)v0->p)[t_68];
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v8, 5, &t_70), 0)) tn_panic(217, 47815065748, 0, 0);
int64_t t_71 = (int64_t)t_70;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065748, t_71, v0->len);
float t_72 = ((float *)v0->p)[t_71];
v16 = (t_66 + ((t_69 - t_72) * v7));
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(v8, 6, &t_73), 0)) tn_panic(217, 47815065749, 0, 0);
int64_t t_74 = (int64_t)t_73;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065749, t_74, v0->len);
float t_75 = ((float *)v0->p)[t_74];
int32_t t_76; if (__builtin_expect(__builtin_add_overflow(v9, 6, &t_76), 0)) tn_panic(217, 47815065749, 0, 0);
int64_t t_77 = (int64_t)t_76;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065749, t_77, v0->len);
float t_78 = ((float *)v0->p)[t_77];
int32_t t_79; if (__builtin_expect(__builtin_add_overflow(v8, 6, &t_79), 0)) tn_panic(217, 47815065749, 0, 0);
int64_t t_80 = (int64_t)t_79;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065749, t_80, v0->len);
float t_81 = ((float *)v0->p)[t_80];
v17 = (t_75 + ((t_78 - t_81) * v7));
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(v8, 3, &t_82), 0)) tn_panic(217, 47815065750, 0, 0);
int64_t t_83 = (int64_t)t_82;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065750, t_83, v0->len);
float t_84 = ((float *)v0->p)[t_83];
int32_t t_85; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_85), 0)) tn_panic(217, 47815065750, 0, 0);
int64_t t_86 = (int64_t)t_85;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065750, t_86, v0->len);
float t_87 = ((float *)v0->p)[t_86];
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(v8, 3, &t_88), 0)) tn_panic(217, 47815065750, 0, 0);
int64_t t_89 = (int64_t)t_88;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v0->len, 0)) tn_panic(1, 47815065750, t_89, v0->len);
float t_90 = ((float *)v0->p)[t_89];
v18 = (t_84 + ((t_87 - t_90) * v7));
S_vec3 t_91 = f__arm_bench_tour(v15, v16, v18);
S_vec3 t_92 = f_shader_sub_vec3_vec3(v14, t_91);
S_bench_tour_TourPlace t_93 = ((S_bench_tour_TourPlace){ .f0 = t_92, .f1 = v18, .f2 = v15, .f3 = v16, .f4 = v17, .f5 = v6 });
tn_release(mark); tn_del_out(dr_1); return t_93;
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
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5182, 52143587347);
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
tn_enum * t_21 = tn_alloc_in(&sv0, sizeof(V_93a359bc_24));
#else
tn_enum * t_21 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_24));
#endif
t_21->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_21)->f0 = t_20;
#else
((V_ea9277c9_24 *)t_21)->f0 = t_20;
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
tn_enum * t_31 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_24 *)t_31)->f0 = t_30;
#endif
return t_31;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_caa9cd69_15));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_32->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_32)->f0 = v1;
#else
((V_9cbc26ad_15 *)t_32)->f0 = v1;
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
v5 = ((V_caa9cd69_15 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_caa9cd69_15));
#else
v5 = ((V_9cbc26ad_15 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_5->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_5)->f0 = v5;
#else
((V_9cbc26ad_15 *)t_5)->f0 = v5;
#endif
t_2 = t_5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_24 *)t_4)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_24));
#else
v4 = ((V_ea9277c9_24 *)t_4)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_6)->f0 = v4;
#else
((V_ea9277c9_24 *)t_6)->f0 = v4;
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
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_24 *)t_26)->f0 = t_25;
#endif
tn_enum * t_27 = t_26;
tn_del_out(dr_12);
return t_27;
}
int64_t t_28 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_10, 0)) tn_panic(1, 52143587367, t_28, l_10);
int32_t t_29 = ((int32_t *)d_10)[t_28];
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v6, t_29, &t_30), 0)) tn_panic(217, 52143587367, 0, 0);
tn_arr * t_31 = tn_arr_slice(v3, v6, (int64_t)t_30, 8, 5182, 52143587367);
v8 = t_31;
tn_arr *x_32 = v8;
int64_t n_32 = x_32->len;
double *p_32 = x_32->p;
uint8_t t_32 = 0;
struct c_mesh_reduce_239 c_mesh_reduce_239 = { p_32, 0 };
if (tn_par(w_mesh_reduce_223, &c_mesh_reduce_239, sizeof c_mesh_reduce_239, n_32, 12, 1)) {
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
tn_enum * t_37 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_37 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_37->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_37)->f0 = t_36;
#else
((V_ea9277c9_24 *)t_37)->f0 = t_36;
#endif
tn_enum * t_38 = t_37;
tn_del_out(dr_12);
return t_38;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_39 = tn_alloc(sizeof(V_caa9cd69_15));
#else
tn_enum * t_39 = tn_alloc(sizeof(V_9cbc26ad_15));
#endif
t_39->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_15 *)t_39)->f0 = v8;
#else
((V_9cbc26ad_15 *)t_39)->f0 = v8;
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
tn_enum * t_53 = tn_alloc(sizeof(V_93a359bc_24));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_ea9277c9_24));
#endif
t_53->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_24 *)t_53)->f0 = t_52;
#else
((V_ea9277c9_24 *)t_53)->f0 = t_52;
#endif
return t_53;
}
static inline S_json_Reader * f_reader_json(tn_str * v0) {
int32_t t_1 = v0->len;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_arr * t_5 = tn_del_arr_new(0, 1, 8, 5182, 27581743132);
((double *)t_5->p)[0] = (0.0);
tn_arr * t_6 = tn_del_arr_new(0, 1, 8, 5181, 27581743132);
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
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_50 *)t_6)->f0 = t_5;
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
static inline int32_t f_place_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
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
tn_arr * t_21 = tn_del_arr_new(0, 2, 8, 5181, 122641449197);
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
static inline uint8_t f__colour_gi_bounce(S_vec3 v0) {
uint8_t t_1 = f_finite3_gi_lattice(v0);
uint8_t t_2 = t_1;
if (t_2) {
float t_3 = v0.f0;
t_2 = (t_3 >= (0.0f));
}
uint8_t t_4 = t_2;
if (t_4) {
float t_5 = v0.f1;
t_4 = (t_5 >= (0.0f));
}
uint8_t t_6 = t_4;
if (t_6) {
float t_7 = v0.f2;
t_6 = (t_7 >= (0.0f));
}
uint8_t t_8 = t_6;
if (t_8) {
float t_9 = v0.f0;
t_8 = (t_9 <= (10000.0f));
}
uint8_t t_10 = t_8;
if (t_10) {
float t_11 = v0.f1;
t_10 = (t_11 <= (10000.0f));
}
uint8_t t_12 = t_10;
if (t_12) {
float t_13 = v0.f2;
t_12 = (t_13 <= (10000.0f));
}
return t_12;
}
static inline uint8_t f__power_gi_bounce(float v0) {
uint8_t t_1 = f_finite_gi_lattice(v0);
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v0 >= (0.0f));
}
uint8_t t_3 = t_2;
if (t_3) {
t_3 = (v0 <= (10000.0f));
}
return t_3;
}
static inline uint8_t f_good_sky_gi_bounce(S_gi_bounce_GiSky v0) {
S_vec3 t_1 = v0.f1;
uint8_t t_2 = f__colour_gi_bounce(t_1);
uint8_t t_3 = t_2;
if (t_3) {
S_vec3 t_4 = v0.f2;
uint8_t t_5 = f__colour_gi_bounce(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f3;
uint8_t t_8 = f__power_gi_bounce(t_7);
t_6 = t_8;
}
uint8_t t_9 = t_6;
if (t_9) {
float t_10 = v0.f4;
uint8_t t_11 = f__power_gi_bounce(t_10);
t_9 = t_11;
}
uint8_t t_12 = t_9;
if (t_12) {
S_vec3 t_13 = v0.f0;
uint8_t t_14 = f_finite3_gi_lattice(t_13);
t_12 = t_14;
}
uint8_t t_15 = t_12;
if (t_15) {
S_vec3 t_16 = v0.f0;
uint8_t t_17 = f__unit_gi_bounce(t_16);
t_15 = t_17;
}
return t_15;
}
static inline uint8_t f__unit_gi_bounce(S_vec3 v0) {
float t_1 = f_shader_fn_dot_vec3_vec3(v0, v0);
float t_2 = (t_1 - (1.0f));
float t_3 = fabsf(t_2);
return (t_3 < (0.002f));
}
static inline uint8_t f_finite_gi_lattice(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f_finite3_gi_lattice(S_vec3 v0) {
float t_1 = v0.f0;
uint8_t t_2 = f_finite_gi_lattice(t_1);
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = v0.f1;
uint8_t t_5 = f_finite_gi_lattice(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
uint8_t t_8 = f_finite_gi_lattice(t_7);
t_6 = t_8;
}
return t_6;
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
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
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
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 19428016144, t_8, t_7->len);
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
if (__builtin_expect(t_18 > INT32_MAX, 0)) tn_panic(117, 19428016153, t_18, 4);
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
if (__builtin_expect(t_23 == 0, 0)) tn_panic(2, 19428016156, 0, 0);
uint64_t t_24 = (v3 % t_23);
if (__builtin_expect(t_24 > INT32_MAX, 0)) tn_panic(117, 19428016156, t_24, 4);
t_21 = ((int32_t)t_24);
break;
}
}
t_20 = (t_21 == 1);
}
t_19 = t_20;
}
if (t_19) {
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_25), 0)) tn_panic(217, 19428016156, 0, 0);
v7 = t_25;
}
} else {
if ((v8 > (0.5))) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_26), 0)) tn_panic(217, 19428016157, 0, 0);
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
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, t_4, &t_5), 0)) tn_panic(217, 19428016167, 0, 0);
tn_str * t_6 = tn_slice(((tn_str *)&s_3), 0, (int64_t)t_5, 19428016167);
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
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(v5, 1, &t_16), 0)) tn_panic(217, 19428016179, 0, 0);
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
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v1, t_1, &t_2), 0)) tn_panic(217, 19428016191, 0, 0);
tn_str * t_3 = f__gap_places(t_2);
tn_str * t_4 = tn_concat(t_3, v0);
return t_4;
}
static tn_str * f_left_places(tn_str * v0, int32_t v1) {
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v1, t_1, &t_2), 0)) tn_panic(217, 19428016192, 0, 0);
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
static inline void * f_out_core(void) { return x_fdg_json_out(); }
static inline void f_text_core(void * v0, tn_str * v1, int64_t v2) { x_fdg_json_text(v0, (const char *)v1->d, v2); }
static inline tn_str * f_take_core(void * v0) { return tn_from_cstr(x_fdg_json_take(v0)); }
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
if (__builtin_expect(tn_counts_in(v2, INT64_C(1), 0, t_13), 1)) {
for (v4 = 0; v4 < t_13; v4++) {
tn_str * t_14 = v0->f0;
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 20250099746, t_15, t_14->len);
int32_t t_16 = (uint8_t)t_14->d[t_15];
if ((t_16 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_17), 0)) tn_panic(217, 20250099750, 0, 0);
v3 = t_17;
}
}
} else {
for (v4 = 0; v4 < t_13; v4++) {
tn_str * t_18 = v0->f0;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 20250099746, t_19, t_18->len);
int32_t t_20 = (uint8_t)t_18->d[t_19];
if ((t_20 == 10)) {
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_21), 0)) tn_panic(217, 20250099747, 0, 0);
v2 = t_21;
v3 = 1;
} else {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_22), 0)) tn_panic(217, 20250099750, 0, 0);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 20250099761, t_10, t_8->len);
int32_t t_11 = (uint8_t)t_8->d[t_10];
tn_str * t_12 = tn_chr(t_11, 20250099761);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 96,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), v1, ((tn_str *)&s_7), t_12, ((tn_str *)&s_13) }, 5);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_14);
}
}
static inline uint8_t f_close_core(S_json_Reader * v0) {
int32_t t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 20250099766, 0, 0);
v0->f1 = t_2;
int32_t t_3 = v0->f4;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 20250099767, 0, 0);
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
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 20250099778, t_4, 4);
v6 = ((int32_t)t_4);
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 20250099779, t_5, v3->len);
tn_str * t_6 = ((tn_str * *)v3->p)[t_5];
v7 = t_6;
int32_t t_7 = v7->len;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_8), 0)) tn_panic(217, 20250099780, 0, 0);
uint8_t t_9 = (t_7 == t_8);
if (t_9) {
int32_t t_10 = v7->len;
uint8_t t_11 = f_same_core(v4, v5, ((int64_t)((int64_t)v1)), ((int64_t)(((int64_t)v2) - ((int64_t)v1))), v7, ((int64_t)((int64_t)t_10)));
t_9 = t_11;
}
if (t_9) {
return v7;
}
tn_str * t_12 = tn_slice(v4, v1, (int64_t)v2, 20250099781);
v8 = t_12;
int32_t t_13 = v7->len;
if ((t_13 == 0)) {
int64_t t_14 = (int64_t)v6;
tn_str * t_15 = tn_keep_ks(v8, ks);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 20250099782, t_14, v3->len);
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
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_1), 0)) tn_panic(217, 20250099787, 0, 0);
if ((t_1 > v2)) {
return (-1);
}
v3 = 0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_2), 0)) tn_panic(217, 20250099789, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
{
for (v4 = v1; v4 < t_3; v4++) {
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 20250099790, t_5, l_4);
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
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v3, 16, &t_10), 0)) tn_panic(217, 20250099800, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v6, &t_11), 0)) tn_panic(217, 20250099800, 0, 0);
v3 = t_11;
}

}

return v3;
}
static inline S_vec3 f_shader_swz_vec4_xyz(S_vec4 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = t_1, .f1 = t_2, .f2 = t_3 });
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
static inline S_vec3 f_shader_new_vec3_float(float v0) {
return ((S_vec3){ .f0 = v0, .f1 = v0, .f2 = v0 });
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
static inline float f_shader_fn_tan_float(float v0) { return x_tanf(v0); }
static inline float f_shader_fn_sin_float(float v0) { return x_sinf(v0); }
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return (((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6));
}
static inline float f_shader_fn_exp_float(float v0) { return x_expf(v0); }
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
static inline float f_shader_fn_cos_float(float v0) { return x_cosf(v0); }
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
static void f_quoted_lambda(void * v0, S_game_data__Out * v1) {
tn_str * t_1 = *(tn_str * *)((char *)v0 + 8);
f__quote_all(v1, t_1);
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
typedef struct TourPlace { vec3 target; float distance; float yaw; float pitch; float view; int32_t shot; } TourPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TourPlace) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(TourPlace) == 4);
FL_STATIC_ASSERT(offsetof(TourPlace, target) == 0);
FL_STATIC_ASSERT(offsetof(TourPlace, distance) == 12);
FL_STATIC_ASSERT(offsetof(TourPlace, yaw) == 16);
FL_STATIC_ASSERT(offsetof(TourPlace, pitch) == 20);
FL_STATIC_ASSERT(offsetof(TourPlace, view) == 24);
FL_STATIC_ASSERT(offsetof(TourPlace, shot) == 28);
typedef struct BodyWay { float stride; float bob; float run_bob; float sway; float roll; float jolt; float breath; float tremor; float lag; float dip; float lean; float speed; } BodyWay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BodyWay) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BodyWay) == 4);
FL_STATIC_ASSERT(offsetof(BodyWay, stride) == 0);
FL_STATIC_ASSERT(offsetof(BodyWay, bob) == 4);
FL_STATIC_ASSERT(offsetof(BodyWay, run_bob) == 8);
FL_STATIC_ASSERT(offsetof(BodyWay, sway) == 12);
FL_STATIC_ASSERT(offsetof(BodyWay, roll) == 16);
FL_STATIC_ASSERT(offsetof(BodyWay, jolt) == 20);
FL_STATIC_ASSERT(offsetof(BodyWay, breath) == 24);
FL_STATIC_ASSERT(offsetof(BodyWay, tremor) == 28);
FL_STATIC_ASSERT(offsetof(BodyWay, lag) == 32);
FL_STATIC_ASSERT(offsetof(BodyWay, dip) == 36);
FL_STATIC_ASSERT(offsetof(BodyWay, lean) == 40);
FL_STATIC_ASSERT(offsetof(BodyWay, speed) == 44);
typedef struct BodyState { double time; float yaw; float pitch; float phase; float speed; float strafe; float turning; float land; float land_speed; float falling; bool seeded; bool grounded; } BodyState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BodyState) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BodyState) == 8);
FL_STATIC_ASSERT(offsetof(BodyState, time) == 0);
FL_STATIC_ASSERT(offsetof(BodyState, yaw) == 8);
FL_STATIC_ASSERT(offsetof(BodyState, pitch) == 12);
FL_STATIC_ASSERT(offsetof(BodyState, phase) == 16);
FL_STATIC_ASSERT(offsetof(BodyState, speed) == 20);
FL_STATIC_ASSERT(offsetof(BodyState, strafe) == 24);
FL_STATIC_ASSERT(offsetof(BodyState, turning) == 28);
FL_STATIC_ASSERT(offsetof(BodyState, land) == 32);
FL_STATIC_ASSERT(offsetof(BodyState, land_speed) == 36);
FL_STATIC_ASSERT(offsetof(BodyState, falling) == 40);
FL_STATIC_ASSERT(offsetof(BodyState, seeded) == 44);
FL_STATIC_ASSERT(offsetof(BodyState, grounded) == 45);
typedef struct BodyStep { BodyState state; vec3 place; vec4 turn; } BodyStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BodyStep) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(BodyStep) == 8);
FL_STATIC_ASSERT(offsetof(BodyStep, state) == 0);
FL_STATIC_ASSERT(offsetof(BodyStep, place) == 48);
FL_STATIC_ASSERT(offsetof(BodyStep, turn) == 60);
typedef struct WornMove { double dt; vec3 eye; vec3 velocity; float yaw; float pitch; float side; bool grounded; bool flying; } WornMove; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WornMove) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(WornMove) == 8);
FL_STATIC_ASSERT(offsetof(WornMove, dt) == 0);
FL_STATIC_ASSERT(offsetof(WornMove, eye) == 8);
FL_STATIC_ASSERT(offsetof(WornMove, velocity) == 20);
FL_STATIC_ASSERT(offsetof(WornMove, yaw) == 32);
FL_STATIC_ASSERT(offsetof(WornMove, pitch) == 36);
FL_STATIC_ASSERT(offsetof(WornMove, side) == 40);
FL_STATIC_ASSERT(offsetof(WornMove, grounded) == 44);
FL_STATIC_ASSERT(offsetof(WornMove, flying) == 45);
typedef struct SunView { vec3 eye; vec3 target; float view; float aspect; } SunView; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SunView) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(SunView) == 4);
FL_STATIC_ASSERT(offsetof(SunView, eye) == 0);
FL_STATIC_ASSERT(offsetof(SunView, target) == 12);
FL_STATIC_ASSERT(offsetof(SunView, view) == 24);
FL_STATIC_ASSERT(offsetof(SunView, aspect) == 28);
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
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_vec3_vec3__vec4
#define FL_TYPE_fl_fn_vec3_vec3__vec4
typedef struct { vec4 (*fn)(void *ctx, vec3, vec3); void *ctx; } fl_fn_vec3_vec3__vec4;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_vec3_vec3__vec4) == FL_ALIGNOF(void *));
#endif
const char *nemi_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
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
TourPlace nemi_fdg_bench_tour_sample(fl_arr_f32 cameras, fl_arr_f64 seconds, double all, bool on, double time);
int32_t nemi_fdg_bench_body_wanted(fl_str text, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_bench_body_load(fl_str text, BodyWay was, float walk, BodyWay *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
BodyStep nemi_fdg_bench_body_step(BodyState was, BodyWay w, WornMove m);
float nemi_fdg_bench_fly_faster(float speed, float steps);
float nemi_fdg_bench_fly_first(float distance);
float nemi_fdg_bench_fly_nearest(float near, float speed);
vec3 nemi_fdg_bench_fly_step(vec3 eye, vec3 ahead, vec3 keys, float speed, bool fast, bool fine, double dt);
float nemi_fdg_bench_fly_above(float y, float top, float distance, float clearance, float near);
bool nemi_fdg_bench_switch_fade(fl_arr_f32 levels, fl_arr_bool on, float seconds, double dt);
bool nemi_fdg_bench_switch_means(fl_str id, fl_str path, fl_str ref);
static inline vec3 fl_out_vec3(S_vec3 v) { vec3 r; memcpy(&r, &v, sizeof r); return r; }
static inline S_vec3 fl_in_vec3(vec3 v) { S_vec3 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec3) == sizeof(S_vec3));
static inline S_vec4 fl_in_vec4(vec4 v) { S_vec4 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec4) == sizeof(S_vec4));
static inline TourPlace fl_out_TourPlace(S_bench_tour_TourPlace v) { TourPlace r; memcpy(&r, &v, sizeof r); return r; }
static inline BodyWay fl_out_BodyWay(S_bench_body_BodyWay v) { BodyWay r; memcpy(&r, &v, sizeof r); return r; }
static inline S_bench_body_BodyWay fl_in_BodyWay(BodyWay v) { S_bench_body_BodyWay r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BodyWay) == sizeof(S_bench_body_BodyWay));
static inline S_bench_body_BodyState fl_in_BodyState(BodyState v) { S_bench_body_BodyState r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(BodyState) == sizeof(S_bench_body_BodyState));
static inline BodyStep fl_out_BodyStep(S_bench_body_BodyStep v) { BodyStep r; memcpy(&r, &v, sizeof r); return r; }
static inline S_bench_body_WornMove fl_in_WornMove(WornMove v) { S_bench_body_WornMove r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(WornMove) == sizeof(S_bench_body_WornMove));
static inline S_bench_sun_SunView fl_in_SunView(SunView v) { S_bench_sun_SunView r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SunView) == sizeof(S_bench_sun_SunView));
static void fl_tramp_92103f32(void *self, tn_str * b0) {
	((void (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
}
static S_vec4 fl_tramp_faf8ff72(void *self, S_vec3 b0, S_vec3 b1) {
	vec4 r = ((vec4 (*)(void *, vec3, vec3))((void **)self)[1])(((void **)self)[2], fl_out_vec3(b0), fl_out_vec3(b1));
	return fl_in_vec4(r);
}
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
	if (TN_LIKELY(tn_lib_ready && tn_lib_brief(fl_a0.ptr, fl_a0.len))) {
		tn_lib_text s0;
		tn_lib_fill(&s0, fl_a0.ptr, fl_a0.len);
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_bench_pose_name((tn_str *)&s0);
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
	{
		tn_lib_ok(); // a short call
		uint64_t x = f_bench_hash_start();
		return (uint64_t)(x);
	}
}
__attribute__((visibility("default"))) uint64_t nemi_fdg_bench_hash_end(uint64_t fl_a0, uint64_t fl_a1) {
	{
		tn_lib_ok(); // a short call
		uint64_t x = f_bench_hash_end((uint64_t)(fl_a0), (uint64_t)(fl_a1));
		return (uint64_t)(x);
	}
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
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_str){ tn_lib_cstr(((V_93a359bc_21 *)x)->f0), (((V_93a359bc_21 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_22 *)x)->f0)->d, (((V_93a359bc_22 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_str){ tn_lib_cstr(((V_ea9277c9_21 *)x)->f0), (((V_ea9277c9_21 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_22 *)x)->f0)->d, (((V_ea9277c9_22 *)x)->f0)->len, -1); r = 1; }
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
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_day(fl_str fl_a0, fl_arr_f32 fl_a1, fl_fn_str__void fl_a2, fl_arr_f32 *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		void * q2 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a2).fn, (fl_a2).ctx);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(float));
		int32_t r;
		tn_enum * x = f_bench_day_load(q0, q1, q2);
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
__attribute__((visibility("default"))) void nemi_fdg_bench_day_mixed(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, float fl_a2, fl_arr_f32 fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_bench_day_mixed(&s0, &s1, (float)(fl_a2), &s3);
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
		float q2 = (float)(fl_a2);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		f_bench_day_mixed(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_tour(fl_str fl_a0, fl_arr_f64 *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t r;
		tn_enum * x = f_bench_tour_load(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_bench_tour_joins(fl_arr_f32 fl_a0, bool fl_a1, int32_t fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_bench_tour_joins(&s0, (uint8_t)((fl_a1) != 0), (int32_t)(fl_a2));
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
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int32_t q2 = (int32_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(float));
		uint8_t x = f_bench_tour_joins(q0, q1, q2);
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
__attribute__((visibility("default"))) TourPlace nemi_fdg_bench_tour_sample(fl_arr_f32 fl_a0, fl_arr_f64 fl_a1, double fl_a2, bool fl_a3, double fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q2 = (double)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		double q4 = (double)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		S_bench_tour_TourPlace x = f_bench_tour_sample(q0, q1, q2, q3, q4);
		tn_lib_ok();
		TourPlace r = fl_out_TourPlace(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	TourPlace r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_body_wanted(fl_str fl_a0, bool *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t r;
		tn_enum * x = f_bench_body_wanted(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_body_load(fl_str fl_a0, BodyWay fl_a1, float fl_a2, BodyWay *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		S_bench_body_BodyWay q1 = fl_in_BodyWay(fl_a1);
		float q2 = (float)(fl_a2);
		int32_t r;
		tn_enum * x = f_bench_body_load(q0, q1, q2);
		tn_lib_ok();
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = fl_out_BodyWay(((V_5fe46d81 *)x)->f0); r = 0; }
#if __SIZEOF_POINTER__ == 8
		else { tn_lib_fail((((V_93a359bc_26 *)x)->f0)->d, (((V_93a359bc_26 *)x)->f0)->len, -1); r = 1; }
#else
		else { tn_lib_fail((((V_ea9277c9_26 *)x)->f0)->d, (((V_ea9277c9_26 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) BodyStep nemi_fdg_bench_body_step(BodyState fl_a0, BodyWay fl_a1, WornMove fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_bench_body_BodyState q0 = fl_in_BodyState(fl_a0);
		S_bench_body_BodyWay q1 = fl_in_BodyWay(fl_a1);
		S_bench_body_WornMove q2 = fl_in_WornMove(fl_a2);
		S_bench_body_BodyStep * x = f_bench_body_step(q0, q1, q2);
		tn_lib_ok();
		BodyStep r = fl_out_BodyStep(*(x));
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	BodyStep r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_fdg_bench_fly_faster(float fl_a0, float fl_a1) {
	{
		tn_lib_ok(); // a short call
		float x = f_bench_fly_faster((float)(fl_a0), (float)(fl_a1));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) float nemi_fdg_bench_fly_first(float fl_a0) {
	{
		tn_lib_ok(); // a short call
		float x = f_bench_fly_first((float)(fl_a0));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) float nemi_fdg_bench_fly_nearest(float fl_a0, float fl_a1) {
	{
		tn_lib_ok(); // a short call
		float x = f_bench_fly_nearest((float)(fl_a0), (float)(fl_a1));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) vec3 nemi_fdg_bench_fly_step(vec3 fl_a0, vec3 fl_a1, vec3 fl_a2, float fl_a3, bool fl_a4, bool fl_a5, double fl_a6) {
	{
		tn_lib_ok(); // a short call
		S_vec3 x = f_bench_fly_step(fl_in_vec3(fl_a0), fl_in_vec3(fl_a1), fl_in_vec3(fl_a2), (float)(fl_a3), (uint8_t)((fl_a4) != 0), (uint8_t)((fl_a5) != 0), (double)(fl_a6));
		return fl_out_vec3(x);
	}
}
__attribute__((visibility("default"))) float nemi_fdg_bench_fly_above(float fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4) {
	{
		tn_lib_ok(); // a short call
		float x = f_bench_fly_above((float)(fl_a0), (float)(fl_a1), (float)(fl_a2), (float)(fl_a3), (float)(fl_a4));
		return (float)(x);
	}
}
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_sun(SunView fl_a0, fl_str fl_a1, fl_fn_vec3_vec3__vec4 fl_a2, fl_str *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_bench_sun_SunView q0 = fl_in_SunView(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		void * q2 = tn_lib_closure((void *)fl_tramp_faf8ff72, (void *)(fl_a2).fn, (fl_a2).ctx);
		int32_t r;
		tn_enum * x = f_bench_sun_study(q0, q1, q2);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_str){ tn_lib_cstr(((V_93a359bc_21 *)x)->f0), (((V_93a359bc_21 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_22 *)x)->f0)->d, (((V_93a359bc_22 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_str){ tn_lib_cstr(((V_ea9277c9_21 *)x)->f0), (((V_ea9277c9_21 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_22 *)x)->f0)->d, (((V_ea9277c9_22 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_switches(fl_str fl_a0, fl_str fl_a1, int32_t fl_a2, int32_t fl_a3, float fl_a4, float fl_a5, fl_fn_str__void fl_a6, fl_fn_str__void fl_a7, fl_arr_f64 *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		void * q6 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a7).fn, (fl_a7).ctx);
		int32_t r;
		tn_enum * x = f_bench_switches_load(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_bench_switch_pick(fl_arr_f32 fl_a0, vec3 fl_a1, vec3 fl_a2, float fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_bench_switch_pick(&s0, fl_in_vec3(fl_a1), fl_in_vec3(fl_a2), (float)(fl_a3));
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
		S_vec3 q1 = fl_in_vec3(fl_a1);
		S_vec3 q2 = fl_in_vec3(fl_a2);
		float q3 = (float)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(float));
		int32_t x = f_bench_switch_pick(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_bench_switch_fade(fl_arr_f32 fl_a0, fl_arr_bool fl_a1, float fl_a2, double fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_bench_switch_fade(&s0, &s1, (float)(fl_a2), (double)(fl_a3));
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
		float q2 = (float)(fl_a2);
		double q3 = (double)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(bool));
		uint8_t x = f_bench_switch_fade(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_bench_switch_means(fl_str fl_a0, fl_str fl_a1, fl_str fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		uint8_t x = f_bench_switch_means(q0, q1, q2);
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
