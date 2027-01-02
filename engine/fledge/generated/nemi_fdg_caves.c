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
typedef struct S_caves_CaveScene S_caves_CaveScene;
typedef struct S_real_Fix S_real_Fix;
typedef struct S_real_Float S_real_Float;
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
typedef struct S_cube_sphere__Point S_cube_sphere__Point;
typedef struct S_cave_field_CaveForm S_cave_field_CaveForm;
typedef struct S_cave_field_CavePoint S_cave_field_CavePoint;
typedef struct S_cave_field_CaveShaft S_cave_field_CaveShaft;
typedef struct S_cave_field_CaveBall S_cave_field_CaveBall;
typedef struct S_cave_field__Tube S_cave_field__Tube;
typedef struct S_cave_field_Caves S_cave_field_Caves;
typedef struct S_cave_index__Reach S_cave_index__Reach;
typedef struct S_cave_index_Probe S_cave_index_Probe;
typedef struct S_cave_index_CaveBody S_cave_index_CaveBody;
typedef struct S_cave_plan_CaveFar S_cave_plan_CaveFar;
typedef struct S_cave_plan_CaveSlot S_cave_plan_CaveSlot;
typedef struct S_cave_plan_CaveStream S_cave_plan_CaveStream;
typedef struct S_cave_plan_CaveBox S_cave_plan_CaveBox;
typedef struct S_cave_plan_CaveDirty S_cave_plan_CaveDirty;
typedef struct S_cave_plan_CaveGroup S_cave_plan_CaveGroup;
typedef struct S_cave_plan_CaveLent S_cave_plan_CaveLent;
typedef struct S_cave_plan_CaveShown S_cave_plan_CaveShown;
typedef struct S_cave_plan_CaveFace S_cave_plan_CaveFace;
typedef struct S_cave_plan_CaveRepair S_cave_plan_CaveRepair;
typedef struct S_cave_plan_CaveEdit S_cave_plan_CaveEdit;
typedef struct S_cave_planet_CaveWish S_cave_planet_CaveWish;
typedef struct S_cave_planet_CaveLeaf S_cave_planet_CaveLeaf;
typedef struct S_cave_show_CaveLoad S_cave_show_CaveLoad;
typedef struct S_cave_show_CaveLoadLimits S_cave_show_CaveLoadLimits;
typedef struct S_cave_show_CavePace S_cave_show_CavePace;
typedef struct S_cave_show_CaveDrawn S_cave_show_CaveDrawn;
typedef struct S_cave_walk_CaveWalker S_cave_walk_CaveWalker;
typedef struct S_cave_walk_Walk S_cave_walk_Walk;
typedef struct S_cave_walk_CaveCells S_cave_walk_CaveCells;
typedef struct S_vec3 S_vec3;
typedef struct S_0globals S_0globals;
typedef struct S_space2_Three__d9eed77c S_space2_Three__d9eed77c;
typedef struct S_space2_Three__4a8d00ed S_space2_Three__4a8d00ed;
typedef struct { int32_t tag; } tn_enum;
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
struct S_cave_field_CaveForm { uint64_t f0; int64_t f1; int64_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_field_CaveForm) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveForm, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveForm, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveForm, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveForm, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveForm, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveForm, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveForm, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveForm, f7) == 40, "layout");
_Static_assert(sizeof(struct S_cave_field_CaveForm) == 48, "layout");
#endif
struct S_cave_walk_CaveWalker { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; uint32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_walk_CaveWalker) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveWalker, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveWalker, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveWalker, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveWalker, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveWalker, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveWalker, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveWalker, f6) == 24, "layout");
_Static_assert(sizeof(struct S_cave_walk_CaveWalker) == 28, "layout");
#endif
struct S_caves_CaveScene { S_cave_field_CaveForm f0; S_cave_walk_CaveWalker f1; int32_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_caves_CaveScene) + 7) / 8 == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_caves_CaveScene, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_caves_CaveScene, f1) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_caves_CaveScene, f2) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_caves_CaveScene, f3) == 80, "layout");
_Static_assert(sizeof(struct S_caves_CaveScene) == 88, "layout");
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
struct S_cube_sphere__Point { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cube_sphere__Point) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_cube_sphere__Point, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cube_sphere__Point, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cube_sphere__Point, f2) == 8, "layout");
_Static_assert(sizeof(struct S_cube_sphere__Point) == 12, "layout");
#endif
struct S_cave_field_CavePoint { int64_t f0; int64_t f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_field_CavePoint) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CavePoint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CavePoint, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CavePoint, f2) == 16, "layout");
_Static_assert(sizeof(struct S_cave_field_CavePoint) == 24, "layout");
#endif
struct S_cave_field_CaveShaft { uint64_t f0; int64_t f1; int64_t f2; int64_t f3; int64_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_field_CaveShaft) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveShaft, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveShaft, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveShaft, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveShaft, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveShaft, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveShaft, f5) == 40, "layout");
_Static_assert(sizeof(struct S_cave_field_CaveShaft) == 48, "layout");
#endif
struct S_cave_field_CaveBall { uint64_t f0; int64_t f1; int64_t f2; int64_t f3; int32_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_field_CaveBall) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveBall, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveBall, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveBall, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveBall, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveBall, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_CaveBall, f5) == 36, "layout");
_Static_assert(sizeof(struct S_cave_field_CaveBall) == 40, "layout");
#endif
struct S_cave_field__Tube { int64_t f0; int64_t f1; int64_t f2; int64_t f3; int64_t f4; int64_t f5; int64_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_field__Tube) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field__Tube, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field__Tube, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field__Tube, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field__Tube, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field__Tube, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field__Tube, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field__Tube, f6) == 48, "layout");
_Static_assert(sizeof(struct S_cave_field__Tube) == 56, "layout");
#endif
struct S_cave_index__Reach { int64_t f1; int64_t f2; int64_t f3; int64_t f4; int64_t f5; int64_t f6; int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_index__Reach) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index__Reach, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index__Reach, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index__Reach, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index__Reach, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index__Reach, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index__Reach, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index__Reach, f0) == 48, "layout");
_Static_assert(sizeof(struct S_cave_index__Reach) == 56, "layout");
#endif
struct S_cave_index_CaveBody { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_index_CaveBody) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_CaveBody, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_CaveBody, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_CaveBody, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_CaveBody, f3) == 12, "layout");
_Static_assert(sizeof(struct S_cave_index_CaveBody) == 16, "layout");
#endif
struct S_cave_plan_CaveFar { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveFar) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFar, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFar, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFar, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFar, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFar, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFar, f5) == 20, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveFar) == 24, "layout");
#endif
struct S_cave_plan_CaveSlot { S_cave_field_CavePoint f0; uint64_t f1; uint64_t f2; int32_t f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveSlot) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveSlot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveSlot, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveSlot, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveSlot, f3) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveSlot, f4) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveSlot, f5) == 48, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveSlot) == 56, "layout");
#endif
struct S_cave_plan_CaveStream { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveStream) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveStream, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveStream, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveStream, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveStream, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveStream, f4) == 16, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveStream) == 20, "layout");
#endif
struct S_cave_plan_CaveBox { S_cave_field_CavePoint f0; S_cave_field_CavePoint f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveBox) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveBox, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveBox, f1) == 24, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveBox) == 48, "layout");
#endif
struct S_cave_plan_CaveDirty { S_cave_field_CavePoint f0; uint64_t f1; uint64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveDirty) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveDirty, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveDirty, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveDirty, f2) == 32, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveDirty) == 40, "layout");
#endif
struct S_cave_plan_CaveGroup { S_cave_field_CavePoint f0; uint64_t f1; uint64_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveGroup) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveGroup, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveGroup, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveGroup, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveGroup, f3) == 40, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveGroup) == 48, "layout");
#endif
struct S_cave_plan_CaveLent { uint32_t f0; uint32_t f1; uint64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveLent) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveLent, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveLent, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveLent, f2) == 8, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveLent) == 16, "layout");
#endif
struct S_cave_plan_CaveShown { S_cave_field_CavePoint f0; uint64_t f1; uint64_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveShown) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveShown, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveShown, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveShown, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveShown, f3) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveShown, f4) == 44, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveShown) == 48, "layout");
#endif
struct S_cave_plan_CaveFace { S_cave_field_CavePoint f0; int32_t f1; int32_t f2; uint64_t f3; uint64_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveFace) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFace, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFace, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFace, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFace, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFace, f4) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFace, f5) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveFace, f6) == 52, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveFace) == 56, "layout");
#endif
struct S_cave_plan_CaveRepair { S_cave_field_CavePoint f0; int32_t f1; int32_t f2; uint64_t f3; uint64_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveRepair) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveRepair, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveRepair, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveRepair, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveRepair, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveRepair, f4) == 40, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveRepair) == 48, "layout");
#endif
struct S_cave_plan_CaveEdit { int32_t f0; S_cave_field_CaveBall f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_plan_CaveEdit) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveEdit, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_plan_CaveEdit, f1) == 8, "layout");
_Static_assert(sizeof(struct S_cave_plan_CaveEdit) == 48, "layout");
#endif
struct S_cave_planet_CaveWish { uint64_t f0; double f1; int32_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_planet_CaveWish) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_planet_CaveWish, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_planet_CaveWish, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_planet_CaveWish, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_planet_CaveWish, f3) == 20, "layout");
_Static_assert(sizeof(struct S_cave_planet_CaveWish) == 24, "layout");
#endif
struct S_cave_planet_CaveLeaf { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_planet_CaveLeaf) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_planet_CaveLeaf, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_planet_CaveLeaf, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_planet_CaveLeaf, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_planet_CaveLeaf, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_planet_CaveLeaf, f4) == 16, "layout");
_Static_assert(sizeof(struct S_cave_planet_CaveLeaf) == 20, "layout");
#endif
struct S_cave_show_CaveLoad { uint64_t f0; uint64_t f1; uint32_t f2; uint64_t f3; uint64_t f4; uint64_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_show_CaveLoad) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoad, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoad, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoad, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoad, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoad, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoad, f5) == 40, "layout");
_Static_assert(sizeof(struct S_cave_show_CaveLoad) == 48, "layout");
#endif
struct S_cave_show_CaveLoadLimits { uint64_t f0; uint32_t f1; uint32_t f2; uint64_t f3; uint32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_show_CaveLoadLimits) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoadLimits, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoadLimits, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoadLimits, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoadLimits, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveLoadLimits, f4) == 24, "layout");
_Static_assert(sizeof(struct S_cave_show_CaveLoadLimits) == 32, "layout");
#endif
struct S_cave_show_CavePace { uint64_t f0; uint64_t f1; uint64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint64_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_show_CavePace) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CavePace, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CavePace, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CavePace, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CavePace, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CavePace, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CavePace, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CavePace, f6) == 48, "layout");
_Static_assert(sizeof(struct S_cave_show_CavePace) == 56, "layout");
#endif
struct S_cave_show_CaveDrawn { S_cave_field_CavePoint f0; uint64_t f1; uint64_t f2; uint64_t f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_show_CaveDrawn) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveDrawn, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveDrawn, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveDrawn, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveDrawn, f3) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveDrawn, f4) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveDrawn, f5) == 49, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveDrawn, f6) == 50, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveDrawn, f7) == 51, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_show_CaveDrawn, f8) == 52, "layout");
_Static_assert(sizeof(struct S_cave_show_CaveDrawn) == 56, "layout");
#endif
struct S_cave_walk_CaveCells { int64_t f0; int64_t f1; int64_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_walk_CaveCells) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveCells, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveCells, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveCells, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveCells, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveCells, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveCells, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_CaveCells, f6) == 36, "layout");
_Static_assert(sizeof(struct S_cave_walk_CaveCells) == 40, "layout");
#endif
struct S_space2_Three__d9eed77c { S_real_Fix f0; S_real_Fix f1; S_real_Fix f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_space2_Three__d9eed77c) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_space2_Three__d9eed77c, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_space2_Three__d9eed77c, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_space2_Three__d9eed77c, f2) == 16, "layout");
_Static_assert(sizeof(struct S_space2_Three__d9eed77c) == 24, "layout");
#endif
struct S_space2_Three__4a8d00ed { S_real_Float f0; S_real_Float f1; S_real_Float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_space2_Three__4a8d00ed) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_space2_Three__4a8d00ed, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_space2_Three__4a8d00ed, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_space2_Three__4a8d00ed, f2) == 16, "layout");
_Static_assert(sizeof(struct S_space2_Three__4a8d00ed) == 24, "layout");
#endif
struct S_cave_field_Caves { S_cave_field_CaveForm f0; int64_t f1; int64_t f2; int64_t f3; int64_t f4; int64_t f5; int64_t f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_cave_field_Caves) + 7) / 8 == 19, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f1) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f2) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f3) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f4) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f5) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f6) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f7) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f8) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f9) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f10) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f11) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f12) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_field_Caves, f13) == 144, "layout");
struct S_cave_index_Probe { S_cave_field_CaveForm f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; int64_t f4; int64_t f5; int64_t f6; tn_enum * f8; int32_t f7; };
_Static_assert((sizeof(struct S_cave_index_Probe) + 7) / 8 == 14, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_Probe, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_Probe, f1) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_Probe, f2) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_Probe, f3) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_Probe, f4) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_Probe, f5) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_Probe, f6) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_Probe, f8) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_index_Probe, f7) == 104, "layout");
struct S_cave_walk_Walk { S_cave_index_Probe * f0; void * f3; tn_arr * f5; S_cave_walk_CaveWalker f1; int32_t f2; uint8_t f4; };
_Static_assert((sizeof(struct S_cave_walk_Walk) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_Walk, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_Walk, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_Walk, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_Walk, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_Walk, f2) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_cave_walk_Walk, f4) == 56, "layout");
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
typedef struct { int32_t tag; S_cave_field_Caves * f0; } V_3ea962c4;
_Static_assert((sizeof(V_3ea962c4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_3ea962c4, f0) == 8, "layout");
#else
struct S_cave_index_Probe { S_cave_field_CaveForm f0; int64_t f4; int64_t f5; int64_t f6; tn_arr * f1; tn_arr * f2; tn_arr * f3; int32_t f7; tn_enum * f8; };
struct S_cave_walk_Walk { S_cave_index_Probe * f0; S_cave_walk_CaveWalker f1; int32_t f2; void * f3; tn_arr * f5; uint8_t f4; };
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
typedef struct { int32_t tag; S_cave_field_Caves * f0; } V_22e85e26;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define x_fdg_math_sin2 fdg_math_sin2
#define x_fdg_math_cos2 fdg_math_cos2
#define x_fdg_encoding_f64_from fdg_encoding_f64_from
static S_cave_walk_Walk * f__walk_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, S_cave_field_CavePoint v6);
static inline int64_t f_walk_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, int32_t v6, S_cave_field_CavePoint v7, S_cave_field_CavePoint v8);
static inline uint8_t f_way_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, S_cave_field_CavePoint v6, S_cave_field_CavePoint v7, tn_arr * v8, uint8_t v9);
static tn_arr * f_floors_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, int64_t v6, int64_t v7, int64_t v8, int64_t v9, int32_t v10, int32_t v11);
static inline int32_t f_steps_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, S_cave_walk_CaveCells v6, int32_t v7, tn_arr * v8);
static tn_arr * f_gates_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, S_cave_walk_CaveCells v6, int32_t v7);
static inline S_cave_walk_CaveCells f_between_caves(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1, int32_t v2, int32_t v3, int32_t v4);
static inline uint8_t f_far_is_sound(S_cave_plan_CaveFar v0);
static inline int32_t f_detail_caves(S_cave_plan_CaveFar v0, int64_t v1, int64_t v2);
static tn_arr * f_details_caves(tn_arr * v0, tn_arr * v1, S_cave_field_CavePoint v2, tn_arr * v3);
static tn_arr * f_stream_caves(tn_arr * v0, S_cave_plan_CaveStream v1, S_cave_field_CavePoint v2, uint64_t v3, int32_t v4, tn_arr * v5, tn_arr * v6);
static tn_arr * f_keep_caves(tn_arr * v0, S_cave_plan_CaveStream v1, S_cave_field_CavePoint v2, uint64_t v3, int32_t v4, S_cave_plan_CaveFar v5, uint8_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10);
static void f_renew_caves(tn_arr * v0, uint64_t v1, int32_t v2, tn_arr * v3);
static tn_arr * f_hold_caves(tn_arr * v0, S_cave_field_CavePoint v1, uint64_t v2, int32_t v3, tn_arr * v4);
static void f_let_go_caves(tn_arr * v0, S_cave_field_CavePoint v1);
static inline int32_t f_answer_caves(tn_arr * v0, S_cave_plan_CaveSlot v1, int32_t v2, tn_arr * v3);
static void f_counted_caves(tn_arr * v0, tn_arr * v1);
static inline S_cave_plan_CaveBox f_box_around(S_cave_field_CaveBall v0, int32_t v1);
static tn_arr * f_touched_caves(S_cave_plan_CaveBox v0, int64_t v1, int32_t v2);
static tn_arr * f_mark_caves(tn_arr * v0, S_cave_plan_CaveBox v1, int64_t v2, uint64_t v3, int32_t v4, tn_arr * v5);
static inline S_cave_plan_CaveBox f_both_caves(S_cave_plan_CaveBox v0, S_cave_plan_CaveBox v1);
static inline int32_t f_marked(tn_arr * v0, S_cave_plan_CaveDirty v1);
static inline uint8_t f_box_cells(S_cave_plan_CaveBox v0, S_cave_walk_CaveCells v1, int32_t v2, int32_t v3, tn_arr * v4);
static tn_arr * f_change_caves(tn_arr * v0, S_cave_field_CavePoint v1, tn_arr * v2);
static tn_arr * f_send_caves(tn_arr * v0, int32_t v1);
static inline int32_t f_sent_caves(tn_arr * v0, S_cave_field_CavePoint v1, uint64_t v2, uint8_t v3, uint8_t v4);
static inline int32_t f_old_groups_caves(tn_arr * v0);
static inline int64_t f_room_caves(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3);
static tn_arr * f_pairs_caves(tn_arr * v0);
static tn_arr * f_faces_caves(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_arr * f_repairs_caves(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static tn_arr * f_oldest_caves(tn_arr * v0, int32_t v1);
static tn_arr * f_without_caves(tn_arr * v0, S_cave_field_CavePoint v1);
static inline uint8_t f_may_show_caves(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_cave_field_CavePoint v3, uint64_t v4);
static inline int32_t f_check_caves(tn_arr * v0, tn_arr * v1, uint8_t v2, uint64_t v3);
static void f_settle_caves(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_is_in_chart_caves(tn_arr * v0, tn_arr * v1, int64_t v2);
static tn_arr * f_edit_caves(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static inline S_cave_plan_CaveEdit f_read_caves(tn_arr * v0, tn_arr * v1);
static tn_arr * f_pieces_caves(S_cave_field_CaveForm v0, tn_arr * v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, int32_t v6, int32_t v7, int32_t v8, int64_t v9, uint8_t v10, void * v11);
static inline uint8_t f_chart_axes(int32_t v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f_chart_axes_float(int32_t v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f_moving_axes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_moving_axes_float(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_may_touch(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline uint8_t f_may_touch_float(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static void f_nearest_caves(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static void f_nearest_float(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static inline int64_t f_cell_size_caves(int32_t v0, int32_t v1);
static tn_arr * f_inner_blocks_caves(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static tn_arr * f_chosen_caves(tn_arr * v0, int32_t v1, int32_t v2);
static inline uint8_t f_is_leaf_caves(S_cave_planet_CaveLeaf v0);
static inline int32_t f_leaf_over(tn_arr * v0, S_cave_planet_CaveLeaf v1);
static inline int64_t f_place_cost_caves(int64_t v0, int64_t v1, int64_t v2, int64_t v3);
static inline uint8_t f_has_place_caves(tn_arr * v0, S_cave_show_CaveLoadLimits v1, uint64_t v2, uint64_t v3, uint64_t v4);
static inline uint8_t f_may_bring_caves(tn_arr * v0, S_cave_show_CaveLoadLimits v1, uint64_t v2, uint64_t v3, uint64_t v4, uint8_t v5);
static inline uint8_t f_may_try_caves(S_cave_show_CavePace v0, uint64_t v1, uint64_t v2);
static inline S_cave_show_CavePace f_after_try(S_cave_show_CavePace v0, uint64_t v1, uint8_t v2);
static inline S_cave_show_CaveDrawn f_begun_caves(S_cave_show_CaveDrawn v0, uint64_t v1, uint64_t v2, uint64_t v3);
static inline uint8_t f_happened_caves(tn_arr * v0, int32_t v1, uint8_t v2);
static inline int64_t f_begins_caves(tn_arr * v0, tn_arr * v1);
static tn_arr * f_edges_caves(tn_arr * v0, tn_arr * v1);
static inline int64_t f_between_cm(tn_arr * v0, tn_arr * v1);
static tn_arr * f_shaft_wall(S_cave_field_CaveShaft v0, int32_t v1, int32_t v2, void * v3, tn_arr * v4);
static tn_arr * f_drawn_ground(tn_arr * v0, double v1, double v2, float v3);
static inline S_real_Fix f___real(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n_2(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n_3(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f____real(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1);
static inline uint64_t f__square_root(uint64_t v0);
static inline S_real_Float f___real_n_5(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_6(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_7(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_8(S_real_Float v0, S_real_Float v1);
static inline uint8_t f____real_n(S_real_Float v0, S_real_Float v1);
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1);
static inline double f_f64_from_bits(uint64_t v0);
static inline S_cube_sphere__Point f__axis_cube_sphere(int32_t v0, int32_t v1);
static inline uint64_t f_mix_cave_field(uint64_t v0);
static inline uint64_t f__x_cave_field(int64_t v0);
static inline uint64_t f__y(int64_t v0);
static inline uint64_t f__z_cave_field(int64_t v0);
static inline uint64_t f__way_cave_field(int32_t v0);
static inline int64_t f_floor_of_cave_field(int64_t v0, int64_t v1);
static inline int64_t f__moved_cave_field(S_cave_field_CaveForm v0, int64_t v1, uint64_t v2);
static inline S_cave_field_CavePoint f__middle_cave_field(S_cave_field_CaveForm v0, int64_t v1, int64_t v2, int64_t v3, uint64_t v4);
static S_cave_field_Caves * f_plain_cave_field(S_cave_field_CaveForm v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2);
static S_cave_field_Caves * f_around_cave_field(S_cave_field_CaveForm v0, tn_arr * v1, tn_arr * v2, int64_t v3, S_cave_field_CavePoint v4, S_cave_field_CavePoint v5);
static void f__cells_cave_field(S_cave_field_Caves * v0, int64_t v1);
static inline int64_t f__in_cap(int64_t v0);
static inline int64_t f__depth_cave_field(int64_t v0, int64_t v1);
static inline int64_t f__square_to(S_cave_field__Tube v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f_lattice_cave_field(S_cave_field_CaveForm v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f__square_between(S_cave_field_CavePoint v0, int64_t v1, int64_t v2, int64_t v3);
static inline S_cave_field__Tube f__tube_cave_field(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1);
static inline int64_t f__lattice_cave_field(S_cave_field_Caves * v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f_in_shaft(S_cave_field_CaveShaft v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f_in_ball(S_cave_field_CaveBall v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f_at_cave_field(S_cave_field_Caves * v0, int64_t v1, int64_t v2, int64_t v3);
static inline int32_t f__bucket_cave_index(int32_t v0, int64_t v1, int64_t v2, int64_t v3, int32_t v4);
static inline S_cave_index__Reach f__reach_cave_index(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1, int32_t v2);
static tn_arr * f_build_cave_index(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline int32_t f__bucket_of(tn_arr * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline int64_t f__changed_cave_index(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6);
static S_cave_index_Probe * f_probe_cave_index(S_cave_field_CaveForm v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_cave_field_CavePoint v4);
static inline int64_t f_at_cave_index(S_cave_index_Probe * v0, int64_t v1, int64_t v2, int64_t v3);
static inline uint8_t f__in_world_cave_index(int64_t v0, int64_t v1, int64_t v2);
static inline uint8_t f__empty_at(S_cave_index_Probe * v0, int64_t v1, int64_t v2, int64_t v3);
static inline int32_t f_stand_cave_index(S_cave_index_Probe * v0, S_cave_index_CaveBody v1, S_cave_field_CavePoint v2);
static inline uint8_t f_has_floor_cave_index(S_cave_index_Probe * v0, S_cave_index_CaveBody v1, S_cave_field_CavePoint v2);
static inline uint8_t f_before_cave_plan(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1);
static inline uint8_t f_is_same_cave_plan(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1);
static inline S_cave_field_CavePoint f__key_cave_plan(int64_t v0, int64_t v1, int64_t v2);
static inline int32_t f__find_cave_plan(int32_t v0, void * v1, S_cave_field_CavePoint v2);
static inline int64_t f__limit_cave_plan(S_cave_plan_CaveFar v0, int32_t v1);
static inline uint8_t f_is_sound_cave_plan(S_cave_plan_CaveFar v0);
static inline int32_t f_detail_cave_plan(S_cave_plan_CaveFar v0, int64_t v1, int64_t v2);
static inline int64_t f__far_cave_plan(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1);
static tn_arr * f_details_cave_plan(tn_arr * v0, tn_arr * v1, S_cave_field_CavePoint v2, tn_arr * v3);
static inline int32_t f_find_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1);
static inline S_cave_plan_CaveSlot f__slot_cave_plan(S_cave_plan_CaveSlot v0, uint64_t v1, int32_t v2);
static inline uint64_t f__next_cave_plan(tn_arr * v0);
static tn_arr * f__around_cave_plan(S_cave_plan_CaveStream v0, S_cave_field_CavePoint v1);
static tn_arr * f__in_order_cave_plan(tn_arr * v0);
static inline uint8_t f__has_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1);
static tn_arr * f__joined_cave_plan(tn_arr * v0, tn_arr * v1);
static tn_arr * f_stream_cave_plan(tn_arr * v0, S_cave_plan_CaveStream v1, S_cave_field_CavePoint v2, uint64_t v3, int32_t v4, tn_arr * v5, tn_arr * v6);
static tn_arr * f__told_cave_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_arr * f_keep_cave_plan(tn_arr * v0, S_cave_plan_CaveStream v1, S_cave_field_CavePoint v2, uint64_t v3, int32_t v4, S_cave_plan_CaveFar v5, uint8_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10);
static void f_renew_cave_plan(tn_arr * v0, uint64_t v1, int32_t v2, tn_arr * v3);
static tn_arr * f_hold_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1, uint64_t v2, int32_t v3, tn_arr * v4);
static void f_let_go_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1);
static inline int32_t f_answer_cave_plan(tn_arr * v0, S_cave_plan_CaveSlot v1, int32_t v2, tn_arr * v3);
static void f_counted_cave_plan(tn_arr * v0, tn_arr * v1);
static inline S_cave_plan_CaveBox f_around_cave_plan(S_cave_field_CaveBall v0, int32_t v1);
static inline S_cave_plan_CaveBox f_both_cave_plan(S_cave_plan_CaveBox v0, S_cave_plan_CaveBox v1);
static tn_arr * f_touched_cave_plan(S_cave_plan_CaveBox v0, int64_t v1, int32_t v2);
static tn_arr * f_mark_cave_plan(tn_arr * v0, tn_arr * v1, uint64_t v2, int32_t v3, tn_arr * v4);
static inline int32_t f_find_dirty(tn_arr * v0, S_cave_plan_CaveDirty v1);
static inline uint8_t f_cells_cave_plan(S_cave_plan_CaveBox v0, S_cave_field_CavePoint v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, tn_arr * v8);
static inline uint8_t f__cells_cave_plan(int64_t v0, int64_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, tn_arr * v6, int32_t v7);
static tn_arr * f_change_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1, tn_arr * v2);
static tn_arr * f_send_cave_plan(tn_arr * v0, int32_t v1);
static inline int32_t f_sent_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1, uint64_t v2, uint8_t v3, uint8_t v4);
static inline int32_t f_old_groups_cave_plan(tn_arr * v0);
static inline int64_t f_room_cave_plan(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3);
static inline S_cave_field_CavePoint f__beside_cave_plan(S_cave_field_CavePoint v0, int32_t v1, int32_t v2);
static inline int32_t f_find_shown(tn_arr * v0, S_cave_field_CavePoint v1);
static tn_arr * f_pairs_cave_plan(tn_arr * v0);
static tn_arr * f_faces_cave_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_arr * f_repairs_cave_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static tn_arr * f_oldest_cave_plan(tn_arr * v0, int32_t v1);
static tn_arr * f_without_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1);
static inline uint8_t f_may_show_cave_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_cave_field_CavePoint v3, uint64_t v4);
static inline uint8_t f__place_cave_plan(int64_t v0, int64_t v1, int64_t v2);
static inline int32_t f__ball_cave_plan(S_cave_field_CaveBall v0);
static inline int32_t f__shaft_cave_plan(S_cave_field_CaveShaft v0);
static inline int32_t f_check_cave_plan(tn_arr * v0, tn_arr * v1, uint8_t v2, uint64_t v3);
static void f_settle_cave_plan(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_is_in_chart_cave_plan(tn_arr * v0, tn_arr * v1, int64_t v2);
static tn_arr * f_edit_cave_plan(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static tn_arr * f__wrong_cave_plan(tn_arr * v0, int32_t v1);
static void f__touch_cave_plan(tn_arr * v0, S_cave_field_CaveBall v1, int32_t v2);
static inline S_cave_plan_CaveEdit f_read_cave_plan(tn_arr * v0, tn_arr * v1);
static inline int64_t f_cell_size_cave_planet(int32_t v0, int32_t v1);
static tn_arr * f_inner_blocks_cave_planet(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static tn_arr * f_chosen_cave_planet(tn_arr * v0, int32_t v1, int32_t v2);
static inline uint8_t f__is_first_cave_planet(S_cave_planet_CaveWish v0, S_cave_planet_CaveWish v1);
static inline uint8_t f_is_leaf_cave_planet(S_cave_planet_CaveLeaf v0);
static inline uint8_t f__meet_cave_planet(S_cave_planet_CaveLeaf v0, S_cave_planet_CaveLeaf v1);
static inline int32_t f_over_cave_planet(tn_arr * v0, S_cave_planet_CaveLeaf v1);
static inline int64_t f_place_cost_cave_planet(int64_t v0, int64_t v1, int64_t v2, int64_t v3);
static inline S_cave_show_CaveLoad f__load_cave_show(S_cave_show_CaveLoad v0, uint64_t v1, uint64_t v2, int64_t v3, uint64_t v4, uint64_t v5, uint64_t v6);
static inline uint8_t f_has_place_cave_show(tn_arr * v0, S_cave_show_CaveLoadLimits v1, uint64_t v2, uint64_t v3, uint64_t v4);
static inline uint8_t f_may_bring_cave_show(tn_arr * v0, S_cave_show_CaveLoadLimits v1, uint64_t v2, uint64_t v3, uint64_t v4, uint8_t v5);
static inline uint8_t f_may_try_cave_show(S_cave_show_CavePace v0, uint64_t v1, uint64_t v2);
static inline S_cave_show_CavePace f_after_cave_show(S_cave_show_CavePace v0, uint64_t v1, uint8_t v2);
static inline S_cave_show_CaveDrawn f__drawn_cave_show(S_cave_show_CaveDrawn v0, int32_t v1, uint8_t v2, uint8_t v3, uint8_t v4, uint8_t v5);
static inline S_cave_show_CaveDrawn f_begun_cave_show(S_cave_show_CaveDrawn v0, uint64_t v1, uint64_t v2, uint64_t v3);
static inline uint8_t f_happened_cave_show(tn_arr * v0, int32_t v1, uint8_t v2);
static inline int64_t f_begins_cave_show(tn_arr * v0, tn_arr * v1);
static tn_arr * f_edges_cave_show(tn_arr * v0, tn_arr * v1);
static inline int64_t f_between_cave_show(tn_arr * v0, tn_arr * v1);
static tn_arr * f_shaft(S_cave_field_CaveShaft v0, int32_t v1, int32_t v2, void * v3, tn_arr * v4);
static inline int64_t f__near_cave_show(double v0);
static tn_arr * f_ground_cave_show(tn_arr * v0, double v1, double v2, float v3);
static inline S_vec3 f__unit_cave_show(S_vec3 v0);
static inline S_cave_field_CavePoint f_place_cave_walk(int64_t v0, int64_t v1, int64_t v2);
static inline uint8_t f_in_world(S_cave_field_CavePoint v0);
static inline int64_t f__asked_cave_walk(S_cave_walk_Walk * v0, int32_t v1, S_cave_field_CavePoint v2, S_cave_field_CavePoint v3);
static inline uint8_t f__knows_cave_walk(S_cave_walk_Walk * v0, int32_t v1);
static inline uint8_t f__is_leaning(S_cave_walk_Walk * v0);
static inline int32_t f__lean_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1);
static inline S_real_Float f__number_cave_walk(int64_t v0);
static inline int64_t f__cm_cave_walk(int64_t v0);
static inline S_cave_field_CavePoint f__moved_cave_walk(tn_arr * v0, S_cave_field_CavePoint v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_is_upright(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1);
static inline uint8_t f_is_there_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2);
static inline uint8_t f__empty_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1);
static inline S_cave_index_CaveBody f__shape_cave_walk(S_cave_walk_Walk * v0);
static inline uint8_t f__holds_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1);
static inline uint8_t f__leans_free(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1);
static inline uint8_t f__leans_on(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1);
static inline uint8_t f_is_free_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1);
static inline uint8_t f_has_floor_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1);
static inline int64_t f_look_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1);
static inline uint8_t f__may_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, uint8_t v2, uint8_t v3, int64_t v4);
static inline uint8_t f__is_step(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2, S_cave_field_CavePoint v3);
static inline uint8_t f_passes_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2, uint8_t v3);
static inline uint8_t f__passes_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2, uint8_t v3);
static inline int64_t f__far_cave_walk(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1);
static inline uint8_t f_holds_way(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2, tn_arr * v3, uint8_t v4);
static tn_arr * f_floors_cave_walk(S_cave_walk_Walk * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int32_t v5, int32_t v6);
static tn_arr * f_pieces_cave_walk(int64_t v0, int64_t v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, void * v6);
static inline S_cave_field_CavePoint f_cell_cave_walk(S_cave_walk_CaveCells v0, int32_t v1);
static inline int32_t f_steps_cave_walk(S_cave_walk_Walk * v0, S_cave_walk_CaveCells v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static inline int64_t f__look_at(S_cave_walk_Walk * v0, S_cave_walk_CaveCells v1, int32_t v2, tn_arr * v3);
static tn_arr * f_gates_cave_walk(S_cave_walk_Walk * v0, S_cave_walk_CaveCells v1, int32_t v2);
static inline uint8_t f__is_other_cave_walk(S_cave_walk_CaveCells v0, int32_t v1, int32_t v2, int32_t v3);
static inline S_cave_walk_CaveCells f_between_cave_walk(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1, int32_t v2, int32_t v3, int32_t v4);
static inline double f_sin2(double v0);
static inline double f_cos2(double v0);
static inline double f_f64_from_core(uint64_t v0);
static inline uint64_t f_next_map_shape(uint64_t v0);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline S_vec3 f_shader_fn_cross_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline int64_t f_shader_cvt_u32_i64(tn_i128 v0);
static inline S_real_Fix f_root_real(S_real_Fix v0);
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1);
static inline int64_t f_steps_real(S_real_Fix v0);
static inline S_real_Fix f_ratio_real(S_real_Fix v0, int64_t v1, int64_t v2);
static inline S_real_Float f_root_real_n(S_real_Float v0);
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1);
static inline int64_t f_steps_real_n(S_real_Float v0);
static inline S_real_Float f_ratio_real_n(S_real_Float v0, int64_t v1, int64_t v2);
static inline S_real_Float f_held_real_n(S_real_Float v0, int64_t v1);
static inline uint8_t f____real_n_2(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f____real_n_5(S_real_Float v0, S_real_Float v1);
static inline uint8_t f_chart_axes_real_Fix_(int32_t v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f_chart_axes_real_Float_(int32_t v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f_moving_axes_real_Fix_(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_moving_axes_real_Float_(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_may_touch_real_Fix_(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline uint8_t f_may_touch_real_Float_(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static void f_nearest_real_Fix__cave_planet(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static void f_nearest_real_Float__cave_planet(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static inline S_real_Fix f_size_real_Fix__real(S_real_Fix v0);
static inline int32_t f__basis_real_Float_(S_real_Float v0, S_real_Float v1, S_real_Float v2, tn_arr * v3);
static inline int32_t f__basis_real_Fix_(S_real_Fix v0, S_real_Fix v1, S_real_Fix v2, tn_arr * v3);
static inline S_real_Float f_size_real_Float__real(S_real_Float v0);
static inline S_space2_Three__d9eed77c f_gap_real_Fix__space(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1);
static inline S_real_Fix f_dot_real_Fix__space(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1);
static inline S_space2_Three__4a8d00ed f_gap_real_Float__space(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1);
static inline S_real_Float f_dot_real_Float__space(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1);
static inline S_space2_Three__d9eed77c f_scaled_real_Fix__space(S_space2_Three__d9eed77c v0, S_real_Fix v1);
static inline S_space2_Three__4a8d00ed f_scaled_real_Float__space(S_space2_Three__4a8d00ed v0, S_real_Float v1);
static inline S_space2_Three__d9eed77c f_over_real_Fix__space(S_space2_Three__d9eed77c v0, S_real_Fix v1);
static inline S_space2_Three__4a8d00ed f_over_real_Float__space(S_space2_Three__4a8d00ed v0, S_real_Float v1);
static inline S_space2_Three__d9eed77c f_cross_real_Fix__space(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1);
static inline S_space2_Three__4a8d00ed f_cross_real_Float__space(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1);
static inline S_space2_Three__d9eed77c f__three_real_Fix__cave_planet(tn_arr * v0, int32_t v1);
static inline S_space2_Three__d9eed77c f_unit_real_Fix__cube_sphere(S_space2_Three__d9eed77c v0);
static inline S_space2_Three__d9eed77c f_along_real_Fix__cube_sphere(int32_t v0, int32_t v1, S_space2_Three__d9eed77c v2);
static inline S_space2_Three__d9eed77c f__flat_real_Fix__cave_planet(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1);
static void f__put_real_Fix__cave_planet(tn_arr * v0, int32_t v1, S_space2_Three__d9eed77c v2);
static inline uint8_t f__is_square_real_Fix_(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1, S_space2_Three__d9eed77c v2, int32_t v3);
static inline S_space2_Three__4a8d00ed f__three_real_Float__cave_planet(tn_arr * v0, int32_t v1);
static inline S_space2_Three__4a8d00ed f_unit_real_Float__cube_sphere(S_space2_Three__4a8d00ed v0);
static inline S_space2_Three__4a8d00ed f_along_real_Float__cube_sphere(int32_t v0, int32_t v1, S_space2_Three__4a8d00ed v2);
static inline S_space2_Three__4a8d00ed f__flat_real_Float__cave_planet(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1);
static void f__put_real_Float__cave_planet(tn_arr * v0, int32_t v1, S_space2_Three__4a8d00ed v2);
static inline uint8_t f__is_square_real_Float_(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1, S_space2_Three__4a8d00ed v2, int32_t v3);
static inline S_real_Fix f_long_of_real_Fix__cube_sphere(S_space2_Three__d9eed77c v0);
static inline S_real_Float f_long_of_real_Float__cube_sphere(S_space2_Three__4a8d00ed v0);
static void f__put_real_Float__cave_walk(tn_arr * v0, int32_t v1, S_space2_Three__4a8d00ed v2);
static void f__put_real_Fix__cave_walk(tn_arr * v0, int32_t v1, S_space2_Three__d9eed77c v2);
static inline S_space2_Three__d9eed77c f__flat_real_Fix__cube_sphere(S_space2_Three__d9eed77c v0, S_cube_sphere__Point v1);
static inline S_space2_Three__4a8d00ed f__flat_real_Float__cube_sphere(S_space2_Three__4a8d00ed v0, S_cube_sphere__Point v1);
static inline int64_t f_pieces_lambda(void * v0, int64_t v1);
static inline S_cave_field_CavePoint f_find_lambda_cave_plan(void * v0, int32_t v1);
static inline S_cave_field_CavePoint f__has_lambda(void * v0, int32_t v1);
static inline S_cave_field_CavePoint f_keep_lambda(void * v0, int32_t v1);
static inline S_cave_field_CavePoint f_find_dirty_lambda(void * v0, int32_t v1);
static inline S_cave_field_CavePoint f_change_lambda(void * v0, int32_t v1);
static inline S_cave_field_CavePoint f_sent_lambda(void * v0, int32_t v1);
static inline S_cave_field_CavePoint f_find_shown_lambda(void * v0, int32_t v1);
static inline S_cave_field_CavePoint f_repairs_lambda(void * v0, int32_t v1);
static inline S_cave_field_CavePoint f_may_show_lambda(void * v0, int32_t v1);
struct c_mesh_reduce_956 { S_cave_field_CavePoint * p_374; S_cave_field_CavePoint *o_374; };
static void w_mesh_reduce_862(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_956 *c = c_;
S_cave_field_CavePoint * p_374 = c->p_374; S_cave_field_CavePoint *o_374 = c->o_374;
S_cave_field_CavePoint v1;
for (int64_t i_374 = lo; i_374 < hi; i_374++) {
v1 = p_374[i_374];
o_374[i_374] = v1;
}
}
typedef struct { int64_t none; } c_mesh_reduce_957;
static inline uint8_t l_mesh_reduce_95(c_mesh_reduce_957 *c, S_cave_field_CavePoint v3, S_cave_field_CavePoint v4) {
uint8_t t_1 = f_before_cave_plan(v3, v4);
uint8_t r = t_1;
return r;
}
TN_SORT_BY(s_mesh_reduce_95, S_cave_field_CavePoint, c_mesh_reduce_957, l_mesh_reduce_95)
typedef struct { int64_t none; } c_mesh_reduce_958;
static inline uint8_t l_mesh_reduce_96(c_mesh_reduce_958 *c, S_cave_plan_CaveSlot v2, S_cave_plan_CaveSlot v3) {
S_cave_field_CavePoint t_1 = v2.f0;
S_cave_field_CavePoint t_2 = v3.f0;
uint8_t t_3 = f_before_cave_plan(t_1, t_2);
uint8_t r = t_3;
return r;
}
TN_SORT_BY(s_mesh_reduce_96, S_cave_plan_CaveSlot, c_mesh_reduce_958, l_mesh_reduce_96)
struct c_mesh_reduce_959 { S_cave_plan_CaveRepair * p_4; S_cave_plan_CaveRepair *o_4; };
static void w_mesh_reduce_863(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_959 *c = c_;
S_cave_plan_CaveRepair * p_4 = c->p_4; S_cave_plan_CaveRepair *o_4 = c->o_4;
S_cave_plan_CaveRepair v2;
for (int64_t i_4 = lo; i_4 < hi; i_4++) {
v2 = p_4[i_4];
o_4[i_4] = v2;
}
}
typedef struct { int64_t none; } c_mesh_reduce_960;
static inline uint8_t l_mesh_reduce_97(c_mesh_reduce_960 *c, S_cave_plan_CaveRepair v4, S_cave_plan_CaveRepair v5) {
uint64_t t_1 = v4.f4;
uint64_t t_2 = v5.f4;
uint8_t r = (t_1 < t_2);
return r;
}
TN_SORT_BY(s_mesh_reduce_97, S_cave_plan_CaveRepair, c_mesh_reduce_960, l_mesh_reduce_97)
struct c_mesh_reduce_961 { S_cave_plan_CaveFace * p_3; S_cave_plan_CaveFace *o_3; S_cave_field_CavePoint v1; };
static void w_mesh_reduce_864(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_961 *c = c_;
S_cave_plan_CaveFace * p_3 = c->p_3; S_cave_plan_CaveFace *o_3 = c->o_3;
S_cave_field_CavePoint v1 = c->v1;
S_cave_plan_CaveFace v2;
int64_t k_3 = base + *acc;
for (int64_t i_3 = lo; i_3 < hi; i_3++) {
v2 = p_3[i_3];
S_cave_field_CavePoint t_4 = v2.f0;
uint8_t t_5 = f_is_same_cave_plan(t_4, v1);
uint8_t t_6 = (!t_5);
if (t_6) {
S_cave_field_CavePoint t_7 = v2.f0;
int32_t t_8 = v2.f1;
S_cave_field_CavePoint t_9 = f__beside_cave_plan(t_7, t_8, 1);
uint8_t t_10 = f_is_same_cave_plan(t_9, v1);
t_6 = (!t_10);
}
o_3[k_3] = v2; k_3 += t_6;
}
*acc = k_3 - base;
}
typedef struct { int64_t none; } c_mesh_reduce_962;
static inline uint8_t l_mesh_reduce_98(c_mesh_reduce_962 *c, S_cave_field_CaveBall v2, S_cave_field_CaveBall v3) {
uint64_t t_1 = v2.f0;
uint64_t t_2 = v3.f0;
uint8_t r = (t_1 < t_2);
return r;
}
TN_SORT_BY(s_mesh_reduce_98, S_cave_field_CaveBall, c_mesh_reduce_962, l_mesh_reduce_98)
typedef struct { int64_t none; } c_mesh_reduce_963;
static inline uint8_t l_mesh_reduce_99(c_mesh_reduce_963 *c, S_cave_field_CaveShaft v4, S_cave_field_CaveShaft v5) {
uint64_t t_1 = v4.f0;
uint64_t t_2 = v5.f0;
uint8_t r = (t_1 < t_2);
return r;
}
TN_SORT_BY(s_mesh_reduce_99, S_cave_field_CaveShaft, c_mesh_reduce_963, l_mesh_reduce_99)
struct c_mesh_reduce_964 { S_cave_field_CaveBall * p_3; S_cave_field_CaveBall *o_3; };
static void w_mesh_reduce_865(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_964 *c = c_;
S_cave_field_CaveBall * p_3 = c->p_3; S_cave_field_CaveBall *o_3 = c->o_3;
S_cave_field_CaveBall v5;
for (int64_t i_3 = lo; i_3 < hi; i_3++) {
v5 = p_3[i_3];
o_3[i_3] = v5;
}
}
typedef struct { int64_t none; tn_arr * v0; } c_mesh_reduce_965;
static inline uint8_t l_mesh_reduce_100(c_mesh_reduce_965 *c, int32_t v4, int32_t v5) {
tn_arr * v0 = c->v0;
int64_t t_1 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760441, t_1, v0->len);
S_cave_planet_CaveWish t_2 = ((S_cave_planet_CaveWish *)v0->p)[t_1];
int64_t t_3 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760441, t_3, v0->len);
S_cave_planet_CaveWish t_4 = ((S_cave_planet_CaveWish *)v0->p)[t_3];
uint8_t t_5 = f__is_first_cave_planet(t_2, t_4);
uint8_t r = t_5;
return r;
}
TN_SORT_BY(s_mesh_reduce_100, int32_t, c_mesh_reduce_965, l_mesh_reduce_100)
static S_cave_walk_Walk * f__walk_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, S_cave_field_CavePoint v6) {
S_cave_field_CaveForm t_1 = v0.f0;
S_cave_index_Probe * t_2 = f_probe_cave_index(t_1, v1, v2, v3, v6);
S_cave_walk_CaveWalker t_3 = v0.f1;
int32_t t_4 = v0.f2;
uint8_t t_5 = v0.f3;
S_cave_walk_Walk * t_6 = tn_alloc(sizeof(S_cave_walk_Walk));
t_6->f0 = t_2;
t_6->f1 = t_3;
t_6->f2 = t_4;
t_6->f3 = v5;
t_6->f4 = t_5;
t_6->f5 = v4;
return t_6;
}
static inline int64_t f_walk_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, int32_t v6, S_cave_field_CavePoint v7, S_cave_field_CavePoint v8) {
S_cave_walk_Walk * v9;
S_cave_walk_Walk * t_1 = f__walk_caves(v0, v1, v2, v3, v4, v5, v7);
v9 = t_1;
int64_t t_2;
int32_t t_3 = v6;
switch (t_3) {
case INT64_C(0):
{
int64_t t_4;
uint8_t t_5 = f_is_there_cave_walk(v9, v7, v8);
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = INT64_C(1);
break;
}
default: {
t_4 = INT64_C(0);
break;
}
}
t_2 = t_4;
break;
}
case INT64_C(1):
{
int64_t t_7;
uint8_t t_8 = f_is_upright(v9, v7);
uint8_t t_9 = t_8;
switch (t_9) {
case INT64_C(1):
{
t_7 = INT64_C(1);
break;
}
default: {
t_7 = INT64_C(0);
break;
}
}
t_2 = t_7;
break;
}
case INT64_C(2):
{
int64_t t_10;
uint8_t t_11 = f_is_free_cave_walk(v9, v7);
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = INT64_C(1);
break;
}
default: {
t_10 = INT64_C(0);
break;
}
}
t_2 = t_10;
break;
}
case INT64_C(3):
{
int64_t t_13;
uint8_t t_14 = f_has_floor_cave_walk(v9, v7);
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_13 = INT64_C(1);
break;
}
default: {
t_13 = INT64_C(0);
break;
}
}
t_2 = t_13;
break;
}
case INT64_C(4):
{
int64_t t_16 = f_look_cave_walk(v9, v7);
t_2 = t_16;
break;
}
default: {
int64_t t_17;
uint8_t t_18 = f_passes_cave_walk(v9, v7, v8, (v6 == 6));
uint8_t t_19 = t_18;
switch (t_19) {
case INT64_C(1):
{
t_17 = INT64_C(1);
break;
}
default: {
t_17 = INT64_C(0);
break;
}
}
t_2 = t_17;
break;
}
}
return t_2;
}
static inline uint8_t f_way_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, S_cave_field_CavePoint v6, S_cave_field_CavePoint v7, tn_arr * v8, uint8_t v9) {
S_cave_walk_Walk * t_1 = f__walk_caves(v0, v1, v2, v3, v4, v5, v6);
uint8_t t_2 = f_holds_way(t_1, v6, v7, v8, v9);
return t_2;
}
static tn_arr * f_floors_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, int64_t v6, int64_t v7, int64_t v8, int64_t v9, int32_t v10, int32_t v11) {
S_cave_walk_Walk * t_1 = f__walk_caves(v0, v1, v2, v3, v4, v5, ((S_cave_field_CavePoint){ .f0 = v6, .f1 = v8, .f2 = v7 }));
tn_arr * t_2 = f_floors_cave_walk(t_1, v6, v7, v8, v9, v10, v11);
return t_2;
}
static inline int32_t f_steps_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, S_cave_walk_CaveCells v6, int32_t v7, tn_arr * v8) {
S_cave_field_CavePoint t_1 = f_cell_cave_walk(v6, v7);
S_cave_walk_Walk * t_2 = f__walk_caves(v0, v1, v2, v3, v4, v5, t_1);
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 5184, 90848624698);
int32_t t_4 = f_steps_cave_walk(t_2, v6, v7, t_3, v8);
return t_4;
}
static tn_arr * f_gates_caves(S_caves_CaveScene v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, void * v5, S_cave_walk_CaveCells v6, int32_t v7) {
S_cave_field_CavePoint t_1 = f_cell_cave_walk(v6, 0);
S_cave_walk_Walk * t_2 = f__walk_caves(v0, v1, v2, v3, v4, v5, t_1);
tn_arr * t_3 = f_gates_cave_walk(t_2, v6, v7);
return t_3;
}
static inline S_cave_walk_CaveCells f_between_caves(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1, int32_t v2, int32_t v3, int32_t v4) {
S_cave_walk_CaveCells t_1 = f_between_cave_walk(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_far_is_sound(S_cave_plan_CaveFar v0) {
uint8_t t_1 = f_is_sound_cave_plan(v0);
return t_1;
}
static inline int32_t f_detail_caves(S_cave_plan_CaveFar v0, int64_t v1, int64_t v2) {
int32_t t_1 = f_detail_cave_plan(v0, v1, v2);
return t_1;
}
static tn_arr * f_details_caves(tn_arr * v0, tn_arr * v1, S_cave_field_CavePoint v2, tn_arr * v3) {
tn_arr * t_1 = f_details_cave_plan(v0, v1, v2, v3);
return t_1;
}
static tn_arr * f_stream_caves(tn_arr * v0, S_cave_plan_CaveStream v1, S_cave_field_CavePoint v2, uint64_t v3, int32_t v4, tn_arr * v5, tn_arr * v6) {
tn_arr * t_1 = f_stream_cave_plan(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static tn_arr * f_keep_caves(tn_arr * v0, S_cave_plan_CaveStream v1, S_cave_field_CavePoint v2, uint64_t v3, int32_t v4, S_cave_plan_CaveFar v5, uint8_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10) {
tn_arr * t_1 = f_keep_cave_plan(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10);
return t_1;
}
static void f_renew_caves(tn_arr * v0, uint64_t v1, int32_t v2, tn_arr * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_renew_cave_plan(v0, v1, v2, v3);
}
static tn_arr * f_hold_caves(tn_arr * v0, S_cave_field_CavePoint v1, uint64_t v2, int32_t v3, tn_arr * v4) {
tn_arr * t_1 = f_hold_cave_plan(v0, v1, v2, v3, v4);
return t_1;
}
static void f_let_go_caves(tn_arr * v0, S_cave_field_CavePoint v1) {
f_let_go_cave_plan(v0, v1);
}
static inline int32_t f_answer_caves(tn_arr * v0, S_cave_plan_CaveSlot v1, int32_t v2, tn_arr * v3) {
int32_t t_1 = f_answer_cave_plan(v0, v1, v2, v3);
return t_1;
}
static void f_counted_caves(tn_arr * v0, tn_arr * v1) {
f_counted_cave_plan(v0, v1);
}
static inline S_cave_plan_CaveBox f_box_around(S_cave_field_CaveBall v0, int32_t v1) {
S_cave_plan_CaveBox t_1 = f_around_cave_plan(v0, v1);
return t_1;
}
static tn_arr * f_touched_caves(S_cave_plan_CaveBox v0, int64_t v1, int32_t v2) {
tn_arr * t_1 = f_touched_cave_plan(v0, v1, v2);
return t_1;
}
static tn_arr * f_mark_caves(tn_arr * v0, S_cave_plan_CaveBox v1, int64_t v2, uint64_t v3, int32_t v4, tn_arr * v5) {
tn_arr * v6;
tn_arr * t_1 = f_touched_cave_plan(v1, v2, v4);
v6 = t_1;
tn_arr * t_2;
int32_t t_3 = v6->len;
uint8_t t_4 = (t_3 == 0);
switch (t_4) {
case INT64_C(1):
{
tn_arr * t_5 = tn_arr_new(0, sizeof(S_cave_plan_CaveDirty), 90848624732);
t_2 = t_5;
break;
}
default: {
tn_arr * t_6 = f_mark_cave_plan(v0, v6, v3, v4, v5);
t_2 = t_6;
break;
}
}
return t_2;
}
static inline S_cave_plan_CaveBox f_both_caves(S_cave_plan_CaveBox v0, S_cave_plan_CaveBox v1) {
S_cave_plan_CaveBox t_1 = f_both_cave_plan(v0, v1);
return t_1;
}
static inline int32_t f_marked(tn_arr * v0, S_cave_plan_CaveDirty v1) {
int32_t t_1 = f_find_dirty(v0, v1);
return t_1;
}
static inline uint8_t f_box_cells(S_cave_plan_CaveBox v0, S_cave_walk_CaveCells v1, int32_t v2, int32_t v3, tn_arr * v4) {
int64_t t_1 = v1.f0;
int64_t t_2 = v1.f1;
int64_t t_3 = v1.f2;
int32_t t_4 = v1.f6;
int32_t t_5 = v1.f3;
int32_t t_6 = v1.f4;
int32_t t_7 = v1.f5;
uint8_t t_8 = f_cells_cave_plan(v0, ((S_cave_field_CavePoint){ .f0 = t_1, .f1 = t_2, .f2 = t_3 }), t_4, t_5, t_6, t_7, v2, v3, v4);
return t_8;
}
static tn_arr * f_change_caves(tn_arr * v0, S_cave_field_CavePoint v1, tn_arr * v2) {
tn_arr * t_1 = f_change_cave_plan(v0, v1, v2);
return t_1;
}
static tn_arr * f_send_caves(tn_arr * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
tn_arr * t_1 = f_send_cave_plan(v0, v1);
return t_1;
}
static inline int32_t f_sent_caves(tn_arr * v0, S_cave_field_CavePoint v1, uint64_t v2, uint8_t v3, uint8_t v4) {
int32_t t_1 = f_sent_cave_plan(v0, v1, v2, v3, v4);
return t_1;
}
static inline int32_t f_old_groups_caves(tn_arr * v0) {
int32_t t_1 = f_old_groups_cave_plan(v0);
return t_1;
}
static inline int64_t f_room_caves(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t t_1 = f_room_cave_plan(v0, v1, v2, v3);
return t_1;
}
static tn_arr * f_pairs_caves(tn_arr * v0) {
tn_arr * t_1 = f_pairs_cave_plan(v0);
return t_1;
}
static tn_arr * f_faces_caves(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * t_1 = f_faces_cave_plan(v0, v1, v2);
return t_1;
}
static tn_arr * f_repairs_caves(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
tn_arr * t_1 = f_repairs_cave_plan(v0, v1, v2, v3, v4);
return t_1;
}
static tn_arr * f_oldest_caves(tn_arr * v0, int32_t v1) {
tn_arr * t_1 = f_oldest_cave_plan(v0, v1);
return t_1;
}
static tn_arr * f_without_caves(tn_arr * v0, S_cave_field_CavePoint v1) {
tn_arr * t_1 = f_without_cave_plan(v0, v1);
return t_1;
}
static inline uint8_t f_may_show_caves(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_cave_field_CavePoint v3, uint64_t v4) {
uint8_t t_1 = f_may_show_cave_plan(v0, v1, v2, v3, v4);
return t_1;
}
static inline int32_t f_check_caves(tn_arr * v0, tn_arr * v1, uint8_t v2, uint64_t v3) {
int32_t t_1 = f_check_cave_plan(v0, v1, v2, v3);
return t_1;
}
static void f_settle_caves(tn_arr * v0, tn_arr * v1) {
f_settle_cave_plan(v0, v1);
}
static inline uint8_t f_is_in_chart_caves(tn_arr * v0, tn_arr * v1, int64_t v2) {
uint8_t t_1 = f_is_in_chart_cave_plan(v0, v1, v2);
return t_1;
}
static tn_arr * f_edit_caves(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
tn_arr * t_1 = f_edit_cave_plan(v0, v1, v2, v3, v4);
return t_1;
}
static inline S_cave_plan_CaveEdit f_read_caves(tn_arr * v0, tn_arr * v1) {
S_cave_plan_CaveEdit t_1 = f_read_cave_plan(v0, v1);
return t_1;
}
static tn_arr * f_pieces_caves(S_cave_field_CaveForm v0, tn_arr * v1, int64_t v2, int64_t v3, int64_t v4, int64_t v5, int32_t v6, int32_t v7, int32_t v8, int64_t v9, uint8_t v10, void * v11) {
S_cave_index_Probe * v12;
int64_t v13;
if (v10) {
tn_arr * t_1 = f_pieces_cave_walk(v4, v5, v6, v7, v8, v9, v11);
return t_1;
}
tn_arr * t_2 = tn_arr_new(0, sizeof(S_cave_field_CaveBall), 90848624772);
tn_arr * t_3 = tn_arr_new(0, sizeof(S_cave_field_CaveBall), 90848624772);
int32_t t_4 = v0.f3;
tn_arr * t_5 = f_build_cave_index(v1, t_3, t_4);
S_cave_index_Probe * t_6 = f_probe_cave_index(v0, v1, t_2, t_5, ((S_cave_field_CavePoint){ .f0 = v2, .f1 = v4, .f2 = v3 }));
v12 = t_6;
#if __SIZEOF_POINTER__ == 8
void * t_7 = tn_alloc(32);
#else
void * t_7 = tn_alloc(28);
#endif
*(void **)t_7 = (void *)f_pieces_lambda;
#if __SIZEOF_POINTER__ == 8
*(S_cave_index_Probe * *)((char *)t_7 + 8) = v12;
*(int64_t *)((char *)t_7 + 16) = v2;
*(int64_t *)((char *)t_7 + 24) = v3;
#else
*(S_cave_index_Probe * *)((char *)t_7 + 24) = v12;
*(int64_t *)((char *)t_7 + 8) = v2;
*(int64_t *)((char *)t_7 + 16) = v3;
#endif
tn_arr * t_8 = f_pieces_cave_walk(v4, v5, v6, v7, v8, v9, t_7);
return t_8;
}
static inline uint8_t f_chart_axes(int32_t v0, tn_arr * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_chart_axes_real_Fix_(v0, v1, v2);
return t_1;
}
static inline uint8_t f_chart_axes_float(int32_t v0, tn_arr * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_chart_axes_real_Float_(v0, v1, v2);
return t_1;
}
static inline uint8_t f_moving_axes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_moving_axes_real_Fix_(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_moving_axes_float(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_moving_axes_real_Float_(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_may_touch(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
uint8_t t_1 = f_may_touch_real_Fix_(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_may_touch_float(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
uint8_t t_1 = f_may_touch_real_Float_(v0, v1, v2, v3);
return t_1;
}
static void f_nearest_caves(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_nearest_real_Fix__cave_planet(v0, v1, v2, v3);
}
static void f_nearest_float(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_nearest_real_Float__cave_planet(v0, v1, v2, v3);
}
static inline int64_t f_cell_size_caves(int32_t v0, int32_t v1) {
int64_t t_1 = f_cell_size_cave_planet(v0, v1);
return t_1;
}
static tn_arr * f_inner_blocks_caves(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
tn_arr * t_1 = f_inner_blocks_cave_planet(v0, v1, v2, v3, v4);
return t_1;
}
static tn_arr * f_chosen_caves(tn_arr * v0, int32_t v1, int32_t v2) {
tn_arr * t_1 = f_chosen_cave_planet(v0, v1, v2);
return t_1;
}
static inline uint8_t f_is_leaf_caves(S_cave_planet_CaveLeaf v0) {
uint8_t t_1 = f_is_leaf_cave_planet(v0);
return t_1;
}
static inline int32_t f_leaf_over(tn_arr * v0, S_cave_planet_CaveLeaf v1) {
int32_t t_1 = f_over_cave_planet(v0, v1);
return t_1;
}
static inline int64_t f_place_cost_caves(int64_t v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t t_1 = f_place_cost_cave_planet(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_has_place_caves(tn_arr * v0, S_cave_show_CaveLoadLimits v1, uint64_t v2, uint64_t v3, uint64_t v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_has_place_cave_show(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_may_bring_caves(tn_arr * v0, S_cave_show_CaveLoadLimits v1, uint64_t v2, uint64_t v3, uint64_t v4, uint8_t v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_may_bring_cave_show(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline uint8_t f_may_try_caves(S_cave_show_CavePace v0, uint64_t v1, uint64_t v2) {
uint8_t t_1 = f_may_try_cave_show(v0, v1, v2);
return t_1;
}
static inline S_cave_show_CavePace f_after_try(S_cave_show_CavePace v0, uint64_t v1, uint8_t v2) {
S_cave_show_CavePace t_1 = f_after_cave_show(v0, v1, v2);
return t_1;
}
static inline S_cave_show_CaveDrawn f_begun_caves(S_cave_show_CaveDrawn v0, uint64_t v1, uint64_t v2, uint64_t v3) {
S_cave_show_CaveDrawn t_1 = f_begun_cave_show(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_happened_caves(tn_arr * v0, int32_t v1, uint8_t v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_happened_cave_show(v0, v1, v2);
return t_1;
}
static inline int64_t f_begins_caves(tn_arr * v0, tn_arr * v1) {
int64_t t_1 = f_begins_cave_show(v0, v1);
return t_1;
}
static tn_arr * f_edges_caves(tn_arr * v0, tn_arr * v1) {
tn_arr * t_1 = f_edges_cave_show(v0, v1);
return t_1;
}
static inline int64_t f_between_cm(tn_arr * v0, tn_arr * v1) {
int64_t t_1 = f_between_cave_show(v0, v1);
return t_1;
}
static tn_arr * f_shaft_wall(S_cave_field_CaveShaft v0, int32_t v1, int32_t v2, void * v3, tn_arr * v4) {
tn_arr * t_1 = f_shaft(v0, v1, v2, v3, v4);
return t_1;
}
static tn_arr * f_drawn_ground(tn_arr * v0, double v1, double v2, float v3) {
tn_arr * t_1 = f_ground_cave_show(v0, v1, v2, v3);
return t_1;
}
static inline S_real_Fix f___real(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return ((S_real_Fix){ .f0 = (t_1 + t_2) });
}
static inline S_real_Fix f___real_n(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return ((S_real_Fix){ .f0 = (t_1 - t_2) });
}
static inline S_real_Fix f___real_n_2(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
tn_i128 t_3 = (((tn_i128)((tn_i128)t_1)) * ((tn_i128)((tn_i128)t_2))) + ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(32768)));
return ((S_real_Fix){ .f0 = ((int64_t)((t_3 >> (16 & 127)))) });
}
static inline S_real_Fix f___real_n_3(S_real_Fix v0, S_real_Fix v1) {
int64_t v2;
int64_t t_1 = v1.f0;
if ((t_1 == INT64_C(0))) {
int64_t t_2;
int64_t t_3 = v0.f0;
uint8_t t_4 = (t_3 >= INT64_C(0));
switch (t_4) {
case INT64_C(1):
{
t_2 = INT64_C(9223372036854775807);
break;
}
default: {
t_2 = (INT64_C(-9223372036854775807) - INT64_C(1));
break;
}
}
return ((S_real_Fix){ .f0 = t_2 });
}
int64_t t_5 = v0.f0;
int64_t t_6 = t_5 < 0 ? -t_5 : t_5;
if ((t_6 < INT64_C(140737488355328))) {
int64_t t_7 = v0.f0;
int64_t t_8 = v1.f0;
int64_t t_9 = (t_7 * INT64_C(65536));
if (__builtin_expect(t_8 == 0, 0)) tn_panic(2, 124000403513, 0, 0);
if (__builtin_expect(t_8 == -1 && t_9 == INT64_MIN, 0)) tn_panic(3, 124000403513, 0, 0);
return ((S_real_Fix){ .f0 = (t_9 / t_8) });
}
int64_t t_10 = v0.f0;
int64_t t_11 = v1.f0;
if (__builtin_expect(t_11 == 0, 0)) tn_panic(2, 124000403514, 0, 0);
if (__builtin_expect(t_11 == -1 && t_10 == INT64_MIN, 0)) tn_panic(3, 124000403514, 0, 0);
v2 = (t_10 / t_11);
int64_t t_12 = v0.f0;
int64_t t_13 = v1.f0;
int64_t t_14 = v1.f0;
int64_t t_15 = ((t_12 - (v2 * t_13)) * INT64_C(65536));
if (__builtin_expect(t_14 == 0, 0)) tn_panic(2, 124000403515, 0, 0);
if (__builtin_expect(t_14 == -1 && t_15 == INT64_MIN, 0)) tn_panic(3, 124000403515, 0, 0);
return ((S_real_Fix){ .f0 = ((v2 * INT64_C(65536)) + (t_15 / t_14)) });
}
static inline uint8_t f____real(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return (t_1 == t_2);
}
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return (t_1 < t_2);
}
static inline uint64_t f__square_root(uint64_t v0) {
uint64_t v1;
if ((v0 == UINT64_C(0))) {
return UINT64_C(0);
}
double t_1 = sqrt(((double)v0));
uint64_t t_2 = tn_f2u(t_1);
uint64_t t_3 = UINT64_C(4294967295);
uint64_t t_4 = t_3 < t_2 ? t_3 : t_2;
v1 = t_4;
for (;;) {
if (!((v1 * v1) > v0)) break;
v1 = (v1 - UINT64_C(1));
}


for (;;) {
uint8_t t_5 = (v1 < UINT64_C(4294967295));
if (t_5) {
t_5 = (((v1 + UINT64_C(1)) * (v1 + UINT64_C(1))) <= v0);
}
if (!t_5) break;
v1 = (v1 + UINT64_C(1));
}


return v1;
}
static inline S_real_Float f___real_n_5(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 + t_2) });
}
static inline S_real_Float f___real_n_6(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 - t_2) });
}
static inline S_real_Float f___real_n_7(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 * t_2) });
}
static inline S_real_Float f___real_n_8(S_real_Float v0, S_real_Float v1) {
double t_1 = v1.f0;
if ((t_1 == (0.0))) {
double t_2;
double t_3 = v0.f0;
uint8_t t_4 = (t_3 >= (0.0));
switch (t_4) {
case INT64_C(1):
{
t_2 = (1.7976931348623157e308);
break;
}
default: {
t_2 = (-1.7976931348623157e308);
break;
}
}
return ((S_real_Float){ .f0 = t_2 });
}
double t_5 = v0.f0;
double t_6 = v1.f0;
return ((S_real_Float){ .f0 = (t_5 / t_6) });
}
static inline uint8_t f____real_n(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return (t_1 == t_2);
}
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((uint8_t)tn_lt_f64(t_1, t_2));
}
static inline double f_f64_from_bits(uint64_t v0) {
double t_1 = f_f64_from_core(v0);
return t_1;
}
static inline S_cube_sphere__Point f__axis_cube_sphere(int32_t v0, int32_t v1) {
int32_t v2;
int32_t t_1;
uint8_t t_2 = (v0 < 0);
if (!t_2) {
t_2 = (v0 > 5);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
t_1 = v0;
break;
}
}
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(t_1, 9, &t_4), 0)) tn_panic(217, 15971909690, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v1, 3, &t_5), 0)) tn_panic(217, 15971909690, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 15971909690, 0, 0);
v2 = t_6;
S_0globals * t_7 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_8 = t_7->f218;
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 15971909691, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
S_0globals * t_11 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_12 = t_11->f218;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_13), 0)) tn_panic(217, 15971909691, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 15971909691, t_14, t_12->len);
int32_t t_15 = ((int32_t *)t_12->p)[t_14];
S_0globals * t_16 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_17 = t_16->f218;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_18), 0)) tn_panic(217, 15971909691, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 15971909691, t_19, t_17->len);
int32_t t_20 = ((int32_t *)t_17->p)[t_19];
return ((S_cube_sphere__Point){ .f0 = t_10, .f1 = t_15, .f2 = t_20 });
}
static inline uint64_t f_mix_cave_field(uint64_t v0) {
uint64_t t_1 = f_next_map_shape((v0 - UINT64_C(11400714819323198485)));
return t_1;
}
static inline uint64_t f__x_cave_field(int64_t v0) {
uint64_t t_1 = f_mix_cave_field((((uint64_t)v0) + UINT64_C(11400714819323198485)));
return t_1;
}
static inline uint64_t f__y(int64_t v0) {
uint64_t t_1 = f_mix_cave_field((((uint64_t)v0) + UINT64_C(15111065706836454659)));
return t_1;
}
static inline uint64_t f__z_cave_field(int64_t v0) {
uint64_t t_1 = f_mix_cave_field((((uint64_t)v0) + UINT64_C(10723151780598845931)));
return t_1;
}
static inline uint64_t f__way_cave_field(int32_t v0) {
uint64_t t_1;
uint8_t t_2 = (v0 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = UINT64_C(12093438059053515543);
break;
}
default: {
uint64_t t_3;
uint8_t t_4 = (v0 == 1);
switch (t_4) {
case INT64_C(1):
{
t_3 = UINT64_C(10898006835210610675);
break;
}
default: {
t_3 = UINT64_C(5888146523179883913);
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static inline int64_t f_floor_of_cave_field(int64_t v0, int64_t v1) {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 17062428722, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT64_MIN, 0)) tn_panic(3, 17062428722, 0, 0);
int64_t t_1;
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 17062428722, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT64_MIN, 0)) tn_panic(3, 17062428722, 0, 0);
uint8_t t_2 = ((v0 % v1) < INT64_C(0));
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
return ((v0 / v1) - t_1);
}
static inline int64_t f__moved_cave_field(S_cave_field_CaveForm v0, int64_t v1, uint64_t v2) {
int32_t t_1 = v0.f3;
int32_t t_2 = v0.f3;
int64_t t_3 = ((int64_t)t_2);
int64_t t_4 = INT64_C(2);
int32_t t_5 = v0.f3;
int64_t t_6 = ((int64_t)t_5);
int64_t t_7 = INT64_C(8);
int64_t t_8 = (((((int64_t)(v2 & UINT64_C(65535))) * INT64_C(2)) - INT64_C(65535)) * ((int64_t)(t_6 / t_7)));
int64_t t_9 = INT64_C(65535);
return (((v1 * ((int64_t)t_1)) + (t_3 / t_4)) + (t_8 / t_9));
}
static inline S_cave_field_CavePoint f__middle_cave_field(S_cave_field_CaveForm v0, int64_t v1, int64_t v2, int64_t v3, uint64_t v4) {
uint64_t v5;
uint64_t t_1 = f_mix_cave_field((v4 ^ UINT64_C(3774817245553408877)));
v5 = t_1;
int64_t t_2 = f__moved_cave_field(v0, v1, v5);
uint64_t t_3 = f_mix_cave_field((v5 ^ UINT64_C(17)));
int64_t t_4 = f__moved_cave_field(v0, v2, t_3);
uint64_t t_5 = f_mix_cave_field((v5 ^ UINT64_C(31)));
int64_t t_6 = f__moved_cave_field(v0, v3, t_5);
return ((S_cave_field_CavePoint){ .f0 = t_2, .f1 = t_4, .f2 = t_6 });
}
static S_cave_field_Caves * f_plain_cave_field(S_cave_field_CaveForm v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_cave_field_CaveShaft), 17062428751);
tn_arr * t_2 = tn_arr_new(0, sizeof(S_cave_field_CaveBall), 17062428751);
S_cave_field_Caves * t_3 = f_around_cave_field(v0, t_1, t_2, INT64_C(0), v1, v2);
return t_3;
}
static S_cave_field_Caves * f_around_cave_field(S_cave_field_CaveForm v0, tn_arr * v1, tn_arr * v2, int64_t v3, S_cave_field_CavePoint v4, S_cave_field_CavePoint v5) {
int64_t v6;
int64_t v7;
int64_t v8;
int64_t v9;
S_cave_field_Caves * v10;
S_cave_field_CaveShaft v11;
int64_t v12;
S_cave_field_CaveBall v13;
int64_t v14;
int32_t t_1 = v0.f3;
v6 = ((int64_t)((int64_t)t_1));
int64_t t_2 = v4.f0;
int64_t t_3 = f_floor_of_cave_field(t_2, v6);
v7 = t_3;
int64_t t_4 = v4.f1;
int64_t t_5 = f_floor_of_cave_field(t_4, v6);
v8 = t_5;
int64_t t_6 = v4.f2;
int64_t t_7 = f_floor_of_cave_field(t_6, v6);
v9 = t_7;
int64_t t_8 = v5.f0;
int64_t t_9 = f_floor_of_cave_field(t_8, v6);
int64_t t_10 = v5.f1;
int64_t t_11 = f_floor_of_cave_field(t_10, v6);
tn_arr * t_12 = tn_arr_new(0, sizeof(S_cave_field__Tube), 17062428759);
tn_arr * t_13 = tn_arr_new(0, sizeof(S_cave_field__Tube), 17062428759);
tn_arr * t_14 = tn_del_arr_new(0, 0, 4, 5180, 17062428759);
tn_arr * t_15 = tn_del_arr_new(0, 0, 4, 5180, 17062428759);
tn_arr * t_16 = tn_arr_new(0, sizeof(S_cave_field_CaveShaft), 17062428760);
tn_arr * t_17 = tn_arr_new(0, sizeof(S_cave_field_CaveBall), 17062428760);
tn_arr * t_18 = tn_arr_new(0, sizeof(S_cave_field_CaveBall), 17062428760);
S_cave_field_Caves * t_19 = tn_alloc(sizeof(S_cave_field_Caves));
t_19->f0 = v0;
t_19->f1 = v3;
t_19->f2 = v7;
t_19->f3 = v8;
t_19->f4 = v9;
t_19->f5 = ((t_9 - v7) + INT64_C(1));
t_19->f6 = ((t_11 - v8) + INT64_C(1));
t_19->f7 = t_12;
t_19->f8 = t_13;
t_19->f9 = t_14;
t_19->f10 = t_15;
t_19->f11 = t_16;
t_19->f12 = t_17;
t_19->f13 = t_18;
v10 = t_19;
int64_t t_20 = v5.f2;
int64_t t_21 = f_floor_of_cave_field(t_20, v6);
f__cells_cave_field(v10, ((t_21 - v9) + INT64_C(1)));
tn_arr * t_22 = v1;
for (int64_t it_22 = 0; it_22 < t_22->len; it_22++) {
v11 = ((S_cave_field_CaveShaft *)t_22->p)[it_22];
int32_t t_23 = v11.f5;
v12 = ((int64_t)((int64_t)t_23));
int64_t t_24 = v11.f1;
int64_t t_25 = v5.f0;
uint8_t t_26 = (((t_24 - v12) - INT64_C(100000)) <= t_25);
if (t_26) {
int64_t t_27 = v11.f1;
int64_t t_28 = v4.f0;
t_26 = (((t_27 + v12) + INT64_C(100000)) >= t_28);
}
uint8_t t_29 = t_26;
if (t_29) {
int64_t t_30 = v11.f2;
int64_t t_31 = v5.f2;
t_29 = (((t_30 - v12) - INT64_C(100000)) <= t_31);
}
uint8_t t_32 = t_29;
if (t_32) {
int64_t t_33 = v11.f2;
int64_t t_34 = v4.f2;
t_32 = (((t_33 + v12) + INT64_C(100000)) >= t_34);
}
uint8_t t_35 = t_32;
if (t_35) {
int64_t t_36 = v11.f4;
int64_t t_37 = v5.f1;
t_35 = ((t_36 - v12) <= t_37);
}
uint8_t t_38 = t_35;
if (t_38) {
int64_t t_39 = v11.f3;
int64_t t_40 = v4.f1;
t_38 = ((t_39 + v12) >= t_40);
}
if (t_38) {
tn_arr * t_41 = v10->f11;
if (__builtin_expect(t_41->len == t_41->cap, 0)) tn_grow(t_41, sizeof(S_cave_field_CaveShaft));
((S_cave_field_CaveShaft *)t_41->p)[t_41->len++] = v11;
}
}


tn_arr * t_42 = v2;
for (int64_t it_42 = 0; it_42 < t_42->len; it_42++) {
v13 = ((S_cave_field_CaveBall *)t_42->p)[it_42];
int32_t t_43 = v13.f4;
v14 = ((int64_t)((int64_t)t_43));
int64_t t_44 = v13.f1;
int64_t t_45 = v5.f0;
uint8_t t_46 = ((t_44 - v14) > t_45);
if (!t_46) {
int64_t t_47 = v13.f1;
int64_t t_48 = v4.f0;
t_46 = ((t_47 + v14) < t_48);
}
uint8_t t_49 = t_46;
if (!t_49) {
int64_t t_50 = v13.f2;
int64_t t_51 = v5.f1;
t_49 = ((t_50 - v14) > t_51);
}
uint8_t t_52 = t_49;
if (!t_52) {
int64_t t_53 = v13.f2;
int64_t t_54 = v4.f1;
t_52 = ((t_53 + v14) < t_54);
}
uint8_t t_55 = t_52;
if (!t_55) {
int64_t t_56 = v13.f3;
int64_t t_57 = v5.f2;
t_55 = ((t_56 - v14) > t_57);
}
uint8_t t_58 = t_55;
if (!t_58) {
int64_t t_59 = v13.f3;
int64_t t_60 = v4.f2;
t_58 = ((t_59 + v14) < t_60);
}
if (t_58) {
continue;
}
uint8_t t_61 = v13.f5;
if (t_61) {
tn_arr * t_62 = v10->f13;
if (__builtin_expect(t_62->len == t_62->cap, 0)) tn_grow(t_62, sizeof(S_cave_field_CaveBall));
((S_cave_field_CaveBall *)t_62->p)[t_62->len++] = v13;
} else {
tn_arr * t_63 = v10->f12;
if (__builtin_expect(t_63->len == t_63->cap, 0)) tn_grow(t_63, sizeof(S_cave_field_CaveBall));
((S_cave_field_CaveBall *)t_63->p)[t_63->len++] = v13;
}
}


return v10;
}
static void f__cells_cave_field(S_cave_field_Caves * v0, int64_t v1) {
S_cave_field_CaveForm v2;
int32_t v3;
int32_t v4;
tn_arr * v5;
tn_arr * v6;
int32_t v7;
int64_t v8;
int32_t v9;
int64_t v10;
uint64_t v11;
int32_t v12;
uint64_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
S_cave_field_CavePoint v21;
int32_t v22;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_cave_field_CaveForm t_1 = v0->f0;
v2 = t_1;
int64_t t_2 = v0->f5;
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 17062428778, t_2, 4);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(((int32_t)t_2), 3, &t_3), 0)) tn_panic(217, 17062428778, 0, 0);
v3 = t_3;
int64_t t_4 = v0->f6;
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 17062428779, t_4, 4);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(((int32_t)t_4), 3, &t_5), 0)) tn_panic(217, 17062428779, 0, 0);
v4 = t_5;
tn_arr * t_6 = tn_arr_new(0, sizeof(S_cave_field_CavePoint), 17062428780);
v5 = t_6;
tn_arr * t_7 = tn_del_arr_new(0, 0, 4, 5180, 17062428781);
v6 = t_7;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 17062428782, v1, 4);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(((int32_t)v1), 3, &t_8), 0)) tn_panic(217, 17062428782, 0, 0);
int32_t t_9 = t_8;
{
for (v7 = 0; v7 < t_9; v7++) {
int64_t t_10 = v0->f4;
v8 = ((t_10 - INT64_C(1)) + ((int64_t)v7));
int32_t t_11 = v4;
{
for (v9 = 0; v9 < t_11; v9++) {
int64_t t_12 = v0->f3;
v10 = ((t_12 - INT64_C(1)) + ((int64_t)v9));
uint64_t t_13 = v2.f0;
uint64_t t_14 = f__z_cave_field(v8);
uint64_t t_15 = f__y(v10);
v11 = ((t_13 ^ t_14) ^ t_15);
int32_t t_16 = v3;
{
for (v12 = 0; v12 < t_16; v12++) {
int64_t t_17 = v0->f2;
uint64_t t_18 = f__x_cave_field(((t_17 - INT64_C(1)) + ((int64_t)v12)));
v13 = (v11 ^ t_18);
int64_t t_19 = v0->f2;
S_cave_field_CavePoint t_20 = f__middle_cave_field(v2, ((t_19 - INT64_C(1)) + ((int64_t)v12)), v10, v8, v13);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_cave_field_CavePoint));
((S_cave_field_CavePoint *)v5->p)[v5->len++] = t_20;
int32_t t_21;
uint64_t t_22 = f_mix_cave_field((v13 ^ UINT64_C(16377936876142721111)));
uint64_t t_23 = UINT64_C(1000);
if (__builtin_expect(t_23 == 0, 0)) tn_panic(2, 17062428790, 0, 0);
int32_t t_24 = v2.f7;
uint8_t t_25 = ((t_22 % t_23) < ((uint64_t)((int64_t)t_24)));
switch (t_25) {
case INT64_C(1):
{
t_21 = 8;
break;
}
default: {
t_21 = 0;
break;
}
}
v14 = t_21;
{
for (v15 = 0; v15 < 3; v15++) {
uint64_t t_26 = f__way_cave_field(v15);
uint64_t t_27 = f_mix_cave_field((v13 ^ t_26));
uint64_t t_28 = UINT64_C(1000);
if (__builtin_expect(t_28 == 0, 0)) tn_panic(2, 17062428791, 0, 0);
int32_t t_29 = v2.f6;
if (((t_27 % t_28) < ((uint64_t)((int64_t)t_29)))) {
v14 = (v14 | ((int32_t)((uint32_t)1 << (v15 & 31))));
}
}

}

tn_del_alive(v6, 0, 17062428792);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = v14;
}

}

}

}

}

}

if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 17062428796, v1, 4);
int32_t t_30 = ((int32_t)v1);
{
for (v16 = 0; v16 < t_30; v16++) {
int64_t t_31 = v0->f6;
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 17062428797, t_31, 4);
int32_t t_32 = ((int32_t)t_31);
{
for (v17 = 0; v17 < t_32; v17++) {
int64_t t_33 = v0->f5;
if (__builtin_expect((int32_t)t_33 != t_33, 0)) tn_panic(17, 17062428798, t_33, 4);
int32_t t_34 = ((int32_t)t_33);
{
for (v18 = 0; v18 < t_34; v18++) {
tn_arr * t_35 = v0->f9;
tn_arr * t_36 = v0->f7;
int32_t t_37 = t_36->len;
tn_del_alive(t_35, 0, 17062428799);
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow_in(t_35, 4, ks);
((int32_t *)t_35->p)[t_35->len++] = t_37;
tn_arr * t_38 = v0->f10;
tn_arr * t_39 = v0->f8;
int32_t t_40 = t_39->len;
tn_del_alive(t_38, 0, 17062428800);
if (__builtin_expect(t_38->len == t_38->cap, 0)) tn_grow_in(t_38, 4, ks);
((int32_t *)t_38->p)[t_38->len++] = t_40;
{
for (v19 = 0; v19 < 27; v19++) {
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v16, (v19 / 9), &t_41), 0)) tn_panic(217, 17062428802, 0, 0);
int32_t t_42; if (__builtin_expect(__builtin_mul_overflow(t_41, v4, &t_42), 0)) tn_panic(217, 17062428802, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, v17, &t_43), 0)) tn_panic(217, 17062428802, 0, 0);
int32_t t_44 = (v19 / 3);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(t_43, (t_44 % 3), &t_45), 0)) tn_panic(217, 17062428802, 0, 0);
int32_t t_46; if (__builtin_expect(__builtin_mul_overflow(t_45, v3, &t_46), 0)) tn_panic(217, 17062428802, 0, 0);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, v18, &t_47), 0)) tn_panic(217, 17062428802, 0, 0);
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(t_47, (v19 % 3), &t_48), 0)) tn_panic(217, 17062428802, 0, 0);
v20 = t_48;
int64_t t_49 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v5->len, 0)) tn_panic(1, 17062428803, t_49, v5->len);
S_cave_field_CavePoint t_50 = ((S_cave_field_CavePoint *)v5->p)[t_49];
v21 = t_50;
int64_t t_51 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v6->len, 0)) tn_panic(1, 17062428804, t_51, v6->len);
int32_t t_52 = ((int32_t *)v6->p)[t_51];
if (((t_52 & 8) != 0)) {
tn_arr * t_53 = v0->f7;
int64_t t_54 = v21.f0;
int64_t t_55 = v21.f1;
int64_t t_56 = v21.f2;
S_cave_field__Tube t_57 = (S_cave_field__Tube){ .f0 = t_54, .f1 = t_55, .f2 = t_56, .f3 = INT64_C(0), .f4 = INT64_C(0), .f5 = INT64_C(0), .f6 = INT64_C(0) };
if (__builtin_expect(t_53->len == t_53->cap, 0)) tn_grow_in(t_53, sizeof(S_cave_field__Tube), ks);
((S_cave_field__Tube *)t_53->p)[t_53->len++] = t_57;
}
{
for (v22 = 0; v22 < 3; v22++) {
int64_t t_58 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v6->len, 0)) tn_panic(1, 17062428806, t_58, v6->len);
int32_t t_59 = ((int32_t *)v6->p)[t_58];
if (((t_59 & ((int32_t)((uint32_t)1 << (v22 & 31)))) == 0)) {
continue;
}
tn_arr * t_60 = v0->f8;
int32_t t_61;
uint8_t t_62 = (v22 == 0);
switch (t_62) {
case INT64_C(1):
{
t_61 = 1;
break;
}
default: {
int32_t t_63;
uint8_t t_64 = (v22 == 1);
switch (t_64) {
case INT64_C(1):
{
t_63 = v3;
break;
}
default: {
int32_t t_65; if (__builtin_expect(__builtin_mul_overflow(v3, v4, &t_65), 0)) tn_panic(217, 17062428807, 0, 0);
t_63 = t_65;
break;
}
}
t_61 = t_63;
break;
}
}
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(v20, t_61, &t_66), 0)) tn_panic(217, 17062428807, 0, 0);
int64_t t_67 = (int64_t)t_66;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v5->len, 0)) tn_panic(1, 17062428807, t_67, v5->len);
S_cave_field_CavePoint t_68 = ((S_cave_field_CavePoint *)v5->p)[t_67];
S_cave_field__Tube t_69 = f__tube_cave_field(v21, t_68);
if (__builtin_expect(t_60->len == t_60->cap, 0)) tn_grow_in(t_60, sizeof(S_cave_field__Tube), ks);
((S_cave_field__Tube *)t_60->p)[t_60->len++] = t_69;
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

tn_arr * t_70 = v0->f9;
tn_arr * t_71 = v0->f7;
int32_t t_72 = t_71->len;
tn_del_alive(t_70, 0, 17062428813);
if (__builtin_expect(t_70->len == t_70->cap, 0)) tn_grow_in(t_70, 4, ks);
((int32_t *)t_70->p)[t_70->len++] = t_72;
tn_arr * t_73 = v0->f10;
tn_arr * t_74 = v0->f8;
int32_t t_75 = t_74->len;
tn_del_alive(t_73, 0, 17062428814);
if (__builtin_expect(t_73->len == t_73->cap, 0)) tn_grow_in(t_73, 4, ks);
((int32_t *)t_73->p)[t_73->len++] = t_75;
}
static inline int64_t f__in_cap(int64_t v0) {
int64_t t_1 = (- INT64_C(100000));
int64_t t_2 = t_1 > v0 ? t_1 : v0;
int64_t t_3 = INT64_C(100000);
int64_t t_4 = t_3 < t_2 ? t_3 : t_2;
return t_4;
}
static inline int64_t f__depth_cave_field(int64_t v0, int64_t v1) {
int64_t t_1 = ((v1 * v1) - v0);
int64_t t_2 = (INT64_C(2) * v1);
if (__builtin_expect(t_2 == 0, 0)) tn_panic(2, 17062428819, 0, 0);
if (__builtin_expect(t_2 == -1 && t_1 == INT64_MIN, 0)) tn_panic(3, 17062428819, 0, 0);
int64_t t_3 = f__in_cap((t_1 / t_2));
return t_3;
}
static inline int64_t f__square_to(S_cave_field__Tube v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t v4;
int64_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
int64_t t_1 = v0.f0;
v4 = (v1 - t_1);
int64_t t_2 = v0.f1;
v5 = (v2 - t_2);
int64_t t_3 = v0.f2;
v6 = (v3 - t_3);
int64_t t_4 = v0.f3;
int64_t t_5 = v0.f4;
int64_t t_6 = v0.f5;
v7 = (((v4 * t_4) + (v5 * t_5)) + (v6 * t_6));
int64_t t_7 = v0.f6;
if ((v7 >= t_7)) {
int64_t t_8 = v0.f3;
v4 = (v4 - t_8);
int64_t t_9 = v0.f4;
v5 = (v5 - t_9);
int64_t t_10 = v0.f5;
v6 = (v6 - t_10);
} else {
if ((v7 > INT64_C(0))) {
int64_t t_11 = v0.f6;
int64_t t_12 = (v7 * INT64_C(65536));
if (__builtin_expect(t_11 == 0, 0)) tn_panic(2, 17062428832, 0, 0);
if (__builtin_expect(t_11 == -1 && t_12 == INT64_MIN, 0)) tn_panic(3, 17062428832, 0, 0);
v8 = (t_12 / t_11);
int64_t t_13 = v0.f3;
int64_t t_14 = (t_13 * v8);
int64_t t_15 = INT64_C(65536);
v4 = (v4 - (t_14 / t_15));
int64_t t_16 = v0.f4;
int64_t t_17 = (t_16 * v8);
int64_t t_18 = INT64_C(65536);
v5 = (v5 - (t_17 / t_18));
int64_t t_19 = v0.f5;
int64_t t_20 = (t_19 * v8);
int64_t t_21 = INT64_C(65536);
v6 = (v6 - (t_20 / t_21));
}
}
return (((v4 * v4) + (v5 * v5)) + (v6 * v6));
}
static inline int64_t f_lattice_cave_field(S_cave_field_CaveForm v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t v4;
int64_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
int64_t v9;
int64_t v10;
uint64_t v11;
uint64_t v12;
int64_t v13;
uint64_t v14;
uint64_t v15;
uint64_t v16;
int64_t v17;
uint64_t v18;
S_cave_field_CavePoint v19;
int64_t v20;
int64_t t_1 = v0.f1;
uint8_t t_2 = (v2 < t_1);
if (!t_2) {
int64_t t_3 = v0.f2;
t_2 = (v2 >= t_3);
}
if (t_2) {
return (- INT64_C(100000));
}
int32_t t_4 = v0.f3;
v4 = ((int64_t)((int64_t)t_4));
int64_t t_5 = f_floor_of_cave_field(v1, v4);
v5 = t_5;
int64_t t_6 = f_floor_of_cave_field(v2, v4);
v6 = t_6;
int64_t t_7 = f_floor_of_cave_field(v3, v4);
v7 = t_7;
v8 = INT64_C(9223372036854775807);
v9 = INT64_C(9223372036854775807);
int64_t t_8 = (v7 + INT64_C(2));
int64_t t_9 = (v7 - INT64_C(1));
{
for (v10 = t_9; v10 < t_8; v10++) {
uint64_t t_10 = v0.f0;
uint64_t t_11 = f__z_cave_field(v10);
v11 = (t_10 ^ t_11);
uint64_t t_12 = f__z_cave_field(v10);
uint64_t t_13 = f__z_cave_field((v10 + INT64_C(1)));
v12 = (t_12 ^ t_13);
int64_t t_14 = (v6 + INT64_C(2));
int64_t t_15 = (v6 - INT64_C(1));
{
for (v13 = t_15; v13 < t_14; v13++) {
uint64_t t_16 = f__y(v13);
v14 = (v11 ^ t_16);
uint64_t t_17 = f__y(v13);
uint64_t t_18 = f__y((v13 + INT64_C(1)));
v15 = (t_17 ^ t_18);
uint64_t t_19 = f__x_cave_field((v5 - INT64_C(1)));
v16 = (v14 ^ t_19);
int64_t t_20 = (v5 + INT64_C(2));
int64_t t_21 = (v5 - INT64_C(1));
{
for (v17 = t_21; v17 < t_20; v17++) {
v18 = v16;
uint64_t t_22 = f__x_cave_field((v17 + INT64_C(1)));
v16 = (v14 ^ t_22);
S_cave_field_CavePoint t_23 = f__middle_cave_field(v0, v17, v13, v10, v18);
v19 = t_23;
uint64_t t_24 = f_mix_cave_field((v18 ^ UINT64_C(16377936876142721111)));
uint64_t t_25 = UINT64_C(1000);
if (__builtin_expect(t_25 == 0, 0)) tn_panic(2, 17062428862, 0, 0);
int32_t t_26 = v0.f7;
if (((t_24 % t_25) < ((uint64_t)((int64_t)t_26)))) {
int64_t t_27 = f__square_between(v19, v1, v2, v3);
int64_t t_28 = t_27 < v8 ? t_27 : v8;
v8 = t_28;
}
uint64_t t_29 = f_mix_cave_field((v18 ^ UINT64_C(12093438059053515543)));
uint64_t t_30 = UINT64_C(1000);
if (__builtin_expect(t_30 == 0, 0)) tn_panic(2, 17062428863, 0, 0);
int32_t t_31 = v0.f6;
if (((t_29 % t_30) < ((uint64_t)((int64_t)t_31)))) {
S_cave_field_CavePoint t_32 = f__middle_cave_field(v0, (v17 + INT64_C(1)), v13, v10, v16);
S_cave_field__Tube t_33 = f__tube_cave_field(v19, t_32);
int64_t t_34 = f__square_to(t_33, v1, v2, v3);
int64_t t_35 = t_34 < v9 ? t_34 : v9;
v9 = t_35;
}
uint64_t t_36 = f_mix_cave_field((v18 ^ UINT64_C(10898006835210610675)));
uint64_t t_37 = UINT64_C(1000);
if (__builtin_expect(t_37 == 0, 0)) tn_panic(2, 17062428864, 0, 0);
int32_t t_38 = v0.f6;
if (((t_36 % t_37) < ((uint64_t)((int64_t)t_38)))) {
S_cave_field_CavePoint t_39 = f__middle_cave_field(v0, v17, (v13 + INT64_C(1)), v10, (v18 ^ v15));
S_cave_field__Tube t_40 = f__tube_cave_field(v19, t_39);
int64_t t_41 = f__square_to(t_40, v1, v2, v3);
int64_t t_42 = t_41 < v9 ? t_41 : v9;
v9 = t_42;
}
uint64_t t_43 = f_mix_cave_field((v18 ^ UINT64_C(5888146523179883913)));
uint64_t t_44 = UINT64_C(1000);
if (__builtin_expect(t_44 == 0, 0)) tn_panic(2, 17062428865, 0, 0);
int32_t t_45 = v0.f6;
if (((t_43 % t_44) < ((uint64_t)((int64_t)t_45)))) {
S_cave_field_CavePoint t_46 = f__middle_cave_field(v0, v17, v13, (v10 + INT64_C(1)), (v18 ^ v12));
S_cave_field__Tube t_47 = f__tube_cave_field(v19, t_46);
int64_t t_48 = f__square_to(t_47, v1, v2, v3);
int64_t t_49 = t_48 < v9 ? t_48 : v9;
v9 = t_49;
}
}

}

}

}

}

}

int64_t t_50;
uint8_t t_51 = (v8 == INT64_C(9223372036854775807));
switch (t_51) {
case INT64_C(1):
{
t_50 = (- INT64_C(100000));
break;
}
default: {
int32_t t_52 = v0.f5;
int64_t t_53 = f__depth_cave_field(v8, ((int64_t)((int64_t)t_52)));
t_50 = t_53;
break;
}
}
int64_t t_54;
uint8_t t_55 = (v9 == INT64_C(9223372036854775807));
switch (t_55) {
case INT64_C(1):
{
t_54 = (- INT64_C(100000));
break;
}
default: {
int32_t t_56 = v0.f4;
int64_t t_57 = f__depth_cave_field(v9, ((int64_t)((int64_t)t_56)));
t_54 = t_57;
break;
}
}
int64_t t_58 = t_54 > t_50 ? t_54 : t_50;
v20 = t_58;
int64_t t_59 = v0.f1;
int64_t t_60 = v0.f2;
int64_t t_61 = (v2 - t_59);
int64_t t_62 = (t_60 - v2);
int64_t t_63 = t_62 < t_61 ? t_62 : t_61;
int64_t t_64 = t_63 < v20 ? t_63 : v20;
return t_64;
}
static inline int64_t f__square_between(S_cave_field_CavePoint v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t t_1 = v0.f0;
int64_t t_2 = v0.f0;
int64_t t_3 = v0.f1;
int64_t t_4 = v0.f1;
int64_t t_5 = v0.f2;
int64_t t_6 = v0.f2;
return ((((v1 - t_1) * (v1 - t_2)) + ((v2 - t_3) * (v2 - t_4))) + ((v3 - t_5) * (v3 - t_6)));
}
static inline S_cave_field__Tube f__tube_cave_field(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1) {
int64_t v2;
int64_t v3;
int64_t v4;
int64_t t_1 = v1.f0;
int64_t t_2 = v0.f0;
v2 = (t_1 - t_2);
int64_t t_3 = v1.f1;
int64_t t_4 = v0.f1;
v3 = (t_3 - t_4);
int64_t t_5 = v1.f2;
int64_t t_6 = v0.f2;
v4 = (t_5 - t_6);
int64_t t_7 = v0.f0;
int64_t t_8 = v0.f1;
int64_t t_9 = v0.f2;
S_cave_field__Tube t_10 = (S_cave_field__Tube){ .f0 = t_7, .f1 = t_8, .f2 = t_9, .f3 = v2, .f4 = v3, .f5 = v4, .f6 = (((v2 * v2) + (v3 * v3)) + (v4 * v4)) };
return t_10;
}
static inline int64_t f__lattice_cave_field(S_cave_field_Caves * v0, int64_t v1, int64_t v2, int64_t v3) {
S_cave_field_CaveForm v4;
int64_t v5;
int32_t v6;
int64_t v7;
int64_t v8;
int32_t v9;
S_cave_field__Tube v10;
int64_t v11;
int64_t v12;
int64_t v13;
int32_t v14;
S_cave_field_CaveForm t_1 = v0->f0;
v4 = t_1;
int64_t t_2 = v4.f1;
uint8_t t_3 = (v2 < t_2);
if (!t_3) {
int64_t t_4 = v4.f2;
t_3 = (v2 >= t_4);
}
if (t_3) {
return (- INT64_C(100000));
}
int32_t t_5 = v4.f3;
v5 = ((int64_t)((int64_t)t_5));
int64_t t_6 = f_floor_of_cave_field(v3, v5);
int64_t t_7 = v0->f4;
int64_t t_8 = v0->f6;
int64_t t_9 = f_floor_of_cave_field(v2, v5);
int64_t t_10 = v0->f3;
int64_t t_11 = v0->f5;
int64_t t_12 = f_floor_of_cave_field(v1, v5);
int64_t t_13 = v0->f2;
int64_t t_14 = (((((((t_6 - t_7) * t_8) + t_9) - t_10) * t_11) + t_12) - t_13);
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 17062428884, t_14, 4);
v6 = ((int32_t)t_14);
v7 = (- INT64_C(100000));
v8 = INT64_C(9223372036854775807);
tn_arr * t_15 = v0->f9;
int64_t t_16 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 17062428887, t_16, t_15->len);
int32_t t_17 = ((int32_t *)t_15->p)[t_16];
tn_arr * t_18 = v0->f9;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_19), 0)) tn_panic(217, 17062428887, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_18->len, 0)) tn_panic(1, 17062428887, t_20, t_18->len);
int32_t t_21 = ((int32_t *)t_18->p)[t_20];
int32_t t_22 = t_21;
tn_arr *r_23 = v0->f7; int64_t l_23 = r_23 ? r_23->len : 0; void *d_23 = r_23 ? r_23->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_17, t_22, l_23), 1), 1, 1.0)) {
for (v9 = t_17; v9 < t_22; v9++) {
S_cave_field__Tube t_24 = ((S_cave_field__Tube *)d_23)[(int64_t)v9];
v10 = t_24;
int64_t t_25 = v10.f0;
v11 = (v1 - t_25);
int64_t t_26 = v10.f1;
v12 = (v2 - t_26);
int64_t t_27 = v10.f2;
v13 = (v3 - t_27);
int64_t t_28 = (((v11 * v11) + (v12 * v12)) + (v13 * v13));
int64_t t_29 = t_28 < v8 ? t_28 : v8;
v8 = t_29;
}
} else {
for (v9 = t_17; v9 < t_22; v9++) {
tn_arr * t_30 = v0->f7;
int64_t t_31 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 17062428888, t_31, t_30->len);
S_cave_field__Tube t_32 = ((S_cave_field__Tube *)t_30->p)[t_31];
v10 = t_32;
int64_t t_33 = v10.f0;
v11 = (v1 - t_33);
int64_t t_34 = v10.f1;
v12 = (v2 - t_34);
int64_t t_35 = v10.f2;
v13 = (v3 - t_35);
int64_t t_36 = (((v11 * v11) + (v12 * v12)) + (v13 * v13));
int64_t t_37 = t_36 < v8 ? t_36 : v8;
v8 = t_37;
}

}

tn_arr * t_38 = v0->f9;
int64_t t_39 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 17062428894, t_39, t_38->len);
int32_t t_40 = ((int32_t *)t_38->p)[t_39];
tn_arr * t_41 = v0->f9;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_42), 0)) tn_panic(217, 17062428894, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_41->len, 0)) tn_panic(1, 17062428894, t_43, t_41->len);
int32_t t_44 = ((int32_t *)t_41->p)[t_43];
if ((t_40 < t_44)) {
int32_t t_45 = v4.f5;
int64_t t_46 = f__depth_cave_field(v8, ((int64_t)((int64_t)t_45)));
v7 = t_46;
}
v8 = INT64_C(9223372036854775807);
tn_arr * t_47 = v0->f10;
int64_t t_48 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 17062428896, t_48, t_47->len);
int32_t t_49 = ((int32_t *)t_47->p)[t_48];
tn_arr * t_50 = v0->f10;
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_51), 0)) tn_panic(217, 17062428896, 0, 0);
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_50->len, 0)) tn_panic(1, 17062428896, t_52, t_50->len);
int32_t t_53 = ((int32_t *)t_50->p)[t_52];
int32_t t_54 = t_53;
tn_arr *r_55 = v0->f8; int64_t l_55 = r_55 ? r_55->len : 0; void *d_55 = r_55 ? r_55->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_49, t_54, l_55), 1), 1, 1.0)) {
for (v14 = t_49; v14 < t_54; v14++) {
S_cave_field__Tube t_56 = ((S_cave_field__Tube *)d_55)[(int64_t)v14];
int64_t t_57 = f__square_to(t_56, v1, v2, v3);
int64_t t_58 = t_57 < v8 ? t_57 : v8;
v8 = t_58;
}
} else {
for (v14 = t_49; v14 < t_54; v14++) {
tn_arr * t_59 = v0->f8;
int64_t t_60 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 17062428897, t_60, t_59->len);
S_cave_field__Tube t_61 = ((S_cave_field__Tube *)t_59->p)[t_60];
int64_t t_62 = f__square_to(t_61, v1, v2, v3);
int64_t t_63 = t_62 < v8 ? t_62 : v8;
v8 = t_63;
}

}

tn_arr * t_64 = v0->f10;
int64_t t_65 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 17062428899, t_65, t_64->len);
int32_t t_66 = ((int32_t *)t_64->p)[t_65];
tn_arr * t_67 = v0->f10;
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_68), 0)) tn_panic(217, 17062428899, 0, 0);
int64_t t_69 = (int64_t)t_68;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_67->len, 0)) tn_panic(1, 17062428899, t_69, t_67->len);
int32_t t_70 = ((int32_t *)t_67->p)[t_69];
if ((t_66 < t_70)) {
int32_t t_71 = v4.f4;
int64_t t_72 = f__depth_cave_field(v8, ((int64_t)((int64_t)t_71)));
int64_t t_73 = t_72 > v7 ? t_72 : v7;
v7 = t_73;
}
int64_t t_74 = v4.f1;
int64_t t_75 = v4.f2;
int64_t t_76 = (v2 - t_74);
int64_t t_77 = (t_75 - v2);
int64_t t_78 = t_77 < t_76 ? t_77 : t_76;
int64_t t_79 = t_78 < v7 ? t_78 : v7;
return t_79;
}
static inline int64_t f_in_shaft(S_cave_field_CaveShaft v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t v4;
int64_t v5;
int64_t v6;
int32_t t_1 = v0.f5;
v4 = ((int64_t)((int64_t)t_1));
int64_t t_2 = v0.f4;
uint8_t t_3 = (v2 < (t_2 - v4));
if (!t_3) {
int64_t t_4 = v0.f3;
t_3 = (v2 > (t_4 + v4));
}
if (t_3) {
return (- INT64_C(100000));
}
int64_t t_5 = v0.f1;
v5 = (v1 - t_5);
int64_t t_6 = v0.f2;
v6 = (v3 - t_6);
int64_t t_7 = (((v4 * v4) - (v5 * v5)) - (v6 * v6));
int64_t t_8 = (INT64_C(2) * v4);
if (__builtin_expect(t_8 == 0, 0)) tn_panic(2, 17062428908, 0, 0);
if (__builtin_expect(t_8 == -1 && t_7 == INT64_MIN, 0)) tn_panic(3, 17062428908, 0, 0);
int64_t t_9 = v0.f4;
int64_t t_10 = v0.f3;
int64_t t_11 = (v2 - (t_9 - v4));
int64_t t_12 = ((t_10 + v4) - v2);
int64_t t_13 = t_12 < t_11 ? t_12 : t_11;
int64_t t_14 = (t_7 / t_8);
int64_t t_15 = t_13 < t_14 ? t_13 : t_14;
int64_t t_16 = f__in_cap(t_15);
return t_16;
}
static inline int64_t f_in_ball(S_cave_field_CaveBall v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t v4;
int64_t v5;
int64_t v6;
int64_t v7;
int32_t t_1 = v0.f4;
v4 = ((int64_t)((int64_t)t_1));
int64_t t_2 = v0.f1;
v5 = (v1 - t_2);
int64_t t_3 = v0.f2;
v6 = (v2 - t_3);
int64_t t_4 = v0.f3;
v7 = (v3 - t_4);
uint8_t t_5 = (v5 > v4);
if (!t_5) {
t_5 = (v5 < (- v4));
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v6 > v4);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v6 < (- v4));
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v7 > v4);
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = (v7 < (- v4));
}
if (t_9) {
return (- INT64_C(100000));
}
int64_t t_10 = f__depth_cave_field((((v5 * v5) + (v6 * v6)) + (v7 * v7)), v4);
return t_10;
}
static inline int64_t f_at_cave_field(S_cave_field_Caves * v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t v4;
S_cave_field_CaveShaft v5;
S_cave_field_CaveBall v6;
S_cave_field_CaveBall v7;
int64_t t_1 = f__lattice_cave_field(v0, v1, v2, v3);
v4 = t_1;
tn_arr * t_2 = v0->f11;
tn_arr * t_3 = t_2;
int32_t t_4 = t_3->len;
for (int64_t it_3 = 0; it_3 < t_4; it_3++) {
v5 = ((S_cave_field_CaveShaft *)t_3->p)[it_3];
int64_t t_5 = f_in_shaft(v5, v1, v2, v3);
int64_t t_6 = t_5 > v4 ? t_5 : v4;
v4 = t_6;
}


tn_arr * t_7 = v0->f12;
tn_arr * t_8 = t_7;
int32_t t_9 = t_8->len;
for (int64_t it_8 = 0; it_8 < t_9; it_8++) {
v6 = ((S_cave_field_CaveBall *)t_8->p)[it_8];
int64_t t_10 = f_in_ball(v6, v1, v2, v3);
int64_t t_11 = t_10 > v4 ? t_10 : v4;
v4 = t_11;
}


tn_arr * t_12 = v0->f13;
tn_arr * t_13 = t_12;
int32_t t_14 = t_13->len;
for (int64_t it_13 = 0; it_13 < t_14; it_13++) {
v7 = ((S_cave_field_CaveBall *)t_13->p)[it_13];
int64_t t_15 = f_in_ball(v7, v1, v2, v3);
int64_t t_16 = (- t_15);
int64_t t_17 = t_16 < v4 ? t_16 : v4;
v4 = t_17;
}


int64_t t_18 = v0->f1;
if ((t_18 > INT64_C(0))) {
int64_t t_19 = v0->f1;
int64_t t_20 = v1 < 0 ? -v1 : v1;
int64_t t_21 = v2 < 0 ? -v2 : v2;
int64_t t_22 = v3 < 0 ? -v3 : v3;
int64_t t_23 = t_22 > t_21 ? t_22 : t_21;
int64_t t_24 = t_23 > t_20 ? t_23 : t_20;
int64_t t_25 = (t_19 - t_24);
int64_t t_26 = t_25 < v4 ? t_25 : v4;
v4 = t_26;
}
return v4;
}
static inline int32_t f__bucket_cave_index(int32_t v0, int64_t v1, int64_t v2, int64_t v3, int32_t v4) {
uint64_t t_1 = f_mix_cave_field(((uint64_t)((((v1 * INT64_C(73856093)) ^ (v2 * INT64_C(19349663))) ^ (v3 * INT64_C(83492791))) ^ ((int64_t)v0))));
uint64_t t_2 = (t_1 & ((uint64_t)(((int64_t)v4) - INT64_C(1))));
if (__builtin_expect(t_2 > INT32_MAX, 0)) tn_panic(117, 17079205898, t_2, 4);
return ((int32_t)t_2);
}
static inline S_cave_index__Reach f__reach_cave_index(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1, int32_t v2) {
int64_t v3;
int32_t v4;
int32_t v5;
int64_t t_1 = v1.f0;
int64_t t_2 = v0.f0;
int64_t t_3 = v1.f1;
int64_t t_4 = v0.f1;
int64_t t_5 = v1.f2;
int64_t t_6 = v0.f2;
int64_t t_7 = (t_3 - t_4);
int64_t t_8 = (t_5 - t_6);
int64_t t_9 = t_8 > t_7 ? t_8 : t_7;
int64_t t_10 = (t_1 - t_2);
int64_t t_11 = t_9 > t_10 ? t_9 : t_10;
v3 = t_11;
v4 = 0;
for (;;) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_12), 0)) tn_panic(217, 17079205909, 0, 0);
if (!(((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (t_12 & 63))) < v3)) break;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_13), 0)) tn_panic(217, 17079205909, 0, 0);
v4 = t_13;
}


int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_14), 0)) tn_panic(217, 17079205910, 0, 0);
v5 = t_14;
int64_t t_15 = v0.f0;
int64_t t_16 = v0.f1;
int64_t t_17 = v0.f2;
int64_t t_18 = v1.f0;
int64_t t_19 = v1.f1;
int64_t t_20 = v1.f2;
S_cave_index__Reach t_21 = (S_cave_index__Reach){ .f0 = v4, .f1 = (t_15 >> (v5 & 63)), .f2 = (t_16 >> (v5 & 63)), .f3 = (t_17 >> (v5 & 63)), .f4 = (t_18 >> (v5 & 63)), .f5 = (t_19 >> (v5 & 63)), .f6 = (t_20 >> (v5 & 63)) };
return t_21;
}
static tn_arr * f_build_cave_index(tn_arr * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
tn_arr * v4;
S_cave_field_CaveShaft v5;
int64_t v6;
int64_t v7;
S_cave_field_CaveBall v8;
int64_t v9;
int32_t v10;
tn_arr * v11;
tn_arr * v12;
int32_t v13;
S_cave_index__Reach v14;
int64_t v15;
int64_t v16;
int64_t v17;
tn_arr * v18;
int32_t v19;
int32_t v20;
int32_t v21;
int32_t v22;
int32_t v23;
int32_t v24;
v3 = 0;
for (;;) {
if (!(((int32_t)((uint32_t)1 << (v3 & 31))) < v2)) break;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_1), 0)) tn_panic(217, 17079205916, 0, 0);
v3 = t_1;
}


tn_arr * t_2 = tn_arr_new(0, sizeof(S_cave_index__Reach), 17079205917);
v4 = t_2;
tn_arr * t_3 = v0;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) {
v5 = ((S_cave_field_CaveShaft *)t_3->p)[it_3];
int32_t t_4 = v5.f5;
v6 = ((int64_t)((int64_t)t_4));
v7 = (v6 + INT64_C(100000));
int64_t t_5 = v5.f1;
int64_t t_6 = v5.f4;
int64_t t_7 = v5.f2;
int64_t t_8 = v5.f1;
int64_t t_9 = v5.f3;
int64_t t_10 = v5.f2;
S_cave_index__Reach t_11 = f__reach_cave_index(((S_cave_field_CavePoint){ .f0 = (t_5 - v7), .f1 = (t_6 - v6), .f2 = (t_7 - v7) }), ((S_cave_field_CavePoint){ .f0 = (t_8 + v7), .f1 = (t_9 + v6), .f2 = (t_10 + v7) }), v3);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_cave_index__Reach));
((S_cave_index__Reach *)v4->p)[v4->len++] = t_11;
}


tn_arr * t_12 = v1;
for (int64_t it_12 = 0; it_12 < t_12->len; it_12++) {
v8 = ((S_cave_field_CaveBall *)t_12->p)[it_12];
int32_t t_13 = v8.f4;
v9 = ((int64_t)((int64_t)t_13));
int64_t t_14 = v8.f1;
int64_t t_15 = v8.f2;
int64_t t_16 = v8.f3;
int64_t t_17 = v8.f1;
int64_t t_18 = v8.f2;
int64_t t_19 = v8.f3;
S_cave_index__Reach t_20 = f__reach_cave_index(((S_cave_field_CavePoint){ .f0 = (t_14 - v9), .f1 = (t_15 - v9), .f2 = (t_16 - v9) }), ((S_cave_field_CavePoint){ .f0 = (t_17 + v9), .f1 = (t_18 + v9), .f2 = (t_19 + v9) }), v3);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_cave_index__Reach));
((S_cave_index__Reach *)v4->p)[v4->len++] = t_20;
}


v10 = 1;
for (;;) {
int32_t t_21 = v4->len;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(t_21, 4, &t_22), 0)) tn_panic(217, 17079205932, 0, 0);
if (!(v10 < t_22)) break;
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(v10, 2, &t_23), 0)) tn_panic(217, 17079205932, 0, 0);
v10 = t_23;
}


int32_t t_24; if (__builtin_expect(__builtin_add_overflow(3, v10, &t_24), 0)) tn_panic(217, 17079205933, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 1, &t_25), 0)) tn_panic(217, 17079205933, 0, 0);
tn_arr * t_26 = tn_del_arr_fill(t_25, &(int32_t){ 0 }, 4, 5180, 17079205933);
v11 = t_26;
tn_arr * t_27 = tn_del_arr_new(0, 0, 4, 5180, 17079205934);
v12 = t_27;
int32_t t_28 = v4->len;
int32_t t_29 = t_28;
{
for (v13 = 0; v13 < t_29; v13++) {
int64_t t_30 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v4->len, 0)) tn_panic(1, 17079205936, t_30, v4->len);
S_cave_index__Reach t_31 = ((S_cave_index__Reach *)v4->p)[t_30];
v14 = t_31;
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v11->len, 0)) tn_panic(1, 17079205937, t_32, v11->len);
int32_t t_33 = ((int32_t *)v11->p)[t_32];
int32_t t_34 = v14.f0;
((int32_t *)v11->p)[t_32] = (t_33 | ((int32_t)((uint32_t)1 << (t_34 & 31))));
int64_t t_35 = v14.f3;
int64_t t_36 = v14.f6;
int64_t t_37 = (t_36 + INT64_C(1));
{
for (v15 = t_35; v15 < t_37; v15++) {
int64_t t_38 = v14.f2;
int64_t t_39 = v14.f5;
int64_t t_40 = (t_39 + INT64_C(1));
{
for (v16 = t_38; v16 < t_40; v16++) {
int64_t t_41 = v14.f1;
int64_t t_42 = v14.f4;
int64_t t_43 = (t_42 + INT64_C(1));
{
for (v17 = t_41; v17 < t_43; v17++) {
int32_t t_44 = v14.f0;
int32_t t_45 = f__bucket_cave_index(t_44, v17, v16, v15, v10);
tn_del_alive(v12, 0, 17079205941);
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
((int32_t *)v12->p)[v12->len++] = t_45;
tn_del_alive(v12, 0, 17079205942);
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
((int32_t *)v12->p)[v12->len++] = v13;
}

}

}

}

}

}

}

}

int64_t t_46 = (int64_t)1;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v11->len, 0)) tn_panic(1, 17079205947, t_46, v11->len);
((int32_t *)v11->p)[t_46] = v3;
int64_t t_47 = (int64_t)2;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v11->len, 0)) tn_panic(1, 17079205948, t_47, v11->len);
((int32_t *)v11->p)[t_47] = v10;
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_48), 0)) tn_panic(217, 17079205949, 0, 0);
tn_arr * t_49 = tn_del_arr_fill(t_48, &(int32_t){ 0 }, 4, 5180, 17079205949);
v18 = t_49;
int32_t t_50 = v12->len;
int32_t t_51 = (t_50 / 2);
int64_t l_52 = v12->len; void *d_52 = (void *)v12->p;
int64_t l_53 = v18->len; void *d_53 = (void *)v18->p;
int64_t t_54 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_54, (int64_t)(0) * 2, ((int64_t)(t_51) - 1) * 2 + 1, l_52), 1), 1, 1.0)) {
for (v19 = 0; v19 < t_51; v19++) {
int32_t t_55 = ((int32_t *)d_52)[((int64_t)v19 * (int64_t)2)];
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, 1, &t_56), 0)) tn_panic(217, 17079205950, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_53, 0)) tn_panic(1, 17079205950, t_57, l_53);
int32_t t_58 = ((int32_t *)d_53)[t_57];
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 17079205950, 0, 0);
((int32_t *)d_53)[t_57] = t_59;
}
} else {
for (v19 = 0; v19 < t_51; v19++) {
int64_t t_60 = ((int64_t)v19 * (int64_t)2);
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_52, 0)) tn_panic(1, 17079205950, t_60, l_52);
int32_t t_61 = ((int32_t *)d_52)[t_60];
int32_t t_62; if (__builtin_expect(__builtin_add_overflow(t_61, 1, &t_62), 0)) tn_panic(217, 17079205950, 0, 0);
int64_t t_63 = (int64_t)t_62;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_53, 0)) tn_panic(1, 17079205950, t_63, l_53);
int32_t t_64 = ((int32_t *)d_53)[t_63];
int32_t t_65; if (__builtin_expect(__builtin_add_overflow(t_64, 1, &t_65), 0)) tn_panic(217, 17079205950, 0, 0);
((int32_t *)d_53)[t_63] = t_65;
}

}

int32_t t_66 = v10;
int64_t l_67 = v18->len; void *d_67 = (void *)v18->p;
int64_t t_68 = 1;
int64_t t_69 = INT64_C(0) + t_68;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_69, 0, t_66, l_67) && tn_fits(INT64_C(0), 0, t_66, l_67), 1), 1, 1.0)) {
for (v20 = 0; v20 < t_66; v20++) {
int64_t t_70 = ((int64_t)v20 + (int64_t)1);
int32_t t_71 = ((int32_t *)d_67)[t_70];
int32_t t_72 = ((int32_t *)d_67)[(int64_t)v20];
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(t_71, t_72, &t_73), 0)) tn_panic(217, 17079205951, 0, 0);
((int32_t *)d_67)[t_70] = t_73;
}
} else {
for (v20 = 0; v20 < t_66; v20++) {
int64_t t_74 = ((int64_t)v20 + (int64_t)1);
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_67, 0)) tn_panic(1, 17079205951, t_74, l_67);
int32_t t_75 = ((int32_t *)d_67)[t_74];
int64_t t_76 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_67, 0)) tn_panic(1, 17079205951, t_76, l_67);
int32_t t_77 = ((int32_t *)d_67)[t_76];
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(t_75, t_77, &t_78), 0)) tn_panic(217, 17079205951, 0, 0);
((int32_t *)d_67)[t_74] = t_78;
}

}

int32_t t_79; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_79), 0)) tn_panic(217, 17079205952, 0, 0);
int32_t t_80 = t_79;
int64_t l_81 = v11->len; void *d_81 = (void *)v11->p;
int64_t l_82 = v18->len; void *d_82 = (void *)v18->p;
int64_t t_83 = 3;
int64_t t_84 = INT64_C(0) + t_83;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_84, 0, t_80) && tn_fits(t_84, 0, t_80, l_81) && tn_fits(INT64_C(0), 0, t_80, l_82), 1), 1, 1.0)) {
for (v21 = 0; v21 < t_80; v21++) {
int64_t t_85 = ((int64_t)3 + (int64_t)v21);
int32_t t_86 = ((int32_t *)d_82)[(int64_t)v21];
((int32_t *)d_81)[t_85] = t_86;
}
} else {
for (v21 = 0; v21 < t_80; v21++) {
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(3, v21, &t_87), 0)) tn_panic(217, 17079205952, 0, 0);
int64_t t_88 = (int64_t)t_87;
int64_t t_89 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_82, 0)) tn_panic(1, 17079205952, t_89, l_82);
int32_t t_90 = ((int32_t *)d_82)[t_89];
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_81, 0)) tn_panic(1, 17079205952, t_88, l_81);
((int32_t *)d_81)[t_88] = t_90;
}

}

int32_t t_91 = v12->len;
int32_t t_92 = (t_91 / 2);
{
for (v22 = 0; v22 < t_92; v22++) {
tn_del_alive(v11, 0, 17079205953);
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, 4);
((int32_t *)v11->p)[v11->len++] = 0;
}

}

int32_t t_93 = v12->len;
int32_t t_94 = (t_93 / 2);
int64_t l_95 = v12->len; void *d_95 = (void *)v12->p;
int64_t l_96 = v18->len; void *d_96 = (void *)v18->p;
int64_t l_97 = v11->len; void *d_97 = (void *)v11->p;
int64_t t_98 = INT64_C(0) * 2;
int64_t t_99 = INT64_C(0) * 2;
int64_t t_100 = 1;
int64_t t_101 = t_99 + t_100;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_98, (int64_t)(0) * 2, ((int64_t)(t_94) - 1) * 2 + 1, l_95) && tn_fits(t_101, (int64_t)(0) * 2, ((int64_t)(t_94) - 1) * 2 + 1, l_95), 1), 1, 1.0)) {
for (v23 = 0; v23 < t_94; v23++) {
int32_t t_102 = ((int32_t *)d_95)[((int64_t)v23 * (int64_t)2)];
v24 = t_102;
int32_t t_103; if (__builtin_expect(__builtin_add_overflow(3, v10, &t_103), 0)) tn_panic(217, 17079205956, 0, 0);
int32_t t_104; if (__builtin_expect(__builtin_add_overflow(t_103, 1, &t_104), 0)) tn_panic(217, 17079205956, 0, 0);
int64_t t_105 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_96, 0)) tn_panic(1, 17079205956, t_105, l_96);
int32_t t_106 = ((int32_t *)d_96)[t_105];
int32_t t_107; if (__builtin_expect(__builtin_add_overflow(t_104, t_106, &t_107), 0)) tn_panic(217, 17079205956, 0, 0);
int64_t t_108 = (int64_t)t_107;
int32_t t_109 = ((int32_t *)d_95)[(((int64_t)v23 * (int64_t)2) + (int64_t)1)];
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)l_97, 0)) tn_panic(1, 17079205956, t_108, l_97);
((int32_t *)d_97)[t_108] = t_109;
int64_t t_110 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_96, 0)) tn_panic(1, 17079205957, t_110, l_96);
int32_t t_111 = ((int32_t *)d_96)[t_110];
int32_t t_112; if (__builtin_expect(__builtin_add_overflow(t_111, 1, &t_112), 0)) tn_panic(217, 17079205957, 0, 0);
((int32_t *)d_96)[t_110] = t_112;
}
} else {
for (v23 = 0; v23 < t_94; v23++) {
int64_t t_113 = ((int64_t)v23 * (int64_t)2);
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)l_95, 0)) tn_panic(1, 17079205955, t_113, l_95);
int32_t t_114 = ((int32_t *)d_95)[t_113];
v24 = t_114;
int32_t t_115; if (__builtin_expect(__builtin_add_overflow(3, v10, &t_115), 0)) tn_panic(217, 17079205956, 0, 0);
int32_t t_116; if (__builtin_expect(__builtin_add_overflow(t_115, 1, &t_116), 0)) tn_panic(217, 17079205956, 0, 0);
int64_t t_117 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)l_96, 0)) tn_panic(1, 17079205956, t_117, l_96);
int32_t t_118 = ((int32_t *)d_96)[t_117];
int32_t t_119; if (__builtin_expect(__builtin_add_overflow(t_116, t_118, &t_119), 0)) tn_panic(217, 17079205956, 0, 0);
int64_t t_120 = (int64_t)t_119;
int64_t t_121 = (((int64_t)v23 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)l_95, 0)) tn_panic(1, 17079205956, t_121, l_95);
int32_t t_122 = ((int32_t *)d_95)[t_121];
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_97, 0)) tn_panic(1, 17079205956, t_120, l_97);
((int32_t *)d_97)[t_120] = t_122;
int64_t t_123 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)l_96, 0)) tn_panic(1, 17079205957, t_123, l_96);
int32_t t_124 = ((int32_t *)d_96)[t_123];
int32_t t_125; if (__builtin_expect(__builtin_add_overflow(t_124, 1, &t_125), 0)) tn_panic(217, 17079205957, 0, 0);
((int32_t *)d_96)[t_123] = t_125;
}

}

return v11;
}
static inline int32_t f__bucket_of(tn_arr * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4) {
int32_t v5;
int64_t t_1 = (int64_t)1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17079205973, t_1, v0->len);
int32_t t_2 = ((int32_t *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, v1, &t_3), 0)) tn_panic(217, 17079205973, 0, 0);
v5 = t_3;
int64_t t_4 = (int64_t)2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17079205974, t_4, v0->len);
int32_t t_5 = ((int32_t *)v0->p)[t_4];
int32_t t_6 = f__bucket_cave_index(v1, (v2 >> (v5 & 63)), (v3 >> (v5 & 63)), (v4 >> (v5 & 63)), t_5);
return t_6;
}
static inline int64_t f__changed_cave_index(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6) {
int64_t v7;
int64_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_cave_field_CaveBall v14;
int64_t v15;
v7 = v6;
v8 = INT64_C(100000);
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 17079205981, t_1, v2->len);
int32_t t_2 = ((int32_t *)v2->p)[t_1];
v9 = t_2;
v10 = 0;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
for (;;) {
if (!(v9 != 0)) break;
if (((v9 & 1) == 1)) {
int32_t t_6 = f__bucket_of(v2, v10, v3, v4, v5);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(3, t_6, &t_7), 0)) tn_panic(217, 17079205985, 0, 0);
v11 = t_7;
int64_t t_8 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 17079205986, t_8, l_3);
int32_t t_9 = ((int32_t *)d_3)[t_8];
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_10), 0)) tn_panic(217, 17079205986, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 17079205986, t_11, l_3);
int32_t t_12 = ((int32_t *)d_3)[t_11];
int32_t t_13 = t_12;
{
for (v12 = t_9; v12 < t_13; v12++) {
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_3, 0)) tn_panic(1, 17079205987, t_14, l_3);
int32_t t_15 = ((int32_t *)d_3)[t_14];
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(3, t_15, &t_16), 0)) tn_panic(217, 17079205987, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 17079205987, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v12, &t_18), 0)) tn_panic(217, 17079205987, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 17079205987, t_19, l_3);
int32_t t_20 = ((int32_t *)d_3)[t_19];
v13 = t_20;
int32_t t_21 = v0->len;
if ((v13 < t_21)) {
int64_t t_22 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_4, 0)) tn_panic(1, 17079205988, t_22, l_4);
S_cave_field_CaveShaft t_23 = ((S_cave_field_CaveShaft *)d_4)[t_22];
int64_t t_24 = f_in_shaft(t_23, v3, v4, v5);
int64_t t_25 = t_24 > v7 ? t_24 : v7;
v7 = t_25;
} else {
int32_t t_26 = v0->len;
int64_t t_27 = ((int64_t)v13 - (int64_t)t_26);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_5, 0)) tn_panic(1, 17079205989, t_27, l_5);
S_cave_field_CaveBall t_28 = ((S_cave_field_CaveBall *)d_5)[t_27];
v14 = t_28;
int64_t t_29 = f_in_ball(v14, v3, v4, v5);
v15 = t_29;
uint8_t t_30 = v14.f5;
if (t_30) {
int64_t t_31 = (- v15);
int64_t t_32 = t_31 < v8 ? t_31 : v8;
v8 = t_32;
} else {
int64_t t_33 = v15 > v7 ? v15 : v7;
v7 = t_33;
}
}
}

}

}
v9 = (v9 >> (1 & 31));
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_34), 0)) tn_panic(217, 17079205996, 0, 0);
v10 = t_34;
}


int64_t t_35 = v8 < v7 ? v8 : v7;
return t_35;
}
static S_cave_index_Probe * f_probe_cave_index(S_cave_field_CaveForm v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_cave_field_CavePoint v4) {
int64_t v5;
int32_t t_1 = v0.f3;
v5 = ((int64_t)((int64_t)t_1));
int64_t t_2 = v4.f0;
int64_t t_3 = f_floor_of_cave_field(t_2, v5);
int64_t t_4 = v4.f1;
int64_t t_5 = f_floor_of_cave_field(t_4, v5);
int64_t t_6 = v4.f2;
int64_t t_7 = f_floor_of_cave_field(t_6, v5);
S_cave_index_Probe * t_8 = tn_alloc(sizeof(S_cave_index_Probe));
t_8->f0 = v0;
t_8->f1 = v1;
t_8->f2 = v2;
t_8->f3 = v3;
t_8->f4 = t_3;
t_8->f5 = t_5;
t_8->f6 = t_7;
t_8->f7 = 0;
t_8->f8 = ((tn_enum *)&tags[1]);
return t_8;
}
static inline int64_t f_at_cave_index(S_cave_index_Probe * v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t v4;
int64_t v5;
int64_t v6;
int64_t v7;
S_cave_field_CavePoint v8;
S_cave_field_Caves * v9;
int32_t t_1 = v0->f0.f3;
v4 = ((int64_t)((int64_t)t_1));
int64_t t_2 = f_floor_of_cave_field(v1, v4);
v5 = t_2;
int64_t t_3 = f_floor_of_cave_field(v2, v4);
v6 = t_3;
int64_t t_4 = f_floor_of_cave_field(v3, v4);
v7 = t_4;
int64_t t_5 = v0->f4;
uint8_t t_6 = (v5 != t_5);
if (!t_6) {
int64_t t_7 = v0->f5;
t_6 = (v6 != t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
int64_t t_9 = v0->f6;
t_8 = (v7 != t_9);
}
if (t_8) {
v0->f4 = v5;
v0->f5 = v6;
v0->f6 = v7;
v0->f7 = 0;
v0->f8 = ((tn_enum *)&tags[1]);
}
int32_t t_10 = v0->f7;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 17079206036, 0, 0);
v0->f7 = t_11;
int32_t t_12 = v0->f7;
if ((t_12 == 4)) {
v8 = ((S_cave_field_CavePoint){ .f0 = v1, .f1 = v2, .f2 = v3 });
S_cave_field_CaveForm t_13 = v0->f0;
S_cave_field_Caves * t_14 = f_plain_cave_field(t_13, v8, v8);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_3ea962c4));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_22e85e26));
#endif
t_15->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_3ea962c4 *)t_15)->f0 = t_14;
#else
((V_22e85e26 *)t_15)->f0 = t_14;
#endif
v0->f8 = t_15;
}
tn_enum * t_16 = v0->f8;
tn_enum * t_17 = t_16;
switch (t_17->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_3ea962c4 *)t_17)->f0;
#else
v9 = ((V_22e85e26 *)t_17)->f0;
#endif
tn_arr * t_18 = v0->f1;
tn_arr * t_19 = v0->f2;
tn_arr * t_20 = v0->f3;
int64_t t_21 = f_at_cave_field(v9, v1, v2, v3);
int64_t t_22 = f__changed_cave_index(t_18, t_19, t_20, v1, v2, v3, t_21);
return t_22;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
tn_arr * t_23 = v0->f1;
tn_arr * t_24 = v0->f2;
tn_arr * t_25 = v0->f3;
S_cave_field_CaveForm t_26 = v0->f0;
int64_t t_27 = f_lattice_cave_field(t_26, v1, v2, v3);
int64_t t_28 = f__changed_cave_index(t_23, t_24, t_25, v1, v2, v3, t_27);
return t_28;
}
static inline uint8_t f__in_world_cave_index(int64_t v0, int64_t v1, int64_t v2) {
int64_t t_1 = v0 < 0 ? -v0 : v0;
int64_t t_2 = v1 < 0 ? -v1 : v1;
int64_t t_3 = v2 < 0 ? -v2 : v2;
int64_t t_4 = t_3 > t_2 ? t_3 : t_2;
int64_t t_5 = t_4 > t_1 ? t_4 : t_1;
return (t_5 <= INT64_C(1000000000));
}
static inline uint8_t f__empty_at(S_cave_index_Probe * v0, int64_t v1, int64_t v2, int64_t v3) {
uint8_t t_1 = f__in_world_cave_index(v1, v2, v3);
uint8_t t_2 = t_1;
if (t_2) {
int64_t t_3 = f_at_cave_index(v0, v1, v2, v3);
t_2 = (t_3 > INT64_C(0));
}
return t_2;
}
static inline int32_t f_stand_cave_index(S_cave_index_Probe * v0, S_cave_index_CaveBody v1, S_cave_field_CavePoint v2) {
int64_t v3;
int64_t v4;
int64_t v5;
int32_t v6;
int64_t v7;
int64_t v8;
int32_t t_1 = v1.f0;
v3 = ((int64_t)((int64_t)t_1));
int64_t t_2 = v2.f1;
int32_t t_3 = v1.f1;
v4 = (t_2 + ((int64_t)t_3));
int64_t t_4 = v2.f1;
v5 = t_4;
for (;;) {
if (!1) break;
{
for (v6 = 0; v6 < 9; v6++) {
int64_t t_5 = v2.f0;
int64_t t_6 = ((int64_t)v6);
int64_t t_7 = INT64_C(3);
v7 = (t_5 + (((t_6 % t_7) - INT64_C(1)) * v3));
int64_t t_8 = v2.f2;
int64_t t_9 = ((int64_t)v6);
int64_t t_10 = INT64_C(3);
v8 = (t_8 + (((t_9 / t_10) - INT64_C(1)) * v3));
uint8_t t_11 = f__empty_at(v0, v7, v5, v8);
if ((!t_11)) {
return 0;
}
}

}

if ((v5 == v4)) {
break;
}
int32_t t_12 = v1.f3;
int64_t t_13 = (v5 + ((int64_t)t_12));
int64_t t_14 = v4 < t_13 ? v4 : t_13;
v5 = t_14;
}


int32_t t_15;
uint8_t t_16 = f_has_floor_cave_index(v0, v1, v2);
uint8_t t_17 = t_16;
switch (t_17) {
case INT64_C(1):
{
t_15 = 2;
break;
}
default: {
t_15 = 0;
break;
}
}
return (1 | t_15);
}
static inline uint8_t f_has_floor_cave_index(S_cave_index_Probe * v0, S_cave_index_CaveBody v1, S_cave_field_CavePoint v2) {
int32_t v3;
int64_t v4;
int64_t t_1 = v2.f0;
int64_t t_2 = v2.f1;
int64_t t_3 = v2.f2;
uint8_t t_4 = f__empty_at(v0, t_1, t_2, t_3);
if ((!t_4)) {
return 0;
}
int32_t t_5 = v1.f2;
int32_t t_6 = v1.f3;
if (__builtin_expect(t_6 == 0, 0)) tn_panic(2, 17079206095, 0, 0);
if (__builtin_expect(t_6 == -1 && t_5 == INT32_MIN, 0)) tn_panic(3, 17079206095, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow((t_5 / t_6), 1, &t_7), 0)) tn_panic(217, 17079206095, 0, 0);
int32_t t_8 = t_7;
{
for (v3 = 1; v3 < t_8; v3++) {
int64_t t_9 = v2.f1;
int32_t t_10 = v1.f3;
v4 = (t_9 - (((int64_t)((int64_t)v3)) * ((int64_t)t_10)));
int64_t t_11 = v2.f0;
int64_t t_12 = v2.f2;
uint8_t t_13 = f__in_world_cave_index(t_11, v4, t_12);
uint8_t t_14 = t_13;
if (t_14) {
int64_t t_15 = v2.f0;
int64_t t_16 = v2.f2;
int64_t t_17 = f_at_cave_index(v0, t_15, v4, t_16);
t_14 = (t_17 <= INT64_C(0));
}
if (t_14) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f_before_cave_plan(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1) {
uint8_t t_1;
int64_t t_2 = v0.f0;
int64_t t_3 = v1.f0;
uint8_t t_4 = (t_2 != t_3);
switch (t_4) {
case INT64_C(1):
{
int64_t t_5 = v0.f0;
int64_t t_6 = v1.f0;
t_1 = (t_5 < t_6);
break;
}
default: {
uint8_t t_7;
int64_t t_8 = v0.f1;
int64_t t_9 = v1.f1;
uint8_t t_10 = (t_8 != t_9);
switch (t_10) {
case INT64_C(1):
{
int64_t t_11 = v0.f1;
int64_t t_12 = v1.f1;
t_7 = (t_11 < t_12);
break;
}
default: {
int64_t t_13 = v0.f2;
int64_t t_14 = v1.f2;
t_7 = (t_13 < t_14);
break;
}
}
t_1 = t_7;
break;
}
}
return t_1;
}
static inline uint8_t f_is_same_cave_plan(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
uint8_t t_3 = (t_1 == t_2);
if (t_3) {
int64_t t_4 = v0.f1;
int64_t t_5 = v1.f1;
t_3 = (t_4 == t_5);
}
uint8_t t_6 = t_3;
if (t_6) {
int64_t t_7 = v0.f2;
int64_t t_8 = v1.f2;
t_6 = (t_7 == t_8);
}
return t_6;
}
static inline S_cave_field_CavePoint f__key_cave_plan(int64_t v0, int64_t v1, int64_t v2) {
return ((S_cave_field_CavePoint){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline int32_t f__find_cave_plan(int32_t v0, void * v1, S_cave_field_CavePoint v2) {
int32_t v3;
int32_t v4;
int32_t v5;
v3 = 0;
v4 = v0;
for (;;) {
if (!(v3 < v4)) break;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t_1), 0)) tn_panic(217, 17095983118, 0, 0);
v5 = (t_1 / 2);
S_cave_field_CavePoint t_2 = ((S_cave_field_CavePoint (*)(void *, int32_t))*(void **)v1)(v1, v5);
uint8_t t_3 = f_before_cave_plan(t_2, v2);
if (t_3) {
v3 = (v5 + 1);
} else {
v4 = v5;
}
}


int32_t t_4;
uint8_t t_5 = (v3 < v0);
if (t_5) {
S_cave_field_CavePoint t_6 = ((S_cave_field_CavePoint (*)(void *, int32_t))*(void **)v1)(v1, v3);
uint8_t t_7 = f_is_same_cave_plan(t_6, v2);
t_5 = t_7;
}
uint8_t t_8 = t_5;
switch (t_8) {
case INT64_C(1):
{
t_4 = v3;
break;
}
default: {
t_4 = ((-1) - v3);
break;
}
}
return t_4;
}
static inline int64_t f__limit_cave_plan(S_cave_plan_CaveFar v0, int32_t v1) {
int64_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
int32_t t_3 = v0.f0;
t_1 = ((int64_t)t_3);
break;
}
default: {
int64_t t_4;
uint8_t t_5 = (v1 == 1);
switch (t_5) {
case INT64_C(1):
{
int32_t t_6 = v0.f1;
t_4 = ((int64_t)t_6);
break;
}
default: {
int64_t t_7;
uint8_t t_8 = (v1 == 2);
switch (t_8) {
case INT64_C(1):
{
int32_t t_9 = v0.f2;
t_7 = ((int64_t)t_9);
break;
}
default: {
int32_t t_10 = v0.f3;
t_7 = ((int64_t)t_10);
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
static inline uint8_t f_is_sound_cave_plan(S_cave_plan_CaveFar v0) {
int32_t v1;
int32_t t_1 = v0.f4;
uint8_t t_2 = (t_1 < 0);
if (!t_2) {
int32_t t_3 = v0.f4;
t_2 = (t_3 > 4);
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v0.f5;
t_4 = (t_5 < 0);
}
uint8_t t_6 = t_4;
if (!t_6) {
int32_t t_7 = v0.f5;
t_6 = (t_7 > 4);
}
if (t_6) {
return 0;
}
{
for (v1 = 0; v1 < 4; v1++) {
int64_t t_8 = f__limit_cave_plan(v0, v1);
uint8_t t_9 = (t_8 < INT64_C(1));
if (!t_9) {
int64_t t_10 = f__limit_cave_plan(v0, v1);
t_9 = (t_10 > INT64_C(128));
}
uint8_t t_11 = t_9;
if (!t_11) {
uint8_t t_12 = (v1 > 0);
if (t_12) {
int64_t t_13 = f__limit_cave_plan(v0, v1);
int64_t t_14 = f__limit_cave_plan(v0, (v1 - 1));
t_12 = (t_13 <= t_14);
}
t_11 = t_12;
}
if (t_11) {
return 0;
}
}

}

return 1;
}
static inline int32_t f_detail_cave_plan(S_cave_plan_CaveFar v0, int64_t v1, int64_t v2) {
int32_t v3;
v3 = 0;
for (;;) {
int32_t t_1 = v0.f4;
uint8_t t_2 = (v3 < t_1);
if (t_2) {
uint8_t t_3 = (v3 == 4);
if (!t_3) {
int64_t t_4 = f__limit_cave_plan(v0, v3);
t_3 = (v1 >= t_4);
}
t_2 = t_3;
}
if (!t_2) break;
v3 = (v3 + 1);
}


int32_t t_5 = v0.f4;
uint8_t t_6 = (v2 > ((int64_t)t_5));
if (!t_6) {
t_6 = (((int64_t)v3) == v2);
}
if (t_6) {
return v3;
}
if ((((int64_t)v3) > v2)) {
int32_t t_7;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 17095983142, v2, 4);
int64_t t_8 = f__limit_cave_plan(v0, ((int32_t)v2));
int32_t t_9 = v0.f5;
uint8_t t_10 = (v1 < (t_8 + ((int64_t)t_9)));
switch (t_10) {
case INT64_C(1):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 17095983142, v2, 4);
t_7 = ((int32_t)v2);
break;
}
default: {
t_7 = v3;
break;
}
}
return t_7;
}
int32_t t_11;
int64_t t_12 = f__limit_cave_plan(v0, v3);
int32_t t_13 = v0.f5;
uint8_t t_14 = (v1 >= (t_12 + ((int64_t)t_13)));
switch (t_14) {
case INT64_C(1):
{
t_11 = ((int32_t)v2);
break;
}
default: {
t_11 = v3;
break;
}
}
return t_11;
}
static inline int64_t f__far_cave_plan(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
int64_t t_3 = (t_1 - t_2);
int64_t t_4 = t_3 < 0 ? -t_3 : t_3;
int64_t t_5 = v0.f1;
int64_t t_6 = v1.f1;
int64_t t_7 = (t_5 - t_6);
int64_t t_8 = t_7 < 0 ? -t_7 : t_7;
int64_t t_9 = v0.f2;
int64_t t_10 = v1.f2;
int64_t t_11 = (t_9 - t_10);
int64_t t_12 = t_11 < 0 ? -t_11 : t_11;
int64_t t_13 = t_12 > t_8 ? t_12 : t_8;
int64_t t_14 = t_13 > t_4 ? t_13 : t_4;
return t_14;
}
static tn_arr * f_details_cave_plan(tn_arr * v0, tn_arr * v1, S_cave_field_CavePoint v2, tn_arr * v3) {
S_cave_plan_CaveFar v4;
tn_arr * v5;
int32_t v6;
v4 = ((S_cave_plan_CaveFar){ .f0 = 2, .f1 = 4, .f2 = 8, .f3 = 16, .f4 = 2, .f5 = 1 });
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_del_arr_fill(t_1, &(int32_t){ 0 }, 4, 5180, 17095983150);
v5 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v5->len; void *d_6 = (void *)v5->p;
int64_t l_7 = v0->len; void *d_7 = (void *)v0->p;
int64_t l_8 = v3->len; void *d_8 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6) && tn_fits(INT64_C(0), 0, t_4, l_7) && tn_fits(INT64_C(0), 0, t_4, l_8), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_4; v6++) {
uint8_t t_9 = ((tn_u8 *)d_5)[(int64_t)v6];
if ((!t_9)) {
int64_t t_10 = (int64_t)v6;
S_cave_field_CavePoint t_11 = ((S_cave_field_CavePoint *)d_7)[(int64_t)v6];
int64_t t_12 = f__far_cave_plan(t_11, v2);
int64_t t_13;
int32_t t_14 = ((int32_t *)d_8)[(int64_t)v6];
uint8_t t_15 = (t_14 < 0);
switch (t_15) {
case INT64_C(1):
{
t_13 = INT64_C(3);
break;
}
default: {
int32_t t_16 = ((int32_t *)d_8)[(int64_t)v6];
t_13 = ((int64_t)t_16);
break;
}
}
int32_t t_17 = f_detail_cave_plan(v4, t_12, t_13);
((int32_t *)d_6)[t_10] = t_17;
}
}
} else {
for (v6 = 0; v6 < t_4; v6++) {
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_5, 0)) tn_panic(1, 17095983151, t_18, l_5);
uint8_t t_19 = ((tn_u8 *)d_5)[t_18];
if ((!t_19)) {
int64_t t_20 = (int64_t)v6;
int64_t t_21 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_7, 0)) tn_panic(1, 17095983151, t_21, l_7);
S_cave_field_CavePoint t_22 = ((S_cave_field_CavePoint *)d_7)[t_21];
int64_t t_23 = f__far_cave_plan(t_22, v2);
int64_t t_24;
int64_t t_25 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_8, 0)) tn_panic(1, 17095983151, t_25, l_8);
int32_t t_26 = ((int32_t *)d_8)[t_25];
uint8_t t_27 = (t_26 < 0);
switch (t_27) {
case INT64_C(1):
{
t_24 = INT64_C(3);
break;
}
default: {
int64_t t_28 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_8, 0)) tn_panic(1, 17095983151, t_28, l_8);
int32_t t_29 = ((int32_t *)d_8)[t_28];
t_24 = ((int64_t)t_29);
break;
}
}
int32_t t_30 = f_detail_cave_plan(v4, t_23, t_24);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_6, 0)) tn_panic(1, 17095983151, t_20, l_6);
((int32_t *)d_6)[t_20] = t_30;
}
}

}

return v5;
}
static inline int32_t f_find_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1) {
int32_t v2;
int32_t t_1 = v0->len;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_find_lambda_cave_plan;
*(tn_arr * *)((char *)t_2 + 8) = v0;
int32_t t_3 = f__find_cave_plan(t_1, t_2, v1);
return t_3;
}
static inline S_cave_plan_CaveSlot f__slot_cave_plan(S_cave_plan_CaveSlot v0, uint64_t v1, int32_t v2) {
S_cave_field_CavePoint t_1 = v0.f0;
uint64_t t_2 = v0.f2;
int32_t t_3 = v0.f3;
int32_t t_4 = v0.f5;
return ((S_cave_plan_CaveSlot){ .f0 = t_1, .f1 = v1, .f2 = t_2, .f3 = t_3, .f4 = v2, .f5 = t_4 });
}
static inline uint64_t f__next_cave_plan(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983178, t_1, v0->len);
uint64_t t_2 = ((uint64_t *)v0->p)[t_1];
((uint64_t *)v0->p)[t_1] = (t_2 + UINT64_C(1));
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983179, t_3, v0->len);
uint64_t t_4 = ((uint64_t *)v0->p)[t_3];
return t_4;
}
static tn_arr * f__around_cave_plan(S_cave_plan_CaveStream v0, S_cave_field_CavePoint v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
int64_t v7;
S_cave_field_CavePoint v8;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5184, 17095983184);
v2 = t_1;
int32_t t_2 = v0.f0;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(0, t_2, &t_3), 0)) tn_panic(217, 17095983185, 0, 0);
int32_t t_4 = v0.f0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 17095983185, 0, 0);
int32_t t_6 = t_5;
{
for (v3 = t_3; v3 < t_6; v3++) {
int32_t t_7 = v0.f1;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(0, t_7, &t_8), 0)) tn_panic(217, 17095983185, 0, 0);
int32_t t_9 = v0.f1;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 17095983185, 0, 0);
int32_t t_11 = t_10;
{
for (v4 = t_8; v4 < t_11; v4++) {
int32_t t_12 = v0.f0;
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(0, t_12, &t_13), 0)) tn_panic(217, 17095983185, 0, 0);
int32_t t_14 = v0.f0;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 17095983185, 0, 0);
int32_t t_16 = t_15;
{
for (v5 = t_13; v5 < t_16; v5++) {
int64_t t_17 = (int64_t)((uint64_t)((int64_t)(((((int64_t)v3) * ((int64_t)v3)) + (((int64_t)v4) * ((int64_t)v4))) + (((int64_t)v5) * ((int64_t)v5)))) << (18 & 63));
int64_t t_18 = (t_17 | ((int64_t)((uint64_t)(((int64_t)v3) + INT64_C(32)) << (12 & 63)))) | ((int64_t)((uint64_t)(((int64_t)v4) + INT64_C(32)) << (6 & 63)));
tn_del_alive(v2, 0, 17095983185);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((int64_t *)v2->p)[v2->len++] = (t_18 | (((int64_t)v5) + INT64_C(32)));
}

}

}

}

}

}

tn_sort(v2, 6);
tn_arr * t_19 = tn_arr_new(0, sizeof(S_cave_field_CavePoint), 17095983187);
v6 = t_19;
tn_arr * t_20 = v2;
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) {
v7 = ((int64_t *)t_20->p)[it_20];
int64_t t_21 = v1.f0;
int64_t t_22 = v1.f1;
int64_t t_23 = v1.f2;
S_cave_field_CavePoint t_24 = f__key_cave_plan(((t_21 + ((v7 >> (12 & 63)) & INT64_C(63))) - INT64_C(32)), ((t_22 + ((v7 >> (6 & 63)) & INT64_C(63))) - INT64_C(32)), ((t_23 + (v7 & INT64_C(63))) - INT64_C(32)));
v8 = t_24;
int64_t t_25 = v8.f0;
int64_t t_26 = t_25 < 0 ? -t_25 : t_25;
int64_t t_27 = v8.f1;
int64_t t_28 = t_27 < 0 ? -t_27 : t_27;
int64_t t_29 = v8.f2;
int64_t t_30 = t_29 < 0 ? -t_29 : t_29;
int64_t t_31 = t_30 > t_28 ? t_30 : t_28;
int64_t t_32 = t_31 > t_26 ? t_31 : t_26;
if ((t_32 <= INT64_C(1000000000))) {
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_cave_field_CavePoint));
((S_cave_field_CavePoint *)v6->p)[v6->len++] = v8;
}
}


return v6;
}
static tn_arr * f__in_order_cave_plan(tn_arr * v0) {
S_cave_field_CavePoint v1;
tn_arr * v2;
S_cave_field_CavePoint v3;
S_cave_field_CavePoint v4;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
S_cave_field_CavePoint *p_1 = x_1->p;
tn_arr *t_1 = tn_arr_new(n_1, sizeof(S_cave_field_CavePoint), 17095983195);
S_cave_field_CavePoint *o_1 = t_1->p;
struct c_mesh_reduce_956 c_mesh_reduce_956 = { p_1, o_1 };
if (tn_par(w_mesh_reduce_862, &c_mesh_reduce_956, sizeof c_mesh_reduce_956, n_1, 4, 0)) {
} else {
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v1 = p_1[i_1];
o_1[i_1] = v1;
}
}
v2 = t_1;
c_mesh_reduce_957 q_2 = { 0 };
s_mesh_reduce_95(&q_2, v2, 1);
return v2;
}
static inline uint8_t f__has_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1) {
int32_t v2;
int32_t t_1 = v0->len;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f__has_lambda;
*(tn_arr * *)((char *)t_2 + 8) = v0;
int32_t t_3 = f__find_cave_plan(t_1, t_2, v1);
return (t_3 >= 0);
}
static tn_arr * f__joined_cave_plan(tn_arr * v0, tn_arr * v1) {
S_cave_plan_CaveSlot v2;
S_cave_plan_CaveSlot v3;
tn_arr * v4;
int32_t v5;
S_cave_plan_CaveSlot v6;
c_mesh_reduce_958 q_1 = { 0 };
s_mesh_reduce_96(&q_1, v1, 1);
tn_arr * t_2 = tn_arr_new(0, sizeof(S_cave_plan_CaveSlot), 17095983203);
v4 = t_2;
v5 = 0;
tn_arr * t_3 = v0;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) {
v6 = ((S_cave_plan_CaveSlot *)t_3->p)[it_3];
for (;;) {
int32_t t_4 = v1->len;
uint8_t t_5 = (v5 < t_4);
if (t_5) {
int64_t t_6 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 17095983206, t_6, v1->len);
S_cave_field_CavePoint t_7 = ((S_cave_plan_CaveSlot *)v1->p)[t_6].f0;
S_cave_field_CavePoint t_8 = v6.f0;
uint8_t t_9 = f_before_cave_plan(t_7, t_8);
t_5 = t_9;
}
if (!t_5) break;
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 17095983207, t_10, v1->len);
S_cave_plan_CaveSlot t_11 = ((S_cave_plan_CaveSlot *)v1->p)[t_10];
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v4->p)[v4->len++] = t_11;
v5 = (v5 + 1);
}


if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v4->p)[v4->len++] = v6;
}


for (;;) {
int32_t t_12 = v1->len;
if (!(v5 < t_12)) break;
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 17095983213, t_13, v1->len);
S_cave_plan_CaveSlot t_14 = ((S_cave_plan_CaveSlot *)v1->p)[t_13];
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v4->p)[v4->len++] = t_14;
v5 = (v5 + 1);
}


return v4;
}
static tn_arr * f_stream_cave_plan(tn_arr * v0, S_cave_plan_CaveStream v1, S_cave_field_CavePoint v2, uint64_t v3, int32_t v4, tn_arr * v5, tn_arr * v6) {
tn_arr * v7;
tn_arr * v8;
tn_arr * v9;
tn_arr * v10;
S_cave_plan_CaveSlot v11;
int32_t v12;
tn_arr * v13;
S_cave_field_CavePoint v14;
int32_t v15;
S_cave_plan_CaveSlot v16;
tn_arr * t_1 = f__around_cave_plan(v1, v2);
v7 = t_1;
for (;;) {
int32_t t_2 = v7->len;
int32_t t_3 = v1.f2;
if (!(t_2 > t_3)) break;
if (__builtin_expect(v7->len == 0, 0)) tn_panic(4, 17095983222, 0, 0);
S_cave_field_CavePoint t_4 = ((S_cave_field_CavePoint *)v7->p)[--v7->len];
}


tn_arr * t_5 = f__in_order_cave_plan(v7);
v8 = t_5;
tn_arr * t_6 = tn_arr_new(0, sizeof(S_cave_plan_CaveSlot), 17095983224);
v9 = t_6;
tn_arr * t_7 = tn_arr_new(0, sizeof(S_cave_plan_CaveSlot), 17095983225);
v10 = t_7;
tn_arr * t_8 = v0;
for (int64_t it_8 = 0; it_8 < t_8->len; it_8++) {
v11 = ((S_cave_plan_CaveSlot *)t_8->p)[it_8];
int32_t t_9 = v9->len;
int32_t t_10 = v1.f4;
uint8_t t_11 = (t_9 < t_10);
if (t_11) {
S_cave_field_CavePoint t_12 = v11.f0;
uint8_t t_13 = f__has_cave_plan(v8, t_12);
t_11 = (!t_13);
}
if (t_11) {
uint64_t t_14 = v11.f1;
S_cave_plan_CaveSlot t_15 = f__slot_cave_plan(v11, t_14, 4);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v9->p)[v9->len++] = t_15;
} else {
if (__builtin_expect(v10->len == v10->cap, 0)) tn_grow(v10, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v10->p)[v10->len++] = v11;
}
}


int32_t t_16 = v9->len;
v12 = t_16;
tn_arr * t_17 = tn_arr_new(0, sizeof(S_cave_plan_CaveSlot), 17095983230);
v13 = t_17;
tn_arr * t_18 = v7;
for (int64_t it_18 = 0; it_18 < t_18->len; it_18++) {
v14 = ((S_cave_field_CavePoint *)t_18->p)[it_18];
int32_t t_19 = f_find_cave_plan(v10, v14);
v15 = t_19;
S_cave_plan_CaveSlot t_20;
uint8_t t_21 = (v15 >= 0);
switch (t_21) {
case INT64_C(1):
{
int64_t t_22 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v10->len, 0)) tn_panic(1, 17095983233, t_22, v10->len);
S_cave_plan_CaveSlot t_23 = ((S_cave_plan_CaveSlot *)v10->p)[t_22];
t_20 = t_23;
break;
}
default: {
uint64_t t_24 = f__next_cave_plan(v5);
t_20 = ((S_cave_plan_CaveSlot){ .f0 = v14, .f1 = t_24, .f2 = v3, .f3 = v4, .f4 = 0, .f5 = 0 });
break;
}
}
v16 = t_20;
int32_t t_25 = v16.f4;
uint8_t t_26 = (t_25 == 0);
if (t_26) {
int32_t t_27 = v9->len;
int32_t t_28 = v1.f3;
t_26 = ((t_27 - v12) < t_28);
}
if (t_26) {
uint64_t t_29 = v16.f1;
S_cave_plan_CaveSlot t_30 = f__slot_cave_plan(v16, t_29, 2);
v16 = t_30;
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v9->p)[v9->len++] = v16;
}
if ((v15 >= 0)) {
int64_t t_31 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v10->len, 0)) tn_panic(1, 17095983238, t_31, v10->len);
((S_cave_plan_CaveSlot *)v10->p)[t_31] = v16;
} else {
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v13->p)[v13->len++] = v16;
}
}


tn_arr * t_32 = f__joined_cave_plan(v10, v13);
tn_arr * t_33 = f__told_cave_plan(v9, t_32, v6);
return t_33;
}
static tn_arr * f__told_cave_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
S_cave_plan_CaveSlot v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
int32_t t_2 = v0->len;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 17095983243, t_1, v2->len);
((int32_t *)v2->p)[t_1] = t_2;
tn_arr * t_3 = v1;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) {
v3 = ((S_cave_plan_CaveSlot *)t_3->p)[it_3];
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_cave_plan_CaveSlot), ks);
((S_cave_plan_CaveSlot *)v0->p)[v0->len++] = v3;
}


return v0;
}
static tn_arr * f_keep_cave_plan(tn_arr * v0, S_cave_plan_CaveStream v1, S_cave_field_CavePoint v2, uint64_t v3, int32_t v4, S_cave_plan_CaveFar v5, uint8_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10) {
tn_arr * v11;
S_cave_plan_CaveSlot v12;
int32_t v13;
S_cave_field_CavePoint v14;
int32_t v15;
tn_arr * v16;
tn_arr * v17;
int32_t v18;
S_cave_plan_CaveSlot v19;
int32_t v20;
tn_arr * v21;
int32_t v22;
S_cave_field_CavePoint v23;
int32_t v24;
S_cave_plan_CaveSlot v25;
int32_t v26;
int32_t v27;
int32_t v28;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_cave_field_CavePoint), 17095983254);
v11 = t_1;
tn_arr * t_2 = v0;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) {
v12 = ((S_cave_plan_CaveSlot *)t_2->p)[it_2];
int32_t t_3 = v12.f5;
if ((t_3 > 0)) {
S_cave_field_CavePoint t_4 = v12.f0;
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, sizeof(S_cave_field_CavePoint));
((S_cave_field_CavePoint *)v11->p)[v11->len++] = t_4;
}
}


int32_t t_5 = v11->len;
int32_t t_6 = v1.f2;
if ((t_5 > t_6)) {
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v10->len, 0)) tn_panic(1, 17095983257, t_7, v10->len);
((int32_t *)v10->p)[t_7] = (-1);
tn_arr * t_8 = tn_arr_new(0, sizeof(S_cave_plan_CaveSlot), 17095983258);
return t_8;
}
int32_t t_9 = v11->len;
v13 = t_9;
tn_arr * t_10;
int32_t t_11 = v7->len;
uint8_t t_12 = (t_11 > 0);
switch (t_12) {
case INT64_C(1):
{
t_10 = v7;
break;
}
default: {
tn_arr * t_13 = f__around_cave_plan(v1, v2);
t_10 = t_13;
break;
}
}
tn_arr * t_14 = t_10;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) {
v14 = ((S_cave_field_CavePoint *)t_14->p)[it_14];
int32_t t_15 = v7->len;
uint8_t t_16 = (t_15 == 0);
if (t_16) {
int32_t t_17 = v11->len;
int32_t t_18 = v1.f2;
t_16 = (t_17 >= t_18);
}
if (t_16) {
break;
}
int32_t t_19 = f_find_cave_plan(v0, v14);
v15 = t_19;
uint8_t t_20 = (v15 < 0);
if (!t_20) {
int64_t t_21 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983264, t_21, v0->len);
int32_t t_22 = ((S_cave_plan_CaveSlot *)v0->p)[t_21].f5;
t_20 = (t_22 == 0);
}
if (t_20) {
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, sizeof(S_cave_field_CavePoint));
((S_cave_field_CavePoint *)v11->p)[v11->len++] = v14;
}
}


tn_arr * t_23 = f__in_order_cave_plan(v11);
v16 = t_23;
tn_arr * t_24 = tn_arr_new(0, sizeof(S_cave_plan_CaveSlot), 17095983267);
v17 = t_24;
int32_t t_25 = v0->len;
int32_t t_26 = t_25;
{
for (v18 = 0; v18 < t_26; v18++) {
int64_t t_27 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983269, t_27, v0->len);
S_cave_plan_CaveSlot t_28 = ((S_cave_plan_CaveSlot *)v0->p)[t_27];
v19 = t_28;
S_cave_field_CavePoint t_29 = v19.f0;
uint8_t t_30 = f__has_cave_plan(v16, t_29);
if (t_30) {
int32_t t_31 = v19.f4;
if (((t_31 & 4) != 0)) {
int64_t t_32 = (int64_t)v18;
uint64_t t_33 = f__next_cave_plan(v9);
int32_t t_34 = v19.f4;
S_cave_plan_CaveSlot t_35 = f__slot_cave_plan(v19, t_33, (t_34 & (~4)));
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983270, t_32, v0->len);
((S_cave_plan_CaveSlot *)v0->p)[t_32] = t_35;
}
} else {
int32_t t_36 = v19.f4;
uint8_t t_37 = ((t_36 & 4) == 0);
if (t_37) {
int32_t t_38 = v17->len;
int32_t t_39 = v1.f4;
t_37 = (t_38 < t_39);
}
if (t_37) {
int64_t t_40 = (int64_t)v18;
uint64_t t_41 = f__next_cave_plan(v9);
int32_t t_42 = v19.f4;
S_cave_plan_CaveSlot t_43 = f__slot_cave_plan(v19, t_41, ((t_42 & 1) | 4));
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983271, t_40, v0->len);
((S_cave_plan_CaveSlot *)v0->p)[t_40] = t_43;
S_cave_field_CavePoint t_44 = v19.f0;
int64_t t_45 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983272, t_45, v0->len);
uint64_t t_46 = ((S_cave_plan_CaveSlot *)v0->p)[t_45].f1;
int32_t t_47 = v19.f3;
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v17->p)[v17->len++] = ((S_cave_plan_CaveSlot){ .f0 = t_44, .f1 = t_46, .f2 = v3, .f3 = t_47, .f4 = 4, .f5 = 0 });
}
}
}

}

int32_t t_48 = v17->len;
v20 = t_48;
tn_arr * t_49 = tn_arr_new(0, sizeof(S_cave_plan_CaveSlot), 17095983276);
v21 = t_49;
int32_t t_50 = v11->len;
int32_t t_51 = t_50;
{
for (v22 = 0; v22 < t_51; v22++) {
int64_t t_52 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v11->len, 0)) tn_panic(1, 17095983278, t_52, v11->len);
S_cave_field_CavePoint t_53 = ((S_cave_field_CavePoint *)v11->p)[t_52];
v23 = t_53;
int32_t t_54 = f_find_cave_plan(v0, v23);
v24 = t_54;
uint8_t t_55 = (v24 < 0);
if (t_55) {
int32_t t_56 = v0->len;
int32_t t_57 = v21->len;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(t_56, t_57, &t_58), 0)) tn_panic(217, 17095983280, 0, 0);
int32_t t_59 = v1.f2;
t_55 = (t_58 >= t_59);
}
if (t_55) {
continue;
}
S_cave_plan_CaveSlot t_60;
uint8_t t_61 = (v24 >= 0);
switch (t_61) {
case INT64_C(1):
{
int64_t t_62 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983281, t_62, v0->len);
S_cave_plan_CaveSlot t_63 = ((S_cave_plan_CaveSlot *)v0->p)[t_62];
t_60 = t_63;
break;
}
default: {
uint64_t t_64 = f__next_cave_plan(v9);
t_60 = ((S_cave_plan_CaveSlot){ .f0 = v23, .f1 = t_64, .f2 = v3, .f3 = v4, .f4 = 0, .f5 = 0 });
break;
}
}
v25 = t_60;
int32_t t_65;
int32_t t_66 = v8->len;
uint8_t t_67 = (t_66 > 0);
switch (t_67) {
case INT64_C(1):
{
int32_t t_68 = v7->len;
#if __SIZEOF_POINTER__ == 8
void * t_69 = tn_alloc(16);
#else
void * t_69 = tn_alloc(12);
#endif
*(void **)t_69 = (void *)f_keep_lambda;
*(tn_arr * *)((char *)t_69 + 8) = v7;
int32_t t_70 = f__find_cave_plan(t_68, t_69, v23);
t_65 = t_70;
break;
}
default: {
t_65 = (-1);
break;
}
}
v27 = t_65;
int32_t t_71;
uint8_t t_72 = (v27 >= 0);
switch (t_72) {
case INT64_C(1):
{
int64_t t_73 = (int64_t)v27;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v8->len, 0)) tn_panic(1, 17095983283, t_73, v8->len);
int32_t t_74 = ((int32_t *)v8->p)[t_73];
t_71 = t_74;
break;
}
default: {
int32_t t_75;
uint8_t t_76 = v6;
switch (t_76) {
case INT64_C(1):
{
int64_t t_77 = f__far_cave_plan(v23, v2);
int32_t t_78 = v25.f3;
int32_t t_79 = f_detail_cave_plan(v5, t_77, ((int64_t)t_78));
t_75 = t_79;
break;
}
default: {
t_75 = v4;
break;
}
}
t_71 = t_75;
break;
}
}
v28 = t_71;
int32_t t_80 = v25.f3;
if ((t_80 != v28)) {
uint64_t t_81 = f__next_cave_plan(v9);
int32_t t_82 = v25.f5;
v25 = ((S_cave_plan_CaveSlot){ .f0 = v23, .f1 = t_81, .f2 = v3, .f3 = v28, .f4 = 0, .f5 = t_82 });
}
int32_t t_83 = v25.f4;
uint8_t t_84 = (t_83 == 0);
if (t_84) {
int32_t t_85 = v17->len;
int32_t t_86 = v1.f3;
t_84 = ((t_85 - v20) < t_86);
}
if (t_84) {
uint64_t t_87 = f__next_cave_plan(v9);
S_cave_plan_CaveSlot t_88 = f__slot_cave_plan(v25, t_87, 2);
v25 = t_88;
uint64_t t_89 = v25.f1;
int32_t t_90 = v25.f3;
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v17->p)[v17->len++] = ((S_cave_plan_CaveSlot){ .f0 = v23, .f1 = t_89, .f2 = v3, .f3 = t_90, .f4 = 2, .f5 = 0 });
}
if ((v24 >= 0)) {
int64_t t_91 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983289, t_91, v0->len);
((S_cave_plan_CaveSlot *)v0->p)[t_91] = v25;
} else {
if (__builtin_expect(v21->len == v21->cap, 0)) tn_grow(v21, sizeof(S_cave_plan_CaveSlot));
((S_cave_plan_CaveSlot *)v21->p)[v21->len++] = v25;
}
}

}

tn_arr * t_92 = f__joined_cave_plan(v0, v21);
tn_arr * t_93 = f__told_cave_plan(v17, t_92, v10);
return t_93;
}
static void f_renew_cave_plan(tn_arr * v0, uint64_t v1, int32_t v2, tn_arr * v3) {
int32_t v4;
S_cave_plan_CaveSlot v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) {
S_cave_plan_CaveSlot t_4 = ((S_cave_plan_CaveSlot *)d_3)[(int64_t)v4];
v5 = t_4;
uint8_t t_5 = (v2 >= 0);
if (t_5) {
int32_t t_6 = v5.f3;
t_5 = (t_6 == v2);
}
if (t_5) {
continue;
}
int64_t t_7 = (int64_t)v4;
S_cave_field_CavePoint t_8 = v5.f0;
uint64_t t_9 = f__next_cave_plan(v3);
int32_t t_10;
uint8_t t_11 = (v2 >= 0);
switch (t_11) {
case INT64_C(1):
{
t_10 = v2;
break;
}
default: {
int32_t t_12 = v5.f3;
t_10 = t_12;
break;
}
}
int32_t t_13 = v5.f5;
((S_cave_plan_CaveSlot *)d_3)[t_7] = ((S_cave_plan_CaveSlot){ .f0 = t_8, .f1 = t_9, .f2 = v1, .f3 = t_10, .f4 = 0, .f5 = t_13 });
}
} else {
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_14 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983297, t_14, l_3);
S_cave_plan_CaveSlot t_15 = ((S_cave_plan_CaveSlot *)d_3)[t_14];
v5 = t_15;
uint8_t t_16 = (v2 >= 0);
if (t_16) {
int32_t t_17 = v5.f3;
t_16 = (t_17 == v2);
}
if (t_16) {
continue;
}
int64_t t_18 = (int64_t)v4;
S_cave_field_CavePoint t_19 = v5.f0;
uint64_t t_20 = f__next_cave_plan(v3);
int32_t t_21;
uint8_t t_22 = (v2 >= 0);
switch (t_22) {
case INT64_C(1):
{
t_21 = v2;
break;
}
default: {
int32_t t_23 = v5.f3;
t_21 = t_23;
break;
}
}
int32_t t_24 = v5.f5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983299, t_18, l_3);
((S_cave_plan_CaveSlot *)d_3)[t_18] = ((S_cave_plan_CaveSlot){ .f0 = t_19, .f1 = t_20, .f2 = v1, .f3 = t_21, .f4 = 0, .f5 = t_24 });
}

}

}
static tn_arr * f_hold_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1, uint64_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
S_cave_plan_CaveSlot v6;
uint8_t v7;
int32_t t_1 = f_find_cave_plan(v0, v1);
v5 = t_1;
if ((v5 < 0)) {
uint64_t t_2 = f__next_cave_plan(v4);
tn_arr * t_3 = tn_arr_new(1, sizeof(S_cave_plan_CaveSlot), 17095983306);
((S_cave_plan_CaveSlot *)t_3->p)[0] = ((S_cave_plan_CaveSlot){ .f0 = v1, .f1 = t_2, .f2 = v2, .f3 = v3, .f4 = 0, .f5 = 1 });
tn_arr * t_4 = f__joined_cave_plan(v0, t_3);
return t_4;
}
int64_t t_5 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983307, t_5, v0->len);
S_cave_plan_CaveSlot t_6 = ((S_cave_plan_CaveSlot *)v0->p)[t_5];
v6 = t_6;
int32_t t_7 = v6.f4;
v7 = ((t_7 & 4) != 0);
int64_t t_8 = (int64_t)v5;
uint64_t t_9;
uint8_t t_10 = v7;
switch (t_10) {
case INT64_C(1):
{
uint64_t t_11 = f__next_cave_plan(v4);
t_9 = t_11;
break;
}
default: {
uint64_t t_12 = v6.f1;
t_9 = t_12;
break;
}
}
uint64_t t_13 = v6.f2;
int32_t t_14 = v6.f3;
int32_t t_15 = v6.f4;
int32_t t_16 = v6.f5;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 17095983309, 0, 0);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983309, t_8, v0->len);
((S_cave_plan_CaveSlot *)v0->p)[t_8] = ((S_cave_plan_CaveSlot){ .f0 = v1, .f1 = t_9, .f2 = t_13, .f3 = t_14, .f4 = (t_15 & (~4)), .f5 = t_17 });
return v0;
}
static void f_let_go_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1) {
int32_t v2;
S_cave_plan_CaveSlot v3;
int32_t t_1 = f_find_cave_plan(v0, v1);
v2 = t_1;
if ((v2 < 0)) {
return;
}
int64_t t_2 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983315, t_2, v0->len);
S_cave_plan_CaveSlot t_3 = ((S_cave_plan_CaveSlot *)v0->p)[t_2];
v3 = t_3;
int64_t t_4 = (int64_t)v2;
uint64_t t_5 = v3.f1;
uint64_t t_6 = v3.f2;
int32_t t_7 = v3.f3;
int32_t t_8 = v3.f4;
int32_t t_9 = v3.f5;
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 17095983316, 0, 0);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983316, t_4, v0->len);
((S_cave_plan_CaveSlot *)v0->p)[t_4] = ((S_cave_plan_CaveSlot){ .f0 = v1, .f1 = t_5, .f2 = t_6, .f3 = t_7, .f4 = t_8, .f5 = t_10 });
}
static inline int32_t f_answer_cave_plan(tn_arr * v0, S_cave_plan_CaveSlot v1, int32_t v2, tn_arr * v3) {
int32_t v4;
S_cave_plan_CaveSlot v5;
S_cave_field_CavePoint t_1 = v1.f0;
int32_t t_2 = f_find_cave_plan(v0, t_1);
v4 = t_2;
uint8_t t_3 = (v4 < 0);
if (!t_3) {
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983326, t_4, v0->len);
uint64_t t_5 = ((S_cave_plan_CaveSlot *)v0->p)[t_4].f1;
uint64_t t_6 = v1.f1;
t_3 = (t_5 != t_6);
}
uint8_t t_7 = t_3;
if (!t_7) {
uint8_t t_8 = (v2 != 1);
if (t_8) {
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983326, t_9, v0->len);
int32_t t_10 = ((S_cave_plan_CaveSlot *)v0->p)[t_9].f3;
int32_t t_11 = v1.f3;
t_8 = (t_10 != t_11);
}
t_7 = t_8;
}
uint8_t t_12 = t_7;
if (!t_12) {
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983326, t_13, v0->len);
int32_t t_14 = ((S_cave_plan_CaveSlot *)v0->p)[t_13].f4;
int32_t t_15 = v1.f4;
t_12 = ((t_14 & t_15) == 0);
}
if (t_12) {
return (-1);
}
if ((v2 == 2)) {
return (-2);
}
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983328, t_16, v0->len);
S_cave_plan_CaveSlot t_17 = ((S_cave_plan_CaveSlot *)v0->p)[t_16];
v5 = t_17;
if ((v2 == 1)) {
int64_t t_18 = (int64_t)v4;
uint64_t t_19 = f__next_cave_plan(v3);
int32_t t_20 = v5.f4;
S_cave_plan_CaveSlot t_21 = f__slot_cave_plan(v5, t_19, (t_20 & 1));
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983329, t_18, v0->len);
((S_cave_plan_CaveSlot *)v0->p)[t_18] = t_21;
} else {
int32_t t_22 = v1.f4;
if ((t_22 == 2)) {
int64_t t_23 = (int64_t)v4;
uint64_t t_24 = v5.f1;
S_cave_plan_CaveSlot t_25 = f__slot_cave_plan(v5, t_24, 1);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983329, t_23, v0->len);
((S_cave_plan_CaveSlot *)v0->p)[t_23] = t_25;
} else {
int32_t t_26;
int32_t t_27 = v5.f5;
uint8_t t_28 = (t_27 > 0);
switch (t_28) {
case INT64_C(1):
{
t_26 = (-1);
break;
}
default: {
t_26 = v4;
break;
}
}
return t_26;
}
}
return (-2);
}
static void f_counted_cave_plan(tn_arr * v0, tn_arr * v1) {
S_cave_plan_CaveSlot v2;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v2 = ((S_cave_plan_CaveSlot *)t_1->p)[it_1];
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983334, t_4, l_3);
int32_t t_5 = ((int32_t *)d_3)[t_4];
int32_t t_6 = v2.f4;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_5, (t_6 & 1), &t_7), 0)) tn_panic(217, 17095983334, 0, 0);
((int32_t *)d_3)[t_4] = t_7;
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983335, t_8, l_3);
int32_t t_9 = ((int32_t *)d_3)[t_8];
int32_t t_10 = v2.f4;
int32_t t_11 = (t_10 & 2);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_9, (t_11 / 2), &t_12), 0)) tn_panic(217, 17095983335, 0, 0);
((int32_t *)d_3)[t_8] = t_12;
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983336, t_13, l_3);
int32_t t_14 = ((int32_t *)d_3)[t_13];
int32_t t_15 = v2.f4;
int32_t t_16 = (t_15 & 4);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_14, (t_16 / 4), &t_17), 0)) tn_panic(217, 17095983336, 0, 0);
((int32_t *)d_3)[t_13] = t_17;
int64_t t_18 = (int64_t)3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983337, t_18, l_3);
int32_t t_19 = ((int32_t *)d_3)[t_18];
int32_t t_20;
int32_t t_21 = v2.f5;
uint8_t t_22 = (t_21 > 0);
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
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_19, t_20, &t_23), 0)) tn_panic(217, 17095983337, 0, 0);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983337, t_18, l_3);
((int32_t *)d_3)[t_18] = t_23;
}


}
static inline S_cave_plan_CaveBox f_around_cave_plan(S_cave_field_CaveBall v0, int32_t v1) {
int64_t v2;
int32_t t_1 = v0.f4;
v2 = (((int64_t)((int64_t)t_1)) + ((int64_t)v1));
int64_t t_2 = v0.f1;
int64_t t_3 = v0.f2;
int64_t t_4 = v0.f3;
S_cave_field_CavePoint t_5 = f__key_cave_plan((t_2 - v2), (t_3 - v2), (t_4 - v2));
int64_t t_6 = v0.f1;
int64_t t_7 = v0.f2;
int64_t t_8 = v0.f3;
S_cave_field_CavePoint t_9 = f__key_cave_plan(((t_6 + v2) + INT64_C(1)), ((t_7 + v2) + INT64_C(1)), ((t_8 + v2) + INT64_C(1)));
return ((S_cave_plan_CaveBox){ .f0 = t_5, .f1 = t_9 });
}
static inline S_cave_plan_CaveBox f_both_cave_plan(S_cave_plan_CaveBox v0, S_cave_plan_CaveBox v1) {
int64_t t_1 = v0.f0.f0;
int64_t t_2 = v1.f0.f0;
int64_t t_3 = t_2 < t_1 ? t_2 : t_1;
int64_t t_4 = v0.f0.f1;
int64_t t_5 = v1.f0.f1;
int64_t t_6 = t_5 < t_4 ? t_5 : t_4;
int64_t t_7 = v0.f0.f2;
int64_t t_8 = v1.f0.f2;
int64_t t_9 = t_8 < t_7 ? t_8 : t_7;
S_cave_field_CavePoint t_10 = f__key_cave_plan(t_3, t_6, t_9);
int64_t t_11 = v0.f1.f0;
int64_t t_12 = v1.f1.f0;
int64_t t_13 = t_12 > t_11 ? t_12 : t_11;
int64_t t_14 = v0.f1.f1;
int64_t t_15 = v1.f1.f1;
int64_t t_16 = t_15 > t_14 ? t_15 : t_14;
int64_t t_17 = v0.f1.f2;
int64_t t_18 = v1.f1.f2;
int64_t t_19 = t_18 > t_17 ? t_18 : t_17;
S_cave_field_CavePoint t_20 = f__key_cave_plan(t_13, t_16, t_19);
return ((S_cave_plan_CaveBox){ .f0 = t_10, .f1 = t_20 });
}
static tn_arr * f_touched_cave_plan(S_cave_plan_CaveBox v0, int64_t v1, int32_t v2) {
S_cave_field_CavePoint v3;
S_cave_field_CavePoint v4;
tn_arr * v5;
int64_t v6;
int64_t v7;
int64_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int64_t t_1 = v0.f0.f0;
int64_t t_2 = f_floor_of_cave_field(t_1, v1);
int64_t t_3 = v0.f0.f1;
int64_t t_4 = f_floor_of_cave_field(t_3, v1);
int64_t t_5 = v0.f0.f2;
int64_t t_6 = f_floor_of_cave_field(t_5, v1);
S_cave_field_CavePoint t_7 = f__key_cave_plan(t_2, t_4, t_6);
v3 = t_7;
int64_t t_8 = v0.f1.f0;
int64_t t_9 = f_floor_of_cave_field((t_8 - INT64_C(1)), v1);
int64_t t_10 = v0.f1.f1;
int64_t t_11 = f_floor_of_cave_field((t_10 - INT64_C(1)), v1);
int64_t t_12 = v0.f1.f2;
int64_t t_13 = f_floor_of_cave_field((t_12 - INT64_C(1)), v1);
S_cave_field_CavePoint t_14 = f__key_cave_plan(t_9, t_11, t_13);
v4 = t_14;
tn_arr * t_15 = tn_arr_new(0, sizeof(S_cave_field_CavePoint), 17095983362);
v5 = t_15;
int64_t t_16 = v4.f0;
int64_t t_17 = v3.f0;
v6 = ((t_16 - t_17) + INT64_C(1));
int64_t t_18 = v4.f1;
int64_t t_19 = v3.f1;
v7 = ((t_18 - t_19) + INT64_C(1));
int64_t t_20 = v4.f2;
int64_t t_21 = v3.f2;
v8 = ((t_20 - t_21) + INT64_C(1));
int64_t t_22 = v8 > v7 ? v8 : v7;
int64_t t_23 = t_22 > v6 ? t_22 : v6;
uint8_t t_24 = (t_23 > ((int64_t)v2));
if (!t_24) {
int64_t t_25 = ((int64_t)v2);
if (__builtin_expect(v7 == 0, 0)) tn_panic(2, 17095983366, 0, 0);
t_24 = (v6 > (t_25 / v7));
}
uint8_t t_26 = t_24;
if (!t_26) {
int64_t t_27 = ((int64_t)v2);
if (__builtin_expect(v8 == 0, 0)) tn_panic(2, 17095983366, 0, 0);
t_26 = ((v6 * v7) > (t_27 / v8));
}
if (t_26) {
return v5;
}
if (__builtin_expect((int32_t)v8 != v8, 0)) tn_panic(17, 17095983367, v8, 4);
int32_t t_28 = ((int32_t)v8);
{
for (v9 = 0; v9 < t_28; v9++) {
if (__builtin_expect((int32_t)v7 != v7, 0)) tn_panic(17, 17095983367, v7, 4);
int32_t t_29 = ((int32_t)v7);
{
for (v10 = 0; v10 < t_29; v10++) {
if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 17095983367, v6, 4);
int32_t t_30 = ((int32_t)v6);
{
for (v11 = 0; v11 < t_30; v11++) {
int64_t t_31 = v3.f0;
int64_t t_32 = v3.f1;
int64_t t_33 = v3.f2;
S_cave_field_CavePoint t_34 = f__key_cave_plan((t_31 + ((int64_t)v11)), (t_32 + ((int64_t)v10)), (t_33 + ((int64_t)v9)));
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_cave_field_CavePoint));
((S_cave_field_CavePoint *)v5->p)[v5->len++] = t_34;
}

}

}

}

}

}

return v5;
}
static tn_arr * f_mark_cave_plan(tn_arr * v0, tn_arr * v1, uint64_t v2, int32_t v3, tn_arr * v4) {
uint64_t v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
S_cave_plan_CaveDirty v9;
uint8_t v10;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v4->len, 0)) tn_panic(1, 17095983378, t_1, v4->len);
uint64_t t_2 = ((uint64_t *)v4->p)[t_1];
v5 = (t_2 + UINT64_C(1));
tn_arr * t_3 = f__in_order_cave_plan(v1);
v6 = t_3;
tn_arr * t_4 = tn_arr_new(0, sizeof(S_cave_plan_CaveDirty), 17095983380);
v7 = t_4;
v8 = 0;
tn_arr * t_5 = v0;
for (int64_t it_5 = 0; it_5 < t_5->len; it_5++) {
v9 = ((S_cave_plan_CaveDirty *)t_5->p)[it_5];
for (;;) {
int32_t t_6 = v6->len;
uint8_t t_7 = (v8 < t_6);
if (t_7) {
int64_t t_8 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983383, t_8, v6->len);
S_cave_field_CavePoint t_9 = ((S_cave_field_CavePoint *)v6->p)[t_8];
S_cave_field_CavePoint t_10 = v9.f0;
uint8_t t_11 = f_before_cave_plan(t_9, t_10);
t_7 = t_11;
}
if (!t_7) break;
int64_t t_12 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983384, t_12, v6->len);
S_cave_field_CavePoint t_13 = ((S_cave_field_CavePoint *)v6->p)[t_12];
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, sizeof(S_cave_plan_CaveDirty));
((S_cave_plan_CaveDirty *)v7->p)[v7->len++] = ((S_cave_plan_CaveDirty){ .f0 = t_13, .f1 = v2, .f2 = v5 });
v8 = (v8 + 1);
}


int32_t t_14 = v6->len;
uint8_t t_15 = (v8 < t_14);
if (t_15) {
int64_t t_16 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983387, t_16, v6->len);
S_cave_field_CavePoint t_17 = ((S_cave_field_CavePoint *)v6->p)[t_16];
S_cave_field_CavePoint t_18 = v9.f0;
uint8_t t_19 = f_is_same_cave_plan(t_17, t_18);
t_15 = t_19;
}
v10 = t_15;
if (v10) {
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_20), 0)) tn_panic(217, 17095983388, 0, 0);
v8 = t_20;
}
S_cave_plan_CaveDirty t_21;
uint8_t t_22 = v10;
if (t_22) {
uint64_t t_23 = v9.f1;
t_22 = (t_23 <= v2);
}
uint8_t t_24 = t_22;
switch (t_24) {
case INT64_C(1):
{
S_cave_field_CavePoint t_25 = v9.f0;
t_21 = ((S_cave_plan_CaveDirty){ .f0 = t_25, .f1 = v2, .f2 = v5 });
break;
}
default: {
t_21 = v9;
break;
}
}
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, sizeof(S_cave_plan_CaveDirty));
((S_cave_plan_CaveDirty *)v7->p)[v7->len++] = t_21;
}


for (;;) {
int32_t t_26 = v6->len;
if (!(v8 < t_26)) break;
int64_t t_27 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983392, t_27, v6->len);
S_cave_field_CavePoint t_28 = ((S_cave_field_CavePoint *)v6->p)[t_27];
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, sizeof(S_cave_plan_CaveDirty));
((S_cave_plan_CaveDirty *)v7->p)[v7->len++] = ((S_cave_plan_CaveDirty){ .f0 = t_28, .f1 = v2, .f2 = v5 });
v8 = (v8 + 1);
}


int32_t t_29 = v7->len;
if ((t_29 > v3)) {
tn_arr * t_30 = tn_arr_new(0, sizeof(S_cave_plan_CaveDirty), 17095983395);
return t_30;
}
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v4->len, 0)) tn_panic(1, 17095983396, t_31, v4->len);
((uint64_t *)v4->p)[t_31] = v5;
return v7;
}
static inline int32_t f_find_dirty(tn_arr * v0, S_cave_plan_CaveDirty v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->len;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_find_dirty_lambda;
*(tn_arr * *)((char *)t_2 + 8) = v0;
S_cave_field_CavePoint t_3 = v1.f0;
int32_t t_4 = f__find_cave_plan(t_1, t_2, t_3);
v3 = t_4;
int32_t t_5;
uint8_t t_6 = (v3 >= 0);
if (t_6) {
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983401, t_7, v0->len);
uint64_t t_8 = ((S_cave_plan_CaveDirty *)v0->p)[t_7].f2;
uint64_t t_9 = v1.f2;
t_6 = (t_8 == t_9);
}
uint8_t t_10 = t_6;
if (t_10) {
int64_t t_11 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983401, t_11, v0->len);
uint64_t t_12 = ((S_cave_plan_CaveDirty *)v0->p)[t_11].f1;
uint64_t t_13 = v1.f1;
t_10 = (t_12 == t_13);
}
uint8_t t_14 = t_10;
switch (t_14) {
case INT64_C(1):
{
t_5 = v3;
break;
}
default: {
t_5 = (-1);
break;
}
}
return t_5;
}
static inline uint8_t f_cells_cave_plan(S_cave_plan_CaveBox v0, S_cave_field_CavePoint v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, tn_arr * v8) {
int64_t t_1 = v0.f1.f0;
int64_t t_2 = v0.f0.f0;
uint8_t t_3 = (t_1 <= t_2);
if (!t_3) {
int64_t t_4 = v0.f1.f1;
int64_t t_5 = v0.f0.f1;
t_3 = (t_4 <= t_5);
}
uint8_t t_6 = t_3;
if (!t_6) {
int64_t t_7 = v0.f1.f2;
int64_t t_8 = v0.f0.f2;
t_6 = (t_7 <= t_8);
}
if (t_6) {
return 0;
}
int64_t t_9 = v0.f0.f0;
int64_t t_10 = v1.f0;
int64_t t_11 = v0.f1.f0;
int64_t t_12 = v1.f0;
uint8_t t_13 = f__cells_cave_plan((t_9 - t_10), (t_11 - t_12), v2, v3, v6, v7, v8, 0);
uint8_t t_14 = t_13;
if (t_14) {
int64_t t_15 = v0.f0.f1;
int64_t t_16 = v1.f1;
int64_t t_17 = v0.f1.f1;
int64_t t_18 = v1.f1;
uint8_t t_19 = f__cells_cave_plan((t_15 - t_16), (t_17 - t_18), v2, v4, v6, v7, v8, 2);
t_14 = t_19;
}
uint8_t t_20 = t_14;
if (t_20) {
int64_t t_21 = v0.f0.f2;
int64_t t_22 = v1.f2;
int64_t t_23 = v0.f1.f2;
int64_t t_24 = v1.f2;
uint8_t t_25 = f__cells_cave_plan((t_21 - t_22), (t_23 - t_24), v2, v5, v6, v7, v8, 4);
t_20 = t_25;
}
return t_20;
}
static inline uint8_t f__cells_cave_plan(int64_t v0, int64_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, tn_arr * v6, int32_t v7) {
int64_t v8;
int64_t v9;
int64_t t_1 = f_floor_of_cave_field(v0, ((int64_t)v2));
int64_t t_2 = INT64_C(0);
int64_t t_3 = (t_1 - ((int64_t)v4));
int64_t t_4 = t_3 > t_2 ? t_3 : t_2;
v8 = t_4;
int64_t t_5 = f_floor_of_cave_field((v1 - INT64_C(1)), ((int64_t)v2));
int64_t t_6 = (((int64_t)v3) - INT64_C(1));
int64_t t_7 = (t_5 + ((int64_t)v4));
int64_t t_8 = t_7 < t_6 ? t_7 : t_6;
v9 = t_8;
if ((v8 > v9)) {
return 0;
}
int64_t t_9 = (int64_t)v7;
int32_t t_10 = ((int32_t)v8);
if (__builtin_expect(v5 == 0, 0)) tn_panic(2, 17095983414, 0, 0);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983414, t_9, v6->len);
((int32_t *)v6->p)[t_9] = (t_10 / v5);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_11), 0)) tn_panic(217, 17095983415, 0, 0);
int64_t t_12 = (int64_t)t_11;
int32_t t_13 = ((int32_t)v9);
if (__builtin_expect(v5 == 0, 0)) tn_panic(2, 17095983415, 0, 0);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983415, t_12, v6->len);
((int32_t *)v6->p)[t_12] = (t_13 / v5);
return 1;
}
static tn_arr * f_change_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
uint64_t v5;
tn_arr * v6;
int32_t v7;
int32_t t_1 = v0->len;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_change_lambda;
*(tn_arr * *)((char *)t_2 + 8) = v0;
int32_t t_3 = f__find_cave_plan(t_1, t_2, v1);
v4 = t_3;
uint64_t t_4 = f__next_cave_plan(v2);
v5 = t_4;
if ((v4 >= 0)) {
int64_t t_5 = (int64_t)v4;
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983436, t_6, v0->len);
uint64_t t_7 = ((S_cave_plan_CaveGroup *)v0->p)[t_6].f2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983436, t_5, v0->len);
((S_cave_plan_CaveGroup *)v0->p)[t_5] = ((S_cave_plan_CaveGroup){ .f0 = v1, .f1 = v5, .f2 = t_7, .f3 = 1 });
return v0;
}
tn_arr * t_8 = tn_arr_new(0, sizeof(S_cave_plan_CaveGroup), 17095983439);
v6 = t_8;
int32_t t_9 = v0->len;
int32_t t_10 = t_9;
{
for (v7 = 0; v7 < t_10; v7++) {
if ((v7 == ((-1) - v4))) {
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_cave_plan_CaveGroup));
((S_cave_plan_CaveGroup *)v6->p)[v6->len++] = ((S_cave_plan_CaveGroup){ .f0 = v1, .f1 = v5, .f2 = UINT64_C(0), .f3 = 1 });
}
int64_t t_11 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983442, t_11, v0->len);
S_cave_plan_CaveGroup t_12 = ((S_cave_plan_CaveGroup *)v0->p)[t_11];
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_cave_plan_CaveGroup));
((S_cave_plan_CaveGroup *)v6->p)[v6->len++] = t_12;
}

}

int32_t t_13 = v0->len;
if ((t_13 == ((-1) - v4))) {
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_cave_plan_CaveGroup));
((S_cave_plan_CaveGroup *)v6->p)[v6->len++] = ((S_cave_plan_CaveGroup){ .f0 = v1, .f1 = v5, .f2 = UINT64_C(0), .f3 = 1 });
}
return v6;
}
static tn_arr * f_send_cave_plan(tn_arr * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
S_cave_plan_CaveGroup v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5180, 17095983449);
v2 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
{
for (v3 = 0; v3 < t_3; v3++) {
int32_t t_4 = v2->len;
if ((t_4 >= v1)) {
break;
}
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983452, t_5, v0->len);
S_cave_plan_CaveGroup t_6 = ((S_cave_plan_CaveGroup *)v0->p)[t_5];
v4 = t_6;
int32_t t_7 = v4.f3;
if ((t_7 != 1)) {
continue;
}
int64_t t_8 = (int64_t)v3;
S_cave_field_CavePoint t_9 = v4.f0;
uint64_t t_10 = v4.f1;
uint64_t t_11 = v4.f2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983454, t_8, v0->len);
((S_cave_plan_CaveGroup *)v0->p)[t_8] = ((S_cave_plan_CaveGroup){ .f0 = t_9, .f1 = t_10, .f2 = t_11, .f3 = (1 | 2) });
tn_del_alive(v2, 0, 17095983455);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
((int32_t *)v2->p)[v2->len++] = v3;
}

}

return v2;
}
static inline int32_t f_sent_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1, uint64_t v2, uint8_t v3, uint8_t v4) {
int32_t v5;
int32_t v6;
int32_t t_1 = v0->len;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_sent_lambda;
*(tn_arr * *)((char *)t_2 + 8) = v0;
int32_t t_3 = f__find_cave_plan(t_1, t_2, v1);
v6 = t_3;
uint8_t t_4 = (v6 < 0);
if (!t_4) {
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983462, t_5, v0->len);
int32_t t_6 = ((S_cave_plan_CaveGroup *)v0->p)[t_5].f3;
t_4 = ((t_6 & 2) == 0);
}
uint8_t t_7 = t_4;
if (!t_7) {
int64_t t_8 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983462, t_8, v0->len);
uint64_t t_9 = ((S_cave_plan_CaveGroup *)v0->p)[t_8].f1;
t_7 = (t_9 != v2);
}
if (t_7) {
return (-1);
}
uint8_t t_10 = v3;
if (t_10) {
t_10 = v4;
}
if (t_10) {
return v6;
}
int64_t t_11 = (int64_t)v6;
uint64_t t_12;
uint8_t t_13 = v3;
switch (t_13) {
case INT64_C(1):
{
t_12 = v2;
break;
}
default: {
int64_t t_14 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983464, t_14, v0->len);
uint64_t t_15 = ((S_cave_plan_CaveGroup *)v0->p)[t_14].f2;
t_12 = t_15;
break;
}
}
int32_t t_16;
uint8_t t_17 = v3;
switch (t_17) {
case INT64_C(1):
{
t_16 = 0;
break;
}
default: {
t_16 = 1;
break;
}
}
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983464, t_11, v0->len);
((S_cave_plan_CaveGroup *)v0->p)[t_11] = ((S_cave_plan_CaveGroup){ .f0 = v1, .f1 = v2, .f2 = t_12, .f3 = t_16 });
return (-2);
}
static inline int32_t f_old_groups_cave_plan(tn_arr * v0) {
int32_t v1;
S_cave_plan_CaveGroup v2;
v1 = 0;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v2 = ((S_cave_plan_CaveGroup *)t_1->p)[it_1];
int32_t t_3 = v2.f3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, (t_3 & 1), &t_4), 0)) tn_panic(217, 17095983469, 0, 0);
v1 = t_4;
}


return v1;
}
static inline int64_t f_room_cave_plan(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t v4;
S_cave_plan_CaveLent v5;
v4 = v1;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v5 = ((S_cave_plan_CaveLent *)t_1->p)[it_1];
int64_t t_3 = v5.f0;
if ((((int64_t)t_3) >= (v4 + v3))) {
break;
}
int64_t t_4 = v5.f0;
int64_t t_5 = v5.f1;
v4 = (((int64_t)t_4) + t_5);
}


int64_t t_6;
uint8_t t_7 = ((v4 + v3) > (v1 + v2));
switch (t_7) {
case INT64_C(1):
{
t_6 = INT64_C(-1);
break;
}
default: {
t_6 = v4;
break;
}
}
return t_6;
}
static inline S_cave_field_CavePoint f__beside_cave_plan(S_cave_field_CavePoint v0, int32_t v1, int32_t v2) {
int64_t t_1 = v0.f0;
int64_t t_2;
uint8_t t_3 = (v1 == 0);
switch (t_3) {
case INT64_C(1):
{
t_2 = ((int64_t)v2);
break;
}
default: {
t_2 = INT64_C(0);
break;
}
}
int64_t t_4 = v0.f1;
int64_t t_5;
uint8_t t_6 = (v1 == 1);
switch (t_6) {
case INT64_C(1):
{
t_5 = ((int64_t)v2);
break;
}
default: {
t_5 = INT64_C(0);
break;
}
}
int64_t t_7 = v0.f2;
int64_t t_8;
uint8_t t_9 = (v1 == 2);
switch (t_9) {
case INT64_C(1):
{
t_8 = ((int64_t)v2);
break;
}
default: {
t_8 = INT64_C(0);
break;
}
}
S_cave_field_CavePoint t_10 = f__key_cave_plan((t_1 + t_2), (t_4 + t_5), (t_7 + t_8));
return t_10;
}
static inline int32_t f_find_shown(tn_arr * v0, S_cave_field_CavePoint v1) {
int32_t v2;
int32_t t_1 = v0->len;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_find_shown_lambda;
*(tn_arr * *)((char *)t_2 + 8) = v0;
int32_t t_3 = f__find_cave_plan(t_1, t_2, v1);
return t_3;
}
static tn_arr * f_pairs_cave_plan(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
int32_t v4;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5180, 17095983515);
v1 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) {
{
for (v3 = 0; v3 < 3; v3++) {
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983518, t_4, v0->len);
S_cave_field_CavePoint t_5 = ((S_cave_plan_CaveShown *)v0->p)[t_4].f0;
S_cave_field_CavePoint t_6 = f__beside_cave_plan(t_5, v3, 1);
int32_t t_7 = f_find_shown(v0, t_6);
v4 = t_7;
if ((v4 < 0)) {
continue;
}
tn_del_alive(v1, 0, 17095983520);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = v2;
tn_del_alive(v1, 0, 17095983521);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = v3;
tn_del_alive(v1, 0, 17095983522);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = v4;
}

}

}

}

return v1;
}
static tn_arr * f_faces_cave_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * v3;
int32_t v4;
S_cave_plan_CaveShown v5;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_cave_plan_CaveFace), 17095983529);
v3 = t_1;
int32_t t_2 = v1->len;
int32_t t_3 = (t_2 / 3);
{
for (v4 = 0; v4 < t_3; v4++) {
int64_t t_4 = ((int64_t)v4 * (int64_t)3);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 17095983531, t_4, v1->len);
int32_t t_5 = ((int32_t *)v1->p)[t_4];
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983531, t_6, v0->len);
S_cave_plan_CaveShown t_7 = ((S_cave_plan_CaveShown *)v0->p)[t_6];
v5 = t_7;
S_cave_field_CavePoint t_8 = v5.f0;
int64_t t_9 = (((int64_t)v4 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 17095983534, t_9, v1->len);
int32_t t_10 = ((int32_t *)v1->p)[t_9];
int64_t t_11 = ((int64_t)v4 * (int64_t)3);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 17095983534, t_11, v2->len);
int32_t t_12 = ((int32_t *)v2->p)[t_11];
uint64_t t_13 = v5.f2;
int64_t t_14 = (((int64_t)v4 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 17095983534, t_14, v1->len);
int32_t t_15 = ((int32_t *)v1->p)[t_14];
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983534, t_16, v0->len);
uint64_t t_17 = ((S_cave_plan_CaveShown *)v0->p)[t_16].f2;
int64_t t_18 = (((int64_t)v4 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 17095983534, t_18, v2->len);
int32_t t_19 = ((int32_t *)v2->p)[t_18];
int64_t t_20 = (((int64_t)v4 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 17095983534, t_20, v2->len);
int32_t t_21 = ((int32_t *)v2->p)[t_20];
S_cave_plan_CaveFace t_22 = (S_cave_plan_CaveFace){ .f0 = t_8, .f1 = t_10, .f2 = t_12, .f3 = t_13, .f4 = t_17, .f5 = t_19, .f6 = t_21 };
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, sizeof(S_cave_plan_CaveFace));
((S_cave_plan_CaveFace *)v3->p)[v3->len++] = t_22;
}

}

return v3;
}
static tn_arr * f_repairs_cave_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
tn_arr * v5;
S_cave_plan_CaveFace v6;
int32_t v7;
int64_t v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
S_cave_plan_CaveShown v12;
int32_t v13;
int32_t v14;
int32_t v15;
uint8_t v16;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_del_arr_fill(t_1, &(int32_t){ 0 }, 4, 5180, 17095983544);
v5 = t_2;
tn_arr * t_3 = v1;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) {
v6 = ((S_cave_plan_CaveFace *)t_3->p)[it_3];
int32_t t_4 = v6.f2;
if ((t_4 != 2)) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v4->len, 0)) tn_panic(1, 17095983547, t_5, v4->len);
int32_t t_6 = ((int32_t *)v4->p)[t_5];
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 17095983547, 0, 0);
((int32_t *)v4->p)[t_5] = t_7;
continue;
}
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 17095983550, t_8, v4->len);
int32_t t_9 = ((int32_t *)v4->p)[t_8];
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 17095983550, 0, 0);
((int32_t *)v4->p)[t_8] = t_10;
S_cave_field_CavePoint t_11 = v6.f0;
int32_t t_12 = f_find_shown(v0, t_11);
v7 = t_12;
int64_t t_13 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983552, t_13, v0->len);
int32_t t_14 = ((S_cave_plan_CaveShown *)v0->p)[t_13].f3;
int64_t t_15 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983552, t_15, v0->len);
int32_t t_16 = ((S_cave_plan_CaveShown *)v0->p)[t_15].f4;
v8 = (((int64_t)((int64_t)t_14)) * ((int64_t)t_16));
int32_t t_17 = v6.f6;
int64_t t_18 = ((int64_t)t_17);
if (__builtin_expect(t_18 == 0, 0)) tn_panic(2, 17095983553, 0, 0);
uint8_t t_19 = ((v8 % t_18) != INT64_C(0));
if (!t_19) {
int32_t t_20 = v6.f6;
int64_t t_21 = ((int64_t)t_20);
if (__builtin_expect(t_21 == 0, 0)) tn_panic(2, 17095983553, 0, 0);
t_19 = ((v8 / t_21) > INT64_C(64));
}
if (t_19) {
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v4->len, 0)) tn_panic(1, 17095983554, t_22, v4->len);
((int32_t *)v4->p)[t_22] = 1;
tn_arr * t_23 = tn_arr_new(0, sizeof(S_cave_plan_CaveRepair), 17095983555);
return t_23;
}
S_cave_field_CavePoint t_24 = v6.f0;
int32_t t_25 = v6.f1;
S_cave_field_CavePoint t_26 = f__beside_cave_plan(t_24, t_25, 1);
int32_t t_27 = f_find_shown(v0, t_26);
tn_arr * t_28 = tn_del_arr_new(0, 2, 4, 5180, 17095983557);
((int32_t *)t_28->p)[0] = v7;
((int32_t *)t_28->p)[1] = t_27;
tn_arr * t_29 = t_28;
int32_t t_30 = t_29->len;
int64_t l_31 = v5->len; void *d_31 = (void *)v5->p;
for (int64_t it_29 = 0; it_29 < t_30; it_29++) {
v9 = ((int32_t *)t_29->p)[it_29];
int64_t t_32 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_31, 0)) tn_panic(1, 17095983557, t_32, l_31);
int32_t t_33 = ((int32_t *)d_31)[t_32];
uint8_t t_34 = (t_33 == 0);
if (!t_34) {
int64_t t_35 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 17095983557, t_35, l_31);
int32_t t_36 = ((int32_t *)d_31)[t_35];
int32_t t_37 = v6.f6;
t_34 = (t_36 > t_37);
}
if (t_34) {
int64_t t_38 = (int64_t)v9;
int32_t t_39 = v6.f6;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_31, 0)) tn_panic(1, 17095983557, t_38, l_31);
((int32_t *)d_31)[t_38] = t_39;
}
}


}


tn_arr * t_40 = tn_arr_new(0, sizeof(S_cave_plan_CaveRepair), 17095983559);
v10 = t_40;
int32_t t_41 = v0->len;
int32_t t_42 = t_41;
{
for (v11 = 0; v11 < t_42; v11++) {
int64_t t_43 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v5->len, 0)) tn_panic(1, 17095983561, t_43, v5->len);
int32_t t_44 = ((int32_t *)v5->p)[t_43];
if ((t_44 == 0)) {
continue;
}
int64_t t_45 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983562, t_45, v0->len);
S_cave_plan_CaveShown t_46 = ((S_cave_plan_CaveShown *)v0->p)[t_45];
v12 = t_46;
int32_t t_47 = v12.f3;
int32_t t_48 = v12.f4;
int64_t t_49 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v5->len, 0)) tn_panic(1, 17095983563, t_49, v5->len);
int32_t t_50 = ((int32_t *)v5->p)[t_49];
int64_t t_51 = (((int64_t)((int64_t)t_47)) * ((int64_t)t_48));
int64_t t_52 = ((int64_t)t_50);
if (__builtin_expect(t_52 == 0, 0)) tn_panic(2, 17095983563, 0, 0);
int64_t t_53 = (t_51 / t_52);
if (__builtin_expect((int32_t)t_53 != t_53, 0)) tn_panic(17, 17095983563, t_53, 4);
v13 = ((int32_t)t_53);
int32_t t_54 = v2->len;
#if __SIZEOF_POINTER__ == 8
void * t_55 = tn_alloc(16);
#else
void * t_55 = tn_alloc(12);
#endif
*(void **)t_55 = (void *)f_repairs_lambda;
*(tn_arr * *)((char *)t_55 + 8) = v2;
S_cave_field_CavePoint t_56 = v12.f0;
int32_t t_57 = f__find_cave_plan(t_54, t_55, t_56);
v15 = t_57;
uint8_t t_58 = (v15 >= 0);
if (t_58) {
int64_t t_59 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v2->len, 0)) tn_panic(1, 17095983565, t_59, v2->len);
int32_t t_60 = ((S_cave_plan_CaveRepair *)v2->p)[t_59].f1;
t_58 = (t_60 == v13);
}
uint8_t t_61 = t_58;
if (t_61) {
int64_t t_62 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 17095983565, t_62, v2->len);
int32_t t_63 = ((S_cave_plan_CaveRepair *)v2->p)[t_62].f2;
int64_t t_64 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v5->len, 0)) tn_panic(1, 17095983565, t_64, v5->len);
int32_t t_65 = ((int32_t *)v5->p)[t_64];
t_61 = (t_63 == t_65);
}
uint8_t t_66 = t_61;
if (t_66) {
int64_t t_67 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v2->len, 0)) tn_panic(1, 17095983565, t_67, v2->len);
uint64_t t_68 = ((S_cave_plan_CaveRepair *)v2->p)[t_67].f3;
uint64_t t_69 = v12.f1;
t_66 = (t_68 == t_69);
}
v16 = t_66;
S_cave_plan_CaveRepair t_70;
uint8_t t_71 = v16;
switch (t_71) {
case INT64_C(1):
{
int64_t t_72 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v2->len, 0)) tn_panic(1, 17095983566, t_72, v2->len);
S_cave_plan_CaveRepair t_73 = ((S_cave_plan_CaveRepair *)v2->p)[t_72];
t_70 = t_73;
break;
}
default: {
S_cave_field_CavePoint t_74 = v12.f0;
int64_t t_75 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v5->len, 0)) tn_panic(1, 17095983566, t_75, v5->len);
int32_t t_76 = ((int32_t *)v5->p)[t_75];
uint64_t t_77 = v12.f1;
uint64_t t_78 = f__next_cave_plan(v3);
t_70 = ((S_cave_plan_CaveRepair){ .f0 = t_74, .f1 = v13, .f2 = t_76, .f3 = t_77, .f4 = t_78 });
break;
}
}
if (__builtin_expect(v10->len == v10->cap, 0)) tn_grow(v10, sizeof(S_cave_plan_CaveRepair));
((S_cave_plan_CaveRepair *)v10->p)[v10->len++] = t_70;
}

}

return v10;
}
static tn_arr * f_oldest_cave_plan(tn_arr * v0, int32_t v1) {
S_cave_plan_CaveRepair v2;
tn_arr * v3;
S_cave_plan_CaveRepair v4;
S_cave_plan_CaveRepair v5;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
S_cave_plan_CaveRepair *p_1 = x_1->p;
tn_arr *t_1 = tn_arr_new(n_1, sizeof(S_cave_plan_CaveRepair), 17095983571);
S_cave_plan_CaveRepair *o_1 = t_1->p;
struct c_mesh_reduce_959 c_mesh_reduce_959 = { p_1, o_1 };
if (tn_par(w_mesh_reduce_863, &c_mesh_reduce_959, sizeof c_mesh_reduce_959, n_1, 4, 0)) {
} else {
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v2 = p_1[i_1];
o_1[i_1] = v2;
}
}
v3 = t_1;
c_mesh_reduce_960 q_2 = { 0 };
s_mesh_reduce_97(&q_2, v3, 1);
for (;;) {
int32_t t_3 = v3->len;
if (!(t_3 > v1)) break;
if (__builtin_expect(v3->len == 0, 0)) tn_panic(4, 17095983573, 0, 0);
S_cave_plan_CaveRepair t_4 = ((S_cave_plan_CaveRepair *)v3->p)[--v3->len];
}


return v3;
}
static tn_arr * f_without_cave_plan(tn_arr * v0, S_cave_field_CavePoint v1) {
S_cave_plan_CaveFace v2;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
S_cave_plan_CaveFace *p_1 = x_1->p;
tn_arr *t_1 = tn_arr_new(n_1, sizeof(S_cave_plan_CaveFace), 17095983578);
S_cave_plan_CaveFace *o_1 = t_1->p;
struct c_mesh_reduce_961 c_mesh_reduce_961 = { p_1, o_1, v1 };
if (tn_par(w_mesh_reduce_864, &c_mesh_reduce_961, sizeof c_mesh_reduce_961, n_1, 99, 0)) {
t_1->len = tn_par_pack(o_1, sizeof(S_cave_plan_CaveFace));
} else {
int64_t k_1 = 0;
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v2 = p_1[i_1];
S_cave_field_CavePoint t_2 = v2.f0;
uint8_t t_3 = f_is_same_cave_plan(t_2, v1);
uint8_t t_4 = (!t_3);
if (t_4) {
S_cave_field_CavePoint t_5 = v2.f0;
int32_t t_6 = v2.f1;
S_cave_field_CavePoint t_7 = f__beside_cave_plan(t_5, t_6, 1);
uint8_t t_8 = f_is_same_cave_plan(t_7, v1);
t_4 = (!t_8);
}
o_1[k_1] = v2; k_1 += t_4;
}
t_1->len = k_1;
}
return t_1;
}
static inline uint8_t f_may_show_cave_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_cave_field_CavePoint v3, uint64_t v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
S_cave_field_CavePoint v9;
int32_t v10;
uint64_t v11;
uint64_t v12;
uint8_t v13;
S_cave_plan_CaveFace v14;
int32_t t_1 = f_find_shown(v0, v3);
v5 = t_1;
uint8_t t_2 = (v5 < 0);
if (!t_2) {
int64_t t_3 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983582, t_3, v0->len);
uint64_t t_4 = ((S_cave_plan_CaveShown *)v0->p)[t_3].f2;
t_2 = (t_4 != v4);
}
uint8_t t_5 = t_2;
if (!t_5) {
int32_t t_6 = v2->len;
#if __SIZEOF_POINTER__ == 8
void * t_7 = tn_alloc(16);
#else
void * t_7 = tn_alloc(12);
#endif
*(void **)t_7 = (void *)f_may_show_lambda;
*(tn_arr * *)((char *)t_7 + 8) = v2;
int32_t t_8 = f__find_cave_plan(t_6, t_7, v3);
t_5 = (t_8 >= 0);
}
if (t_5) {
return 0;
}
{
for (v7 = 0; v7 < 3; v7++) {
{
for (v8 = 0; v8 < 2; v8++) {
S_cave_field_CavePoint t_9;
uint8_t t_10 = (v8 == 0);
switch (t_10) {
case INT64_C(1):
{
t_9 = v3;
break;
}
default: {
S_cave_field_CavePoint t_11 = f__beside_cave_plan(v3, v7, (-1));
t_9 = t_11;
break;
}
}
v9 = t_9;
S_cave_field_CavePoint t_12;
uint8_t t_13 = (v8 == 0);
switch (t_13) {
case INT64_C(1):
{
S_cave_field_CavePoint t_14 = f__beside_cave_plan(v3, v7, 1);
t_12 = t_14;
break;
}
default: {
t_12 = v9;
break;
}
}
int32_t t_15 = f_find_shown(v0, t_12);
v10 = t_15;
if ((v10 < 0)) {
continue;
}
uint64_t t_16;
uint8_t t_17 = (v8 == 0);
switch (t_17) {
case INT64_C(1):
{
t_16 = v4;
break;
}
default: {
int64_t t_18 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983588, t_18, v0->len);
uint64_t t_19 = ((S_cave_plan_CaveShown *)v0->p)[t_18].f2;
t_16 = t_19;
break;
}
}
v11 = t_16;
uint64_t t_20;
uint8_t t_21 = (v8 == 0);
switch (t_21) {
case INT64_C(1):
{
int64_t t_22 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983589, t_22, v0->len);
uint64_t t_23 = ((S_cave_plan_CaveShown *)v0->p)[t_22].f2;
t_20 = t_23;
break;
}
default: {
t_20 = v4;
break;
}
}
v12 = t_20;
v13 = 0;
tn_arr * t_24 = v1;
int32_t t_25 = t_24->len;
for (int64_t it_24 = 0; it_24 < t_25; it_24++) {
v14 = ((S_cave_plan_CaveFace *)t_24->p)[it_24];
int32_t t_26 = v14.f1;
uint8_t t_27 = (t_26 == v7);
if (t_27) {
S_cave_field_CavePoint t_28 = v14.f0;
uint8_t t_29 = f_is_same_cave_plan(t_28, v9);
t_27 = t_29;
}
if (t_27) {
int32_t t_30 = v14.f2;
uint8_t t_31 = (t_30 != 2);
if (t_31) {
t_31 = (v11 != UINT64_C(0));
}
uint8_t t_32 = t_31;
if (t_32) {
t_32 = (v12 != UINT64_C(0));
}
uint8_t t_33 = t_32;
if (t_33) {
uint64_t t_34 = v14.f3;
t_33 = (t_34 == v11);
}
uint8_t t_35 = t_33;
if (t_35) {
uint64_t t_36 = v14.f4;
t_35 = (t_36 == v12);
}
v13 = t_35;
}
}


if ((!v13)) {
return 0;
}
}

}

}

}

return 1;
}
static inline uint8_t f__place_cave_plan(int64_t v0, int64_t v1, int64_t v2) {
int64_t t_1 = v0 < 0 ? -v0 : v0;
int64_t t_2 = v1 < 0 ? -v1 : v1;
int64_t t_3 = v2 < 0 ? -v2 : v2;
int64_t t_4 = t_3 > t_2 ? t_3 : t_2;
int64_t t_5 = t_4 > t_1 ? t_4 : t_1;
return (t_5 <= INT64_C(1000000000));
}
static inline int32_t f__ball_cave_plan(S_cave_field_CaveBall v0) {
int32_t t_1;
int64_t t_2 = v0.f1;
int64_t t_3 = v0.f2;
int64_t t_4 = v0.f3;
uint8_t t_5 = f__place_cave_plan(t_2, t_3, t_4);
uint8_t t_6 = (!t_5);
switch (t_6) {
case INT64_C(1):
{
t_1 = 2;
break;
}
default: {
int32_t t_7;
int32_t t_8 = v0.f4;
uint8_t t_9 = (t_8 < 1);
if (!t_9) {
int32_t t_10 = v0.f4;
t_9 = (t_10 > 1000000);
}
uint8_t t_11 = t_9;
switch (t_11) {
case INT64_C(1):
{
t_7 = 1;
break;
}
default: {
t_7 = 0;
break;
}
}
t_1 = t_7;
break;
}
}
return t_1;
}
static inline int32_t f__shaft_cave_plan(S_cave_field_CaveShaft v0) {
int64_t t_1 = v0.f1;
int64_t t_2 = v0.f3;
int64_t t_3 = v0.f2;
uint8_t t_4 = f__place_cave_plan(t_1, t_2, t_3);
uint8_t t_5 = (!t_4);
if (!t_5) {
int64_t t_6 = v0.f1;
int64_t t_7 = v0.f4;
int64_t t_8 = v0.f2;
uint8_t t_9 = f__place_cave_plan(t_6, t_7, t_8);
t_5 = (!t_9);
}
if (t_5) {
return 2;
}
int32_t t_10;
int32_t t_11 = v0.f5;
uint8_t t_12 = (t_11 < 1);
if (!t_12) {
int32_t t_13 = v0.f5;
t_12 = (t_13 > 1000000);
}
uint8_t t_14 = t_12;
if (!t_14) {
int64_t t_15 = v0.f3;
int64_t t_16 = v0.f4;
t_14 = (t_15 < t_16);
}
uint8_t t_17 = t_14;
switch (t_17) {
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
return t_10;
}
static inline int32_t f_check_cave_plan(tn_arr * v0, tn_arr * v1, uint8_t v2, uint64_t v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t t_1 = v1->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) {
S_cave_field_CaveBall t_4 = ((S_cave_field_CaveBall *)d_3)[(int64_t)v4];
int32_t t_5 = f__ball_cave_plan(t_4);
v5 = t_5;
if ((v5 != 0)) {
return v5;
}
uint8_t t_6 = v2;
if (t_6) {
t_6 = (v4 > 0);
}
uint8_t t_7 = t_6;
if (t_7) {
int64_t t_8 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983616, t_8, l_3);
uint64_t t_9 = ((S_cave_field_CaveBall *)d_3)[t_8].f0;
int64_t t_10 = (int64_t)v4;
uint64_t t_11 = ((S_cave_field_CaveBall *)d_3)[t_10].f0;
t_7 = (t_9 >= t_11);
}
uint8_t t_12 = t_7;
if (!t_12) {
uint8_t t_13 = (v3 > UINT64_C(0));
if (t_13) {
int64_t t_14 = (int64_t)v4;
uint64_t t_15 = ((S_cave_field_CaveBall *)d_3)[t_14].f0;
uint8_t t_16 = (t_15 == UINT64_C(0));
if (!t_16) {
int64_t t_17 = (int64_t)v4;
uint64_t t_18 = ((S_cave_field_CaveBall *)d_3)[t_17].f0;
t_16 = (t_18 >= v3);
}
t_13 = t_16;
}
t_12 = t_13;
}
if (t_12) {
return 1;
}
}
} else {
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983614, t_19, l_3);
S_cave_field_CaveBall t_20 = ((S_cave_field_CaveBall *)d_3)[t_19];
int32_t t_21 = f__ball_cave_plan(t_20);
v5 = t_21;
if ((v5 != 0)) {
return v5;
}
uint8_t t_22 = v2;
if (t_22) {
t_22 = (v4 > 0);
}
uint8_t t_23 = t_22;
if (t_23) {
int64_t t_24 = ((int64_t)v4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983616, t_24, l_3);
uint64_t t_25 = ((S_cave_field_CaveBall *)d_3)[t_24].f0;
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983616, t_26, l_3);
uint64_t t_27 = ((S_cave_field_CaveBall *)d_3)[t_26].f0;
t_23 = (t_25 >= t_27);
}
uint8_t t_28 = t_23;
if (!t_28) {
uint8_t t_29 = (v3 > UINT64_C(0));
if (t_29) {
int64_t t_30 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983616, t_30, l_3);
uint64_t t_31 = ((S_cave_field_CaveBall *)d_3)[t_30].f0;
uint8_t t_32 = (t_31 == UINT64_C(0));
if (!t_32) {
int64_t t_33 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_3, 0)) tn_panic(1, 17095983616, t_33, l_3);
uint64_t t_34 = ((S_cave_field_CaveBall *)d_3)[t_33].f0;
t_32 = (t_34 >= v3);
}
t_29 = t_32;
}
t_28 = t_29;
}
if (t_28) {
return 1;
}
}

}

int32_t t_35 = v0->len;
int32_t t_36 = t_35;
int64_t l_37 = v0->len; void *d_37 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_36, l_37), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_36; v6++) {
S_cave_field_CaveShaft t_38 = ((S_cave_field_CaveShaft *)d_37)[(int64_t)v6];
int32_t t_39 = f__shaft_cave_plan(t_38);
v7 = t_39;
if ((v7 != 0)) {
return v7;
}
uint8_t t_40 = v2;
if (t_40) {
t_40 = (v6 > 0);
}
uint8_t t_41 = t_40;
if (t_41) {
int64_t t_42 = ((int64_t)v6 - (int64_t)1);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_37, 0)) tn_panic(1, 17095983621, t_42, l_37);
uint64_t t_43 = ((S_cave_field_CaveShaft *)d_37)[t_42].f0;
int64_t t_44 = (int64_t)v6;
uint64_t t_45 = ((S_cave_field_CaveShaft *)d_37)[t_44].f0;
t_41 = (t_43 >= t_45);
}
if (t_41) {
return 1;
}
}
} else {
for (v6 = 0; v6 < t_36; v6++) {
int64_t t_46 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_37, 0)) tn_panic(1, 17095983619, t_46, l_37);
S_cave_field_CaveShaft t_47 = ((S_cave_field_CaveShaft *)d_37)[t_46];
int32_t t_48 = f__shaft_cave_plan(t_47);
v7 = t_48;
if ((v7 != 0)) {
return v7;
}
uint8_t t_49 = v2;
if (t_49) {
t_49 = (v6 > 0);
}
uint8_t t_50 = t_49;
if (t_50) {
int64_t t_51 = ((int64_t)v6 - (int64_t)1);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_37, 0)) tn_panic(1, 17095983621, t_51, l_37);
uint64_t t_52 = ((S_cave_field_CaveShaft *)d_37)[t_51].f0;
int64_t t_53 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_37, 0)) tn_panic(1, 17095983621, t_53, l_37);
uint64_t t_54 = ((S_cave_field_CaveShaft *)d_37)[t_53].f0;
t_50 = (t_52 >= t_54);
}
if (t_50) {
return 1;
}
}

}

return 0;
}
static inline void f_settle_cave_plan(tn_arr * v0, tn_arr * v1) {
S_cave_field_CaveBall v2;
S_cave_field_CaveBall v3;
S_cave_field_CaveShaft v4;
S_cave_field_CaveShaft v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
c_mesh_reduce_962 q_2 = { 0 };
s_mesh_reduce_98(&q_2, v1, 1);
c_mesh_reduce_963 q_3 = { 0 };
s_mesh_reduce_99(&q_3, v0, 1);
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f_is_in_chart_cave_plan(tn_arr * v0, tn_arr * v1, int64_t v2) {
S_cave_field_CaveBall v3;
S_cave_field_CaveShaft v4;
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v3 = ((S_cave_field_CaveBall *)t_1->p)[it_1];
int32_t t_3 = v3.f4;
uint8_t t_4 = (t_3 < 1);
if (!t_4) {
int64_t t_5 = v3.f1;
int64_t t_6 = t_5 < 0 ? -t_5 : t_5;
int64_t t_7 = v3.f2;
int64_t t_8 = t_7 < 0 ? -t_7 : t_7;
int64_t t_9 = v3.f3;
int64_t t_10 = t_9 < 0 ? -t_9 : t_9;
int64_t t_11 = t_10 > t_8 ? t_10 : t_8;
int64_t t_12 = t_11 > t_6 ? t_11 : t_6;
int32_t t_13 = v3.f4;
t_4 = (t_12 > (v2 - ((int64_t)t_13)));
}
if (t_4) {
return 0;
}
}


tn_arr * t_14 = v0;
int32_t t_15 = t_14->len;
for (int64_t it_14 = 0; it_14 < t_15; it_14++) {
v4 = ((S_cave_field_CaveShaft *)t_14->p)[it_14];
int32_t t_16 = v4.f5;
uint8_t t_17 = (t_16 < 1);
if (!t_17) {
int64_t t_18 = v4.f1;
int64_t t_19 = t_18 < 0 ? -t_18 : t_18;
int64_t t_20 = v4.f2;
int64_t t_21 = t_20 < 0 ? -t_20 : t_20;
int64_t t_22 = t_21 > t_19 ? t_21 : t_19;
int64_t t_23 = v4.f3;
int64_t t_24 = t_23 < 0 ? -t_23 : t_23;
int64_t t_25 = v4.f4;
int64_t t_26 = t_25 < 0 ? -t_25 : t_25;
int64_t t_27 = t_26 > t_24 ? t_26 : t_24;
int64_t t_28 = t_27 > t_22 ? t_27 : t_22;
int32_t t_29 = v4.f5;
t_17 = (t_28 > (v2 - ((int64_t)t_29)));
}
if (t_17) {
return 0;
}
}


return 1;
}
static tn_arr * f_edit_cave_plan(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
S_cave_field_CaveBall v5;
tn_arr * v6;
tn_arr * v7;
S_cave_plan_CaveEdit v8;
uint64_t v9;
S_cave_field_CaveBall v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_cave_field_CaveBall v14;
S_cave_field_CaveBall v15;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
S_cave_field_CaveBall *p_1 = x_1->p;
tn_arr *t_1 = tn_arr_new(n_1, sizeof(S_cave_field_CaveBall), 17095983646);
S_cave_field_CaveBall *o_1 = t_1->p;
struct c_mesh_reduce_964 c_mesh_reduce_964 = { p_1, o_1 };
if (tn_par(w_mesh_reduce_865, &c_mesh_reduce_964, sizeof c_mesh_reduce_964, n_1, 4, 0)) {
} else {
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v5 = p_1[i_1];
o_1[i_1] = v5;
}
}
v6 = t_1;
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5181, 17095983647);
v7 = t_2;
tn_arr * t_3 = v1;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) {
v8 = ((S_cave_plan_CaveEdit *)t_3->p)[it_3];
uint64_t t_4 = v8.f1.f0;
v9 = t_4;
int32_t t_5 = v8.f0;
if ((t_5 == 0)) {
uint8_t t_6 = (v9 != UINT64_C(0));
if (!t_6) {
int32_t t_7 = v6->len;
t_6 = (t_7 >= 16384);
}
uint8_t t_8 = t_6;
if (!t_8) {
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v3->len, 0)) tn_panic(1, 17095983651, t_9, v3->len);
uint64_t t_10 = ((uint64_t *)v3->p)[t_9];
t_8 = (t_10 == UINT64_C(18446744073709551615));
}
if (t_8) {
tn_arr * t_11 = f__wrong_cave_plan(v4, 1);
return t_11;
}
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 17095983652, t_12, v3->len);
uint64_t t_13 = ((uint64_t *)v3->p)[t_12];
int64_t t_14 = v8.f1.f1;
int64_t t_15 = v8.f1.f2;
int64_t t_16 = v8.f1.f3;
int32_t t_17 = v8.f1.f4;
uint8_t t_18 = v8.f1.f5;
v10 = ((S_cave_field_CaveBall){ .f0 = t_13, .f1 = t_14, .f2 = t_15, .f3 = t_16, .f4 = t_17, .f5 = t_18 });
int32_t t_19 = f__ball_cave_plan(v10);
if ((t_19 != 0)) {
int32_t t_20 = f__ball_cave_plan(v10);
tn_arr * t_21 = f__wrong_cave_plan(v4, t_20);
return t_21;
}
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 17095983654, t_22, v3->len);
uint64_t t_23 = ((uint64_t *)v3->p)[t_22];
((uint64_t *)v3->p)[t_22] = (t_23 + UINT64_C(1));
uint64_t t_24 = v10.f0;
tn_del_alive(v7, 0, 17095983655);
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
((uint64_t *)v7->p)[v7->len++] = t_24;
f__touch_cave_plan(v4, v10, v2);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_cave_field_CaveBall));
((S_cave_field_CaveBall *)v6->p)[v6->len++] = v10;
continue;
}
int32_t t_25 = v8.f0;
uint8_t t_26 = (t_25 != 1);
if (t_26) {
int32_t t_27 = v8.f0;
t_26 = (t_27 != 2);
}
uint8_t t_28 = t_26;
if (!t_28) {
t_28 = (v9 == UINT64_C(0));
}
uint8_t t_29 = t_28;
if (!t_29) {
uint8_t t_30 = tn_index_u64(v7, (int64_t)v9) >= 0;
t_29 = t_30;
}
if (t_29) {
tn_arr * t_31 = f__wrong_cave_plan(v4, 1);
return t_31;
}
tn_del_alive(v7, 0, 17095983661);
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
((uint64_t *)v7->p)[v7->len++] = v9;
v11 = 0;
int32_t t_32 = v6->len;
v12 = t_32;
int64_t l_33 = v6->len; void *d_33 = (void *)v6->p;
for (;;) {
if (!(v11 < v12)) break;
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v11, v12, &t_34), 0)) tn_panic(217, 17095983665, 0, 0);
v13 = (t_34 / 2);
int64_t t_35 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_33, 0)) tn_panic(1, 17095983666, t_35, l_33);
uint64_t t_36 = ((S_cave_field_CaveBall *)d_33)[t_35].f0;
if ((t_36 < v9)) {
v11 = (v13 + 1);
} else {
v12 = v13;
}
}


int32_t t_37 = v6->len;
uint8_t t_38 = (v11 == t_37);
if (!t_38) {
int64_t t_39 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983668, t_39, v6->len);
uint64_t t_40 = ((S_cave_field_CaveBall *)v6->p)[t_39].f0;
t_38 = (t_40 != v9);
}
if (t_38) {
tn_arr * t_41 = f__wrong_cave_plan(v4, 1);
return t_41;
}
int64_t t_42 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983669, t_42, v6->len);
S_cave_field_CaveBall t_43 = ((S_cave_field_CaveBall *)v6->p)[t_42];
v14 = t_43;
int32_t t_44 = v8.f0;
if ((t_44 == 2)) {
f__touch_cave_plan(v4, v14, v2);
int64_t t_45 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983672, t_45, v6->len);
S_cave_field_CaveBall t_46 = ((S_cave_field_CaveBall *)v6->p)[t_45];
tn_remove_at(v6, t_45, sizeof(S_cave_field_CaveBall));
continue;
}
S_cave_field_CaveBall t_47 = v8.f1;
v15 = t_47;
int32_t t_48 = f__ball_cave_plan(v15);
if ((t_48 != 0)) {
int32_t t_49 = f__ball_cave_plan(v15);
tn_arr * t_50 = f__wrong_cave_plan(v4, t_49);
return t_50;
}
int64_t t_51 = v14.f1;
int64_t t_52 = v15.f1;
uint8_t t_53 = (t_51 == t_52);
if (t_53) {
int64_t t_54 = v14.f2;
int64_t t_55 = v15.f2;
t_53 = (t_54 == t_55);
}
uint8_t t_56 = t_53;
if (t_56) {
int64_t t_57 = v14.f3;
int64_t t_58 = v15.f3;
t_56 = (t_57 == t_58);
}
uint8_t t_59 = t_56;
if (t_59) {
int32_t t_60 = v14.f4;
int32_t t_61 = v15.f4;
t_59 = (t_60 == t_61);
}
uint8_t t_62 = t_59;
if (t_62) {
uint8_t t_63 = v14.f5;
uint8_t t_64 = v15.f5;
t_62 = (t_63 == t_64);
}
if (t_62) {
continue;
}
f__touch_cave_plan(v4, v14, v2);
f__touch_cave_plan(v4, v15, v2);
int64_t t_65 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v6->len, 0)) tn_panic(1, 17095983680, t_65, v6->len);
((S_cave_field_CaveBall *)v6->p)[t_65] = v15;
}


return v6;
}
static inline tn_arr * f__wrong_cave_plan(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)7;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983685, t_1, v0->len);
((int64_t *)v0->p)[t_1] = ((int64_t)v1);
tn_arr * t_2 = tn_arr_new(0, sizeof(S_cave_field_CaveBall), 17095983686);
return t_2;
}
static void f__touch_cave_plan(tn_arr * v0, S_cave_field_CaveBall v1, int32_t v2) {
S_cave_plan_CaveBox v3;
tn_arr * v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_cave_plan_CaveBox t_2 = f_around_cave_plan(v1, v2);
v3 = t_2;
int64_t t_3 = (int64_t)6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983690, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
if ((t_4 != INT64_C(0))) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983690, t_5, v0->len);
int64_t t_6 = ((int64_t *)v0->p)[t_5];
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983690, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983690, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
S_cave_field_CavePoint t_11 = f__key_cave_plan(t_6, t_8, t_10);
int64_t t_12 = (int64_t)3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983690, t_12, v0->len);
int64_t t_13 = ((int64_t *)v0->p)[t_12];
int64_t t_14 = (int64_t)4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983690, t_14, v0->len);
int64_t t_15 = ((int64_t *)v0->p)[t_14];
int64_t t_16 = (int64_t)5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983690, t_16, v0->len);
int64_t t_17 = ((int64_t *)v0->p)[t_16];
S_cave_field_CavePoint t_18 = f__key_cave_plan(t_13, t_15, t_17);
S_cave_plan_CaveBox t_19 = f_both_cave_plan(v3, ((S_cave_plan_CaveBox){ .f0 = t_11, .f1 = t_18 }));
v3 = t_19;
}
int64_t t_20 = v3.f0.f0;
int64_t t_21 = v3.f0.f1;
int64_t t_22 = v3.f0.f2;
int64_t t_23 = v3.f1.f0;
int64_t t_24 = v3.f1.f1;
int64_t t_25 = v3.f1.f2;
tn_arr * t_26 = tn_del_arr_new(0, 7, 8, 5184, 17095983691);
((int64_t *)t_26->p)[0] = t_20;
((int64_t *)t_26->p)[1] = t_21;
((int64_t *)t_26->p)[2] = t_22;
((int64_t *)t_26->p)[3] = t_23;
((int64_t *)t_26->p)[4] = t_24;
((int64_t *)t_26->p)[5] = t_25;
((int64_t *)t_26->p)[6] = INT64_C(1);
v4 = t_26;
int64_t l_27 = v0->len; void *d_27 = (void *)v0->p;
int64_t l_28 = v4->len; void *d_28 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 7, l_27) && tn_fits(INT64_C(0), 0, 7, l_28), 1), 1, 1.0)) {
for (v5 = 0; v5 < 7; v5++) {
int64_t t_29 = (int64_t)v5;
int64_t t_30 = ((int64_t *)d_28)[(int64_t)v5];
((int64_t *)d_27)[t_29] = t_30;
}
} else {
for (v5 = 0; v5 < 7; v5++) {
int64_t t_31 = (int64_t)v5;
int64_t t_32 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_28, 0)) tn_panic(1, 17095983692, t_32, l_28);
int64_t t_33 = ((int64_t *)d_28)[t_32];
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_27, 0)) tn_panic(1, 17095983692, t_31, l_27);
((int64_t *)d_27)[t_31] = t_33;
}

}

tn_release(mark); tn_del_out(dr_1);
}
static inline S_cave_plan_CaveEdit f_read_cave_plan(tn_arr * v0, tn_arr * v1) {
S_cave_plan_CaveEdit v2;
int32_t v3;
int32_t v4;
uint64_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_cave_plan_CaveEdit t_2 = (S_cave_plan_CaveEdit){ .f0 = (-1), .f1 = ((S_cave_field_CaveBall){ .f0 = UINT64_C(0), .f1 = INT64_C(0), .f2 = INT64_C(0), .f3 = INT64_C(0), .f4 = 0, .f5 = 0 }) };
v2 = t_2;
tn_arr * t_3 = tn_del_arr_new(0, 4, 4, 5180, 17095983698);
((int32_t *)t_3->p)[0] = 0;
((int32_t *)t_3->p)[1] = 1;
((int32_t *)t_3->p)[2] = 3;
((int32_t *)t_3->p)[3] = 4;
tn_arr * t_4 = t_3;
int32_t t_5 = t_4->len;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) {
v3 = ((int32_t *)t_4->p)[it_4];
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_6, 0)) tn_panic(1, 17095983698, t_7, l_6);
int64_t t_8 = ((int64_t *)d_6)[t_7];
uint8_t t_9 = (t_8 < INT64_C(0));
if (!t_9) {
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 17095983698, t_10, l_6);
int64_t t_11 = ((int64_t *)d_6)[t_10];
t_9 = (t_11 > INT64_C(4294967295));
}
if (t_9) {
S_cave_plan_CaveEdit t_12 = v2;
tn_release(mark); tn_del_out(dr_1); return t_12;
}
}


int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983699, t_13, v0->len);
int64_t t_14 = ((int64_t *)v0->p)[t_13];
uint8_t t_15 = (t_14 < INT64_C(0));
if (!t_15) {
int64_t t_16 = (int64_t)2;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983699, t_16, v0->len);
int64_t t_17 = ((int64_t *)v0->p)[t_16];
t_15 = (t_17 > INT64_C(2));
}
uint8_t t_18 = t_15;
if (!t_18) {
int64_t t_19 = (int64_t)8;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983699, t_19, v0->len);
int64_t t_20 = ((int64_t *)v0->p)[t_19];
t_18 = (t_20 < INT64_C(0));
}
uint8_t t_21 = t_18;
if (!t_21) {
int64_t t_22 = (int64_t)8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983699, t_22, v0->len);
int64_t t_23 = ((int64_t *)v0->p)[t_22];
t_21 = (t_23 > INT64_C(1000000));
}
uint8_t t_24 = t_21;
if (!t_24) {
int64_t t_25 = (int64_t)9;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983699, t_25, v0->len);
int64_t t_26 = ((int64_t *)v0->p)[t_25];
t_24 = (t_26 < INT64_C(0));
}
uint8_t t_27 = t_24;
if (!t_27) {
int64_t t_28 = (int64_t)9;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983699, t_28, v0->len);
int64_t t_29 = ((int64_t *)v0->p)[t_28];
t_27 = (t_29 > INT64_C(1));
}
if (t_27) {
S_cave_plan_CaveEdit t_30 = v2;
tn_release(mark); tn_del_out(dr_1); return t_30;
}
int64_t t_31 = (int64_t)2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983700, t_31, v0->len);
int64_t t_32 = ((int64_t *)v0->p)[t_31];
if (__builtin_expect((int32_t)t_32 != t_32, 0)) tn_panic(17, 17095983700, t_32, 4);
v4 = ((int32_t)t_32);
int64_t t_33 = (int64_t)3;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983701, t_33, v0->len);
int64_t t_34 = ((int64_t *)v0->p)[t_33];
int64_t t_35 = (int64_t)4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983701, t_35, v0->len);
int64_t t_36 = ((int64_t *)v0->p)[t_35];
v5 = (((uint64_t)t_34) | ((uint64_t)((uint64_t)((uint64_t)t_36) << (32 & 63))));
int64_t t_37 = (int64_t)0;
int64_t t_38 = (int64_t)0;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983702, t_38, v0->len);
int64_t t_39 = ((int64_t *)v0->p)[t_38];
int64_t t_40 = (int64_t)1;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983702, t_40, v0->len);
int64_t t_41 = ((int64_t *)v0->p)[t_40];
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v1->len, 0)) tn_panic(1, 17095983702, t_37, v1->len);
((uint64_t *)v1->p)[t_37] = (((uint64_t)t_39) | ((uint64_t)((uint64_t)((uint64_t)t_41) << (32 & 63))));
int64_t t_42 = (int64_t)0;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v1->len, 0)) tn_panic(1, 17095983703, t_42, v1->len);
uint64_t t_43 = ((uint64_t *)v1->p)[t_42];
uint8_t t_44 = (t_43 == UINT64_C(0));
if (!t_44) {
t_44 = ((v4 == 0) != (v5 == UINT64_C(0)));
}
if (t_44) {
S_cave_plan_CaveEdit t_45 = v2;
tn_release(mark); tn_del_out(dr_1); return t_45;
}
if ((v4 == 2)) {
int64_t t_46 = (int64_t)5;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983704, t_46, v0->len);
int64_t t_47 = ((int64_t *)v0->p)[t_46];
uint8_t t_48 = (t_47 != INT64_C(0));
if (!t_48) {
int64_t t_49 = (int64_t)6;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983704, t_49, v0->len);
int64_t t_50 = ((int64_t *)v0->p)[t_49];
t_48 = (t_50 != INT64_C(0));
}
uint8_t t_51 = t_48;
if (!t_51) {
int64_t t_52 = (int64_t)7;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983704, t_52, v0->len);
int64_t t_53 = ((int64_t *)v0->p)[t_52];
t_51 = (t_53 != INT64_C(0));
}
uint8_t t_54 = t_51;
if (!t_54) {
int64_t t_55 = (int64_t)8;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983704, t_55, v0->len);
int64_t t_56 = ((int64_t *)v0->p)[t_55];
t_54 = (t_56 != INT64_C(0));
}
uint8_t t_57 = t_54;
if (!t_57) {
int64_t t_58 = (int64_t)9;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983704, t_58, v0->len);
int64_t t_59 = ((int64_t *)v0->p)[t_58];
t_57 = (t_59 != INT64_C(0));
}
if (t_57) {
S_cave_plan_CaveEdit t_60 = v2;
tn_release(mark); tn_del_out(dr_1); return t_60;
}
} else {
int64_t t_61 = (int64_t)5;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983704, t_61, v0->len);
int64_t t_62 = ((int64_t *)v0->p)[t_61];
int64_t t_63 = (int64_t)6;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983704, t_63, v0->len);
int64_t t_64 = ((int64_t *)v0->p)[t_63];
int64_t t_65 = (int64_t)7;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983704, t_65, v0->len);
int64_t t_66 = ((int64_t *)v0->p)[t_65];
uint8_t t_67 = f__place_cave_plan(t_62, t_64, t_66);
uint8_t t_68 = (!t_67);
if (!t_68) {
int64_t t_69 = (int64_t)8;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983704, t_69, v0->len);
int64_t t_70 = ((int64_t *)v0->p)[t_69];
t_68 = (t_70 == INT64_C(0));
}
if (t_68) {
S_cave_plan_CaveEdit t_71 = v2;
tn_release(mark); tn_del_out(dr_1); return t_71;
}
}
int64_t t_72 = (int64_t)5;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983705, t_72, v0->len);
int64_t t_73 = ((int64_t *)v0->p)[t_72];
int64_t t_74 = (int64_t)6;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983705, t_74, v0->len);
int64_t t_75 = ((int64_t *)v0->p)[t_74];
int64_t t_76 = (int64_t)7;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983705, t_76, v0->len);
int64_t t_77 = ((int64_t *)v0->p)[t_76];
int64_t t_78 = (int64_t)8;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983705, t_78, v0->len);
int64_t t_79 = ((int64_t *)v0->p)[t_78];
if (__builtin_expect((int32_t)t_79 != t_79, 0)) tn_panic(17, 17095983705, t_79, 4);
int64_t t_80 = (int64_t)9;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v0->len, 0)) tn_panic(1, 17095983705, t_80, v0->len);
int64_t t_81 = ((int64_t *)v0->p)[t_80];
S_cave_field_CaveBall t_82 = (S_cave_field_CaveBall){ .f0 = v5, .f1 = t_73, .f2 = t_75, .f3 = t_77, .f4 = ((int32_t)t_79), .f5 = (t_81 == INT64_C(1)) };
S_cave_plan_CaveEdit t_83 = ((S_cave_plan_CaveEdit){ .f0 = v4, .f1 = t_82 });
tn_release(mark); tn_del_out(dr_1); return t_83;
}
static inline int64_t f_cell_size_cave_planet(int32_t v0, int32_t v1) {
int64_t v2;
int64_t t_1 = ((int64_t)((int64_t)v0));
int64_t t_2 = ((INT64_C(25) * ((int64_t)((int64_t)v1))) + INT64_C(13));
if (__builtin_expect(t_2 == 0, 0)) tn_panic(2, 17112760404, 0, 0);
v2 = (INT64_C(25) * (t_1 / t_2));
int64_t t_3;
uint8_t t_4 = (v2 > INT64_C(10000));
switch (t_4) {
case INT64_C(1):
{
t_3 = INT64_C(0);
break;
}
default: {
t_3 = v2;
break;
}
}
return t_3;
}
static tn_arr * f_inner_blocks_cave_planet(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
tn_arr * v5;
int64_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_cave_field_CavePoint), 17112760414);
v5 = t_1;
v6 = (((int64_t)((int64_t)v1)) * ((int64_t)v2));
int64_t t_2 = (v6 * INT64_C(65536));
int64_t t_3 = INT64_C(100);
if (((t_2 % t_3) != INT64_C(0))) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 17112760417, t_4, v4->len);
((int32_t *)v4->p)[t_4] = 1;
return v5;
}
int64_t t_5 = ((int64_t)v2);
int64_t t_6 = INT64_C(2);
int64_t t_7 = INT64_C(1);
int64_t t_8 = (t_5 / t_6);
int64_t t_9 = t_8 > t_7 ? t_8 : t_7;
int64_t t_10 = (((int64_t)((int64_t)v0)) - t_9);
if (__builtin_expect(v6 == 0, 0)) tn_panic(2, 17112760420, 0, 0);
int64_t t_11 = (t_10 / v6);
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 17112760420, t_11, 4);
v7 = ((int32_t)t_11);
uint8_t t_12 = (v7 < 1);
if (!t_12) {
t_12 = (v7 > 2);
}
uint8_t t_13 = t_12;
if (!t_13) {
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(8, v7, &t_14), 0)) tn_panic(217, 17112760421, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(t_14, v7, &t_15), 0)) tn_panic(217, 17112760421, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(t_15, v7, &t_16), 0)) tn_panic(217, 17112760421, 0, 0);
t_13 = (t_16 > v3);
}
if (t_13) {
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v4->len, 0)) tn_panic(1, 17112760422, t_17, v4->len);
((int32_t *)v4->p)[t_17] = 2;
return v5;
}
int32_t t_18 = v7;
int32_t t_19 = (- v7);
{
for (v8 = t_19; v8 < t_18; v8++) {
int32_t t_20 = v7;
int32_t t_21 = (- v7);
{
for (v9 = t_21; v9 < t_20; v9++) {
int32_t t_22 = v7;
int32_t t_23 = (- v7);
{
for (v10 = t_23; v10 < t_22; v10++) {
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_cave_field_CavePoint));
((S_cave_field_CavePoint *)v5->p)[v5->len++] = ((S_cave_field_CavePoint){ .f0 = ((int64_t)v8), .f1 = ((int64_t)v9), .f2 = ((int64_t)v10) });
}

}

}

}

}

}

return v5;
}
static tn_arr * f_chosen_cave_planet(tn_arr * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_range(0, t_1, 17112760440);
v3 = t_2;
c_mesh_reduce_965 q_3 = { 0, v0 };
s_mesh_reduce_100(&q_3, v3, 0);
int32_t t_4 = v0->len;
tn_arr * t_5 = tn_del_arr_fill(t_4, &(int32_t){ 0 }, 4, 5180, 17112760442);
v6 = t_5;
v7 = 0;
v8 = v2;
tn_arr * t_6 = v3;
int32_t t_7 = t_6->len;
int64_t l_8 = v0->len; void *d_8 = (void *)v0->p;
int64_t l_9 = v6->len; void *d_9 = (void *)v6->p;
if (tn_counts(v7, INT64_C(1), t_7)) {
for (int64_t it_6 = 0; it_6 < t_7; it_6++) {
v9 = ((int32_t *)t_6->p)[it_6];
uint8_t t_10 = (v7 >= v1);
if (!t_10) {
int64_t t_11 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_8, 0)) tn_panic(1, 17112760446, t_11, l_8);
int32_t t_12 = ((S_cave_planet_CaveWish *)d_8)[t_11].f2;
t_10 = (t_12 > v8);
}
if (t_10) {
continue;
}
int64_t t_13 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_9, 0)) tn_panic(1, 17112760447, t_13, l_9);
((int32_t *)d_9)[t_13] = 1;
v7 = (v7 + 1);
int64_t t_14 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_8, 0)) tn_panic(1, 17112760449, t_14, l_8);
int32_t t_15 = ((S_cave_planet_CaveWish *)d_8)[t_14].f2;
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(v8, t_15, &t_16), 0)) tn_panic(217, 17112760449, 0, 0);
v8 = t_16;
}

} else
for (int64_t it_6 = 0; it_6 < t_7; it_6++) {
v9 = ((int32_t *)t_6->p)[it_6];
uint8_t t_17 = (v7 >= v1);
if (!t_17) {
int64_t t_18 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_8, 0)) tn_panic(1, 17112760446, t_18, l_8);
int32_t t_19 = ((S_cave_planet_CaveWish *)d_8)[t_18].f2;
t_17 = (t_19 > v8);
}
if (t_17) {
continue;
}
int64_t t_20 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_9, 0)) tn_panic(1, 17112760447, t_20, l_9);
((int32_t *)d_9)[t_20] = 1;
v7 = (v7 + 1);
int64_t t_21 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_8, 0)) tn_panic(1, 17112760449, t_21, l_8);
int32_t t_22 = ((S_cave_planet_CaveWish *)d_8)[t_21].f2;
int32_t t_23; if (__builtin_expect(__builtin_sub_overflow(v8, t_22, &t_23), 0)) tn_panic(217, 17112760449, 0, 0);
v8 = t_23;
}


return v6;
}
static inline uint8_t f__is_first_cave_planet(S_cave_planet_CaveWish v0, S_cave_planet_CaveWish v1) {
uint8_t t_1;
uint8_t t_2 = v0.f3;
uint8_t t_3 = v1.f3;
uint8_t t_4 = (t_2 != t_3);
switch (t_4) {
case INT64_C(1):
{
uint8_t t_5 = v0.f3;
t_1 = t_5;
break;
}
default: {
uint8_t t_6;
double t_7 = v0.f1;
double t_8 = v1.f1;
uint8_t t_9 = (t_7 != t_8);
switch (t_9) {
case INT64_C(1):
{
double t_10 = v0.f1;
double t_11 = v1.f1;
t_6 = ((uint8_t)tn_lt_f64(t_10, t_11));
break;
}
default: {
uint64_t t_12 = v0.f0;
uint64_t t_13 = v1.f0;
t_6 = (t_12 < t_13);
break;
}
}
t_1 = t_6;
break;
}
}
return t_1;
}
static inline uint8_t f_is_leaf_cave_planet(S_cave_planet_CaveLeaf v0) {
int32_t t_1 = v0.f0;
uint8_t t_2 = (t_1 >= 0);
if (t_2) {
int32_t t_3 = v0.f0;
t_2 = (t_3 < 6);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v0.f1;
t_4 = (t_5 >= 0);
}
uint8_t t_6 = t_4;
if (t_6) {
int32_t t_7 = v0.f2;
t_6 = (t_7 >= 0);
}
uint8_t t_8 = t_6;
if (t_8) {
int32_t t_9 = v0.f3;
t_8 = (t_9 > 0);
}
uint8_t t_10 = t_8;
if (t_10) {
int32_t t_11 = v0.f4;
t_10 = (t_11 >= 0);
}
return t_10;
}
static inline uint8_t f__meet_cave_planet(S_cave_planet_CaveLeaf v0, S_cave_planet_CaveLeaf v1) {
int32_t t_1 = v0.f0;
int32_t t_2 = v1.f0;
uint8_t t_3 = (t_1 == t_2);
if (t_3) {
int32_t t_4 = v0.f1;
int32_t t_5 = v1.f1;
int32_t t_6 = v1.f3;
t_3 = (((int64_t)t_4) < (((int64_t)((int64_t)t_5)) + ((int64_t)t_6)));
}
uint8_t t_7 = t_3;
if (t_7) {
int32_t t_8 = v1.f1;
int32_t t_9 = v0.f1;
int32_t t_10 = v0.f3;
t_7 = (((int64_t)t_8) < (((int64_t)((int64_t)t_9)) + ((int64_t)t_10)));
}
uint8_t t_11 = t_7;
if (t_11) {
int32_t t_12 = v0.f2;
int32_t t_13 = v1.f2;
int32_t t_14 = v1.f3;
t_11 = (((int64_t)t_12) < (((int64_t)((int64_t)t_13)) + ((int64_t)t_14)));
}
uint8_t t_15 = t_11;
if (t_15) {
int32_t t_16 = v1.f2;
int32_t t_17 = v0.f2;
int32_t t_18 = v0.f3;
t_15 = (((int64_t)t_16) < (((int64_t)((int64_t)t_17)) + ((int64_t)t_18)));
}
return t_15;
}
static inline int32_t f_over_cave_planet(tn_arr * v0, S_cave_planet_CaveLeaf v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) {
S_cave_planet_CaveLeaf t_4 = ((S_cave_planet_CaveLeaf *)d_3)[(int64_t)v2];
uint8_t t_5 = f__meet_cave_planet(t_4, v1);
if (t_5) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 17112760466, t_6, l_3);
S_cave_planet_CaveLeaf t_7 = ((S_cave_planet_CaveLeaf *)d_3)[t_6];
uint8_t t_8 = f__meet_cave_planet(t_7, v1);
if (t_8) {
return v2;
}
}

}

return (-1);
}
static inline int64_t f_place_cost_cave_planet(int64_t v0, int64_t v1, int64_t v2, int64_t v3) {
int64_t v4;
int64_t v5;
v4 = (v0 + v1);
if ((v3 >= INT64_C(0))) {
int64_t t_1 = INT64_C(1);
int64_t t_2 = v3 > t_1 ? v3 : t_1;
v5 = t_2;
int64_t t_3 = (((v0 * INT64_C(65536)) + v5) - INT64_C(1));
int64_t t_4 = (t_3 / v5);
int64_t t_5 = t_4 > v4 ? t_4 : v4;
v4 = t_5;
}
int64_t t_6 = v2 < v4 ? v2 : v4;
return t_6;
}
static inline S_cave_show_CaveLoad f__load_cave_show(S_cave_show_CaveLoad v0, uint64_t v1, uint64_t v2, int64_t v3, uint64_t v4, uint64_t v5, uint64_t v6) {
if (__builtin_expect((uint32_t)v3 != v3, 0)) tn_panic(17, 17129537558, v3, 5);
uint64_t t_1 = v0.f3;
uint64_t t_2 = v0.f4;
uint64_t t_3 = v0.f5;
return ((S_cave_show_CaveLoad){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = (t_1 + v4), .f4 = (t_2 + v5), .f5 = (t_3 + v6) });
}
static inline uint8_t f_has_place_cave_show(tn_arr * v0, S_cave_show_CaveLoadLimits v1, uint64_t v2, uint64_t v3, uint64_t v4) {
S_cave_show_CaveLoad v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17129537562, t_1, v0->len);
S_cave_show_CaveLoad t_2 = ((S_cave_show_CaveLoad *)v0->p)[t_1];
v5 = t_2;
uint8_t t_3 = (v4 == UINT64_C(0));
if (!t_3) {
int64_t t_4 = v1.f4;
uint8_t t_5 = (v3 < ((uint64_t)t_4));
if (t_5) {
uint64_t t_6 = v1.f3;
t_5 = (v2 <= t_6);
}
uint8_t t_7 = t_5;
if (t_7) {
uint64_t t_8 = v1.f3;
t_7 = (v4 <= (t_8 - v2));
}
t_3 = t_7;
}
if (t_3) {
return 1;
}
int64_t t_9 = (int64_t)0;
uint64_t t_10 = v5.f0;
uint64_t t_11 = v5.f1;
int64_t t_12 = v5.f2;
S_cave_show_CaveLoad t_13 = f__load_cave_show(v5, t_10, t_11, t_12, UINT64_C(0), UINT64_C(0), UINT64_C(1));
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 17129537564, t_9, v0->len);
((S_cave_show_CaveLoad *)v0->p)[t_9] = t_13;
return 0;
}
static inline uint8_t f_may_bring_cave_show(tn_arr * v0, S_cave_show_CaveLoadLimits v1, uint64_t v2, uint64_t v3, uint64_t v4, uint8_t v5) {
S_cave_show_CaveLoad v6;
uint64_t v7;
int64_t v8;
uint8_t v9;
uint8_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17129537569, t_1, v0->len);
S_cave_show_CaveLoad t_2 = ((S_cave_show_CaveLoad *)v0->p)[t_1];
v6 = t_2;
uint8_t t_3 = (v2 == UINT64_C(0));
if (t_3) {
t_3 = v5;
}
if (t_3) {
return 0;
}
uint8_t t_4 = (!v5);
if (t_4) {
uint8_t t_5 = (v2 == UINT64_C(0));
if (!t_5) {
t_5 = (v3 == UINT64_C(0));
}
uint8_t t_6 = t_5;
if (!t_6) {
uint64_t t_7 = v1.f0;
t_6 = (v3 > t_7);
}
t_4 = t_6;
}
if (t_4) {
int64_t t_8 = (int64_t)0;
uint64_t t_9 = v6.f0;
uint64_t t_10 = v6.f1;
int64_t t_11 = v6.f2;
S_cave_show_CaveLoad t_12 = f__load_cave_show(v6, t_9, t_10, t_11, UINT64_C(1), UINT64_C(0), UINT64_C(0));
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 17129537572, t_8, v0->len);
((S_cave_show_CaveLoad *)v0->p)[t_8] = t_12;
return 0;
}
uint64_t t_13;
uint64_t t_14 = v6.f0;
uint8_t t_15 = (t_14 == v2);
switch (t_15) {
case INT64_C(1):
{
uint64_t t_16 = v6.f1;
t_13 = t_16;
break;
}
default: {
t_13 = ((uint64_t)UINT64_C(0));
break;
}
}
v7 = t_13;
int64_t t_17;
uint64_t t_18 = v6.f0;
uint8_t t_19 = (t_18 == v2);
switch (t_19) {
case INT64_C(1):
{
int64_t t_20 = v6.f2;
t_17 = t_20;
break;
}
default: {
t_17 = INT64_C(0);
break;
}
}
v8 = t_17;
int64_t t_21 = v1.f2;
v9 = (v4 >= ((uint64_t)t_21));
uint8_t t_22 = v9;
if (!t_22) {
int64_t t_23 = v1.f1;
t_22 = (v8 >= t_23);
}
uint8_t t_24 = t_22;
if (!t_24) {
uint64_t t_25 = v1.f0;
t_24 = (v3 > (t_25 - v7));
}
v10 = t_24;
int64_t t_26 = (int64_t)0;
S_cave_show_CaveLoad t_27;
uint8_t t_28 = v10;
switch (t_28) {
case INT64_C(1):
{
uint64_t t_29;
uint8_t t_30 = v9;
if (!t_30) {
t_30 = v5;
}
uint8_t t_31 = t_30;
switch (t_31) {
case INT64_C(1):
{
t_29 = UINT64_C(0);
break;
}
default: {
t_29 = UINT64_C(1);
break;
}
}
uint64_t t_32;
uint8_t t_33 = v9;
switch (t_33) {
case INT64_C(1):
{
t_32 = UINT64_C(1);
break;
}
default: {
t_32 = UINT64_C(0);
break;
}
}
S_cave_show_CaveLoad t_34 = f__load_cave_show(v6, v2, v7, v8, t_29, t_32, UINT64_C(0));
t_27 = t_34;
break;
}
default: {
S_cave_show_CaveLoad t_35 = f__load_cave_show(v6, v2, (v7 + v3), (v8 + INT64_C(1)), UINT64_C(0), UINT64_C(0), UINT64_C(0));
t_27 = t_35;
break;
}
}
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 17129537579, t_26, v0->len);
((S_cave_show_CaveLoad *)v0->p)[t_26] = t_27;
return (!v10);
}
static inline uint8_t f_may_try_cave_show(S_cave_show_CavePace v0, uint64_t v1, uint64_t v2) {
uint64_t t_1 = v0.f1;
uint8_t t_2 = (v1 == t_1);
if (t_2) {
uint64_t t_3 = v0.f5;
uint64_t t_4 = v0.f4;
t_2 = (t_3 < t_4);
}
uint8_t t_5 = t_2;
if (t_5) {
uint64_t t_6 = v0.f3;
t_5 = (v2 >= t_6);
}
uint8_t t_7 = t_5;
if (t_7) {
uint64_t t_8 = v0.f2;
t_7 = (v2 != t_8);
}
return t_7;
}
static inline S_cave_show_CavePace f_after_cave_show(S_cave_show_CavePace v0, uint64_t v1, uint8_t v2) {
uint64_t v3;
uint64_t v4;
if (v2) {
uint64_t t_1 = v0.f0;
uint64_t t_2 = v0.f1;
uint64_t t_3 = v0.f3;
uint64_t t_4 = v0.f4;
uint64_t t_5 = v0.f5;
S_cave_show_CavePace t_6 = (S_cave_show_CavePace){ .f0 = t_1, .f1 = t_2, .f2 = v1, .f3 = t_3, .f4 = t_4, .f5 = (t_5 + UINT64_C(1)), .f6 = UINT64_C(0) };
return t_6;
}
v3 = UINT64_C(18446744073709551615);
uint64_t t_7;
uint64_t t_8 = v0.f0;
uint8_t t_9 = (v1 > (v3 - t_8));
switch (t_9) {
case INT64_C(1):
{
t_7 = v3;
break;
}
default: {
uint64_t t_10 = v0.f0;
t_7 = (v1 + t_10);
break;
}
}
v4 = t_7;
uint64_t t_11 = v0.f0;
uint64_t t_12 = v0.f1;
uint64_t t_13 = v0.f4;
uint64_t t_14 = v0.f5;
uint64_t t_15 = v0.f6;
S_cave_show_CavePace t_16 = (S_cave_show_CavePace){ .f0 = t_11, .f1 = t_12, .f2 = v1, .f3 = v4, .f4 = t_13, .f5 = t_14, .f6 = (t_15 + UINT64_C(1)) };
return t_16;
}
static inline S_cave_show_CaveDrawn f__drawn_cave_show(S_cave_show_CaveDrawn v0, int32_t v1, uint8_t v2, uint8_t v3, uint8_t v4, uint8_t v5) {
S_cave_field_CavePoint t_1 = v0.f0;
uint64_t t_2 = v0.f1;
uint64_t t_3 = v0.f2;
uint64_t t_4 = v0.f3;
if (__builtin_expect((uint8_t)v1 != v1, 0)) tn_panic(17, 17129537615, v1, 1);
S_cave_show_CaveDrawn t_5 = (S_cave_show_CaveDrawn){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = t_4, .f4 = v1, .f5 = v2, .f6 = v3, .f7 = v4, .f8 = v5 };
return t_5;
}
static inline S_cave_show_CaveDrawn f_begun_cave_show(S_cave_show_CaveDrawn v0, uint64_t v1, uint64_t v2, uint64_t v3) {
S_cave_show_CaveDrawn v4;
S_cave_field_CavePoint t_1 = v0.f0;
int32_t t_2 = v0.f4;
uint8_t t_3 = v0.f5;
S_cave_show_CaveDrawn t_4 = (S_cave_show_CaveDrawn){ .f0 = t_1, .f1 = v1, .f2 = v2, .f3 = v3, .f4 = t_2, .f5 = t_3, .f6 = 0, .f7 = 0, .f8 = 0 };
v4 = t_4;
int32_t t_5;
uint8_t t_6 = v0.f5;
uint8_t t_7 = t_6;
switch (t_7) {
case INT64_C(1):
{
t_5 = 1;
break;
}
default: {
t_5 = 0;
break;
}
}
uint8_t t_8 = v0.f5;
S_cave_show_CaveDrawn t_9 = f__drawn_cave_show(v4, t_5, t_8, 0, 0, 0);
return t_9;
}
static inline uint8_t f_happened_cave_show(tn_arr * v0, int32_t v1, uint8_t v2) {
S_cave_show_CaveDrawn v3;
uint8_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17129537632, t_1, v0->len);
S_cave_show_CaveDrawn t_2 = ((S_cave_show_CaveDrawn *)v0->p)[t_1];
v3 = t_2;
uint8_t t_3;
int32_t t_4 = v1;
switch (t_4) {
case INT64_C(0):
{
uint8_t t_5 = v3.f8;
t_3 = (!t_5);
break;
}
case INT64_C(1):
{
uint8_t t_6 = v3.f8;
t_3 = (!t_6);
break;
}
case INT64_C(2):
{
uint8_t t_7 = v3.f6;
uint8_t t_8 = t_7;
if (t_8) {
uint8_t t_9 = v3.f5;
t_8 = t_9;
}
uint8_t t_10 = t_8;
if (t_10) {
t_10 = v2;
}
uint8_t t_11 = t_10;
if (t_11) {
uint8_t t_12 = v3.f8;
t_11 = (!t_12);
}
t_3 = t_11;
break;
}
case INT64_C(3):
{
uint8_t t_13 = v3.f5;
t_3 = t_13;
break;
}
case INT64_C(4):
{
t_3 = 1;
break;
}
default: {
uint8_t t_14 = v3.f8;
uint8_t t_15 = t_14;
if (t_15) {
t_15 = v2;
}
t_3 = t_15;
break;
}
}
v4 = t_3;
if ((!v4)) {
return 0;
}
int64_t t_16 = (int64_t)0;
S_cave_show_CaveDrawn t_17;
int32_t t_18 = v1;
switch (t_18) {
case INT64_C(0):
{
int32_t t_19;
uint8_t t_20 = v3.f7;
uint8_t t_21 = t_20;
switch (t_21) {
case INT64_C(1):
{
int32_t t_22 = v3.f4;
t_19 = t_22;
break;
}
default: {
t_19 = 1;
break;
}
}
uint8_t t_23 = v3.f6;
uint8_t t_24 = v3.f7;
S_cave_show_CaveDrawn t_25 = f__drawn_cave_show(v3, t_19, 1, t_23, t_24, 0);
t_17 = t_25;
break;
}
case INT64_C(1):
{
int32_t t_26 = v3.f4;
uint8_t t_27 = v3.f5;
uint8_t t_28 = v3.f7;
S_cave_show_CaveDrawn t_29 = f__drawn_cave_show(v3, t_26, t_27, 1, t_28, 0);
t_17 = t_29;
break;
}
case INT64_C(2):
{
S_cave_show_CaveDrawn t_30 = f__drawn_cave_show(v3, 2, 1, 1, 1, 0);
t_17 = t_30;
break;
}
case INT64_C(3):
{
uint8_t t_31 = v3.f8;
S_cave_show_CaveDrawn t_32 = f__drawn_cave_show(v3, 1, 1, 0, 0, t_31);
t_17 = t_32;
break;
}
default: {
int32_t t_33 = v3.f4;
uint8_t t_34 = v3.f5;
uint8_t t_35 = v3.f6;
uint8_t t_36 = v3.f7;
S_cave_show_CaveDrawn t_37 = f__drawn_cave_show(v3, t_33, t_34, t_35, t_36, 1);
t_17 = t_37;
break;
}
}
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 17129537642, t_16, v0->len);
((S_cave_show_CaveDrawn *)v0->p)[t_16] = t_17;
return 1;
}
static inline int64_t f_begins_cave_show(tn_arr * v0, tn_arr * v1) {
int64_t v2;
int32_t v3;
v2 = INT64_C(0);
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_5 = (int64_t)v3;
((uint32_t *)d_3)[t_5] = v2;
int64_t t_6 = ((uint32_t *)d_4)[(int64_t)v3];
v2 = ((v2 + t_6) & INT64_C(4294967295));
}
} else {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 17129537658, t_7, l_3);
((uint32_t *)d_3)[t_7] = v2;
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 17129537659, t_8, l_4);
int64_t t_9 = ((uint32_t *)d_4)[t_8];
v2 = ((v2 + t_9) & INT64_C(4294967295));
}

}

return v2;
}
static tn_arr * f_edges_cave_show(tn_arr * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int64_t v4;
int32_t v5;
tn_arr * t_1 = tn_arr_new(0, 4, 17129537665);
v2 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
{
for (v3 = 0; v3 < t_3; v3++) {
int64_t t_4 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17129537667, t_4, v0->len);
int64_t t_5 = ((uint32_t *)v0->p)[t_4];
v4 = (t_5 & INT64_C(127));
int64_t t_6 = (int64_t)v3;
int32_t t_7 = v2->len;
int64_t t_8 = (((int64_t)((uint64_t)((int64_t)((int64_t)t_7)) << (7 & 63))) | v4);
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 17129537668, t_8, 5);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 17129537668, t_6, v1->len);
((uint32_t *)v1->p)[t_6] = t_8;
if ((v4 == INT64_C(0))) {
continue;
}
{
for (v5 = 0; v5 < 7; v5++) {
if ((((v4 >> (v5 & 63)) & INT64_C(1)) == INT64_C(1))) {
int64_t t_9 = ((((int64_t)v3) * INT64_C(8)) + ((int64_t)v5));
if (__builtin_expect((uint32_t)t_9 != t_9, 0)) tn_panic(17, 17129537670, t_9, 5);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
((uint32_t *)v2->p)[v2->len++] = t_9;
}
}

}

}

}

return v2;
}
static inline int64_t f_between_cave_show(tn_arr * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
v2 = 0;
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (tn_counts(v2, INT64_C(1), t_2)) {
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v3 = ((int32_t *)t_1->p)[it_1];
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow((v3 >> (1 & 31)), 8, &t_4), 0)) tn_panic(217, 17129537677, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 7, &t_5), 0)) tn_panic(217, 17129537677, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 17129537677, t_6, l_3);
int32_t t_7 = ((int32_t *)d_3)[t_6];
if ((t_7 != 0)) {
v2 = (v2 + 1);
}
}

} else
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v3 = ((int32_t *)t_1->p)[it_1];
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow((v3 >> (1 & 31)), 8, &t_8), 0)) tn_panic(217, 17129537677, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 7, &t_9), 0)) tn_panic(217, 17129537677, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 17129537677, t_10, l_3);
int32_t t_11 = ((int32_t *)d_3)[t_10];
if ((t_11 != 0)) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_12), 0)) tn_panic(217, 17129537677, 0, 0);
v2 = t_12;
}
}


return ((int64_t)v2);
}
static tn_arr * f_shaft(S_cave_field_CaveShaft v0, int32_t v1, int32_t v2, void * v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
int32_t v7;
double v8;
int32_t v9;
double v10;
double v11;
double v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5185, 17129537685);
v5 = t_1;
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5185, 17129537686);
v6 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_3), 0)) tn_panic(217, 17129537687, 0, 0);
int32_t t_4 = t_3;
{
for (v7 = 0; v7 < t_4; v7++) {
v8 = (((double)v7) / ((double)v2));
int32_t t_5 = v1;
{
for (v9 = 0; v9 < t_5; v9++) {
v10 = (((6.283185307179586) * ((double)v9)) / ((double)v1));
int64_t t_6 = v0.f1;
int32_t t_7 = v0.f5;
v11 = (((double)t_6) + (((double)t_7) * (f_cos2(v10))));
int64_t t_8 = v0.f2;
int32_t t_9 = v0.f5;
v12 = (((double)t_8) + (((double)t_9) * (f_sin2(v10))));
if ((v7 == 0)) {
int64_t t_10 = f__near_cave_show(v11);
int64_t t_11 = f__near_cave_show(v12);
double t_12 = ((double (*)(void *, int64_t, int64_t))*(void **)v3)(v3, t_10, t_11);
tn_del_alive(v6, 0, 17129537693);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
((double *)v6->p)[v6->len++] = t_12;
}
tn_del_alive(v5, 0, 17129537694);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
((double *)v5->p)[v5->len++] = v11;
int64_t t_13 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v6->len, 0)) tn_panic(1, 17129537695, t_13, v6->len);
double t_14 = ((double *)v6->p)[t_13];
int64_t t_15 = v0.f4;
int64_t t_16 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v6->len, 0)) tn_panic(1, 17129537695, t_16, v6->len);
double t_17 = ((double *)v6->p)[t_16];
tn_del_alive(v5, 0, 17129537695);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
((double *)v5->p)[v5->len++] = (t_14 + ((((double)t_15) - t_17) * v8));
tn_del_alive(v5, 0, 17129537696);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
((double *)v5->p)[v5->len++] = v12;
}

}

}

}

v13 = 0;
int32_t t_18 = v2;
int64_t l_19 = v4->len; void *d_19 = (void *)v4->p;
char *m_20 = tn_mark();
int64_t dr_21 = tn_del_in();
{
for (v14 = 0; v14 < t_18; v14++) { tn_release(m_20); tn_del_round(dr_21);
int32_t t_22 = v1;
char *m_23 = tn_mark();
int64_t dr_24 = tn_del_in();
{
for (v15 = 0; v15 < t_22; v15++) { tn_release(m_23); tn_del_round(dr_24);
int32_t t_25 = (v15 + 1);
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 17129537702, 0, 0);
v16 = (t_25 % v1);
int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(v14, v1, &t_26), 0)) tn_panic(217, 17129537703, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, v15, &t_27), 0)) tn_panic(217, 17129537703, 0, 0);
v17 = t_27;
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(v14, v1, &t_28), 0)) tn_panic(217, 17129537704, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, v16, &t_29), 0)) tn_panic(217, 17129537704, 0, 0);
v18 = t_29;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v17, v1, &t_30), 0)) tn_panic(217, 17129537705, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v18, v1, &t_31), 0)) tn_panic(217, 17129537705, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v17, v1, &t_32), 0)) tn_panic(217, 17129537705, 0, 0);
tn_arr * t_33 = tn_del_arr_new(0, 6, 4, 5180, 17129537705);
((int32_t *)t_33->p)[0] = v17;
((int32_t *)t_33->p)[1] = v18;
((int32_t *)t_33->p)[2] = t_30;
((int32_t *)t_33->p)[3] = v18;
((int32_t *)t_33->p)[4] = t_31;
((int32_t *)t_33->p)[5] = t_32;
tn_arr * t_34 = t_33;
int32_t t_35 = t_34->len;
if (tn_counts(v13, INT64_C(1), t_35)) {
for (int64_t it_34 = 0; it_34 < t_35; it_34++) {
v19 = ((int32_t *)t_34->p)[it_34];
int64_t t_36 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_19, 0)) tn_panic(1, 17129537706, t_36, l_19);
((int32_t *)d_19)[t_36] = v19;
v13 = (v13 + 1);
}

} else
for (int64_t it_34 = 0; it_34 < t_35; it_34++) {
v19 = ((int32_t *)t_34->p)[it_34];
int64_t t_37 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_19, 0)) tn_panic(1, 17129537706, t_37, l_19);
((int32_t *)d_19)[t_37] = v19;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v13, 1, &t_38), 0)) tn_panic(217, 17129537707, 0, 0);
v13 = t_38;
}


}
tn_release(m_23); tn_del_round(dr_24);
}
 tn_del_out(dr_24);
}
tn_release(m_20); tn_del_round(dr_21);
}
 tn_del_out(dr_21);
return v5;
}
static inline int64_t f__near_cave_show(double v0) {
int64_t t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_2) {
case INT64_C(1):
{
int64_t t_3 = tn_f2i((v0 - (0.5)));
t_1 = t_3;
break;
}
default: {
int64_t t_4 = tn_f2i((v0 + (0.5)));
t_1 = t_4;
break;
}
}
return t_1;
}
static tn_arr * f_ground_cave_show(tn_arr * v0, double v1, double v2, float v3) {
tn_arr * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
S_vec3 v8;
S_vec3 v9;
int32_t v10;
int32_t v11;
float v12;
float v13;
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow((t_1 / 9), 24, &t_2), 0)) tn_panic(217, 17129537717, 0, 0);
tn_arr * t_3 = tn_del_arr_fill(t_2, &(float){ (0.0f) }, 4, 5183, 17129537717);
v4 = t_3;
tn_arr * t_4 = tn_del_arr_fill(9, &(float){ (0.0f) }, 4, 5183, 17129537718);
v5 = t_4;
int32_t t_5 = v0->len;
int32_t t_6 = (t_5 / 9);
int64_t l_7 = v5->len; void *d_7 = (void *)v5->p;
int64_t l_8 = v0->len; void *d_8 = (void *)v0->p;
int64_t l_9 = v4->len; void *d_9 = (void *)v4->p;
{
for (v6 = 0; v6 < t_6; v6++) {
int64_t t_10 = v6;
int64_t t_11 = 9;
int64_t t_12 = t_10 * t_11;
int64_t t_13 = INT64_C(0) + t_12;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 9, l_7) && tn_fits(t_13, 0, 9, l_8), 1), 1, 1.0)) {
for (v7 = 0; v7 < 9; v7++) {
int64_t t_14 = (int64_t)v7;
double t_15 = ((double *)d_8)[(((int64_t)v6 * (int64_t)9) + (int64_t)v7)];
double t_16;
uint8_t t_17 = ((v7 % 3) == 0);
switch (t_17) {
case INT64_C(1):
{
t_16 = v1;
break;
}
default: {
double t_18;
uint8_t t_19 = ((v7 % 3) == 2);
switch (t_19) {
case INT64_C(1):
{
t_18 = v2;
break;
}
default: {
t_18 = (0.0);
break;
}
}
t_16 = t_18;
break;
}
}
((float *)d_7)[t_14] = ((float)(t_15 - t_16));
}
} else {
for (v7 = 0; v7 < 9; v7++) {
int64_t t_20 = (int64_t)v7;
int64_t t_21 = (((int64_t)v6 * (int64_t)9) + (int64_t)v7);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_8, 0)) tn_panic(1, 17129537720, t_21, l_8);
double t_22 = ((double *)d_8)[t_21];
double t_23;
uint8_t t_24 = ((v7 % 3) == 0);
switch (t_24) {
case INT64_C(1):
{
t_23 = v1;
break;
}
default: {
double t_25;
uint8_t t_26 = ((v7 % 3) == 2);
switch (t_26) {
case INT64_C(1):
{
t_25 = v2;
break;
}
default: {
t_25 = (0.0);
break;
}
}
t_23 = t_25;
break;
}
}
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537720, t_20, l_7);
((float *)d_7)[t_20] = ((float)(t_22 - t_23));
}

}

int64_t t_27 = (int64_t)0;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537721, t_27, l_7);
float t_28 = ((float *)d_7)[t_27];
int64_t t_29 = (int64_t)1;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537721, t_29, l_7);
float t_30 = ((float *)d_7)[t_29];
int64_t t_31 = (int64_t)2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537721, t_31, l_7);
float t_32 = ((float *)d_7)[t_31];
S_vec3 t_33 = f_shader_new_vec3_float_float_float(t_28, t_30, t_32);
v8 = t_33;
int64_t t_34 = (int64_t)3;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537722, t_34, l_7);
float t_35 = ((float *)d_7)[t_34];
int64_t t_36 = (int64_t)4;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537722, t_36, l_7);
float t_37 = ((float *)d_7)[t_36];
int64_t t_38 = (int64_t)5;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537722, t_38, l_7);
float t_39 = ((float *)d_7)[t_38];
S_vec3 t_40 = f_shader_new_vec3_float_float_float(t_35, t_37, t_39);
S_vec3 t_41 = f_shader_sub_vec3_vec3(t_40, v8);
int64_t t_42 = (int64_t)6;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537722, t_42, l_7);
float t_43 = ((float *)d_7)[t_42];
int64_t t_44 = (int64_t)7;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537722, t_44, l_7);
float t_45 = ((float *)d_7)[t_44];
int64_t t_46 = (int64_t)8;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537722, t_46, l_7);
float t_47 = ((float *)d_7)[t_46];
S_vec3 t_48 = f_shader_new_vec3_float_float_float(t_43, t_45, t_47);
S_vec3 t_49 = f_shader_sub_vec3_vec3(t_48, v8);
S_vec3 t_50 = f_shader_fn_cross_vec3_vec3(t_41, t_49);
S_vec3 t_51 = f__unit_cave_show(t_50);
v9 = t_51;
int64_t t_52 = INT64_C(0) * 3;
int64_t t_53 = INT64_C(0) * 3;
int64_t t_54 = 2;
int64_t t_55 = t_53 + t_54;
int64_t t_56 = INT64_C(0) * 3;
int64_t t_57 = 1;
int64_t t_58 = t_56 + t_57;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_52, (int64_t)(0) * 3, ((int64_t)(3) - 1) * 3 + 1, l_7) && tn_fits(t_55, (int64_t)(0) * 3, ((int64_t)(3) - 1) * 3 + 1, l_7) && tn_fits(t_58, (int64_t)(0) * 3, ((int64_t)(3) - 1) * 3 + 1, l_7), 1), 1, 1.0)) {
for (v10 = 0; v10 < 3; v10++) {
int32_t t_59; if (__builtin_expect(__builtin_mul_overflow(((v6 * 3) + v10), 8, &t_59), 0)) tn_panic(217, 17129537724, 0, 0);
v11 = t_59;
float t_60 = ((float *)d_7)[((int64_t)v10 * (int64_t)3)];
v12 = t_60;
float t_61 = ((float *)d_7)[(((int64_t)v10 * (int64_t)3) + (int64_t)2)];
v13 = t_61;
int64_t t_62 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537727, t_62, l_9);
((float *)d_9)[t_62] = v12;
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_63), 0)) tn_panic(217, 17129537728, 0, 0);
int64_t t_64 = (int64_t)t_63;
float t_65 = ((float *)d_7)[(((int64_t)v10 * (int64_t)3) + (int64_t)1)];
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537728, t_64, l_9);
((float *)d_9)[t_64] = t_65;
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_66), 0)) tn_panic(217, 17129537729, 0, 0);
int64_t t_67 = (int64_t)t_66;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537729, t_67, l_9);
((float *)d_9)[t_67] = v13;
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v11, 3, &t_68), 0)) tn_panic(217, 17129537730, 0, 0);
int64_t t_69 = (int64_t)t_68;
float t_70 = v9.f0;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537730, t_69, l_9);
((float *)d_9)[t_69] = t_70;
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v11, 4, &t_71), 0)) tn_panic(217, 17129537731, 0, 0);
int64_t t_72 = (int64_t)t_71;
float t_73 = v9.f1;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537731, t_72, l_9);
((float *)d_9)[t_72] = t_73;
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(v11, 5, &t_74), 0)) tn_panic(217, 17129537732, 0, 0);
int64_t t_75 = (int64_t)t_74;
float t_76 = v9.f2;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537732, t_75, l_9);
((float *)d_9)[t_75] = t_76;
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(v11, 6, &t_77), 0)) tn_panic(217, 17129537733, 0, 0);
int64_t t_78 = (int64_t)t_77;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537733, t_78, l_9);
((float *)d_9)[t_78] = (((float)(v1 + ((double)v12))) * v3);
int32_t t_79; if (__builtin_expect(__builtin_add_overflow(v11, 7, &t_79), 0)) tn_panic(217, 17129537734, 0, 0);
int64_t t_80 = (int64_t)t_79;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537734, t_80, l_9);
((float *)d_9)[t_80] = (((float)(v2 + ((double)v13))) * v3);
}
} else {
for (v10 = 0; v10 < 3; v10++) {
int32_t t_81; if (__builtin_expect(__builtin_mul_overflow(((v6 * 3) + v10), 8, &t_81), 0)) tn_panic(217, 17129537724, 0, 0);
v11 = t_81;
int64_t t_82 = ((int64_t)v10 * (int64_t)3);
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537725, t_82, l_7);
float t_83 = ((float *)d_7)[t_82];
v12 = t_83;
int64_t t_84 = (((int64_t)v10 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537726, t_84, l_7);
float t_85 = ((float *)d_7)[t_84];
v13 = t_85;
int64_t t_86 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537727, t_86, l_9);
((float *)d_9)[t_86] = v12;
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_87), 0)) tn_panic(217, 17129537728, 0, 0);
int64_t t_88 = (int64_t)t_87;
int64_t t_89 = (((int64_t)v10 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_7, 0)) tn_panic(1, 17129537728, t_89, l_7);
float t_90 = ((float *)d_7)[t_89];
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537728, t_88, l_9);
((float *)d_9)[t_88] = t_90;
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_91), 0)) tn_panic(217, 17129537729, 0, 0);
int64_t t_92 = (int64_t)t_91;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537729, t_92, l_9);
((float *)d_9)[t_92] = v13;
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(v11, 3, &t_93), 0)) tn_panic(217, 17129537730, 0, 0);
int64_t t_94 = (int64_t)t_93;
float t_95 = v9.f0;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537730, t_94, l_9);
((float *)d_9)[t_94] = t_95;
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(v11, 4, &t_96), 0)) tn_panic(217, 17129537731, 0, 0);
int64_t t_97 = (int64_t)t_96;
float t_98 = v9.f1;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537731, t_97, l_9);
((float *)d_9)[t_97] = t_98;
int32_t t_99; if (__builtin_expect(__builtin_add_overflow(v11, 5, &t_99), 0)) tn_panic(217, 17129537732, 0, 0);
int64_t t_100 = (int64_t)t_99;
float t_101 = v9.f2;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537732, t_100, l_9);
((float *)d_9)[t_100] = t_101;
int32_t t_102; if (__builtin_expect(__builtin_add_overflow(v11, 6, &t_102), 0)) tn_panic(217, 17129537733, 0, 0);
int64_t t_103 = (int64_t)t_102;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537733, t_103, l_9);
((float *)d_9)[t_103] = (((float)(v1 + ((double)v12))) * v3);
int32_t t_104; if (__builtin_expect(__builtin_add_overflow(v11, 7, &t_104), 0)) tn_panic(217, 17129537734, 0, 0);
int64_t t_105 = (int64_t)t_104;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_9, 0)) tn_panic(1, 17129537734, t_105, l_9);
((float *)d_9)[t_105] = (((float)(v2 + ((double)v13))) * v3);
}

}

}

}

return v4;
}
static inline S_vec3 f__unit_cave_show(S_vec3 v0) {
float v1;
float t_1 = v0.f0;
float t_2 = v0.f0;
float t_3 = v0.f1;
float t_4 = v0.f1;
float t_5 = v0.f2;
float t_6 = v0.f2;
float t_7 = sqrtf((((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6)));
v1 = t_7;
S_vec3 t_8;
uint8_t t_9 = (v1 > (1e-8f));
switch (t_9) {
case INT64_C(1):
{
S_vec3 t_10 = f_shader_mul_vec3_float(v0, ((1.0f) / v1));
t_8 = t_10;
break;
}
default: {
S_vec3 t_11 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
t_8 = t_11;
break;
}
}
return t_8;
}
static inline S_cave_field_CavePoint f_place_cave_walk(int64_t v0, int64_t v1, int64_t v2) {
return ((S_cave_field_CavePoint){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline uint8_t f_in_world(S_cave_field_CavePoint v0) {
int64_t t_1 = v0.f0;
int64_t t_2 = t_1 < 0 ? -t_1 : t_1;
int64_t t_3 = v0.f1;
int64_t t_4 = t_3 < 0 ? -t_3 : t_3;
int64_t t_5 = v0.f2;
int64_t t_6 = t_5 < 0 ? -t_5 : t_5;
int64_t t_7 = t_6 > t_4 ? t_6 : t_4;
int64_t t_8 = t_7 > t_2 ? t_7 : t_2;
return (t_8 <= INT64_C(1000000000));
}
static inline int64_t f__asked_cave_walk(S_cave_walk_Walk * v0, int32_t v1, S_cave_field_CavePoint v2, S_cave_field_CavePoint v3) {
void * t_1 = v0->f3;
int64_t t_2 = v2.f0;
int64_t t_3 = v2.f1;
int64_t t_4 = v2.f2;
int64_t t_5 = v3.f0;
int64_t t_6 = v3.f1;
int64_t t_7 = v3.f2;
int64_t t_8 = ((int64_t (*)(void *, int32_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t))*(void **)t_1)(t_1, v1, t_2, t_3, t_4, t_5, t_6, t_7);
return t_8;
}
static inline uint8_t f__knows_cave_walk(S_cave_walk_Walk * v0, int32_t v1) {
int32_t t_1 = v0->f2;
return (((t_1 >> (v1 & 31)) & 1) == 1);
}
static inline uint8_t f__is_leaning(S_cave_walk_Walk * v0) {
int32_t t_1 = v0->f1.f0;
uint8_t t_2 = (t_1 == 0);
if (t_2) {
uint8_t t_3 = f__knows_cave_walk(v0, 7);
t_2 = t_3;
}
return t_2;
}
static inline int32_t f__lean_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1) {
tn_arr * v2;
uint8_t t_1 = f_in_world(v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__knows_cave_walk(v0, 7);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f__knows_cave_walk(v0, 0);
uint8_t t_6 = t_5;
if (t_6) {
int64_t t_7 = f__asked_cave_walk(v0, 0, v1, v1);
t_6 = (t_7 == INT64_C(0));
}
t_4 = t_6;
}
if (t_4) {
return 0;
}
int64_t t_8 = f__asked_cave_walk(v0, 7, v1, v1);
if ((t_8 == INT64_C(0))) {
return 0;
}
tn_arr * t_9 = v0->f5;
v2 = t_9;
uint8_t t_10 = v0->f4;
if (t_10) {
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 17146314833, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
S_real_Float t_13 = f__number_cave_walk(t_12);
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 17146314833, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
S_real_Float t_16 = f__number_cave_walk(t_15);
int64_t t_17 = (int64_t)2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 17146314833, t_17, v2->len);
int64_t t_18 = ((int64_t *)v2->p)[t_17];
S_real_Float t_19 = f__number_cave_walk(t_18);
int32_t t_20 = f__basis_real_Float_(t_13, t_16, t_19, v2);
return t_20;
}
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 17146314834, t_21, v2->len);
int64_t t_22 = ((int64_t *)v2->p)[t_21];
int64_t t_23 = (int64_t)1;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 17146314834, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
int64_t t_25 = (int64_t)2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 17146314834, t_25, v2->len);
int64_t t_26 = ((int64_t *)v2->p)[t_25];
int32_t t_27 = f__basis_real_Fix_(((S_real_Fix){ .f0 = t_22 }), ((S_real_Fix){ .f0 = t_24 }), ((S_real_Fix){ .f0 = t_26 }), v2);
return t_27;
}
static inline S_real_Float f__number_cave_walk(int64_t v0) {
S_real_Float t_1 = f_held_real_n(((S_real_Float){ .f0 = (0.0) }), v0);
return t_1;
}
static inline int64_t f__cm_cave_walk(int64_t v0) {
int64_t t_1;
uint8_t t_2 = (v0 < INT64_C(0));
switch (t_2) {
case INT64_C(1):
{
t_1 = INT64_C(-32768);
break;
}
default: {
t_1 = INT64_C(32768);
break;
}
}
int64_t t_3 = (v0 + t_1);
int64_t t_4 = INT64_C(65536);
return (t_3 / t_4);
}
static inline S_cave_field_CavePoint f__moved_cave_walk(tn_arr * v0, S_cave_field_CavePoint v1, int64_t v2, int64_t v3, int64_t v4) {
int64_t t_1 = v1.f0;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314839, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
int64_t t_4 = (int64_t)3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314839, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
int64_t t_6 = (int64_t)6;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314839, t_6, v0->len);
int64_t t_7 = ((int64_t *)v0->p)[t_6];
int64_t t_8 = f__cm_cave_walk((((v2 * t_3) + (v3 * t_5)) + (v4 * t_7)));
int64_t t_9 = v1.f1;
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314839, t_10, v0->len);
int64_t t_11 = ((int64_t *)v0->p)[t_10];
int64_t t_12 = (int64_t)4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314839, t_12, v0->len);
int64_t t_13 = ((int64_t *)v0->p)[t_12];
int64_t t_14 = (int64_t)7;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314839, t_14, v0->len);
int64_t t_15 = ((int64_t *)v0->p)[t_14];
int64_t t_16 = f__cm_cave_walk((((v2 * t_11) + (v3 * t_13)) + (v4 * t_15)));
int64_t t_17 = v1.f2;
int64_t t_18 = (int64_t)2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314839, t_18, v0->len);
int64_t t_19 = ((int64_t *)v0->p)[t_18];
int64_t t_20 = (int64_t)5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314839, t_20, v0->len);
int64_t t_21 = ((int64_t *)v0->p)[t_20];
int64_t t_22 = (int64_t)8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314839, t_22, v0->len);
int64_t t_23 = ((int64_t *)v0->p)[t_22];
int64_t t_24 = f__cm_cave_walk((((v2 * t_19) + (v3 * t_21)) + (v4 * t_23)));
S_cave_field_CavePoint t_25 = f_place_cave_walk((t_1 + t_8), (t_9 + t_16), (t_17 + t_24));
return t_25;
}
static inline uint8_t f_is_upright(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1) {
uint8_t t_1 = f_in_world(v1);
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = f__is_leaning(v0);
uint8_t t_4 = (!t_3);
if (!t_4) {
int32_t t_5 = f__lean_cave_walk(v0, v1);
t_4 = (t_5 == 3);
}
t_2 = t_4;
}
return t_2;
}
static inline uint8_t f_is_there_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2) {
int64_t v3;
S_cave_field_CavePoint v4;
S_cave_field_CavePoint v5;
int64_t v6;
uint8_t t_1 = f_in_world(v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f_in_world(v2);
t_2 = (!t_3);
}
if (t_2) {
return 0;
}
uint8_t t_4 = f__knows_cave_walk(v0, 0);
if ((!t_4)) {
return 1;
}
int32_t t_5 = v0->f1.f1;
v3 = ((int64_t)((int64_t)t_5));
int64_t t_6 = v1.f0;
int64_t t_7 = v2.f0;
int64_t t_8 = t_7 < t_6 ? t_7 : t_6;
int64_t t_9 = v1.f1;
int64_t t_10 = v2.f1;
int64_t t_11 = t_10 < t_9 ? t_10 : t_9;
int64_t t_12 = v1.f2;
int64_t t_13 = v2.f2;
int64_t t_14 = t_13 < t_12 ? t_13 : t_12;
S_cave_field_CavePoint t_15 = f_place_cave_walk(t_8, t_11, t_14);
v4 = t_15;
int64_t t_16 = v1.f0;
int64_t t_17 = v2.f0;
int64_t t_18 = t_17 > t_16 ? t_17 : t_16;
int64_t t_19 = v1.f1;
int64_t t_20 = v2.f1;
int64_t t_21 = t_20 > t_19 ? t_20 : t_19;
int64_t t_22 = v1.f2;
int64_t t_23 = v2.f2;
int64_t t_24 = t_23 > t_22 ? t_23 : t_22;
S_cave_field_CavePoint t_25 = f_place_cave_walk(t_18, t_21, t_24);
v5 = t_25;
uint8_t t_26 = f__is_leaning(v0);
if (t_26) {
int32_t t_27 = v0->f1.f2;
int32_t t_28 = v0->f1.f4;
int64_t t_29 = ((int64_t)t_27);
int64_t t_30 = ((int64_t)t_28);
int64_t t_31 = t_30 > t_29 ? t_30 : t_29;
v6 = (t_31 + (INT64_C(2) * v3));
int64_t t_32 = v4.f0;
int64_t t_33 = v4.f1;
int64_t t_34 = v4.f2;
S_cave_field_CavePoint t_35 = f_place_cave_walk((t_32 - v6), (t_33 - v6), (t_34 - v6));
v4 = t_35;
int64_t t_36 = v5.f0;
int64_t t_37 = v5.f1;
int64_t t_38 = v5.f2;
S_cave_field_CavePoint t_39 = f_place_cave_walk((t_36 + v6), (t_37 + v6), (t_38 + v6));
v5 = t_39;
} else {
int64_t t_40 = v4.f0;
int64_t t_41 = v4.f1;
int64_t t_42;
int32_t t_43 = v0->f1.f0;
uint8_t t_44 = (t_43 == 0);
switch (t_44) {
case INT64_C(1):
{
int32_t t_45 = v0->f1.f4;
t_42 = ((int64_t)t_45);
break;
}
default: {
t_42 = INT64_C(0);
break;
}
}
int64_t t_46 = v4.f2;
S_cave_field_CavePoint t_47 = f_place_cave_walk((t_40 - v3), (t_41 - t_42), (t_46 - v3));
v4 = t_47;
int64_t t_48 = v5.f0;
int64_t t_49 = v5.f1;
int32_t t_50 = v0->f1.f2;
int64_t t_51 = v5.f2;
S_cave_field_CavePoint t_52 = f_place_cave_walk((t_48 + v3), (t_49 + ((int64_t)t_50)), (t_51 + v3));
v5 = t_52;
}
uint8_t t_53 = f_in_world(v4);
uint8_t t_54 = t_53;
if (t_54) {
uint8_t t_55 = f_in_world(v5);
t_54 = t_55;
}
uint8_t t_56 = t_54;
if (t_56) {
int64_t t_57 = f__asked_cave_walk(v0, 0, v4, v5);
t_56 = (t_57 != INT64_C(0));
}
return t_56;
}
static inline uint8_t f__empty_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1) {
uint8_t t_1 = f_in_world(v1);
uint8_t t_2 = t_1;
if (t_2) {
S_cave_index_Probe * t_3 = v0->f0;
int64_t t_4 = v1.f0;
int64_t t_5 = v1.f1;
int64_t t_6 = v1.f2;
int64_t t_7 = f_at_cave_index(t_3, t_4, t_5, t_6);
t_2 = (t_7 > INT64_C(0));
}
return t_2;
}
static inline S_cave_index_CaveBody f__shape_cave_walk(S_cave_walk_Walk * v0) {
int32_t t_1 = v0->f1.f1;
int32_t t_2 = v0->f1.f2;
int32_t t_3 = v0->f1.f4;
int32_t t_4 = v0->f1.f5;
return ((S_cave_index_CaveBody){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = t_4 });
}
static inline uint8_t f__holds_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1) {
uint8_t t_1 = f__knows_cave_walk(v0, 6);
uint8_t t_2 = (!t_1);
if (!t_2) {
int64_t t_3 = f__asked_cave_walk(v0, 6, v1, v1);
t_2 = (t_3 != INT64_C(0));
}
return t_2;
}
static inline uint8_t f__leans_free(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1) {
int64_t v2;
int64_t v3;
int64_t v4;
int32_t v5;
int32_t t_1 = v0->f1.f1;
v2 = ((int64_t)((int64_t)t_1));
int32_t t_2 = v0->f1.f2;
v3 = ((int64_t)((int64_t)t_2));
v4 = INT64_C(0);
for (;;) {
if (!1) break;
{
for (v5 = 0; v5 < 9; v5++) {
tn_arr * t_3 = v0->f5;
int64_t t_4 = ((int64_t)v5);
int64_t t_5 = INT64_C(3);
int64_t t_6 = ((int64_t)v5);
int64_t t_7 = INT64_C(3);
S_cave_field_CavePoint t_8 = f__moved_cave_walk(t_3, v1, (((t_4 % t_5) - INT64_C(1)) * v2), v4, (((t_6 / t_7) - INT64_C(1)) * v2));
uint8_t t_9 = f__empty_cave_walk(v0, t_8);
if ((!t_9)) {
return 0;
}
}

}

if ((v4 == v3)) {
return 1;
}
int32_t t_10 = v0->f1.f5;
int64_t t_11 = (v4 + ((int64_t)t_10));
int64_t t_12 = v3 < t_11 ? v3 : t_11;
v4 = t_12;
}


return 0;
}
static inline uint8_t f__leans_on(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1) {
int32_t v2;
S_cave_field_CavePoint v3;
int32_t t_1 = v0->f1.f4;
int32_t t_2 = v0->f1.f5;
if (__builtin_expect(t_2 == 0, 0)) tn_panic(2, 17146314884, 0, 0);
if (__builtin_expect(t_2 == -1 && t_1 == INT32_MIN, 0)) tn_panic(3, 17146314884, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow((t_1 / t_2), 1, &t_3), 0)) tn_panic(217, 17146314884, 0, 0);
int32_t t_4 = t_3;
{
for (v2 = 1; v2 < t_4; v2++) {
tn_arr * t_5 = v0->f5;
int32_t t_6 = v0->f1.f5;
S_cave_field_CavePoint t_7 = f__moved_cave_walk(t_5, v1, INT64_C(0), ((- ((int64_t)((int64_t)v2))) * ((int64_t)t_6)), INT64_C(0));
v3 = t_7;
uint8_t t_8 = f_in_world(v3);
uint8_t t_9 = t_8;
if (t_9) {
uint8_t t_10 = f__empty_cave_walk(v0, v3);
t_9 = (!t_10);
}
if (t_9) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f_is_free_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1) {
uint8_t t_1 = f_is_there_cave_walk(v0, v1, v1);
if ((!t_1)) {
return 0;
}
uint8_t t_2 = f__is_leaning(v0);
if (t_2) {
int32_t t_3 = f__lean_cave_walk(v0, v1);
uint8_t t_4 = (t_3 != 0);
if (t_4) {
uint8_t t_5 = f__leans_free(v0, v1);
t_4 = t_5;
}
return t_4;
}
S_cave_index_Probe * t_6 = v0->f0;
S_cave_index_CaveBody t_7 = f__shape_cave_walk(v0);
int32_t t_8 = f_stand_cave_index(t_6, t_7, v1);
return (t_8 != 0);
}
static inline uint8_t f_has_floor_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1) {
uint8_t t_1 = f_in_world(v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__holds_cave_walk(v0, v1);
t_2 = (!t_3);
}
if (t_2) {
return 0;
}
uint8_t t_4 = f__is_leaning(v0);
if ((!t_4)) {
S_cave_index_Probe * t_5 = v0->f0;
S_cave_index_CaveBody t_6 = f__shape_cave_walk(v0);
uint8_t t_7 = f_has_floor_cave_index(t_5, t_6, v1);
return t_7;
}
uint8_t t_8 = f_is_there_cave_walk(v0, v1, v1);
uint8_t t_9 = t_8;
if (t_9) {
uint8_t t_10 = f__empty_cave_walk(v0, v1);
t_9 = t_10;
}
uint8_t t_11 = t_9;
if (t_11) {
int32_t t_12 = f__lean_cave_walk(v0, v1);
t_11 = (t_12 != 0);
}
uint8_t t_13 = t_11;
if (t_13) {
uint8_t t_14 = f__leans_on(v0, v1);
t_13 = t_14;
}
return t_13;
}
static inline int64_t f_look_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1) {
uint8_t v2;
int32_t v3;
uint8_t v4;
int64_t v5;
int64_t v6;
uint8_t t_1 = f_is_there_cave_walk(v0, v1, v1);
if ((!t_1)) {
return INT64_C(5242880);
}
v2 = 0;
uint8_t t_2 = f__is_leaning(v0);
if (t_2) {
int32_t t_3 = f__lean_cave_walk(v0, v1);
uint8_t t_4 = (t_3 == 0);
if (!t_4) {
uint8_t t_5 = f__leans_free(v0, v1);
t_4 = (!t_5);
}
if (t_4) {
return INT64_C(5242880);
}
uint8_t t_6 = f__leans_on(v0, v1);
uint8_t t_7 = t_6;
if (t_7) {
uint8_t t_8 = f__holds_cave_walk(v0, v1);
t_7 = t_8;
}
v2 = t_7;
} else {
S_cave_index_Probe * t_9 = v0->f0;
S_cave_index_CaveBody t_10 = f__shape_cave_walk(v0);
int32_t t_11 = f_stand_cave_index(t_9, t_10, v1);
v3 = t_11;
if ((v3 == 0)) {
return INT64_C(5242880);
}
uint8_t t_12 = ((v3 & 2) != 0);
if (t_12) {
uint8_t t_13 = f__holds_cave_walk(v0, v1);
t_12 = t_13;
}
v2 = t_12;
}
uint8_t t_14 = f__knows_cave_walk(v0, 1);
uint8_t t_15 = t_14;
if (t_15) {
int64_t t_16 = f__asked_cave_walk(v0, 1, v1, v1);
t_15 = (t_16 != INT64_C(0));
}
v4 = t_15;
int64_t t_17;
uint8_t t_18 = f__knows_cave_walk(v0, 5);
uint8_t t_19 = t_18;
switch (t_19) {
case INT64_C(1):
{
int64_t t_20 = f__asked_cave_walk(v0, 5, v1, v1);
t_17 = t_20;
break;
}
default: {
t_17 = INT64_C(0);
break;
}
}
v5 = t_17;
int64_t t_21;
uint8_t t_22 = f__knows_cave_walk(v0, 3);
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
int64_t t_24 = f__asked_cave_walk(v0, 3, v1, v1);
int64_t t_25 = INT64_C(1);
int64_t t_26 = t_24 > t_25 ? t_24 : t_25;
t_21 = t_26;
break;
}
default: {
t_21 = INT64_C(10);
break;
}
}
v6 = t_21;
int64_t t_27;
uint8_t t_28 = f__may_cave_walk(v0, v1, v2, v4, v5);
uint8_t t_29 = t_28;
switch (t_29) {
case INT64_C(1):
{
t_27 = INT64_C(1);
break;
}
default: {
t_27 = INT64_C(0);
break;
}
}
int64_t t_30;
uint8_t t_31 = v2;
switch (t_31) {
case INT64_C(1):
{
t_30 = INT64_C(2);
break;
}
default: {
t_30 = INT64_C(0);
break;
}
}
int64_t t_32;
uint8_t t_33 = v4;
switch (t_33) {
case INT64_C(1):
{
t_32 = INT64_C(4);
break;
}
default: {
t_32 = INT64_C(0);
break;
}
}
return ((((t_27 | t_30) | t_32) | ((int64_t)((uint64_t)v5 << (3 & 63)))) | ((int64_t)((uint64_t)v6 << (19 & 63))));
}
static inline uint8_t f__may_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, uint8_t v2, uint8_t v3, int64_t v4) {
uint8_t t_1 = (v4 >= INT64_C(32));
if (!t_1) {
int64_t t_2 = v0->f1.f6;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 17146314925, v4, 4);
t_1 = (((t_2 >> (((int32_t)v4) & 63)) & INT64_C(1)) == INT64_C(0));
}
if (t_1) {
return 0;
}
uint8_t t_3;
int32_t t_4 = v0->f1.f0;
int32_t t_5 = t_4;
switch (t_5) {
case INT64_C(0):
{
t_3 = v2;
break;
}
case INT64_C(2):
{
t_3 = v3;
break;
}
case INT64_C(3):
{
uint8_t t_6 = f__knows_cave_walk(v0, 2);
uint8_t t_7 = t_6;
if (t_7) {
int64_t t_8 = v1.f0;
int64_t t_9 = v1.f1;
int32_t t_10 = v0->f1.f5;
int64_t t_11 = v1.f2;
S_cave_field_CavePoint t_12 = f_place_cave_walk(t_8, (t_9 - ((int64_t)t_10)), t_11);
int64_t t_13 = f__asked_cave_walk(v0, 2, v1, t_12);
t_7 = (t_13 != INT64_C(0));
}
t_3 = t_7;
break;
}
default: {
t_3 = 1;
break;
}
}
return t_3;
}
static inline uint8_t f__is_step(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2, S_cave_field_CavePoint v3) {
int64_t v4;
int32_t t_1 = f__lean_cave_walk(v0, v3);
if ((t_1 == 0)) {
return 0;
}
int64_t t_2 = v2.f0;
int64_t t_3 = v1.f0;
tn_arr * t_4 = v0->f5;
int64_t t_5 = (int64_t)3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 17146314939, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
int64_t t_7 = v2.f1;
int64_t t_8 = v1.f1;
tn_arr * t_9 = v0->f5;
int64_t t_10 = (int64_t)4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 17146314939, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
int64_t t_12 = v2.f2;
int64_t t_13 = v1.f2;
tn_arr * t_14 = v0->f5;
int64_t t_15 = (int64_t)5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 17146314939, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
v4 = ((((t_2 - t_3) * t_6) + ((t_7 - t_8) * t_11)) + ((t_12 - t_13) * t_16));
int64_t t_17 = v4 < 0 ? -v4 : v4;
int32_t t_18 = v0->f1.f3;
return (t_17 <= (((int64_t)((int64_t)t_18)) * INT64_C(65536)));
}
static inline uint8_t f_passes_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2, uint8_t v3) {
uint8_t t_1 = f_is_there_cave_walk(v0, v1, v2);
uint8_t t_2 = (!t_1);
if (!t_2) {
int32_t t_3 = v0->f1.f0;
uint8_t t_4 = (t_3 == 4);
if (t_4) {
uint8_t t_5 = f__knows_cave_walk(v0, 4);
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (t_6) {
int64_t t_7 = f__asked_cave_walk(v0, 4, v1, v2);
t_6 = (t_7 == INT64_C(0));
}
t_2 = t_6;
}
if (t_2) {
return 0;
}
int64_t t_8 = f_look_cave_walk(v0, v1);
uint8_t t_9 = ((t_8 & INT64_C(1)) != INT64_C(0));
if (t_9) {
int64_t t_10 = f_look_cave_walk(v0, v2);
t_9 = ((t_10 & INT64_C(1)) != INT64_C(0));
}
uint8_t t_11 = t_9;
if (t_11) {
uint8_t t_12 = f__passes_cave_walk(v0, v1, v2, v3);
t_11 = t_12;
}
return t_11;
}
static inline uint8_t f__passes_cave_walk(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2, uint8_t v3) {
uint8_t v4;
int64_t v5;
int32_t v6;
int64_t v7;
S_cave_field_CavePoint v8;
uint8_t t_1 = v3;
if (t_1) {
uint8_t t_2 = f_is_upright(v0, v1);
uint8_t t_3 = (!t_2);
if (!t_3) {
uint8_t t_4 = f_is_upright(v0, v2);
t_3 = (!t_4);
}
t_1 = t_3;
}
if (t_1) {
return 0;
}
uint8_t t_5 = f__is_leaning(v0);
v4 = t_5;
if (v4) {
uint8_t t_6 = f__is_step(v0, v1, v2, v1);
uint8_t t_7 = (!t_6);
if (!t_7) {
uint8_t t_8 = f__is_step(v0, v1, v2, v2);
t_7 = (!t_8);
}
if (t_7) {
return 0;
}
} else {
int32_t t_9 = v0->f1.f0;
uint8_t t_10 = (t_9 == 0);
if (t_10) {
int64_t t_11 = v1.f1;
int64_t t_12 = v2.f1;
int64_t t_13 = (t_11 - t_12);
int64_t t_14 = t_13 < 0 ? -t_13 : t_13;
int32_t t_15 = v0->f1.f3;
t_10 = (t_14 > ((int64_t)t_15));
}
if (t_10) {
return 0;
}
}
int64_t t_16 = f__far_cave_walk(v1, v2);
int32_t t_17 = v0->f1.f5;
int32_t t_18 = v0->f1.f5;
int64_t t_19 = ((t_16 + ((int64_t)t_17)) - INT64_C(1));
int64_t t_20 = ((int64_t)t_18);
if (__builtin_expect(t_20 == 0, 0)) tn_panic(2, 17146314953, 0, 0);
if (__builtin_expect(t_20 == -1 && t_19 == INT64_MIN, 0)) tn_panic(3, 17146314953, 0, 0);
int64_t t_21 = INT64_C(1);
int64_t t_22 = (t_19 / t_20);
int64_t t_23 = t_22 > t_21 ? t_22 : t_21;
v5 = t_23;
if ((v5 > INT64_C(65536))) {
return 0;
}
int32_t t_24 = ((int32_t)v5);
{
for (v6 = 1; v6 < t_24; v6++) {
v7 = ((int64_t)((int64_t)v6));
int64_t t_25 = v1.f0;
int64_t t_26 = v2.f0;
int64_t t_27 = v1.f0;
int64_t t_28 = ((t_26 - t_27) * v7);
int64_t t_29 = v1.f1;
int64_t t_30 = v2.f1;
int64_t t_31 = v1.f1;
int64_t t_32 = ((t_30 - t_31) * v7);
int64_t t_33 = v1.f2;
int64_t t_34 = v2.f2;
int64_t t_35 = v1.f2;
int64_t t_36 = ((t_34 - t_35) * v7);
S_cave_field_CavePoint t_37 = f_place_cave_walk((t_25 + (t_28 / v5)), (t_29 + (t_32 / v5)), (t_33 + (t_36 / v5)));
v8 = t_37;
int64_t t_38 = f_look_cave_walk(v0, v8);
uint8_t t_39 = ((t_38 & INT64_C(1)) == INT64_C(0));
if (!t_39) {
uint8_t t_40 = v3;
if (t_40) {
uint8_t t_41 = f_is_upright(v0, v8);
t_40 = (!t_41);
}
t_39 = t_40;
}
uint8_t t_42 = t_39;
if (!t_42) {
uint8_t t_43 = v4;
if (t_43) {
uint8_t t_44 = f__is_step(v0, v1, v2, v8);
t_43 = (!t_44);
}
t_42 = t_43;
}
if (t_42) {
return 0;
}
}

}

return 1;
}
static inline int64_t f__far_cave_walk(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
int64_t t_3 = (t_1 - t_2);
int64_t t_4 = t_3 < 0 ? -t_3 : t_3;
int64_t t_5 = v0.f1;
int64_t t_6 = v1.f1;
int64_t t_7 = (t_5 - t_6);
int64_t t_8 = t_7 < 0 ? -t_7 : t_7;
int64_t t_9 = v0.f2;
int64_t t_10 = v1.f2;
int64_t t_11 = (t_9 - t_10);
int64_t t_12 = t_11 < 0 ? -t_11 : t_11;
int64_t t_13 = t_12 > t_8 ? t_12 : t_8;
int64_t t_14 = t_13 > t_4 ? t_13 : t_4;
return t_14;
}
static inline uint8_t f_holds_way(S_cave_walk_Walk * v0, S_cave_field_CavePoint v1, S_cave_field_CavePoint v2, tn_arr * v3, uint8_t v4) {
int32_t v5;
int64_t v6;
S_cave_field_CavePoint v7;
int32_t v8;
S_cave_field_CavePoint v9;
int64_t v10;
int32_t t_1 = v3->len;
v5 = (t_1 / 3);
uint8_t t_2 = (v5 == 0);
if (!t_2) {
t_2 = (v5 > 65536);
}
if (t_2) {
return 0;
}
v6 = INT64_C(1048576);
v7 = v1;
int32_t t_3 = (v5 + 1);
{
for (v8 = 0; v8 < t_3; v8++) {
S_cave_field_CavePoint t_4;
uint8_t t_5 = (v8 == v5);
switch (t_5) {
case INT64_C(1):
{
t_4 = v2;
break;
}
default: {
int64_t t_6 = ((int64_t)v8 * (int64_t)3);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 17146314971, t_6, v3->len);
int64_t t_7 = ((int64_t *)v3->p)[t_6];
int64_t t_8 = (((int64_t)v8 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 17146314971, t_8, v3->len);
int64_t t_9 = ((int64_t *)v3->p)[t_8];
int64_t t_10 = (((int64_t)v8 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 17146314971, t_10, v3->len);
int64_t t_11 = ((int64_t *)v3->p)[t_10];
S_cave_field_CavePoint t_12 = f_place_cave_walk(t_7, t_9, t_11);
t_4 = t_12;
break;
}
}
v9 = t_4;
int64_t t_13 = f__far_cave_walk(v7, v9);
int32_t t_14 = v0->f1.f5;
int64_t t_15 = ((int64_t)t_14);
if (__builtin_expect(t_15 == 0, 0)) tn_panic(2, 17146314972, 0, 0);
if (__builtin_expect(t_15 == -1 && t_13 == INT64_MIN, 0)) tn_panic(3, 17146314972, 0, 0);
v10 = ((t_13 / t_15) + INT64_C(2));
uint8_t t_16 = (v10 > v6);
if (!t_16) {
uint8_t t_17 = f_passes_cave_walk(v0, v7, v9, v4);
t_16 = (!t_17);
}
if (t_16) {
return 0;
}
v6 = (v6 - v10);
v7 = v9;
}

}

return 1;
}
static tn_arr * f_floors_cave_walk(S_cave_walk_Walk * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, int32_t v5, int32_t v6) {
tn_arr * v7;
uint8_t v8;
int32_t v9;
S_cave_field_CavePoint v10;
int64_t v11;
uint8_t v12;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5184, 17146314982);
v7 = t_1;
v8 = 0;
int64_t t_2 = (v4 - v3);
int64_t t_3 = ((int64_t)v5);
if (__builtin_expect(t_3 == 0, 0)) tn_panic(2, 17146314984, 0, 0);
if (__builtin_expect(t_3 == -1 && t_2 == INT64_MIN, 0)) tn_panic(3, 17146314984, 0, 0);
int64_t t_4 = (t_2 / t_3);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 17146314984, t_4, 4);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(((int32_t)t_4), 1, &t_5), 0)) tn_panic(217, 17146314984, 0, 0);
int32_t t_6 = t_5;
{
for (v9 = 0; v9 < t_6; v9++) {
S_cave_field_CavePoint t_7 = f_place_cave_walk(v1, (v3 + (((int64_t)((int64_t)v9)) * ((int64_t)v5))), v2);
v10 = t_7;
int64_t t_8;
uint8_t t_9 = f_is_upright(v0, v10);
uint8_t t_10 = t_9;
switch (t_10) {
case INT64_C(1):
{
int64_t t_11 = f_look_cave_walk(v0, v10);
t_8 = t_11;
break;
}
default: {
t_8 = INT64_C(5242880);
break;
}
}
v11 = t_8;
v12 = ((v11 & INT64_C(1)) != INT64_C(0));
uint8_t t_12 = v12;
if (t_12) {
t_12 = (!v8);
}
if (t_12) {
int64_t t_13 = v10.f1;
tn_del_alive(v7, 0, 17146314989);
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
((int64_t *)v7->p)[v7->len++] = t_13;
tn_del_alive(v7, 0, 17146314990);
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
((int64_t *)v7->p)[v7->len++] = ((v11 >> (3 & 63)) & INT64_C(65535));
int32_t t_14 = v7->len;
if (((t_14 / 2) > v6)) {
break;
}
}
v8 = v12;
}

}

return v7;
}
static tn_arr * f_pieces_cave_walk(int64_t v0, int64_t v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, void * v6) {
tn_arr * v7;
uint8_t v8;
int32_t v9;
int64_t v10;
uint8_t v11;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5184, 17146315000);
v7 = t_1;
v8 = 0;
int64_t t_2 = (v1 - v0);
int64_t t_3 = ((int64_t)v2);
if (__builtin_expect(t_3 == 0, 0)) tn_panic(2, 17146315002, 0, 0);
if (__builtin_expect(t_3 == -1 && t_2 == INT64_MIN, 0)) tn_panic(3, 17146315002, 0, 0);
int64_t t_4 = (t_2 / t_3);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 17146315002, t_4, 4);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(((int32_t)t_4), 1, &t_5), 0)) tn_panic(217, 17146315002, 0, 0);
int32_t t_6 = t_5;
{
for (v9 = 0; v9 < t_6; v9++) {
v10 = (v0 + (((int64_t)((int64_t)v9)) * ((int64_t)v2)));
uint8_t t_7 = ((v10 + ((int64_t)v3)) < v5);
if (t_7) {
int64_t t_8 = ((int64_t (*)(void *, int64_t))*(void **)v6)(v6, v10);
t_7 = (t_8 > INT64_C(0));
}
uint8_t t_9 = t_7;
if (t_9) {
int64_t t_10 = ((int64_t (*)(void *, int64_t))*(void **)v6)(v6, (v10 + ((int64_t)v3)));
t_9 = (t_10 > INT64_C(0));
}
v11 = t_9;
uint8_t t_11 = v11;
if (t_11) {
t_11 = (!v8);
}
if (t_11) {
tn_del_alive(v7, 0, 17146315006);
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
((int64_t *)v7->p)[v7->len++] = v10;
int32_t t_12 = v7->len;
if ((t_12 > v4)) {
break;
}
}
v8 = v11;
}

}

return v7;
}
static inline S_cave_field_CavePoint f_cell_cave_walk(S_cave_walk_CaveCells v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0.f3;
if (__builtin_expect(t_1 == 0, 0)) tn_panic(2, 17146315023, 0, 0);
if (__builtin_expect(t_1 == -1 && v1 == INT32_MIN, 0)) tn_panic(3, 17146315023, 0, 0);
v2 = (v1 / t_1);
int32_t t_2 = v0.f6;
v3 = (t_2 / 2);
int64_t t_3 = v0.f0;
int32_t t_4 = v0.f3;
int64_t t_5 = ((int64_t)v1);
int64_t t_6 = ((int64_t)t_4);
if (__builtin_expect(t_6 == 0, 0)) tn_panic(2, 17146315025, 0, 0);
int32_t t_7 = v0.f6;
int64_t t_8 = v0.f1;
int32_t t_9 = v0.f4;
int64_t t_10 = ((int64_t)v2);
int64_t t_11 = ((int64_t)t_9);
if (__builtin_expect(t_11 == 0, 0)) tn_panic(2, 17146315025, 0, 0);
int32_t t_12 = v0.f6;
int64_t t_13 = v0.f2;
int32_t t_14 = v0.f4;
int64_t t_15 = ((int64_t)v2);
int64_t t_16 = ((int64_t)t_14);
if (__builtin_expect(t_16 == 0, 0)) tn_panic(2, 17146315025, 0, 0);
int32_t t_17 = v0.f6;
S_cave_field_CavePoint t_18 = f_place_cave_walk(((t_3 + (((int64_t)(t_5 % t_6)) * ((int64_t)t_7))) + ((int64_t)v3)), ((t_8 + (((int64_t)(t_10 % t_11)) * ((int64_t)t_12))) + ((int64_t)v3)), ((t_13 + (((int64_t)(t_15 / t_16)) * ((int64_t)t_17))) + ((int64_t)v3)));
return t_18;
}
static inline int32_t f_steps_cave_walk(S_cave_walk_Walk * v0, S_cave_walk_CaveCells v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
int32_t v6;
int32_t v7;
S_cave_field_CavePoint v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int64_t v16;
S_cave_field_CavePoint v17;
int64_t t_1 = f__look_at(v0, v1, v2, v3);
if (((t_1 & INT64_C(1)) == INT64_C(0))) {
return 0;
}
int32_t t_2 = v1.f3;
if (__builtin_expect(t_2 == 0, 0)) tn_panic(2, 17146315032, 0, 0);
if (__builtin_expect(t_2 == -1 && v2 == INT32_MIN, 0)) tn_panic(3, 17146315032, 0, 0);
v5 = (v2 % t_2);
int32_t t_3 = v1.f3;
if (__builtin_expect(t_3 == 0, 0)) tn_panic(2, 17146315033, 0, 0);
if (__builtin_expect(t_3 == -1 && v2 == INT32_MIN, 0)) tn_panic(3, 17146315033, 0, 0);
int32_t t_4 = v1.f4;
int32_t t_5 = (v2 / t_3);
if (__builtin_expect(t_4 == 0, 0)) tn_panic(2, 17146315033, 0, 0);
if (__builtin_expect(t_4 == -1 && t_5 == INT32_MIN, 0)) tn_panic(3, 17146315033, 0, 0);
v6 = (t_5 % t_4);
int32_t t_6 = v1.f3;
if (__builtin_expect(t_6 == 0, 0)) tn_panic(2, 17146315034, 0, 0);
if (__builtin_expect(t_6 == -1 && v2 == INT32_MIN, 0)) tn_panic(3, 17146315034, 0, 0);
int32_t t_7 = v1.f4;
int32_t t_8 = (v2 / t_6);
if (__builtin_expect(t_7 == 0, 0)) tn_panic(2, 17146315034, 0, 0);
if (__builtin_expect(t_7 == -1 && t_8 == INT32_MIN, 0)) tn_panic(3, 17146315034, 0, 0);
v7 = (t_8 / t_7);
S_cave_field_CavePoint t_9 = f_cell_cave_walk(v1, v2);
v8 = t_9;
v9 = 0;
{
for (v10 = 0; v10 < 6; v10++) {
v11 = (((v10 % 2) * 2) - 1);
int32_t t_10;
uint8_t t_11 = ((v10 / 2) == 0);
switch (t_11) {
case INT64_C(1):
{
t_10 = v11;
break;
}
default: {
t_10 = 0;
break;
}
}
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, t_10, &t_12), 0)) tn_panic(217, 17146315039, 0, 0);
v12 = t_12;
int32_t t_13;
uint8_t t_14 = ((v10 / 2) == 1);
switch (t_14) {
case INT64_C(1):
{
t_13 = v11;
break;
}
default: {
t_13 = 0;
break;
}
}
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v6, t_13, &t_15), 0)) tn_panic(217, 17146315040, 0, 0);
v13 = t_15;
int32_t t_16;
uint8_t t_17 = ((v10 / 2) == 2);
switch (t_17) {
case INT64_C(1):
{
t_16 = v11;
break;
}
default: {
t_16 = 0;
break;
}
}
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v7, t_16, &t_18), 0)) tn_panic(217, 17146315041, 0, 0);
v14 = t_18;
uint8_t t_19 = (v12 < 0);
if (!t_19) {
t_19 = (v13 < 0);
}
uint8_t t_20 = t_19;
if (!t_20) {
t_20 = (v14 < 0);
}
uint8_t t_21 = t_20;
if (!t_21) {
int32_t t_22 = v1.f3;
t_21 = (v12 >= t_22);
}
uint8_t t_23 = t_21;
if (!t_23) {
int32_t t_24 = v1.f4;
t_23 = (v13 >= t_24);
}
uint8_t t_25 = t_23;
if (!t_25) {
int32_t t_26 = v1.f5;
t_25 = (v14 >= t_26);
}
if (t_25) {
continue;
}
int32_t t_27 = v1.f4;
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(v14, t_27, &t_28), 0)) tn_panic(217, 17146315043, 0, 0);
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, v13, &t_29), 0)) tn_panic(217, 17146315043, 0, 0);
int32_t t_30 = v1.f3;
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(t_29, t_30, &t_31), 0)) tn_panic(217, 17146315043, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, v12, &t_32), 0)) tn_panic(217, 17146315043, 0, 0);
v15 = t_32;
int64_t t_33 = f__look_at(v0, v1, v15, v3);
v16 = t_33;
if (((v16 & INT64_C(1)) == INT64_C(0))) {
continue;
}
S_cave_field_CavePoint t_34 = f_cell_cave_walk(v1, v15);
v17 = t_34;
uint8_t t_35 = f_is_there_cave_walk(v0, v8, v17);
uint8_t t_36 = (!t_35);
if (!t_36) {
int32_t t_37 = v0->f1.f0;
uint8_t t_38 = (t_37 == 4);
if (t_38) {
uint8_t t_39 = f__knows_cave_walk(v0, 4);
t_38 = t_39;
}
uint8_t t_40 = t_38;
if (t_40) {
int64_t t_41 = f__asked_cave_walk(v0, 4, v8, v17);
t_40 = (t_41 == INT64_C(0));
}
t_36 = t_40;
}
uint8_t t_42 = t_36;
if (!t_42) {
uint8_t t_43 = f__passes_cave_walk(v0, v8, v17, 0);
t_42 = (!t_43);
}
if (t_42) {
continue;
}
int32_t t_44; if (__builtin_expect(__builtin_mul_overflow(v9, 2, &t_44), 0)) tn_panic(217, 17146315048, 0, 0);
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v4->len, 0)) tn_panic(1, 17146315048, t_45, v4->len);
((int32_t *)v4->p)[t_45] = v15;
int32_t t_46; if (__builtin_expect(__builtin_mul_overflow(v9, 2, &t_46), 0)) tn_panic(217, 17146315049, 0, 0);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, 1, &t_47), 0)) tn_panic(217, 17146315049, 0, 0);
int64_t t_48 = (int64_t)t_47;
tn_i128 t_49 = ((((tn_i128)v16) >> (19 & 127)) * ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(10))));
tn_i128 t_50 = ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(4294967295)));
tn_i128 t_51 = t_50 < t_49 ? t_50 : t_49;
int64_t t_52 = f_shader_cvt_u32_i64(t_51);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v4->len, 0)) tn_panic(1, 17146315049, t_48, v4->len);
((int32_t *)v4->p)[t_48] = ((int32_t)(t_52));
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_53), 0)) tn_panic(217, 17146315050, 0, 0);
v9 = t_53;
}

}

return v9;
}
static inline int64_t f__look_at(S_cave_walk_Walk * v0, S_cave_walk_CaveCells v1, int32_t v2, tn_arr * v3) {
int32_t t_1 = v3->len;
if ((t_1 == 0)) {
S_cave_field_CavePoint t_2 = f_cell_cave_walk(v1, v2);
int64_t t_3 = f_look_cave_walk(v0, t_2);
return t_3;
}
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 17146315056, t_4, v3->len);
int64_t t_5 = ((int64_t *)v3->p)[t_4];
if ((t_5 < INT64_C(0))) {
int64_t t_6 = (int64_t)v2;
S_cave_field_CavePoint t_7 = f_cell_cave_walk(v1, v2);
int64_t t_8 = f_look_cave_walk(v0, t_7);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 17146315056, t_6, v3->len);
((int64_t *)v3->p)[t_6] = t_8;
}
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v3->len, 0)) tn_panic(1, 17146315057, t_9, v3->len);
int64_t t_10 = ((int64_t *)v3->p)[t_9];
return t_10;
}
static tn_arr * f_gates_cave_walk(S_cave_walk_Walk * v0, S_cave_walk_CaveCells v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
tn_arr * v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5180, 17146315062);
v3 = t_1;
int32_t t_2 = v1.f3;
int32_t t_3 = v1.f4;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(t_2, t_3, &t_4), 0)) tn_panic(217, 17146315063, 0, 0);
int32_t t_5 = v1.f5;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 17146315063, 0, 0);
v4 = t_6;
tn_arr * t_7 = tn_del_arr_fill(v4, &(int64_t){ ((int64_t)INT64_C(-1)) }, 8, 5184, 17146315064);
v5 = t_7;
tn_arr * t_8 = tn_del_arr_fill(12, &(int32_t){ 0 }, 4, 5180, 17146315065);
v6 = t_8;
int32_t t_9 = v4;
{
for (v7 = 0; v7 < t_9; v7++) {
int32_t t_10 = f_steps_cave_walk(v0, v1, v7, v5, v6);
int32_t t_11 = t_10;
{
for (v8 = 0; v8 < t_11; v8++) {
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v8, 2, &t_12), 0)) tn_panic(217, 17146315068, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v6->len, 0)) tn_panic(1, 17146315068, t_13, v6->len);
int32_t t_14 = ((int32_t *)v6->p)[t_13];
v9 = t_14;
uint8_t t_15 = f__is_other_cave_walk(v1, v7, v9, v2);
if (t_15) {
tn_del_alive(v3, 0, 17146315070);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((int32_t *)v3->p)[v3->len++] = v7;
tn_del_alive(v3, 0, 17146315071);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((int32_t *)v3->p)[v3->len++] = v9;
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v8, 2, &t_16), 0)) tn_panic(217, 17146315072, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 17146315072, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v6->len, 0)) tn_panic(1, 17146315072, t_18, v6->len);
int32_t t_19 = ((int32_t *)v6->p)[t_18];
tn_del_alive(v3, 0, 17146315072);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((int32_t *)v3->p)[v3->len++] = t_19;
}
}

}

}

}

return v3;
}
static inline uint8_t f__is_other_cave_walk(S_cave_walk_CaveCells v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
int32_t t_1 = v0.f3;
if (__builtin_expect(t_1 == 0, 0)) tn_panic(2, 17146315079, 0, 0);
if (__builtin_expect(t_1 == -1 && v1 == INT32_MIN, 0)) tn_panic(3, 17146315079, 0, 0);
int32_t t_2 = (v1 % t_1);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 17146315079, 0, 0);
int32_t t_3 = v0.f3;
if (__builtin_expect(t_3 == 0, 0)) tn_panic(2, 17146315079, 0, 0);
if (__builtin_expect(t_3 == -1 && v2 == INT32_MIN, 0)) tn_panic(3, 17146315079, 0, 0);
int32_t t_4 = (v2 % t_3);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 17146315079, 0, 0);
if (((t_2 / v3) != (t_4 / v3))) {
return 1;
}
int32_t t_5 = v0.f3;
if (__builtin_expect(t_5 == 0, 0)) tn_panic(2, 17146315080, 0, 0);
if (__builtin_expect(t_5 == -1 && v1 == INT32_MIN, 0)) tn_panic(3, 17146315080, 0, 0);
v4 = (v1 / t_5);
int32_t t_6 = v0.f3;
if (__builtin_expect(t_6 == 0, 0)) tn_panic(2, 17146315081, 0, 0);
if (__builtin_expect(t_6 == -1 && v2 == INT32_MIN, 0)) tn_panic(3, 17146315081, 0, 0);
v5 = (v2 / t_6);
int32_t t_7 = v0.f4;
if (__builtin_expect(t_7 == 0, 0)) tn_panic(2, 17146315082, 0, 0);
if (__builtin_expect(t_7 == -1 && v4 == INT32_MIN, 0)) tn_panic(3, 17146315082, 0, 0);
int32_t t_8 = (v4 % t_7);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 17146315082, 0, 0);
int32_t t_9 = v0.f4;
if (__builtin_expect(t_9 == 0, 0)) tn_panic(2, 17146315082, 0, 0);
if (__builtin_expect(t_9 == -1 && v5 == INT32_MIN, 0)) tn_panic(3, 17146315082, 0, 0);
int32_t t_10 = (v5 % t_9);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 17146315082, 0, 0);
uint8_t t_11 = ((t_8 / v3) != (t_10 / v3));
if (!t_11) {
int32_t t_12 = v0.f4;
if (__builtin_expect(t_12 == 0, 0)) tn_panic(2, 17146315082, 0, 0);
if (__builtin_expect(t_12 == -1 && v4 == INT32_MIN, 0)) tn_panic(3, 17146315082, 0, 0);
int32_t t_13 = (v4 / t_12);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 17146315082, 0, 0);
if (__builtin_expect(v3 == -1 && t_13 == INT32_MIN, 0)) tn_panic(3, 17146315082, 0, 0);
int32_t t_14 = v0.f4;
if (__builtin_expect(t_14 == 0, 0)) tn_panic(2, 17146315082, 0, 0);
if (__builtin_expect(t_14 == -1 && v5 == INT32_MIN, 0)) tn_panic(3, 17146315082, 0, 0);
int32_t t_15 = (v5 / t_14);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 17146315082, 0, 0);
if (__builtin_expect(v3 == -1 && t_15 == INT32_MIN, 0)) tn_panic(3, 17146315082, 0, 0);
t_11 = ((t_13 / v3) != (t_15 / v3));
}
return t_11;
}
static inline S_cave_walk_CaveCells f_between_cave_walk(S_cave_field_CavePoint v0, S_cave_field_CavePoint v1, int32_t v2, int32_t v3, int32_t v4) {
int64_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
int64_t v9;
int64_t v10;
int64_t v11;
v5 = (((int64_t)((int64_t)v2)) * ((int64_t)v3));
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
int64_t t_3 = t_2 < t_1 ? t_2 : t_1;
int64_t t_4 = (- INT64_C(1000000000));
int64_t t_5 = (t_3 - v5);
int64_t t_6 = t_5 > t_4 ? t_5 : t_4;
v6 = t_6;
int64_t t_7 = v0.f1;
int64_t t_8 = v1.f1;
int64_t t_9 = t_8 < t_7 ? t_8 : t_7;
int64_t t_10 = (- INT64_C(1000000000));
int64_t t_11 = (t_9 - v5);
int64_t t_12 = t_11 > t_10 ? t_11 : t_10;
v7 = t_12;
int64_t t_13 = v0.f2;
int64_t t_14 = v1.f2;
int64_t t_15 = t_14 < t_13 ? t_14 : t_13;
int64_t t_16 = (- INT64_C(1000000000));
int64_t t_17 = (t_15 - v5);
int64_t t_18 = t_17 > t_16 ? t_17 : t_16;
v8 = t_18;
int64_t t_19 = v0.f0;
int64_t t_20 = v1.f0;
int64_t t_21 = t_20 > t_19 ? t_20 : t_19;
int64_t t_22 = INT64_C(1000000000);
int64_t t_23 = (t_21 + v5);
int64_t t_24 = t_23 < t_22 ? t_23 : t_22;
int64_t t_25 = (t_24 - v6);
int64_t t_26 = ((int64_t)v2);
if (__builtin_expect(t_26 == 0, 0)) tn_panic(2, 17146315091, 0, 0);
if (__builtin_expect(t_26 == -1 && t_25 == INT64_MIN, 0)) tn_panic(3, 17146315091, 0, 0);
v9 = ((t_25 / t_26) + INT64_C(1));
int64_t t_27 = v0.f1;
int64_t t_28 = v1.f1;
int64_t t_29 = t_28 > t_27 ? t_28 : t_27;
int64_t t_30 = INT64_C(1000000000);
int64_t t_31 = (t_29 + v5);
int64_t t_32 = t_31 < t_30 ? t_31 : t_30;
int64_t t_33 = (t_32 - v7);
int64_t t_34 = ((int64_t)v2);
if (__builtin_expect(t_34 == 0, 0)) tn_panic(2, 17146315092, 0, 0);
if (__builtin_expect(t_34 == -1 && t_33 == INT64_MIN, 0)) tn_panic(3, 17146315092, 0, 0);
v10 = ((t_33 / t_34) + INT64_C(1));
int64_t t_35 = v0.f2;
int64_t t_36 = v1.f2;
int64_t t_37 = t_36 > t_35 ? t_36 : t_35;
int64_t t_38 = INT64_C(1000000000);
int64_t t_39 = (t_37 + v5);
int64_t t_40 = t_39 < t_38 ? t_39 : t_38;
int64_t t_41 = (t_40 - v8);
int64_t t_42 = ((int64_t)v2);
if (__builtin_expect(t_42 == 0, 0)) tn_panic(2, 17146315093, 0, 0);
if (__builtin_expect(t_42 == -1 && t_41 == INT64_MIN, 0)) tn_panic(3, 17146315093, 0, 0);
v11 = ((t_41 / t_42) + INT64_C(1));
int64_t t_43 = v11 < v10 ? v11 : v10;
int64_t t_44 = t_43 < v9 ? t_43 : v9;
uint8_t t_45 = (t_44 < INT64_C(1));
if (!t_45) {
t_45 = (v9 > ((int64_t)v4));
}
uint8_t t_46 = t_45;
if (!t_46) {
int64_t t_47 = ((int64_t)v4);
if (__builtin_expect(v9 == 0, 0)) tn_panic(2, 17146315094, 0, 0);
t_46 = (v10 > (t_47 / v9));
}
uint8_t t_48 = t_46;
if (!t_48) {
int64_t t_49 = ((int64_t)v4);
int64_t t_50 = (v9 * v10);
if (__builtin_expect(t_50 == 0, 0)) tn_panic(2, 17146315094, 0, 0);
t_48 = (v11 > (t_49 / t_50));
}
if (t_48) {
return ((S_cave_walk_CaveCells){ .f0 = v6, .f1 = v7, .f2 = v8, .f3 = 0, .f4 = 0, .f5 = 0, .f6 = v2 });
}
if (__builtin_expect((int32_t)v9 != v9, 0)) tn_panic(17, 17146315095, v9, 4);
if (__builtin_expect((int32_t)v10 != v10, 0)) tn_panic(17, 17146315095, v10, 4);
if (__builtin_expect((int32_t)v11 != v11, 0)) tn_panic(17, 17146315095, v11, 4);
S_cave_walk_CaveCells t_51 = (S_cave_walk_CaveCells){ .f0 = v6, .f1 = v7, .f2 = v8, .f3 = ((int32_t)v9), .f4 = ((int32_t)v10), .f5 = ((int32_t)v11), .f6 = v2 };
return t_51;
}
static inline double f_sin2(double v0) { return x_fdg_math_sin2(v0); }
static inline double f_cos2(double v0) { return x_fdg_math_cos2(v0); }
static inline double f_f64_from_core(uint64_t v0) { return x_fdg_encoding_f64_from(v0); }
static inline uint64_t f_next_map_shape(uint64_t v0) {
uint64_t v1;
v1 = (v0 + UINT64_C(11400714819323198485));
v1 = ((v1 ^ (v1 >> (30 & 63))) * UINT64_C(13787848793156543929));
v1 = ((v1 ^ (v1 >> (27 & 63))) * UINT64_C(10723151780598845931));
return (v1 ^ (v1 >> (31 & 63)));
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
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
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
static inline int64_t f_shader_cvt_u32_i64(tn_i128 v0) {
tn_i128 t_1 = (((tn_i128)v0) & ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(4294967295))));
if (__builtin_expect((tn_u128)(int64_t)t_1 != (tn_u128)t_1, 0)) tn_no_fit(t_1, t_1 < 0, 6, 16777217);
return ((int64_t)t_1);
}
static inline S_real_Fix f_root_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
if ((t_1 <= INT64_C(0))) {
return ((S_real_Fix){ .f0 = INT64_C(0) });
}
int64_t t_2 = v0.f0;
if ((t_2 < INT64_C(140737488355328))) {
int64_t t_3 = v0.f0;
uint64_t t_4 = f__square_root(((uint64_t)((uint64_t)((uint64_t)t_3) << (16 & 63))));
return ((S_real_Fix){ .f0 = ((int64_t)t_4) });
}
int64_t t_5 = v0.f0;
uint64_t t_6 = f__square_root(((uint64_t)t_5));
return ((S_real_Fix){ .f0 = ((int64_t)((uint64_t)((int64_t)t_6) << (8 & 63))) });
}
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1) {
return ((S_real_Fix){ .f0 = (v1 * INT64_C(65536)) });
}
static inline int64_t f_steps_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
return t_1;
}
static inline S_real_Fix f_ratio_real(S_real_Fix v0, int64_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
int64_t t_1;
uint8_t t_2 = (v2 < INT64_C(0));
switch (t_2) {
case INT64_C(1):
{
t_1 = (- v1);
break;
}
default: {
t_1 = v1;
break;
}
}
v3 = (t_1 * INT64_C(65536));
int64_t t_3 = v2 < 0 ? -v2 : v2;
v4 = t_3;
int64_t t_4;
uint8_t t_5 = (v3 >= INT64_C(0));
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = INT64_C(2);
int64_t t_7 = (v3 + (v4 / t_6));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 124000403545, 0, 0);
if (__builtin_expect(v4 == -1 && t_7 == INT64_MIN, 0)) tn_panic(3, 124000403545, 0, 0);
t_4 = (t_7 / v4);
break;
}
default: {
int64_t t_8 = INT64_C(2);
int64_t t_9 = ((- v3) + (v4 / t_8));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 124000403545, 0, 0);
if (__builtin_expect(v4 == -1 && t_9 == INT64_MIN, 0)) tn_panic(3, 124000403545, 0, 0);
t_4 = (- (t_9 / v4));
break;
}
}
return ((S_real_Fix){ .f0 = t_4 });
}
static inline S_real_Float f_root_real_n(S_real_Float v0) {
double t_1;
double t_2 = v0.f0;
uint8_t t_3 = (t_2 <= (0.0));
switch (t_3) {
case INT64_C(1):
{
t_1 = (0.0);
break;
}
default: {
double t_4 = v0.f0;
double t_5 = sqrt(t_4);
t_1 = t_5;
break;
}
}
return ((S_real_Float){ .f0 = t_1 });
}
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1) {
return ((S_real_Float){ .f0 = ((double)v1) });
}
static inline int64_t f_steps_real_n(S_real_Float v0) {
double v1;
double t_1 = v0.f0;
v1 = (t_1 * (65536.0));
if ((v1 != v1)) {
return INT64_C(0);
}
if ((v1 >= (9.2e18))) {
return INT64_C(9200000000000000000);
}
if ((v1 <= (-9.2e18))) {
return INT64_C(-9200000000000000000);
}
int64_t t_2;
uint8_t t_3 = (v1 >= (0.0));
switch (t_3) {
case INT64_C(1):
{
int64_t t_4 = tn_f2i((v1 + (0.5)));
t_2 = t_4;
break;
}
default: {
int64_t t_5 = tn_f2i(((- v1) + (0.5)));
t_2 = (- t_5);
break;
}
}
return t_2;
}
static inline S_real_Float f_ratio_real_n(S_real_Float v0, int64_t v1, int64_t v2) {
return ((S_real_Float){ .f0 = (((double)v1) / ((double)v2)) });
}
static inline S_real_Float f_held_real_n(S_real_Float v0, int64_t v1) {
double t_1 = f_f64_from_bits(((uint64_t)v1));
return ((S_real_Float){ .f0 = t_1 });
}
static inline uint8_t f____real_n_2(S_real_Fix v0, S_real_Fix v1) {
uint8_t t_1 = f____real(v0, v1);
return (!t_1);
}
static inline uint8_t f____real_n_5(S_real_Float v0, S_real_Float v1) {
uint8_t t_1 = f____real_n(v0, v1);
return (!t_1);
}
static inline uint8_t f_chart_axes_real_Fix_(int32_t v0, tn_arr * v1, tn_arr * v2) {
S_space2_Three__d9eed77c v3;
S_space2_Three__d9eed77c v4;
S_space2_Three__d9eed77c v5;
S_space2_Three__d9eed77c v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_space2_Three__d9eed77c t_1 = f__three_real_Fix__cave_planet(v1, 0);
S_space2_Three__d9eed77c t_2 = f_unit_real_Fix__cube_sphere(t_1);
v3 = t_2;
S_space2_Three__d9eed77c t_3 = f_along_real_Fix__cube_sphere(v0, 1, v3);
S_space2_Three__d9eed77c t_4 = f__flat_real_Fix__cave_planet(t_3, v3);
S_space2_Three__d9eed77c t_5 = f_unit_real_Fix__cube_sphere(t_4);
v4 = t_5;
S_space2_Three__d9eed77c t_6 = f_cross_real_Fix__space(v4, v3);
S_space2_Three__d9eed77c t_7 = f_unit_real_Fix__cube_sphere(t_6);
v5 = t_7;
S_space2_Three__d9eed77c t_8 = f_cross_real_Fix__space(v3, v5);
S_space2_Three__d9eed77c t_9 = f_unit_real_Fix__cube_sphere(t_8);
v6 = t_9;
tn_ks = ks; tn_ksd = 0;
f__put_real_Fix__cave_planet(v2, 0, v6);
tn_ks = ks; tn_ksd = 0;
f__put_real_Fix__cave_planet(v2, 3, v3);
tn_ks = ks; tn_ksd = 0;
f__put_real_Fix__cave_planet(v2, 6, v5);
uint8_t t_10 = f__is_square_real_Fix_(v6, v3, v5, 256);
return t_10;
}
static inline uint8_t f_chart_axes_real_Float_(int32_t v0, tn_arr * v1, tn_arr * v2) {
S_space2_Three__4a8d00ed v3;
S_space2_Three__4a8d00ed v4;
S_space2_Three__4a8d00ed v5;
S_space2_Three__4a8d00ed v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_space2_Three__4a8d00ed t_1 = f__three_real_Float__cave_planet(v1, 0);
S_space2_Three__4a8d00ed t_2 = f_unit_real_Float__cube_sphere(t_1);
v3 = t_2;
S_space2_Three__4a8d00ed t_3 = f_along_real_Float__cube_sphere(v0, 1, v3);
S_space2_Three__4a8d00ed t_4 = f__flat_real_Float__cave_planet(t_3, v3);
S_space2_Three__4a8d00ed t_5 = f_unit_real_Float__cube_sphere(t_4);
v4 = t_5;
S_space2_Three__4a8d00ed t_6 = f_cross_real_Float__space(v4, v3);
S_space2_Three__4a8d00ed t_7 = f_unit_real_Float__cube_sphere(t_6);
v5 = t_7;
S_space2_Three__4a8d00ed t_8 = f_cross_real_Float__space(v3, v5);
S_space2_Three__4a8d00ed t_9 = f_unit_real_Float__cube_sphere(t_8);
v6 = t_9;
tn_ks = ks; tn_ksd = 0;
f__put_real_Float__cave_planet(v2, 0, v6);
tn_ks = ks; tn_ksd = 0;
f__put_real_Float__cave_planet(v2, 3, v3);
tn_ks = ks; tn_ksd = 0;
f__put_real_Float__cave_planet(v2, 6, v5);
uint8_t t_10 = f__is_square_real_Float_(v6, v3, v5, 256);
return t_10;
}
static inline uint8_t f_moving_axes_real_Fix_(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
S_space2_Three__d9eed77c v4;
S_real_Fix v5;
S_space2_Three__d9eed77c v6;
S_space2_Three__d9eed77c v7;
S_space2_Three__d9eed77c v8;
S_space2_Three__d9eed77c v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_space2_Three__d9eed77c t_1 = f__three_real_Fix__cave_planet(v0, 0);
v4 = t_1;
S_real_Fix t_2 = f_long_of_real_Fix__cube_sphere(v4);
v5 = t_2;
int64_t t_3 = (int64_t)9;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 17112760361, t_3, v3->len);
((S_real_Fix *)v3->p)[t_3] = v5;
S_real_Fix t_4 = f_ratio_real(v5, INT64_C(1), INT64_C(100));
uint8_t t_5 = f___real_n_4(t_4, v5);
if ((!t_5)) {
return 0;
}
S_real_Fix t_6 = f_whole_real(v5, INT64_C(-1));
S_space2_Three__d9eed77c t_7 = f_scaled_real_Fix__space(v4, t_6);
S_space2_Three__d9eed77c t_8 = f_unit_real_Fix__cube_sphere(t_7);
v6 = t_8;
S_space2_Three__d9eed77c t_9 = f__three_real_Fix__cave_planet(v1, 0);
S_space2_Three__d9eed77c t_10 = f__flat_real_Fix__cave_planet(t_9, v6);
v7 = t_10;
S_real_Fix t_11 = f_dot_real_Fix__space(v7, v7);
S_real_Fix t_12 = f_ratio_real(v5, INT64_C(1), INT64_C(64));
uint8_t t_13 = f___real_n_4(t_11, t_12);
if (t_13) {
S_space2_Three__d9eed77c t_14 = f__three_real_Fix__cave_planet(v2, 0);
S_space2_Three__d9eed77c t_15 = f__flat_real_Fix__cave_planet(t_14, v6);
v7 = t_15;
}
S_space2_Three__d9eed77c t_16 = f_unit_real_Fix__cube_sphere(v7);
S_space2_Three__d9eed77c t_17 = f_cross_real_Fix__space(t_16, v6);
S_space2_Three__d9eed77c t_18 = f_unit_real_Fix__cube_sphere(t_17);
v8 = t_18;
S_space2_Three__d9eed77c t_19 = f_cross_real_Fix__space(v6, v8);
S_space2_Three__d9eed77c t_20 = f_unit_real_Fix__cube_sphere(t_19);
v9 = t_20;
tn_ks = ks; tn_ksd = 0;
f__put_real_Fix__cave_planet(v3, 0, v9);
tn_ks = ks; tn_ksd = 0;
f__put_real_Fix__cave_planet(v3, 3, v6);
tn_ks = ks; tn_ksd = 0;
f__put_real_Fix__cave_planet(v3, 6, v8);
uint8_t t_21 = f__is_square_real_Fix_(v9, v6, v8, 128);
return t_21;
}
static inline uint8_t f_moving_axes_real_Float_(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
S_space2_Three__4a8d00ed v4;
S_real_Float v5;
S_space2_Three__4a8d00ed v6;
S_space2_Three__4a8d00ed v7;
S_space2_Three__4a8d00ed v8;
S_space2_Three__4a8d00ed v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_space2_Three__4a8d00ed t_1 = f__three_real_Float__cave_planet(v0, 0);
v4 = t_1;
S_real_Float t_2 = f_long_of_real_Float__cube_sphere(v4);
v5 = t_2;
int64_t t_3 = (int64_t)9;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 17112760361, t_3, v3->len);
((S_real_Float *)v3->p)[t_3] = v5;
S_real_Float t_4 = f_ratio_real_n(v5, INT64_C(1), INT64_C(100));
uint8_t t_5 = f___real_n_9(t_4, v5);
if ((!t_5)) {
return 0;
}
S_real_Float t_6 = f_whole_real_n(v5, INT64_C(-1));
S_space2_Three__4a8d00ed t_7 = f_scaled_real_Float__space(v4, t_6);
S_space2_Three__4a8d00ed t_8 = f_unit_real_Float__cube_sphere(t_7);
v6 = t_8;
S_space2_Three__4a8d00ed t_9 = f__three_real_Float__cave_planet(v1, 0);
S_space2_Three__4a8d00ed t_10 = f__flat_real_Float__cave_planet(t_9, v6);
v7 = t_10;
S_real_Float t_11 = f_dot_real_Float__space(v7, v7);
S_real_Float t_12 = f_ratio_real_n(v5, INT64_C(1), INT64_C(64));
uint8_t t_13 = f___real_n_9(t_11, t_12);
if (t_13) {
S_space2_Three__4a8d00ed t_14 = f__three_real_Float__cave_planet(v2, 0);
S_space2_Three__4a8d00ed t_15 = f__flat_real_Float__cave_planet(t_14, v6);
v7 = t_15;
}
S_space2_Three__4a8d00ed t_16 = f_unit_real_Float__cube_sphere(v7);
S_space2_Three__4a8d00ed t_17 = f_cross_real_Float__space(t_16, v6);
S_space2_Three__4a8d00ed t_18 = f_unit_real_Float__cube_sphere(t_17);
v8 = t_18;
S_space2_Three__4a8d00ed t_19 = f_cross_real_Float__space(v6, v8);
S_space2_Three__4a8d00ed t_20 = f_unit_real_Float__cube_sphere(t_19);
v9 = t_20;
tn_ks = ks; tn_ksd = 0;
f__put_real_Float__cave_planet(v3, 0, v9);
tn_ks = ks; tn_ksd = 0;
f__put_real_Float__cave_planet(v3, 3, v6);
tn_ks = ks; tn_ksd = 0;
f__put_real_Float__cave_planet(v3, 6, v8);
uint8_t t_21 = f__is_square_real_Float_(v9, v6, v8, 128);
return t_21;
}
static inline uint8_t f_may_touch_real_Fix_(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
S_space2_Three__d9eed77c v4;
S_real_Fix v5;
S_space2_Three__d9eed77c t_1 = f__three_real_Fix__cave_planet(v0, 0);
S_space2_Three__d9eed77c t_2 = f__three_real_Fix__cave_planet(v1, 0);
S_space2_Three__d9eed77c t_3 = f_gap_real_Fix__space(t_1, t_2);
v4 = t_3;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760377, t_4, v0->len);
S_real_Fix t_5 = ((S_real_Fix *)v0->p)[t_4];
S_real_Fix t_6 = f_ratio_real(t_5, (((int64_t)((int64_t)v2)) + ((int64_t)v3)), INT64_C(100));
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760377, t_7, v0->len);
S_real_Fix t_8 = ((S_real_Fix *)v0->p)[t_7];
S_real_Fix t_9 = f_ratio_real(t_8, INT64_C(1733), INT64_C(1000));
S_real_Fix t_10 = f___real_n_2(t_6, t_9);
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760377, t_11, v0->len);
S_real_Fix t_12 = ((S_real_Fix *)v0->p)[t_11];
S_real_Fix t_13 = f_ratio_real(t_12, INT64_C(5), INT64_C(100));
S_real_Fix t_14 = f___real(t_10, t_13);
v5 = t_14;
S_real_Fix t_15 = f___real_n_2(v5, v5);
S_real_Fix t_16 = f_dot_real_Fix__space(v4, v4);
uint8_t t_17 = f___real_n_4(t_15, t_16);
return (!t_17);
}
static inline uint8_t f_may_touch_real_Float_(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
S_space2_Three__4a8d00ed v4;
S_real_Float v5;
S_space2_Three__4a8d00ed t_1 = f__three_real_Float__cave_planet(v0, 0);
S_space2_Three__4a8d00ed t_2 = f__three_real_Float__cave_planet(v1, 0);
S_space2_Three__4a8d00ed t_3 = f_gap_real_Float__space(t_1, t_2);
v4 = t_3;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760377, t_4, v0->len);
S_real_Float t_5 = ((S_real_Float *)v0->p)[t_4];
S_real_Float t_6 = f_ratio_real_n(t_5, (((int64_t)((int64_t)v2)) + ((int64_t)v3)), INT64_C(100));
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760377, t_7, v0->len);
S_real_Float t_8 = ((S_real_Float *)v0->p)[t_7];
S_real_Float t_9 = f_ratio_real_n(t_8, INT64_C(1733), INT64_C(1000));
S_real_Float t_10 = f___real_n_7(t_6, t_9);
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760377, t_11, v0->len);
S_real_Float t_12 = ((S_real_Float *)v0->p)[t_11];
S_real_Float t_13 = f_ratio_real_n(t_12, INT64_C(5), INT64_C(100));
S_real_Float t_14 = f___real_n_5(t_10, t_13);
v5 = t_14;
S_real_Float t_15 = f___real_n_7(v5, v5);
S_real_Float t_16 = f_dot_real_Float__space(v4, v4);
uint8_t t_17 = f___real_n_9(t_15, t_16);
return (!t_17);
}
static void f_nearest_real_Fix__cave_planet(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
S_real_Fix v4;
S_real_Fix v5;
S_real_Fix v6;
int32_t v7;
S_space2_Three__d9eed77c v8;
S_real_Fix v9;
int32_t v10;
S_real_Fix v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760384, t_1, v0->len);
S_real_Fix t_2 = ((S_real_Fix *)v0->p)[t_1];
S_real_Fix t_3 = f_ratio_real(t_2, ((int64_t)v2), INT64_C(100));
v4 = t_3;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760385, t_4, v0->len);
S_real_Fix t_5 = ((S_real_Fix *)v0->p)[t_4];
S_real_Fix t_6 = f_whole_real(t_5, INT64_C(4096));
v5 = t_6;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760386, t_7, v0->len);
S_real_Fix t_8 = ((S_real_Fix *)v0->p)[t_7];
S_real_Fix t_9 = f_whole_real(t_8, INT64_C(100000));
v6 = t_9;
int32_t t_10 = v1->len;
int32_t t_11 = (t_10 / 3);
{
for (v7 = 0; v7 < t_11; v7++) {
S_space2_Three__d9eed77c t_12 = f__three_real_Fix__cave_planet(v1, (v7 * 3));
v8 = t_12;
S_real_Fix t_13 = v8.f0;
S_real_Fix t_14 = f_size_real_Fix__real(t_13);
uint8_t t_15 = f___real_n_4(v5, t_14);
uint8_t t_16 = t_15;
if (!t_16) {
S_real_Fix t_17 = v8.f1;
S_real_Fix t_18 = f_size_real_Fix__real(t_17);
uint8_t t_19 = f___real_n_4(v5, t_18);
t_16 = t_19;
}
uint8_t t_20 = t_16;
if (!t_20) {
S_real_Fix t_21 = v8.f2;
S_real_Fix t_22 = f_size_real_Fix__real(t_21);
uint8_t t_23 = f___real_n_4(v5, t_22);
t_20 = t_23;
}
if (t_20) {
continue;
}
S_real_Fix t_24 = f_whole_real(v6, INT64_C(0));
v9 = t_24;
{
for (v10 = 0; v10 < 3; v10++) {
S_space2_Three__d9eed77c t_25 = f__three_real_Fix__cave_planet(v0, (v10 * 3));
S_real_Fix t_26 = f_dot_real_Fix__space(v8, t_25);
S_real_Fix t_27 = f_size_real_Fix__real(t_26);
S_real_Fix t_28 = f___real_n(t_27, v4);
v11 = t_28;
uint8_t t_29 = f___real_n_4(v9, v11);
if (t_29) {
v9 = v11;
}
}

}

uint8_t t_30 = f___real_n_4(v9, v6);
if (t_30) {
v6 = v9;
}
}

}

int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v3->len, 0)) tn_panic(1, 17112760397, t_31, v3->len);
((S_real_Fix *)v3->p)[t_31] = v6;
}
static void f_nearest_real_Float__cave_planet(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
S_real_Float v4;
S_real_Float v5;
S_real_Float v6;
int32_t v7;
S_space2_Three__4a8d00ed v8;
S_real_Float v9;
int32_t v10;
S_real_Float v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760384, t_1, v0->len);
S_real_Float t_2 = ((S_real_Float *)v0->p)[t_1];
S_real_Float t_3 = f_ratio_real_n(t_2, ((int64_t)v2), INT64_C(100));
v4 = t_3;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760385, t_4, v0->len);
S_real_Float t_5 = ((S_real_Float *)v0->p)[t_4];
S_real_Float t_6 = f_whole_real_n(t_5, INT64_C(4096));
v5 = t_6;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760386, t_7, v0->len);
S_real_Float t_8 = ((S_real_Float *)v0->p)[t_7];
S_real_Float t_9 = f_whole_real_n(t_8, INT64_C(100000));
v6 = t_9;
int32_t t_10 = v1->len;
int32_t t_11 = (t_10 / 3);
{
for (v7 = 0; v7 < t_11; v7++) {
S_space2_Three__4a8d00ed t_12 = f__three_real_Float__cave_planet(v1, (v7 * 3));
v8 = t_12;
S_real_Float t_13 = v8.f0;
S_real_Float t_14 = f_size_real_Float__real(t_13);
uint8_t t_15 = f___real_n_9(v5, t_14);
uint8_t t_16 = t_15;
if (!t_16) {
S_real_Float t_17 = v8.f1;
S_real_Float t_18 = f_size_real_Float__real(t_17);
uint8_t t_19 = f___real_n_9(v5, t_18);
t_16 = t_19;
}
uint8_t t_20 = t_16;
if (!t_20) {
S_real_Float t_21 = v8.f2;
S_real_Float t_22 = f_size_real_Float__real(t_21);
uint8_t t_23 = f___real_n_9(v5, t_22);
t_20 = t_23;
}
if (t_20) {
continue;
}
S_real_Float t_24 = f_whole_real_n(v6, INT64_C(0));
v9 = t_24;
{
for (v10 = 0; v10 < 3; v10++) {
S_space2_Three__4a8d00ed t_25 = f__three_real_Float__cave_planet(v0, (v10 * 3));
S_real_Float t_26 = f_dot_real_Float__space(v8, t_25);
S_real_Float t_27 = f_size_real_Float__real(t_26);
S_real_Float t_28 = f___real_n_6(t_27, v4);
v11 = t_28;
uint8_t t_29 = f___real_n_9(v9, v11);
if (t_29) {
v9 = v11;
}
}

}

uint8_t t_30 = f___real_n_9(v9, v6);
if (t_30) {
v6 = v9;
}
}

}

int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v3->len, 0)) tn_panic(1, 17112760397, t_31, v3->len);
((S_real_Float *)v3->p)[t_31] = v6;
}
static inline S_real_Fix f_size_real_Fix__real(S_real_Fix v0) {
S_real_Fix t_1;
S_real_Fix t_2 = f_whole_real(v0, INT64_C(0));
uint8_t t_3 = f___real_n_4(v0, t_2);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
S_real_Fix t_5 = f_whole_real(v0, INT64_C(0));
S_real_Fix t_6 = f___real_n(t_5, v0);
t_1 = t_6;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline int32_t f__basis_real_Float_(S_real_Float v0, S_real_Float v1, S_real_Float v2, tn_arr * v3) {
S_real_Float v4;
S_real_Float v5;
S_space2_Three__4a8d00ed v6;
S_real_Float v7;
S_space2_Three__4a8d00ed v8;
S_space2_Three__4a8d00ed v9;
S_space2_Three__4a8d00ed v10;
S_space2_Three__4a8d00ed v11;
S_real_Float t_1 = f_whole_real_n(v0, INT64_C(1));
v4 = t_1;
S_real_Float t_2 = f_ratio_real_n(v0, INT64_C(1), INT64_C(128));
v5 = t_2;
S_real_Float t_3 = f___real_n_5(v4, v5);
S_real_Float t_4 = f_size_real_Float__real(v0);
uint8_t t_5 = f___real_n_9(t_3, t_4);
uint8_t t_6 = t_5;
if (!t_6) {
S_real_Float t_7 = f___real_n_5(v4, v5);
S_real_Float t_8 = f_size_real_Float__real(v1);
uint8_t t_9 = f___real_n_9(t_7, t_8);
t_6 = t_9;
}
uint8_t t_10 = t_6;
if (!t_10) {
S_real_Float t_11 = f___real_n_5(v4, v5);
S_real_Float t_12 = f_size_real_Float__real(v2);
uint8_t t_13 = f___real_n_9(t_11, t_12);
t_10 = t_13;
}
if (t_10) {
return 0;
}
v6 = ((S_space2_Three__4a8d00ed){ .f0 = v0, .f1 = v1, .f2 = v2 });
S_real_Float t_14 = f_dot_real_Float__space(v6, v6);
S_real_Float t_15 = f___real_n_6(t_14, v4);
S_real_Float t_16 = f_size_real_Float__real(t_15);
uint8_t t_17 = f___real_n_9(v5, t_16);
if (t_17) {
return 0;
}
S_real_Float t_18 = f_whole_real_n(v0, INT64_C(0));
v7 = t_18;
S_space2_Three__4a8d00ed t_19;
S_real_Float t_20 = f_size_real_Float__real(v0);
S_real_Float t_21 = f_ratio_real_n(v0, INT64_C(7), INT64_C(8));
uint8_t t_22 = f___real_n_9(t_20, t_21);
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
t_19 = ((S_space2_Three__4a8d00ed){ .f0 = v4, .f1 = v7, .f2 = v7 });
break;
}
default: {
t_19 = ((S_space2_Three__4a8d00ed){ .f0 = v7, .f1 = v7, .f2 = v4 });
break;
}
}
v8 = t_19;
S_real_Float t_24 = f_dot_real_Float__space(v8, v6);
S_space2_Three__4a8d00ed t_25 = f_scaled_real_Float__space(v6, t_24);
S_space2_Three__4a8d00ed t_26 = f_gap_real_Float__space(v8, t_25);
S_space2_Three__4a8d00ed t_27 = f_unit_real_Float__cube_sphere(t_26);
v9 = t_27;
S_space2_Three__4a8d00ed t_28 = f_cross_real_Float__space(v9, v6);
S_space2_Three__4a8d00ed t_29 = f_unit_real_Float__cube_sphere(t_28);
v10 = t_29;
S_space2_Three__4a8d00ed t_30 = f_cross_real_Float__space(v6, v10);
S_space2_Three__4a8d00ed t_31 = f_unit_real_Float__cube_sphere(t_30);
v11 = t_31;
S_real_Float t_32 = f_dot_real_Float__space(v11, v11);
S_real_Float t_33 = f___real_n_6(t_32, v4);
S_real_Float t_34 = f_size_real_Float__real(t_33);
uint8_t t_35 = f___real_n_9(v5, t_34);
uint8_t t_36 = t_35;
if (!t_36) {
S_real_Float t_37 = f_dot_real_Float__space(v10, v10);
S_real_Float t_38 = f___real_n_6(t_37, v4);
S_real_Float t_39 = f_size_real_Float__real(t_38);
uint8_t t_40 = f___real_n_9(v5, t_39);
t_36 = t_40;
}
uint8_t t_41 = t_36;
if (!t_41) {
S_real_Float t_42 = f_dot_real_Float__space(v11, v6);
S_real_Float t_43 = f_size_real_Float__real(t_42);
uint8_t t_44 = f___real_n_9(v5, t_43);
t_41 = t_44;
}
if (t_41) {
return 0;
}
S_real_Float t_45 = f_dot_real_Float__space(v10, v6);
S_real_Float t_46 = f_size_real_Float__real(t_45);
uint8_t t_47 = f___real_n_9(v5, t_46);
uint8_t t_48 = t_47;
if (!t_48) {
S_real_Float t_49 = f_dot_real_Float__space(v11, v10);
S_real_Float t_50 = f_size_real_Float__real(t_49);
uint8_t t_51 = f___real_n_9(v5, t_50);
t_48 = t_51;
}
if (t_48) {
return 0;
}
f__put_real_Float__cave_walk(v3, 0, v11);
f__put_real_Float__cave_walk(v3, 3, v6);
f__put_real_Float__cave_walk(v3, 6, v10);
int32_t t_52;
S_real_Float t_53 = f_ratio_real_n(v4, INT64_C(99), INT64_C(100));
uint8_t t_54 = f___real_n_9(v1, t_53);
uint8_t t_55 = t_54;
switch (t_55) {
case INT64_C(1):
{
t_52 = 1;
break;
}
default: {
t_52 = 3;
break;
}
}
return t_52;
}
static inline int32_t f__basis_real_Fix_(S_real_Fix v0, S_real_Fix v1, S_real_Fix v2, tn_arr * v3) {
S_real_Fix v4;
S_real_Fix v5;
S_space2_Three__d9eed77c v6;
S_real_Fix v7;
S_space2_Three__d9eed77c v8;
S_space2_Three__d9eed77c v9;
S_space2_Three__d9eed77c v10;
S_space2_Three__d9eed77c v11;
S_real_Fix t_1 = f_whole_real(v0, INT64_C(1));
v4 = t_1;
S_real_Fix t_2 = f_ratio_real(v0, INT64_C(1), INT64_C(128));
v5 = t_2;
S_real_Fix t_3 = f___real(v4, v5);
S_real_Fix t_4 = f_size_real_Fix__real(v0);
uint8_t t_5 = f___real_n_4(t_3, t_4);
uint8_t t_6 = t_5;
if (!t_6) {
S_real_Fix t_7 = f___real(v4, v5);
S_real_Fix t_8 = f_size_real_Fix__real(v1);
uint8_t t_9 = f___real_n_4(t_7, t_8);
t_6 = t_9;
}
uint8_t t_10 = t_6;
if (!t_10) {
S_real_Fix t_11 = f___real(v4, v5);
S_real_Fix t_12 = f_size_real_Fix__real(v2);
uint8_t t_13 = f___real_n_4(t_11, t_12);
t_10 = t_13;
}
if (t_10) {
return 0;
}
v6 = ((S_space2_Three__d9eed77c){ .f0 = v0, .f1 = v1, .f2 = v2 });
S_real_Fix t_14 = f_dot_real_Fix__space(v6, v6);
S_real_Fix t_15 = f___real_n(t_14, v4);
S_real_Fix t_16 = f_size_real_Fix__real(t_15);
uint8_t t_17 = f___real_n_4(v5, t_16);
if (t_17) {
return 0;
}
S_real_Fix t_18 = f_whole_real(v0, INT64_C(0));
v7 = t_18;
S_space2_Three__d9eed77c t_19;
S_real_Fix t_20 = f_size_real_Fix__real(v0);
S_real_Fix t_21 = f_ratio_real(v0, INT64_C(7), INT64_C(8));
uint8_t t_22 = f___real_n_4(t_20, t_21);
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
t_19 = ((S_space2_Three__d9eed77c){ .f0 = v4, .f1 = v7, .f2 = v7 });
break;
}
default: {
t_19 = ((S_space2_Three__d9eed77c){ .f0 = v7, .f1 = v7, .f2 = v4 });
break;
}
}
v8 = t_19;
S_real_Fix t_24 = f_dot_real_Fix__space(v8, v6);
S_space2_Three__d9eed77c t_25 = f_scaled_real_Fix__space(v6, t_24);
S_space2_Three__d9eed77c t_26 = f_gap_real_Fix__space(v8, t_25);
S_space2_Three__d9eed77c t_27 = f_unit_real_Fix__cube_sphere(t_26);
v9 = t_27;
S_space2_Three__d9eed77c t_28 = f_cross_real_Fix__space(v9, v6);
S_space2_Three__d9eed77c t_29 = f_unit_real_Fix__cube_sphere(t_28);
v10 = t_29;
S_space2_Three__d9eed77c t_30 = f_cross_real_Fix__space(v6, v10);
S_space2_Three__d9eed77c t_31 = f_unit_real_Fix__cube_sphere(t_30);
v11 = t_31;
S_real_Fix t_32 = f_dot_real_Fix__space(v11, v11);
S_real_Fix t_33 = f___real_n(t_32, v4);
S_real_Fix t_34 = f_size_real_Fix__real(t_33);
uint8_t t_35 = f___real_n_4(v5, t_34);
uint8_t t_36 = t_35;
if (!t_36) {
S_real_Fix t_37 = f_dot_real_Fix__space(v10, v10);
S_real_Fix t_38 = f___real_n(t_37, v4);
S_real_Fix t_39 = f_size_real_Fix__real(t_38);
uint8_t t_40 = f___real_n_4(v5, t_39);
t_36 = t_40;
}
uint8_t t_41 = t_36;
if (!t_41) {
S_real_Fix t_42 = f_dot_real_Fix__space(v11, v6);
S_real_Fix t_43 = f_size_real_Fix__real(t_42);
uint8_t t_44 = f___real_n_4(v5, t_43);
t_41 = t_44;
}
if (t_41) {
return 0;
}
S_real_Fix t_45 = f_dot_real_Fix__space(v10, v6);
S_real_Fix t_46 = f_size_real_Fix__real(t_45);
uint8_t t_47 = f___real_n_4(v5, t_46);
uint8_t t_48 = t_47;
if (!t_48) {
S_real_Fix t_49 = f_dot_real_Fix__space(v11, v10);
S_real_Fix t_50 = f_size_real_Fix__real(t_49);
uint8_t t_51 = f___real_n_4(v5, t_50);
t_48 = t_51;
}
if (t_48) {
return 0;
}
f__put_real_Fix__cave_walk(v3, 0, v11);
f__put_real_Fix__cave_walk(v3, 3, v6);
f__put_real_Fix__cave_walk(v3, 6, v10);
int32_t t_52;
S_real_Fix t_53 = f_ratio_real(v4, INT64_C(99), INT64_C(100));
uint8_t t_54 = f___real_n_4(v1, t_53);
uint8_t t_55 = t_54;
switch (t_55) {
case INT64_C(1):
{
t_52 = 1;
break;
}
default: {
t_52 = 3;
break;
}
}
return t_52;
}
static inline S_real_Float f_size_real_Float__real(S_real_Float v0) {
S_real_Float t_1;
S_real_Float t_2 = f_whole_real_n(v0, INT64_C(0));
uint8_t t_3 = f___real_n_9(v0, t_2);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
S_real_Float t_5 = f_whole_real_n(v0, INT64_C(0));
S_real_Float t_6 = f___real_n_6(t_5, v0);
t_1 = t_6;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline S_space2_Three__d9eed77c f_gap_real_Fix__space(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1) {
S_real_Fix t_1 = v0.f0;
S_real_Fix t_2 = v1.f0;
S_real_Fix t_3 = f___real_n(t_1, t_2);
S_real_Fix t_4 = v0.f1;
S_real_Fix t_5 = v1.f1;
S_real_Fix t_6 = f___real_n(t_4, t_5);
S_real_Fix t_7 = v0.f2;
S_real_Fix t_8 = v1.f2;
S_real_Fix t_9 = f___real_n(t_7, t_8);
return ((S_space2_Three__d9eed77c){ .f0 = t_3, .f1 = t_6, .f2 = t_9 });
}
static inline S_real_Fix f_dot_real_Fix__space(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1) {
S_real_Fix t_1 = v0.f0;
S_real_Fix t_2 = v1.f0;
S_real_Fix t_3 = f___real_n_2(t_1, t_2);
S_real_Fix t_4 = v0.f1;
S_real_Fix t_5 = v1.f1;
S_real_Fix t_6 = f___real_n_2(t_4, t_5);
S_real_Fix t_7 = f___real(t_3, t_6);
S_real_Fix t_8 = v0.f2;
S_real_Fix t_9 = v1.f2;
S_real_Fix t_10 = f___real_n_2(t_8, t_9);
S_real_Fix t_11 = f___real(t_7, t_10);
return t_11;
}
static inline S_space2_Three__4a8d00ed f_gap_real_Float__space(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1) {
S_real_Float t_1 = v0.f0;
S_real_Float t_2 = v1.f0;
S_real_Float t_3 = f___real_n_6(t_1, t_2);
S_real_Float t_4 = v0.f1;
S_real_Float t_5 = v1.f1;
S_real_Float t_6 = f___real_n_6(t_4, t_5);
S_real_Float t_7 = v0.f2;
S_real_Float t_8 = v1.f2;
S_real_Float t_9 = f___real_n_6(t_7, t_8);
return ((S_space2_Three__4a8d00ed){ .f0 = t_3, .f1 = t_6, .f2 = t_9 });
}
static inline S_real_Float f_dot_real_Float__space(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1) {
S_real_Float t_1 = v0.f0;
S_real_Float t_2 = v1.f0;
S_real_Float t_3 = f___real_n_7(t_1, t_2);
S_real_Float t_4 = v0.f1;
S_real_Float t_5 = v1.f1;
S_real_Float t_6 = f___real_n_7(t_4, t_5);
S_real_Float t_7 = f___real_n_5(t_3, t_6);
S_real_Float t_8 = v0.f2;
S_real_Float t_9 = v1.f2;
S_real_Float t_10 = f___real_n_7(t_8, t_9);
S_real_Float t_11 = f___real_n_5(t_7, t_10);
return t_11;
}
static inline S_space2_Three__d9eed77c f_scaled_real_Fix__space(S_space2_Three__d9eed77c v0, S_real_Fix v1) {
S_real_Fix t_1 = v0.f0;
S_real_Fix t_2 = f___real_n_2(t_1, v1);
S_real_Fix t_3 = v0.f1;
S_real_Fix t_4 = f___real_n_2(t_3, v1);
S_real_Fix t_5 = v0.f2;
S_real_Fix t_6 = f___real_n_2(t_5, v1);
return ((S_space2_Three__d9eed77c){ .f0 = t_2, .f1 = t_4, .f2 = t_6 });
}
static inline S_space2_Three__4a8d00ed f_scaled_real_Float__space(S_space2_Three__4a8d00ed v0, S_real_Float v1) {
S_real_Float t_1 = v0.f0;
S_real_Float t_2 = f___real_n_7(t_1, v1);
S_real_Float t_3 = v0.f1;
S_real_Float t_4 = f___real_n_7(t_3, v1);
S_real_Float t_5 = v0.f2;
S_real_Float t_6 = f___real_n_7(t_5, v1);
return ((S_space2_Three__4a8d00ed){ .f0 = t_2, .f1 = t_4, .f2 = t_6 });
}
static inline S_space2_Three__d9eed77c f_over_real_Fix__space(S_space2_Three__d9eed77c v0, S_real_Fix v1) {
S_real_Fix t_1 = v0.f0;
S_real_Fix t_2 = f___real_n_3(t_1, v1);
S_real_Fix t_3 = v0.f1;
S_real_Fix t_4 = f___real_n_3(t_3, v1);
S_real_Fix t_5 = v0.f2;
S_real_Fix t_6 = f___real_n_3(t_5, v1);
return ((S_space2_Three__d9eed77c){ .f0 = t_2, .f1 = t_4, .f2 = t_6 });
}
static inline S_space2_Three__4a8d00ed f_over_real_Float__space(S_space2_Three__4a8d00ed v0, S_real_Float v1) {
S_real_Float t_1 = v0.f0;
S_real_Float t_2 = f___real_n_8(t_1, v1);
S_real_Float t_3 = v0.f1;
S_real_Float t_4 = f___real_n_8(t_3, v1);
S_real_Float t_5 = v0.f2;
S_real_Float t_6 = f___real_n_8(t_5, v1);
return ((S_space2_Three__4a8d00ed){ .f0 = t_2, .f1 = t_4, .f2 = t_6 });
}
static inline S_space2_Three__d9eed77c f_cross_real_Fix__space(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1) {
S_real_Fix t_1 = v0.f1;
S_real_Fix t_2 = v1.f2;
S_real_Fix t_3 = f___real_n_2(t_1, t_2);
S_real_Fix t_4 = v0.f2;
S_real_Fix t_5 = v1.f1;
S_real_Fix t_6 = f___real_n_2(t_4, t_5);
S_real_Fix t_7 = f___real_n(t_3, t_6);
S_real_Fix t_8 = v0.f2;
S_real_Fix t_9 = v1.f0;
S_real_Fix t_10 = f___real_n_2(t_8, t_9);
S_real_Fix t_11 = v0.f0;
S_real_Fix t_12 = v1.f2;
S_real_Fix t_13 = f___real_n_2(t_11, t_12);
S_real_Fix t_14 = f___real_n(t_10, t_13);
S_real_Fix t_15 = v0.f0;
S_real_Fix t_16 = v1.f1;
S_real_Fix t_17 = f___real_n_2(t_15, t_16);
S_real_Fix t_18 = v0.f1;
S_real_Fix t_19 = v1.f0;
S_real_Fix t_20 = f___real_n_2(t_18, t_19);
S_real_Fix t_21 = f___real_n(t_17, t_20);
return ((S_space2_Three__d9eed77c){ .f0 = t_7, .f1 = t_14, .f2 = t_21 });
}
static inline S_space2_Three__4a8d00ed f_cross_real_Float__space(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1) {
S_real_Float t_1 = v0.f1;
S_real_Float t_2 = v1.f2;
S_real_Float t_3 = f___real_n_7(t_1, t_2);
S_real_Float t_4 = v0.f2;
S_real_Float t_5 = v1.f1;
S_real_Float t_6 = f___real_n_7(t_4, t_5);
S_real_Float t_7 = f___real_n_6(t_3, t_6);
S_real_Float t_8 = v0.f2;
S_real_Float t_9 = v1.f0;
S_real_Float t_10 = f___real_n_7(t_8, t_9);
S_real_Float t_11 = v0.f0;
S_real_Float t_12 = v1.f2;
S_real_Float t_13 = f___real_n_7(t_11, t_12);
S_real_Float t_14 = f___real_n_6(t_10, t_13);
S_real_Float t_15 = v0.f0;
S_real_Float t_16 = v1.f1;
S_real_Float t_17 = f___real_n_7(t_15, t_16);
S_real_Float t_18 = v0.f1;
S_real_Float t_19 = v1.f0;
S_real_Float t_20 = f___real_n_7(t_18, t_19);
S_real_Float t_21 = f___real_n_6(t_17, t_20);
return ((S_space2_Three__4a8d00ed){ .f0 = t_7, .f1 = t_14, .f2 = t_21 });
}
static inline S_space2_Three__d9eed77c f__three_real_Fix__cave_planet(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760328, t_1, v0->len);
S_real_Fix t_2 = ((S_real_Fix *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 17112760328, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760328, t_4, v0->len);
S_real_Fix t_5 = ((S_real_Fix *)v0->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 17112760328, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760328, t_7, v0->len);
S_real_Fix t_8 = ((S_real_Fix *)v0->p)[t_7];
return ((S_space2_Three__d9eed77c){ .f0 = t_2, .f1 = t_5, .f2 = t_8 });
}
static inline S_space2_Three__d9eed77c f_unit_real_Fix__cube_sphere(S_space2_Three__d9eed77c v0) {
S_real_Fix v1;
S_real_Fix v2;
S_real_Fix t_1 = f_long_of_real_Fix__cube_sphere(v0);
v1 = t_1;
S_real_Fix t_2 = f_whole_real(v1, INT64_C(0));
uint8_t t_3 = f____real_n_2(v1, t_2);
if (t_3) {
S_space2_Three__d9eed77c t_4 = f_over_real_Fix__space(v0, v1);
return t_4;
}
S_real_Fix t_5 = f_whole_real(v1, INT64_C(0));
v2 = t_5;
return ((S_space2_Three__d9eed77c){ .f0 = v2, .f1 = v2, .f2 = v2 });
}
static inline S_space2_Three__d9eed77c f_along_real_Fix__cube_sphere(int32_t v0, int32_t v1, S_space2_Three__d9eed77c v2) {
S_cube_sphere__Point t_1 = f__axis_cube_sphere(v0, v1);
S_space2_Three__d9eed77c t_2 = f__flat_real_Fix__cube_sphere(v2, t_1);
return t_2;
}
static inline S_space2_Three__d9eed77c f__flat_real_Fix__cave_planet(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1) {
S_real_Fix t_1 = f_dot_real_Fix__space(v0, v1);
S_space2_Three__d9eed77c t_2 = f_scaled_real_Fix__space(v1, t_1);
S_space2_Three__d9eed77c t_3 = f_gap_real_Fix__space(v0, t_2);
return t_3;
}
static inline void f__put_real_Fix__cave_planet(tn_arr * v0, int32_t v1, S_space2_Three__d9eed77c v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)v1;
S_real_Fix t_2 = v2.f0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760330, t_1, v0->len);
((S_real_Fix *)v0->p)[t_1] = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 17112760331, 0, 0);
int64_t t_4 = (int64_t)t_3;
S_real_Fix t_5 = v2.f1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760331, t_4, v0->len);
((S_real_Fix *)v0->p)[t_4] = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 17112760332, 0, 0);
int64_t t_7 = (int64_t)t_6;
S_real_Fix t_8 = v2.f2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760332, t_7, v0->len);
((S_real_Fix *)v0->p)[t_7] = t_8;
}
static inline uint8_t f__is_square_real_Fix_(S_space2_Three__d9eed77c v0, S_space2_Three__d9eed77c v1, S_space2_Three__d9eed77c v2, int32_t v3) {
S_real_Fix v4;
S_real_Fix v5;
S_space2_Three__d9eed77c v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_real_Fix t_2 = v0.f0;
S_real_Fix t_3 = f_whole_real(t_2, INT64_C(1));
v4 = t_3;
S_real_Fix t_4 = v0.f0;
S_real_Fix t_5 = f_ratio_real(t_4, INT64_C(1), ((int64_t)v3));
v5 = t_5;
tn_arr * t_6 = tn_arr_new(3, sizeof(S_space2_Three__d9eed77c), 17112760340);
((S_space2_Three__d9eed77c *)t_6->p)[0] = v0;
((S_space2_Three__d9eed77c *)t_6->p)[1] = v1;
((S_space2_Three__d9eed77c *)t_6->p)[2] = v2;
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v6 = ((S_space2_Three__d9eed77c *)t_7->p)[it_7];
S_real_Fix t_9 = f_dot_real_Fix__space(v6, v6);
S_real_Fix t_10 = f___real_n(t_9, v4);
S_real_Fix t_11 = f_size_real_Fix__real(t_10);
uint8_t t_12 = f___real_n_4(v5, t_11);
if (t_12) {
uint8_t t_13 = 0;
tn_release(mark); tn_del_out(dr_1); return t_13;
}
}


S_real_Fix t_14 = f_dot_real_Fix__space(v0, v1);
S_real_Fix t_15 = f_size_real_Fix__real(t_14);
uint8_t t_16 = f___real_n_4(v5, t_15);
uint8_t t_17 = (!t_16);
if (t_17) {
S_real_Fix t_18 = f_dot_real_Fix__space(v1, v2);
S_real_Fix t_19 = f_size_real_Fix__real(t_18);
uint8_t t_20 = f___real_n_4(v5, t_19);
t_17 = (!t_20);
}
uint8_t t_21 = t_17;
if (t_21) {
S_real_Fix t_22 = f_dot_real_Fix__space(v0, v2);
S_real_Fix t_23 = f_size_real_Fix__real(t_22);
uint8_t t_24 = f___real_n_4(v5, t_23);
t_21 = (!t_24);
}
uint8_t t_25 = t_21;
tn_release(mark); tn_del_out(dr_1); return t_25;
}
static inline S_space2_Three__4a8d00ed f__three_real_Float__cave_planet(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760328, t_1, v0->len);
S_real_Float t_2 = ((S_real_Float *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 17112760328, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760328, t_4, v0->len);
S_real_Float t_5 = ((S_real_Float *)v0->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 17112760328, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760328, t_7, v0->len);
S_real_Float t_8 = ((S_real_Float *)v0->p)[t_7];
return ((S_space2_Three__4a8d00ed){ .f0 = t_2, .f1 = t_5, .f2 = t_8 });
}
static inline S_space2_Three__4a8d00ed f_unit_real_Float__cube_sphere(S_space2_Three__4a8d00ed v0) {
S_real_Float v1;
S_real_Float v2;
S_real_Float t_1 = f_long_of_real_Float__cube_sphere(v0);
v1 = t_1;
S_real_Float t_2 = f_whole_real_n(v1, INT64_C(0));
uint8_t t_3 = f____real_n_5(v1, t_2);
if (t_3) {
S_space2_Three__4a8d00ed t_4 = f_over_real_Float__space(v0, v1);
return t_4;
}
S_real_Float t_5 = f_whole_real_n(v1, INT64_C(0));
v2 = t_5;
return ((S_space2_Three__4a8d00ed){ .f0 = v2, .f1 = v2, .f2 = v2 });
}
static inline S_space2_Three__4a8d00ed f_along_real_Float__cube_sphere(int32_t v0, int32_t v1, S_space2_Three__4a8d00ed v2) {
S_cube_sphere__Point t_1 = f__axis_cube_sphere(v0, v1);
S_space2_Three__4a8d00ed t_2 = f__flat_real_Float__cube_sphere(v2, t_1);
return t_2;
}
static inline S_space2_Three__4a8d00ed f__flat_real_Float__cave_planet(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1) {
S_real_Float t_1 = f_dot_real_Float__space(v0, v1);
S_space2_Three__4a8d00ed t_2 = f_scaled_real_Float__space(v1, t_1);
S_space2_Three__4a8d00ed t_3 = f_gap_real_Float__space(v0, t_2);
return t_3;
}
static inline void f__put_real_Float__cave_planet(tn_arr * v0, int32_t v1, S_space2_Three__4a8d00ed v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)v1;
S_real_Float t_2 = v2.f0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760330, t_1, v0->len);
((S_real_Float *)v0->p)[t_1] = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 17112760331, 0, 0);
int64_t t_4 = (int64_t)t_3;
S_real_Float t_5 = v2.f1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760331, t_4, v0->len);
((S_real_Float *)v0->p)[t_4] = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 17112760332, 0, 0);
int64_t t_7 = (int64_t)t_6;
S_real_Float t_8 = v2.f2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 17112760332, t_7, v0->len);
((S_real_Float *)v0->p)[t_7] = t_8;
}
static inline uint8_t f__is_square_real_Float_(S_space2_Three__4a8d00ed v0, S_space2_Three__4a8d00ed v1, S_space2_Three__4a8d00ed v2, int32_t v3) {
S_real_Float v4;
S_real_Float v5;
S_space2_Three__4a8d00ed v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_real_Float t_2 = v0.f0;
S_real_Float t_3 = f_whole_real_n(t_2, INT64_C(1));
v4 = t_3;
S_real_Float t_4 = v0.f0;
S_real_Float t_5 = f_ratio_real_n(t_4, INT64_C(1), ((int64_t)v3));
v5 = t_5;
tn_arr * t_6 = tn_arr_new(3, sizeof(S_space2_Three__4a8d00ed), 17112760340);
((S_space2_Three__4a8d00ed *)t_6->p)[0] = v0;
((S_space2_Three__4a8d00ed *)t_6->p)[1] = v1;
((S_space2_Three__4a8d00ed *)t_6->p)[2] = v2;
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v6 = ((S_space2_Three__4a8d00ed *)t_7->p)[it_7];
S_real_Float t_9 = f_dot_real_Float__space(v6, v6);
S_real_Float t_10 = f___real_n_6(t_9, v4);
S_real_Float t_11 = f_size_real_Float__real(t_10);
uint8_t t_12 = f___real_n_9(v5, t_11);
if (t_12) {
uint8_t t_13 = 0;
tn_release(mark); tn_del_out(dr_1); return t_13;
}
}


S_real_Float t_14 = f_dot_real_Float__space(v0, v1);
S_real_Float t_15 = f_size_real_Float__real(t_14);
uint8_t t_16 = f___real_n_9(v5, t_15);
uint8_t t_17 = (!t_16);
if (t_17) {
S_real_Float t_18 = f_dot_real_Float__space(v1, v2);
S_real_Float t_19 = f_size_real_Float__real(t_18);
uint8_t t_20 = f___real_n_9(v5, t_19);
t_17 = (!t_20);
}
uint8_t t_21 = t_17;
if (t_21) {
S_real_Float t_22 = f_dot_real_Float__space(v0, v2);
S_real_Float t_23 = f_size_real_Float__real(t_22);
uint8_t t_24 = f___real_n_9(v5, t_23);
t_21 = (!t_24);
}
uint8_t t_25 = t_21;
tn_release(mark); tn_del_out(dr_1); return t_25;
}
static inline S_real_Fix f_long_of_real_Fix__cube_sphere(S_space2_Three__d9eed77c v0) {
S_real_Fix t_1 = f_dot_real_Fix__space(v0, v0);
S_real_Fix t_2 = f_root_real(t_1);
return t_2;
}
static inline S_real_Float f_long_of_real_Float__cube_sphere(S_space2_Three__4a8d00ed v0) {
S_real_Float t_1 = f_dot_real_Float__space(v0, v0);
S_real_Float t_2 = f_root_real_n(t_1);
return t_2;
}
static void f__put_real_Float__cave_walk(tn_arr * v0, int32_t v1, S_space2_Three__4a8d00ed v2) {
int64_t t_1 = (int64_t)v1;
S_real_Float t_2 = v2.f0;
int64_t t_3 = f_steps_real_n(t_2);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314823, t_1, v0->len);
((int64_t *)v0->p)[t_1] = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 17146314824, 0, 0);
int64_t t_5 = (int64_t)t_4;
S_real_Float t_6 = v2.f1;
int64_t t_7 = f_steps_real_n(t_6);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314824, t_5, v0->len);
((int64_t *)v0->p)[t_5] = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_8), 0)) tn_panic(217, 17146314825, 0, 0);
int64_t t_9 = (int64_t)t_8;
S_real_Float t_10 = v2.f2;
int64_t t_11 = f_steps_real_n(t_10);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314825, t_9, v0->len);
((int64_t *)v0->p)[t_9] = t_11;
}
static void f__put_real_Fix__cave_walk(tn_arr * v0, int32_t v1, S_space2_Three__d9eed77c v2) {
int64_t t_1 = (int64_t)v1;
S_real_Fix t_2 = v2.f0;
int64_t t_3 = f_steps_real(t_2);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314823, t_1, v0->len);
((int64_t *)v0->p)[t_1] = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 17146314824, 0, 0);
int64_t t_5 = (int64_t)t_4;
S_real_Fix t_6 = v2.f1;
int64_t t_7 = f_steps_real(t_6);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314824, t_5, v0->len);
((int64_t *)v0->p)[t_5] = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_8), 0)) tn_panic(217, 17146314825, 0, 0);
int64_t t_9 = (int64_t)t_8;
S_real_Fix t_10 = v2.f2;
int64_t t_11 = f_steps_real(t_10);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 17146314825, t_9, v0->len);
((int64_t *)v0->p)[t_9] = t_11;
}
static inline S_space2_Three__d9eed77c f__flat_real_Fix__cube_sphere(S_space2_Three__d9eed77c v0, S_cube_sphere__Point v1) {
S_space2_Three__d9eed77c v2;
S_real_Fix t_1 = v0.f0;
int32_t t_2 = v1.f0;
S_real_Fix t_3 = f_whole_real(t_1, ((int64_t)t_2));
S_real_Fix t_4 = v0.f0;
int32_t t_5 = v1.f1;
S_real_Fix t_6 = f_whole_real(t_4, ((int64_t)t_5));
S_real_Fix t_7 = v0.f0;
int32_t t_8 = v1.f2;
S_real_Fix t_9 = f_whole_real(t_7, ((int64_t)t_8));
v2 = ((S_space2_Three__d9eed77c){ .f0 = t_3, .f1 = t_6, .f2 = t_9 });
S_real_Fix t_10 = f_dot_real_Fix__space(v0, v2);
S_space2_Three__d9eed77c t_11 = f_scaled_real_Fix__space(v0, t_10);
S_space2_Three__d9eed77c t_12 = f_gap_real_Fix__space(v2, t_11);
S_space2_Three__d9eed77c t_13 = f_unit_real_Fix__cube_sphere(t_12);
return t_13;
}
static inline S_space2_Three__4a8d00ed f__flat_real_Float__cube_sphere(S_space2_Three__4a8d00ed v0, S_cube_sphere__Point v1) {
S_space2_Three__4a8d00ed v2;
S_real_Float t_1 = v0.f0;
int32_t t_2 = v1.f0;
S_real_Float t_3 = f_whole_real_n(t_1, ((int64_t)t_2));
S_real_Float t_4 = v0.f0;
int32_t t_5 = v1.f1;
S_real_Float t_6 = f_whole_real_n(t_4, ((int64_t)t_5));
S_real_Float t_7 = v0.f0;
int32_t t_8 = v1.f2;
S_real_Float t_9 = f_whole_real_n(t_7, ((int64_t)t_8));
v2 = ((S_space2_Three__4a8d00ed){ .f0 = t_3, .f1 = t_6, .f2 = t_9 });
S_real_Float t_10 = f_dot_real_Float__space(v0, v2);
S_space2_Three__4a8d00ed t_11 = f_scaled_real_Float__space(v0, t_10);
S_space2_Three__4a8d00ed t_12 = f_gap_real_Float__space(v2, t_11);
S_space2_Three__4a8d00ed t_13 = f_unit_real_Float__cube_sphere(t_12);
return t_13;
}
static inline int64_t f_pieces_lambda(void * v0, int64_t v1) {
#if __SIZEOF_POINTER__ == 8
S_cave_index_Probe * t_1 = *(S_cave_index_Probe * *)((char *)v0 + 8);
int64_t t_2 = *(int64_t *)((char *)v0 + 16);
int64_t t_3 = *(int64_t *)((char *)v0 + 24);
#else
S_cave_index_Probe * t_1 = *(S_cave_index_Probe * *)((char *)v0 + 24);
int64_t t_2 = *(int64_t *)((char *)v0 + 8);
int64_t t_3 = *(int64_t *)((char *)v0 + 16);
#endif
int64_t t_4 = f_at_cave_index(t_1, t_2, v1, t_3);
return t_4;
}
static inline S_cave_field_CavePoint f_find_lambda_cave_plan(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17095983174, t_2, t_1->len);
S_cave_field_CavePoint t_3 = ((S_cave_plan_CaveSlot *)t_1->p)[t_2].f0;
return t_3;
}
static inline S_cave_field_CavePoint f__has_lambda(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17095983199, t_2, t_1->len);
S_cave_field_CavePoint t_3 = ((S_cave_field_CavePoint *)t_1->p)[t_2];
return t_3;
}
static inline S_cave_field_CavePoint f_keep_lambda(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17095983282, t_2, t_1->len);
S_cave_field_CavePoint t_3 = ((S_cave_field_CavePoint *)t_1->p)[t_2];
return t_3;
}
static inline S_cave_field_CavePoint f_find_dirty_lambda(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17095983400, t_2, t_1->len);
S_cave_field_CavePoint t_3 = ((S_cave_plan_CaveDirty *)t_1->p)[t_2].f0;
return t_3;
}
static inline S_cave_field_CavePoint f_change_lambda(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17095983433, t_2, t_1->len);
S_cave_field_CavePoint t_3 = ((S_cave_plan_CaveGroup *)t_1->p)[t_2].f0;
return t_3;
}
static inline S_cave_field_CavePoint f_sent_lambda(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17095983461, t_2, t_1->len);
S_cave_field_CavePoint t_3 = ((S_cave_plan_CaveGroup *)t_1->p)[t_2].f0;
return t_3;
}
static inline S_cave_field_CavePoint f_find_shown_lambda(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17095983511, t_2, t_1->len);
S_cave_field_CavePoint t_3 = ((S_cave_plan_CaveShown *)t_1->p)[t_2].f0;
return t_3;
}
static inline S_cave_field_CavePoint f_repairs_lambda(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17095983564, t_2, t_1->len);
S_cave_field_CavePoint t_3 = ((S_cave_plan_CaveRepair *)t_1->p)[t_2].f0;
return t_3;
}
static inline S_cave_field_CavePoint f_may_show_lambda(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 17095983582, t_2, t_1->len);
S_cave_field_CavePoint t_3 = ((S_cave_plan_CaveRepair *)t_1->p)[t_2].f0;
return t_3;
}
typedef struct Fix { int64_t raw; } Fix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fix) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Fix) == 8);
FL_STATIC_ASSERT(offsetof(Fix, raw) == 0);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct CaveForm { uint64_t seed; int64_t bottom; int64_t top; int32_t cell; int32_t tunnel; int32_t chamber; int32_t tunnels; int32_t chambers; } CaveForm; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CaveForm) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveForm) == 8);
FL_STATIC_ASSERT(offsetof(CaveForm, seed) == 0);
FL_STATIC_ASSERT(offsetof(CaveForm, bottom) == 8);
FL_STATIC_ASSERT(offsetof(CaveForm, top) == 16);
FL_STATIC_ASSERT(offsetof(CaveForm, cell) == 24);
FL_STATIC_ASSERT(offsetof(CaveForm, tunnel) == 28);
FL_STATIC_ASSERT(offsetof(CaveForm, chamber) == 32);
FL_STATIC_ASSERT(offsetof(CaveForm, tunnels) == 36);
FL_STATIC_ASSERT(offsetof(CaveForm, chambers) == 40);
typedef struct CaveWalker { int32_t way; int32_t radius; int32_t high; int32_t step; int32_t probe; int32_t apart; uint32_t areas; } CaveWalker; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveWalker) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveWalker) == 4);
FL_STATIC_ASSERT(offsetof(CaveWalker, way) == 0);
FL_STATIC_ASSERT(offsetof(CaveWalker, radius) == 4);
FL_STATIC_ASSERT(offsetof(CaveWalker, high) == 8);
FL_STATIC_ASSERT(offsetof(CaveWalker, step) == 12);
FL_STATIC_ASSERT(offsetof(CaveWalker, probe) == 16);
FL_STATIC_ASSERT(offsetof(CaveWalker, apart) == 20);
FL_STATIC_ASSERT(offsetof(CaveWalker, areas) == 24);
typedef struct CaveScene { CaveForm form; CaveWalker body; int32_t known; bool is_float; } CaveScene; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveScene) == 88);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveScene) == 8);
FL_STATIC_ASSERT(offsetof(CaveScene, form) == 0);
FL_STATIC_ASSERT(offsetof(CaveScene, body) == 48);
FL_STATIC_ASSERT(offsetof(CaveScene, known) == 76);
FL_STATIC_ASSERT(offsetof(CaveScene, is_float) == 80);
typedef struct CaveShaft { uint64_t id; int64_t x; int64_t z; int64_t top; int64_t floor; int32_t radius; } CaveShaft; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CaveShaft) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveShaft) == 8);
FL_STATIC_ASSERT(offsetof(CaveShaft, id) == 0);
FL_STATIC_ASSERT(offsetof(CaveShaft, x) == 8);
FL_STATIC_ASSERT(offsetof(CaveShaft, z) == 16);
FL_STATIC_ASSERT(offsetof(CaveShaft, top) == 24);
FL_STATIC_ASSERT(offsetof(CaveShaft, floor) == 32);
FL_STATIC_ASSERT(offsetof(CaveShaft, radius) == 40);
typedef struct CaveBall { uint64_t id; int64_t x; int64_t y; int64_t z; int32_t radius; bool fill; } CaveBall; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CaveBall) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveBall) == 8);
FL_STATIC_ASSERT(offsetof(CaveBall, id) == 0);
FL_STATIC_ASSERT(offsetof(CaveBall, x) == 8);
FL_STATIC_ASSERT(offsetof(CaveBall, y) == 16);
FL_STATIC_ASSERT(offsetof(CaveBall, z) == 24);
FL_STATIC_ASSERT(offsetof(CaveBall, radius) == 32);
FL_STATIC_ASSERT(offsetof(CaveBall, fill) == 36);
typedef struct CavePoint { int64_t x; int64_t y; int64_t z; } CavePoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CavePoint) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(CavePoint) == 8);
FL_STATIC_ASSERT(offsetof(CavePoint, x) == 0);
FL_STATIC_ASSERT(offsetof(CavePoint, y) == 8);
FL_STATIC_ASSERT(offsetof(CavePoint, z) == 16);
typedef struct CaveCells { int64_t x; int64_t y; int64_t z; int32_t wide; int32_t high; int32_t deep; int32_t size; } CaveCells; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveCells) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveCells) == 8);
FL_STATIC_ASSERT(offsetof(CaveCells, x) == 0);
FL_STATIC_ASSERT(offsetof(CaveCells, y) == 8);
FL_STATIC_ASSERT(offsetof(CaveCells, z) == 16);
FL_STATIC_ASSERT(offsetof(CaveCells, wide) == 24);
FL_STATIC_ASSERT(offsetof(CaveCells, high) == 28);
FL_STATIC_ASSERT(offsetof(CaveCells, deep) == 32);
FL_STATIC_ASSERT(offsetof(CaveCells, size) == 36);
typedef struct CaveFar { int32_t first; int32_t second; int32_t third; int32_t fourth; int32_t most; int32_t slack; } CaveFar; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveFar) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveFar) == 4);
FL_STATIC_ASSERT(offsetof(CaveFar, first) == 0);
FL_STATIC_ASSERT(offsetof(CaveFar, second) == 4);
FL_STATIC_ASSERT(offsetof(CaveFar, third) == 8);
FL_STATIC_ASSERT(offsetof(CaveFar, fourth) == 12);
FL_STATIC_ASSERT(offsetof(CaveFar, most) == 16);
FL_STATIC_ASSERT(offsetof(CaveFar, slack) == 20);
typedef struct CaveSlot { CavePoint key; uint64_t order; uint64_t revision; int32_t detail; int32_t state; int32_t held; } CaveSlot; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveSlot) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveSlot) == 8);
FL_STATIC_ASSERT(offsetof(CaveSlot, key) == 0);
FL_STATIC_ASSERT(offsetof(CaveSlot, order) == 24);
FL_STATIC_ASSERT(offsetof(CaveSlot, revision) == 32);
FL_STATIC_ASSERT(offsetof(CaveSlot, detail) == 40);
FL_STATIC_ASSERT(offsetof(CaveSlot, state) == 44);
FL_STATIC_ASSERT(offsetof(CaveSlot, held) == 48);
typedef struct CaveStream { int32_t wide; int32_t high; int32_t most; int32_t builds; int32_t retires; } CaveStream; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveStream) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveStream) == 4);
FL_STATIC_ASSERT(offsetof(CaveStream, wide) == 0);
FL_STATIC_ASSERT(offsetof(CaveStream, high) == 4);
FL_STATIC_ASSERT(offsetof(CaveStream, most) == 8);
FL_STATIC_ASSERT(offsetof(CaveStream, builds) == 12);
FL_STATIC_ASSERT(offsetof(CaveStream, retires) == 16);
typedef struct CaveBox { CavePoint low; CavePoint high; } CaveBox; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveBox) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveBox) == 8);
FL_STATIC_ASSERT(offsetof(CaveBox, low) == 0);
FL_STATIC_ASSERT(offsetof(CaveBox, high) == 24);
typedef struct CaveDirty { CavePoint key; uint64_t revision; uint64_t order; } CaveDirty; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveDirty) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveDirty) == 8);
FL_STATIC_ASSERT(offsetof(CaveDirty, key) == 0);
FL_STATIC_ASSERT(offsetof(CaveDirty, revision) == 24);
FL_STATIC_ASSERT(offsetof(CaveDirty, order) == 32);
typedef struct CaveGroup { CavePoint key; uint64_t order; uint64_t shown; int32_t state; } CaveGroup; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveGroup) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveGroup) == 8);
FL_STATIC_ASSERT(offsetof(CaveGroup, key) == 0);
FL_STATIC_ASSERT(offsetof(CaveGroup, order) == 24);
FL_STATIC_ASSERT(offsetof(CaveGroup, shown) == 32);
FL_STATIC_ASSERT(offsetof(CaveGroup, state) == 40);
typedef struct CaveLent { uint32_t first; uint32_t count; uint64_t token; } CaveLent; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveLent) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveLent) == 8);
FL_STATIC_ASSERT(offsetof(CaveLent, first) == 0);
FL_STATIC_ASSERT(offsetof(CaveLent, count) == 4);
FL_STATIC_ASSERT(offsetof(CaveLent, token) == 8);
typedef struct CaveShown { CavePoint key; uint64_t revision; uint64_t shown; int32_t cells; int32_t size; } CaveShown; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveShown) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveShown) == 8);
FL_STATIC_ASSERT(offsetof(CaveShown, key) == 0);
FL_STATIC_ASSERT(offsetof(CaveShown, revision) == 24);
FL_STATIC_ASSERT(offsetof(CaveShown, shown) == 32);
FL_STATIC_ASSERT(offsetof(CaveShown, cells) == 40);
FL_STATIC_ASSERT(offsetof(CaveShown, size) == 44);
typedef struct CaveFace { CavePoint low; int32_t axis; int32_t how; uint64_t one; uint64_t two; int32_t cells; int32_t size; } CaveFace; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveFace) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveFace) == 8);
FL_STATIC_ASSERT(offsetof(CaveFace, low) == 0);
FL_STATIC_ASSERT(offsetof(CaveFace, axis) == 24);
FL_STATIC_ASSERT(offsetof(CaveFace, how) == 28);
FL_STATIC_ASSERT(offsetof(CaveFace, one) == 32);
FL_STATIC_ASSERT(offsetof(CaveFace, two) == 40);
FL_STATIC_ASSERT(offsetof(CaveFace, cells) == 48);
FL_STATIC_ASSERT(offsetof(CaveFace, size) == 52);
typedef struct CaveRepair { CavePoint key; int32_t cells; int32_t size; uint64_t revision; uint64_t order; } CaveRepair; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveRepair) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveRepair) == 8);
FL_STATIC_ASSERT(offsetof(CaveRepair, key) == 0);
FL_STATIC_ASSERT(offsetof(CaveRepair, cells) == 24);
FL_STATIC_ASSERT(offsetof(CaveRepair, size) == 28);
FL_STATIC_ASSERT(offsetof(CaveRepair, revision) == 32);
FL_STATIC_ASSERT(offsetof(CaveRepair, order) == 40);
typedef struct CaveEdit { int32_t kind; CaveBall ball; } CaveEdit; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveEdit) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveEdit) == 8);
FL_STATIC_ASSERT(offsetof(CaveEdit, kind) == 0);
FL_STATIC_ASSERT(offsetof(CaveEdit, ball) == 8);
typedef struct CaveWish { uint64_t id; double far; int32_t blocks; bool is_held; } CaveWish; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveWish) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveWish) == 8);
FL_STATIC_ASSERT(offsetof(CaveWish, id) == 0);
FL_STATIC_ASSERT(offsetof(CaveWish, far) == 8);
FL_STATIC_ASSERT(offsetof(CaveWish, blocks) == 16);
FL_STATIC_ASSERT(offsetof(CaveWish, is_held) == 20);
typedef struct CaveLeaf { int32_t face; int32_t x; int32_t z; int32_t size; int32_t level; } CaveLeaf; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveLeaf) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveLeaf) == 4);
FL_STATIC_ASSERT(offsetof(CaveLeaf, face) == 0);
FL_STATIC_ASSERT(offsetof(CaveLeaf, x) == 4);
FL_STATIC_ASSERT(offsetof(CaveLeaf, z) == 8);
FL_STATIC_ASSERT(offsetof(CaveLeaf, size) == 12);
FL_STATIC_ASSERT(offsetof(CaveLeaf, level) == 16);
typedef struct CaveLoad { uint64_t frame; uint64_t bytes; uint32_t count; uint64_t too_large; uint64_t waiting; uint64_t too_many; } CaveLoad; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveLoad) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveLoad) == 8);
FL_STATIC_ASSERT(offsetof(CaveLoad, frame) == 0);
FL_STATIC_ASSERT(offsetof(CaveLoad, bytes) == 8);
FL_STATIC_ASSERT(offsetof(CaveLoad, count) == 16);
FL_STATIC_ASSERT(offsetof(CaveLoad, too_large) == 24);
FL_STATIC_ASSERT(offsetof(CaveLoad, waiting) == 32);
FL_STATIC_ASSERT(offsetof(CaveLoad, too_many) == 40);
typedef struct CaveLoadLimits { uint64_t bytes; uint32_t count; uint32_t waiting; uint64_t all_bytes; uint32_t scenes; } CaveLoadLimits; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveLoadLimits) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveLoadLimits) == 8);
FL_STATIC_ASSERT(offsetof(CaveLoadLimits, bytes) == 0);
FL_STATIC_ASSERT(offsetof(CaveLoadLimits, count) == 8);
FL_STATIC_ASSERT(offsetof(CaveLoadLimits, waiting) == 12);
FL_STATIC_ASSERT(offsetof(CaveLoadLimits, all_bytes) == 16);
FL_STATIC_ASSERT(offsetof(CaveLoadLimits, scenes) == 24);
typedef struct CavePace { uint64_t wait; uint64_t epoch; uint64_t last; uint64_t again; uint64_t all; uint64_t done; uint64_t failed; } CavePace; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CavePace) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(CavePace) == 8);
FL_STATIC_ASSERT(offsetof(CavePace, wait) == 0);
FL_STATIC_ASSERT(offsetof(CavePace, epoch) == 8);
FL_STATIC_ASSERT(offsetof(CavePace, last) == 16);
FL_STATIC_ASSERT(offsetof(CavePace, again) == 24);
FL_STATIC_ASSERT(offsetof(CavePace, all) == 32);
FL_STATIC_ASSERT(offsetof(CavePace, done) == 40);
FL_STATIC_ASSERT(offsetof(CavePace, failed) == 48);
typedef struct CaveDrawn { CavePoint key; uint64_t order; uint64_t revision; uint64_t shown; uint8_t way; bool has_plain; bool has_paged; bool is_paged; bool goes; } CaveDrawn; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(CaveDrawn) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveDrawn) == 8);
FL_STATIC_ASSERT(offsetof(CaveDrawn, key) == 0);
FL_STATIC_ASSERT(offsetof(CaveDrawn, order) == 24);
FL_STATIC_ASSERT(offsetof(CaveDrawn, revision) == 32);
FL_STATIC_ASSERT(offsetof(CaveDrawn, shown) == 40);
FL_STATIC_ASSERT(offsetof(CaveDrawn, way) == 48);
FL_STATIC_ASSERT(offsetof(CaveDrawn, has_plain) == 49);
FL_STATIC_ASSERT(offsetof(CaveDrawn, has_paged) == 50);
FL_STATIC_ASSERT(offsetof(CaveDrawn, is_paged) == 51);
FL_STATIC_ASSERT(offsetof(CaveDrawn, goes) == 52);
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
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_bool
#define FL_TYPE_fl_arr_bool
typedef struct { bool *ptr; int64_t len; } fl_arr_bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_bool) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_fn_long__long
#define FL_TYPE_fl_fn_long__long
typedef struct { int64_t (*fn)(void *ctx, int64_t); void *ctx; } fl_fn_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_CaveShaft
#define FL_TYPE_fl_arr_CaveShaft
typedef struct { CaveShaft *ptr; int64_t len; } fl_arr_CaveShaft;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveShaft) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveBall
#define FL_TYPE_fl_arr_CaveBall
typedef struct { CaveBall *ptr; int64_t len; } fl_arr_CaveBall;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveBall) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_long_long_long_long_long_long__long
#define FL_TYPE_fl_fn_int_long_long_long_long_long_long__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t); void *ctx; } fl_fn_int_long_long_long_long_long_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_long_long_long_long_long_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_CavePoint
#define FL_TYPE_fl_arr_CavePoint
typedef struct { CavePoint *ptr; int64_t len; } fl_arr_CavePoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CavePoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveSlot
#define FL_TYPE_fl_arr_CaveSlot
typedef struct { CaveSlot *ptr; int64_t len; } fl_arr_CaveSlot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveSlot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveDirty
#define FL_TYPE_fl_arr_CaveDirty
typedef struct { CaveDirty *ptr; int64_t len; } fl_arr_CaveDirty;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveDirty) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveGroup
#define FL_TYPE_fl_arr_CaveGroup
typedef struct { CaveGroup *ptr; int64_t len; } fl_arr_CaveGroup;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveGroup) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveLent
#define FL_TYPE_fl_arr_CaveLent
typedef struct { CaveLent *ptr; int64_t len; } fl_arr_CaveLent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveLent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveShown
#define FL_TYPE_fl_arr_CaveShown
typedef struct { CaveShown *ptr; int64_t len; } fl_arr_CaveShown;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveShown) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveFace
#define FL_TYPE_fl_arr_CaveFace
typedef struct { CaveFace *ptr; int64_t len; } fl_arr_CaveFace;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveFace) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveRepair
#define FL_TYPE_fl_arr_CaveRepair
typedef struct { CaveRepair *ptr; int64_t len; } fl_arr_CaveRepair;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveRepair) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveEdit
#define FL_TYPE_fl_arr_CaveEdit
typedef struct { CaveEdit *ptr; int64_t len; } fl_arr_CaveEdit;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveEdit) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveWish
#define FL_TYPE_fl_arr_CaveWish
typedef struct { CaveWish *ptr; int64_t len; } fl_arr_CaveWish;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveWish) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveLeaf
#define FL_TYPE_fl_arr_CaveLeaf
typedef struct { CaveLeaf *ptr; int64_t len; } fl_arr_CaveLeaf;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveLeaf) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveLoad
#define FL_TYPE_fl_arr_CaveLoad
typedef struct { CaveLoad *ptr; int64_t len; } fl_arr_CaveLoad;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveLoad) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaveDrawn
#define FL_TYPE_fl_arr_CaveDrawn
typedef struct { CaveDrawn *ptr; int64_t len; } fl_arr_CaveDrawn;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveDrawn) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_long_long__f64
#define FL_TYPE_fl_fn_long_long__f64
typedef struct { double (*fn)(void *ctx, int64_t, int64_t); void *ctx; } fl_fn_long_long__f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long__f64) == FL_ALIGNOF(void *));
#endif
int64_t nemi_fdg_cave_walk(CaveScene s, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, fl_arr_int index, fl_arr_long axes, fl_fn_int_long_long_long_long_long_long__long ask, int32_t what, CavePoint a, CavePoint b);
bool nemi_fdg_cave_way(CaveScene s, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, fl_arr_int index, fl_arr_long axes, fl_fn_int_long_long_long_long_long_long__long ask, CavePoint start, CavePoint goal, fl_arr_long places, bool upright);
fl_arr_long nemi_fdg_cave_floors(CaveScene s, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, fl_arr_int index, fl_arr_long axes, fl_fn_int_long_long_long_long_long_long__long ask, int64_t x, int64_t z, int64_t low, int64_t high, int32_t step, int32_t most);
int32_t nemi_fdg_cave_steps(CaveScene s, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, fl_arr_int index, fl_arr_long axes, fl_fn_int_long_long_long_long_long_long__long ask, CaveCells g, int32_t i, fl_arr_int a8);
fl_arr_int nemi_fdg_cave_gates(CaveScene s, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, fl_arr_int index, fl_arr_long axes, fl_fn_int_long_long_long_long_long_long__long ask, CaveCells g, int32_t block);
CaveCells nemi_fdg_cave_between(CavePoint a, CavePoint b, int32_t size, int32_t margin, int32_t most);
bool nemi_fdg_cave_far(CaveFar f);
int32_t nemi_fdg_cave_detail(CaveFar f, int64_t far, int64_t now);
fl_arr_int nemi_fdg_cave_details(fl_arr_CavePoint keys, fl_arr_bool exact, CavePoint eye, fl_arr_int now);
fl_arr_CaveSlot nemi_fdg_cave_stream(fl_arr_CaveSlot list, CaveStream f, CavePoint eye, uint64_t revision, int32_t coarse, fl_arr_u64 count, fl_arr_int counts);
fl_arr_CaveSlot nemi_fdg_cave_keep(fl_arr_CaveSlot list, CaveStream f, CavePoint eye, uint64_t revision, int32_t coarse, CaveFar far, bool by_distance, fl_arr_CavePoint demand, fl_arr_int fine, fl_arr_u64 count, fl_arr_int counts);
void nemi_fdg_cave_renew(fl_arr_CaveSlot list, uint64_t revision, int32_t coarse, fl_arr_u64 count);
fl_arr_CaveSlot nemi_fdg_cave_hold(fl_arr_CaveSlot list, CavePoint key, uint64_t revision, int32_t coarse, fl_arr_u64 count);
void nemi_fdg_cave_let_go(fl_arr_CaveSlot list, CavePoint key);
int32_t nemi_fdg_cave_answer(fl_arr_CaveSlot list, CaveSlot o, int32_t what, fl_arr_u64 count);
void nemi_fdg_cave_counted(fl_arr_CaveSlot list, fl_arr_int a1);
CaveBox nemi_fdg_cave_around(CaveBall b, int32_t halo);
fl_arr_CavePoint nemi_fdg_cave_touched(CaveBox b, int64_t span, int32_t most);
fl_arr_CaveDirty nemi_fdg_cave_mark(fl_arr_CaveDirty list, CaveBox b, int64_t span, uint64_t revision, int32_t most, fl_arr_u64 count);
CaveBox nemi_fdg_cave_both(CaveBox a, CaveBox b);
int32_t nemi_fdg_cave_marked(fl_arr_CaveDirty list, CaveDirty d);
bool nemi_fdg_cave_box_cells(CaveBox b, CaveCells g, int32_t halo, int32_t by, fl_arr_int a4);
fl_arr_CaveGroup nemi_fdg_cave_change(fl_arr_CaveGroup list, CavePoint key, fl_arr_u64 count);
fl_arr_int nemi_fdg_cave_send(fl_arr_CaveGroup list, int32_t most);
int32_t nemi_fdg_cave_sent(fl_arr_CaveGroup list, CavePoint key, uint64_t order, bool done, bool is_empty);
int32_t nemi_fdg_cave_old_groups(fl_arr_CaveGroup list);
int64_t nemi_fdg_cave_room(fl_arr_CaveLent lent, int64_t first, int64_t count, int64_t want);
fl_arr_int nemi_fdg_cave_pairs(fl_arr_CaveShown list);
fl_arr_CaveFace nemi_fdg_cave_faces(fl_arr_CaveShown list, fl_arr_int pairs, fl_arr_int fits);
fl_arr_CaveRepair nemi_fdg_cave_repairs(fl_arr_CaveShown list, fl_arr_CaveFace faces, fl_arr_CaveRepair now, fl_arr_u64 count, fl_arr_int counts);
fl_arr_CaveRepair nemi_fdg_cave_oldest(fl_arr_CaveRepair now, int32_t most);
fl_arr_CaveFace nemi_fdg_cave_without(fl_arr_CaveFace faces, CavePoint key);
bool nemi_fdg_cave_may_show(fl_arr_CaveShown list, fl_arr_CaveFace faces, fl_arr_CaveRepair now, CavePoint key, uint64_t shown);
int32_t nemi_fdg_cave_check(fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, bool sorted, uint64_t above);
void nemi_fdg_cave_settle(fl_arr_CaveShaft shafts, fl_arr_CaveBall balls);
bool nemi_fdg_cave_in_chart(fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, int64_t half);
fl_arr_CaveBall nemi_fdg_cave_edit(fl_arr_CaveBall balls, fl_arr_CaveEdit edits, int32_t halo, fl_arr_u64 next, fl_arr_long bounds);
CaveEdit nemi_fdg_cave_read(fl_arr_long a, fl_arr_u64 revision);
fl_arr_long nemi_fdg_cave_pieces(CaveForm f, fl_arr_CaveShaft shafts, int64_t x, int64_t z, int64_t low, int64_t high, int32_t step, int32_t tall, int32_t most, int64_t ground, bool is_own, fl_fn_long__long own);
bool nemi_fdg_cave_chart_axes(int32_t face, fl_arr_Fix place, fl_arr_Fix a2);
bool nemi_fdg_cave_chart_axes_float(int32_t face, fl_arr_Float place, fl_arr_Float a2);
bool nemi_fdg_cave_moving_axes(fl_arr_Fix pull, fl_arr_Fix east, fl_arr_Fix south, fl_arr_Fix a3);
bool nemi_fdg_cave_moving_axes_float(fl_arr_Float pull, fl_arr_Float east, fl_arr_Float south, fl_arr_Float a3);
bool nemi_fdg_cave_may_touch(fl_arr_Fix a, fl_arr_Fix b, int32_t one, int32_t two);
bool nemi_fdg_cave_may_touch_float(fl_arr_Float a, fl_arr_Float b, int32_t one, int32_t two);
void nemi_fdg_cave_nearest(fl_arr_Fix axes, fl_arr_Fix places, int32_t half, fl_arr_Fix a3);
void nemi_fdg_cave_nearest_float(fl_arr_Float axes, fl_arr_Float places, int32_t half, fl_arr_Float a3);
int64_t nemi_fdg_cave_cell_size(int32_t half, int32_t cells);
fl_arr_CavePoint nemi_fdg_cave_inner(int32_t half, int32_t cells, int32_t size, int32_t most, fl_arr_int state);
fl_arr_int nemi_fdg_cave_chosen(fl_arr_CaveWish list, int32_t charts, int32_t blocks);
bool nemi_fdg_cave_is_leaf(CaveLeaf a);
int32_t nemi_fdg_cave_over(fl_arr_CaveLeaf list, CaveLeaf one);
int64_t nemi_fdg_cave_cost(int64_t base, int64_t more, int64_t most, int64_t grip);
bool nemi_fdg_cave_has_place(fl_arr_CaveLoad l, CaveLoadLimits m, uint64_t bytes, uint64_t scenes, uint64_t more);
bool nemi_fdg_cave_may_bring(fl_arr_CaveLoad l, CaveLoadLimits m, uint64_t frame, uint64_t bytes, uint64_t waiting, bool is_empty);
bool nemi_fdg_cave_may_try(CavePace p, uint64_t epoch, uint64_t frame);
CavePace nemi_fdg_cave_after(CavePace p, uint64_t frame, bool is_good);
CaveDrawn nemi_fdg_cave_begun(CaveDrawn d, uint64_t order, uint64_t revision, uint64_t shown);
bool nemi_fdg_cave_happened(fl_arr_CaveDrawn list, int32_t what, bool yes);
int64_t nemi_fdg_cave_begins(fl_arr_u32 counts, fl_arr_u32 a1);
fl_arr_u32 nemi_fdg_cave_edge_table(fl_arr_u32 masks, fl_arr_u32 table);
int64_t nemi_fdg_cave_between_cm(fl_arr_int edges, fl_arr_int corners);
fl_arr_f64 nemi_fdg_cave_shaft_wall(CaveShaft s, int32_t sides, int32_t rings, fl_fn_long_long__f64 ground, fl_arr_int faces);
fl_arr_f32 nemi_fdg_cave_ground(fl_arr_f64 tris, double ox, double oz, float scale);
static inline S_cave_field_CaveForm fl_in_CaveForm(CaveForm v) { S_cave_field_CaveForm r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveForm) == sizeof(S_cave_field_CaveForm));
static inline S_caves_CaveScene fl_in_CaveScene(CaveScene v) { S_caves_CaveScene r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveScene) == sizeof(S_caves_CaveScene));
static inline S_cave_field_CaveShaft fl_in_CaveShaft(CaveShaft v) { S_cave_field_CaveShaft r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveShaft) == sizeof(S_cave_field_CaveShaft));
static inline S_cave_field_CaveBall fl_in_CaveBall(CaveBall v) { S_cave_field_CaveBall r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveBall) == sizeof(S_cave_field_CaveBall));
static inline S_cave_field_CavePoint fl_in_CavePoint(CavePoint v) { S_cave_field_CavePoint r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CavePoint) == sizeof(S_cave_field_CavePoint));
static inline CaveCells fl_out_CaveCells(S_cave_walk_CaveCells v) { CaveCells r; memcpy(&r, &v, sizeof r); return r; }
static inline S_cave_walk_CaveCells fl_in_CaveCells(CaveCells v) { S_cave_walk_CaveCells r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveCells) == sizeof(S_cave_walk_CaveCells));
static inline S_cave_plan_CaveFar fl_in_CaveFar(CaveFar v) { S_cave_plan_CaveFar r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveFar) == sizeof(S_cave_plan_CaveFar));
static inline S_cave_plan_CaveSlot fl_in_CaveSlot(CaveSlot v) { S_cave_plan_CaveSlot r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveSlot) == sizeof(S_cave_plan_CaveSlot));
static inline S_cave_plan_CaveStream fl_in_CaveStream(CaveStream v) { S_cave_plan_CaveStream r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveStream) == sizeof(S_cave_plan_CaveStream));
static inline CaveBox fl_out_CaveBox(S_cave_plan_CaveBox v) { CaveBox r; memcpy(&r, &v, sizeof r); return r; }
static inline S_cave_plan_CaveBox fl_in_CaveBox(CaveBox v) { S_cave_plan_CaveBox r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveBox) == sizeof(S_cave_plan_CaveBox));
static inline S_cave_plan_CaveDirty fl_in_CaveDirty(CaveDirty v) { S_cave_plan_CaveDirty r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveDirty) == sizeof(S_cave_plan_CaveDirty));
static inline CaveEdit fl_out_CaveEdit(S_cave_plan_CaveEdit v) { CaveEdit r; memcpy(&r, &v, sizeof r); return r; }
static inline S_cave_planet_CaveLeaf fl_in_CaveLeaf(CaveLeaf v) { S_cave_planet_CaveLeaf r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveLeaf) == sizeof(S_cave_planet_CaveLeaf));
static inline S_cave_show_CaveLoadLimits fl_in_CaveLoadLimits(CaveLoadLimits v) { S_cave_show_CaveLoadLimits r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveLoadLimits) == sizeof(S_cave_show_CaveLoadLimits));
static inline CavePace fl_out_CavePace(S_cave_show_CavePace v) { CavePace r; memcpy(&r, &v, sizeof r); return r; }
static inline S_cave_show_CavePace fl_in_CavePace(CavePace v) { S_cave_show_CavePace r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CavePace) == sizeof(S_cave_show_CavePace));
static inline CaveDrawn fl_out_CaveDrawn(S_cave_show_CaveDrawn v) { CaveDrawn r; memcpy(&r, &v, sizeof r); return r; }
static inline S_cave_show_CaveDrawn fl_in_CaveDrawn(CaveDrawn v) { S_cave_show_CaveDrawn r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(CaveDrawn) == sizeof(S_cave_show_CaveDrawn));
static int64_t fl_tramp_64a0e887(void *self, int64_t b0) {
	int64_t r = ((int64_t (*)(void *, int64_t))((void **)self)[1])(((void **)self)[2], (int64_t)(b0));
	return (int64_t)(r);
}
static int64_t fl_tramp_36d8b5bf(void *self, int32_t b0, int64_t b1, int64_t b2, int64_t b3, int64_t b4, int64_t b5, int64_t b6) {
	int64_t r = ((int64_t (*)(void *, int32_t, int64_t, int64_t, int64_t, int64_t, int64_t, int64_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int64_t)(b1), (int64_t)(b2), (int64_t)(b3), (int64_t)(b4), (int64_t)(b5), (int64_t)(b6));
	return (int64_t)(r);
}
static double fl_tramp_de338ff0(void *self, int64_t b0, int64_t b1) {
	double r = ((double (*)(void *, int64_t, int64_t))((void **)self)[1])(((void **)self)[2], (int64_t)(b0), (int64_t)(b1));
	return (double)(r);
}
__attribute__((visibility("default"))) int64_t nemi_fdg_cave_walk(CaveScene fl_a0, fl_arr_CaveShaft fl_a1, fl_arr_CaveBall fl_a2, fl_arr_int fl_a3, fl_arr_long fl_a4, fl_fn_int_long_long_long_long_long_long__long fl_a5, int32_t fl_a6, CavePoint fl_a7, CavePoint fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_caves_CaveScene q0 = fl_in_CaveScene(fl_a0);
		void * q5 = tn_lib_closure((void *)fl_tramp_36d8b5bf, (void *)(fl_a5).fn, (fl_a5).ctx);
		int32_t q6 = (int32_t)(fl_a6);
		S_cave_field_CavePoint q7 = fl_in_CavePoint(fl_a7);
		S_cave_field_CavePoint q8 = fl_in_CavePoint(fl_a8);
		int room = tn_lib_room(4);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_field_CaveShaft));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_cave_field_CaveBall));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		int64_t x = f_walk_caves(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_way(CaveScene fl_a0, fl_arr_CaveShaft fl_a1, fl_arr_CaveBall fl_a2, fl_arr_int fl_a3, fl_arr_long fl_a4, fl_fn_int_long_long_long_long_long_long__long fl_a5, CavePoint fl_a6, CavePoint fl_a7, fl_arr_long fl_a8, bool fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_caves_CaveScene q0 = fl_in_CaveScene(fl_a0);
		void * q5 = tn_lib_closure((void *)fl_tramp_36d8b5bf, (void *)(fl_a5).fn, (fl_a5).ctx);
		S_cave_field_CavePoint q6 = fl_in_CavePoint(fl_a6);
		S_cave_field_CavePoint q7 = fl_in_CavePoint(fl_a7);
		uint8_t q9 = (uint8_t)((fl_a9) != 0);
		int room = tn_lib_room(5);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_field_CaveShaft));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_cave_field_CaveBall));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(int64_t));
		uint8_t x = f_way_caves(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_long nemi_fdg_cave_floors(CaveScene fl_a0, fl_arr_CaveShaft fl_a1, fl_arr_CaveBall fl_a2, fl_arr_int fl_a3, fl_arr_long fl_a4, fl_fn_int_long_long_long_long_long_long__long fl_a5, int64_t fl_a6, int64_t fl_a7, int64_t fl_a8, int64_t fl_a9, int32_t fl_a10, int32_t fl_a11) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_caves_CaveScene q0 = fl_in_CaveScene(fl_a0);
		void * q5 = tn_lib_closure((void *)fl_tramp_36d8b5bf, (void *)(fl_a5).fn, (fl_a5).ctx);
		int64_t q6 = (int64_t)(fl_a6);
		int64_t q7 = (int64_t)(fl_a7);
		int64_t q8 = (int64_t)(fl_a8);
		int64_t q9 = (int64_t)(fl_a9);
		int32_t q10 = (int32_t)(fl_a10);
		int32_t q11 = (int32_t)(fl_a11);
		int room = tn_lib_room(4);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_field_CaveShaft));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_cave_field_CaveBall));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * x = f_floors_caves(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11);
		tn_lib_ok();
		fl_arr_long r = (fl_arr_long){ (int64_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_long r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_cave_steps(CaveScene fl_a0, fl_arr_CaveShaft fl_a1, fl_arr_CaveBall fl_a2, fl_arr_int fl_a3, fl_arr_long fl_a4, fl_fn_int_long_long_long_long_long_long__long fl_a5, CaveCells fl_a6, int32_t fl_a7, fl_arr_int fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_caves_CaveScene q0 = fl_in_CaveScene(fl_a0);
		void * q5 = tn_lib_closure((void *)fl_tramp_36d8b5bf, (void *)(fl_a5).fn, (fl_a5).ctx);
		S_cave_walk_CaveCells q6 = fl_in_CaveCells(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int room = tn_lib_room(5);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_field_CaveShaft));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_cave_field_CaveBall));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(int32_t));
		int32_t x = f_steps_caves(q0, q1, q2, q3, q4, q5, q6, q7, q8);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_cave_gates(CaveScene fl_a0, fl_arr_CaveShaft fl_a1, fl_arr_CaveBall fl_a2, fl_arr_int fl_a3, fl_arr_long fl_a4, fl_fn_int_long_long_long_long_long_long__long fl_a5, CaveCells fl_a6, int32_t fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_caves_CaveScene q0 = fl_in_CaveScene(fl_a0);
		void * q5 = tn_lib_closure((void *)fl_tramp_36d8b5bf, (void *)(fl_a5).fn, (fl_a5).ctx);
		S_cave_walk_CaveCells q6 = fl_in_CaveCells(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int room = tn_lib_room(4);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_field_CaveShaft));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_cave_field_CaveBall));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * x = f_gates_caves(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) CaveCells nemi_fdg_cave_between(CavePoint fl_a0, CavePoint fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_cave_walk_CaveCells x = f_between_caves(fl_in_CavePoint(fl_a0), fl_in_CavePoint(fl_a1), (int32_t)(fl_a2), (int32_t)(fl_a3), (int32_t)(fl_a4));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_CaveCells(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		CaveCells none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CavePoint q0 = fl_in_CavePoint(fl_a0);
		S_cave_field_CavePoint q1 = fl_in_CavePoint(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		S_cave_walk_CaveCells x = f_between_caves(q0, q1, q2, q3, q4);
		tn_lib_ok();
		CaveCells r = fl_out_CaveCells(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	CaveCells r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_cave_far(CaveFar fl_a0) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_far_is_sound(fl_in_CaveFar(fl_a0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) int32_t nemi_fdg_cave_detail(CaveFar fl_a0, int64_t fl_a1, int64_t fl_a2) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_detail_caves(fl_in_CaveFar(fl_a0), (int64_t)(fl_a1), (int64_t)(fl_a2));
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
		S_cave_plan_CaveFar q0 = fl_in_CaveFar(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		int32_t x = f_detail_caves(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_cave_details(fl_arr_CavePoint fl_a0, fl_arr_bool fl_a1, CavePoint fl_a2, fl_arr_int fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CavePoint q2 = fl_in_CavePoint(fl_a2);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_field_CavePoint));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(bool));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * x = f_details_caves(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) fl_arr_CaveSlot nemi_fdg_cave_stream(fl_arr_CaveSlot fl_a0, CaveStream fl_a1, CavePoint fl_a2, uint64_t fl_a3, int32_t fl_a4, fl_arr_u64 fl_a5, fl_arr_int fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_plan_CaveStream q1 = fl_in_CaveStream(fl_a1);
		S_cave_field_CavePoint q2 = fl_in_CavePoint(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveSlot));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint64_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_arr * x = f_stream_caves(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_CaveSlot r = (fl_arr_CaveSlot){ (CaveSlot *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveSlot r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_CaveSlot nemi_fdg_cave_keep(fl_arr_CaveSlot fl_a0, CaveStream fl_a1, CavePoint fl_a2, uint64_t fl_a3, int32_t fl_a4, CaveFar fl_a5, bool fl_a6, fl_arr_CavePoint fl_a7, fl_arr_int fl_a8, fl_arr_u64 fl_a9, fl_arr_int fl_a10) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_plan_CaveStream q1 = fl_in_CaveStream(fl_a1);
		S_cave_field_CavePoint q2 = fl_in_CavePoint(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		S_cave_plan_CaveFar q5 = fl_in_CaveFar(fl_a5);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveSlot));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_cave_field_CavePoint));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(int32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(uint64_t));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(int32_t));
		tn_arr * x = f_keep_caves(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
		tn_lib_ok();
		fl_arr_CaveSlot r = (fl_arr_CaveSlot){ (CaveSlot *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveSlot r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_cave_renew(fl_arr_CaveSlot fl_a0, uint64_t fl_a1, int32_t fl_a2, fl_arr_u64 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q1 = (uint64_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveSlot));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint64_t));
		f_renew_caves(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_CaveSlot nemi_fdg_cave_hold(fl_arr_CaveSlot fl_a0, CavePoint fl_a1, uint64_t fl_a2, int32_t fl_a3, fl_arr_u64 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CavePoint q1 = fl_in_CavePoint(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveSlot));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint64_t));
		tn_arr * x = f_hold_caves(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_CaveSlot r = (fl_arr_CaveSlot){ (CaveSlot *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveSlot r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_cave_let_go(fl_arr_CaveSlot fl_a0, CavePoint fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CavePoint q1 = fl_in_CavePoint(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveSlot));
		f_let_go_caves(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_cave_answer(fl_arr_CaveSlot fl_a0, CaveSlot fl_a1, int32_t fl_a2, fl_arr_u64 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_plan_CaveSlot q1 = fl_in_CaveSlot(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveSlot));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint64_t));
		int32_t x = f_answer_caves(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) void nemi_fdg_cave_counted(fl_arr_CaveSlot fl_a0, fl_arr_int fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_counted_caves(&s0, &s1);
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
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveSlot));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		f_counted_caves(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) CaveBox nemi_fdg_cave_around(CaveBall fl_a0, int32_t fl_a1) {
	{
		tn_lib_ok(); // a short call
		S_cave_plan_CaveBox x = f_box_around(fl_in_CaveBall(fl_a0), (int32_t)(fl_a1));
		return fl_out_CaveBox(x);
	}
}
__attribute__((visibility("default"))) fl_arr_CavePoint nemi_fdg_cave_touched(CaveBox fl_a0, int64_t fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_plan_CaveBox q0 = fl_in_CaveBox(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_arr * x = f_touched_caves(q0, q1, q2);
		tn_lib_ok();
		fl_arr_CavePoint r = (fl_arr_CavePoint){ (CavePoint *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CavePoint r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_CaveDirty nemi_fdg_cave_mark(fl_arr_CaveDirty fl_a0, CaveBox fl_a1, int64_t fl_a2, uint64_t fl_a3, int32_t fl_a4, fl_arr_u64 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_plan_CaveBox q1 = fl_in_CaveBox(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveDirty));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint64_t));
		tn_arr * x = f_mark_caves(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		fl_arr_CaveDirty r = (fl_arr_CaveDirty){ (CaveDirty *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveDirty r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) CaveBox nemi_fdg_cave_both(CaveBox fl_a0, CaveBox fl_a1) {
	{
		tn_lib_ok(); // a short call
		S_cave_plan_CaveBox x = f_both_caves(fl_in_CaveBox(fl_a0), fl_in_CaveBox(fl_a1));
		return fl_out_CaveBox(x);
	}
}
__attribute__((visibility("default"))) int32_t nemi_fdg_cave_marked(fl_arr_CaveDirty fl_a0, CaveDirty fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_plan_CaveDirty q1 = fl_in_CaveDirty(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveDirty));
		int32_t x = f_marked(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_box_cells(CaveBox fl_a0, CaveCells fl_a1, int32_t fl_a2, int32_t fl_a3, fl_arr_int fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a4.ptr, fl_a4.len))) {
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_box_cells(fl_in_CaveBox(fl_a0), fl_in_CaveCells(fl_a1), (int32_t)(fl_a2), (int32_t)(fl_a3), &s4);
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
		S_cave_plan_CaveBox q0 = fl_in_CaveBox(fl_a0);
		S_cave_walk_CaveCells q1 = fl_in_CaveCells(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		uint8_t x = f_box_cells(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) fl_arr_CaveGroup nemi_fdg_cave_change(fl_arr_CaveGroup fl_a0, CavePoint fl_a1, fl_arr_u64 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CavePoint q1 = fl_in_CavePoint(fl_a1);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveGroup));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint64_t));
		tn_arr * x = f_change_caves(q0, q1, q2);
		tn_lib_ok();
		fl_arr_CaveGroup r = (fl_arr_CaveGroup){ (CaveGroup *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveGroup r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_cave_send(fl_arr_CaveGroup fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveGroup));
		tn_arr * x = f_send_caves(q0, q1);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_cave_sent(fl_arr_CaveGroup fl_a0, CavePoint fl_a1, uint64_t fl_a2, bool fl_a3, bool fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CavePoint q1 = fl_in_CavePoint(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveGroup));
		int32_t x = f_sent_caves(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_cave_old_groups(fl_arr_CaveGroup fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_old_groups_caves(&s0);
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
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveGroup));
		int32_t x = f_old_groups_caves(q0);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_cave_room(fl_arr_CaveLent fl_a0, int64_t fl_a1, int64_t fl_a2, int64_t fl_a3) {
	if (TN_LIKELY(tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_ok(); // a short call
		int64_t x = f_room_caves(&s0, (int64_t)(fl_a1), (int64_t)(fl_a2), (int64_t)(fl_a3));
		return (int64_t)(x);
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveLent));
		int64_t x = f_room_caves(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_cave_pairs(fl_arr_CaveShown fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveShown));
		tn_arr * x = f_pairs_caves(q0);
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
__attribute__((visibility("default"))) fl_arr_CaveFace nemi_fdg_cave_faces(fl_arr_CaveShown fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveShown));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * x = f_faces_caves(q0, q1, q2);
		tn_lib_ok();
		fl_arr_CaveFace r = (fl_arr_CaveFace){ (CaveFace *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveFace r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_CaveRepair nemi_fdg_cave_repairs(fl_arr_CaveShown fl_a0, fl_arr_CaveFace fl_a1, fl_arr_CaveRepair fl_a2, fl_arr_u64 fl_a3, fl_arr_int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveShown));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_plan_CaveFace));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_cave_plan_CaveRepair));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * x = f_repairs_caves(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_CaveRepair r = (fl_arr_CaveRepair){ (CaveRepair *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveRepair r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_CaveRepair nemi_fdg_cave_oldest(fl_arr_CaveRepair fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveRepair));
		tn_arr * x = f_oldest_caves(q0, q1);
		tn_lib_ok();
		fl_arr_CaveRepair r = (fl_arr_CaveRepair){ (CaveRepair *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveRepair r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_CaveFace nemi_fdg_cave_without(fl_arr_CaveFace fl_a0, CavePoint fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CavePoint q1 = fl_in_CavePoint(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveFace));
		tn_arr * x = f_without_caves(q0, q1);
		tn_lib_ok();
		fl_arr_CaveFace r = (fl_arr_CaveFace){ (CaveFace *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveFace r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_cave_may_show(fl_arr_CaveShown fl_a0, fl_arr_CaveFace fl_a1, fl_arr_CaveRepair fl_a2, CavePoint fl_a3, uint64_t fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CavePoint q3 = fl_in_CavePoint(fl_a3);
		uint64_t q4 = (uint64_t)(fl_a4);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_plan_CaveShown));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_plan_CaveFace));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_cave_plan_CaveRepair));
		uint8_t x = f_may_show_caves(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_cave_check(fl_arr_CaveShaft fl_a0, fl_arr_CaveBall fl_a1, bool fl_a2, uint64_t fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_check_caves(&s0, &s1, (uint8_t)((fl_a2) != 0), (uint64_t)(fl_a3));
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
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		uint64_t q3 = (uint64_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_field_CaveShaft));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_field_CaveBall));
		int32_t x = f_check_caves(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) void nemi_fdg_cave_settle(fl_arr_CaveShaft fl_a0, fl_arr_CaveBall fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_field_CaveShaft));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_field_CaveBall));
		f_settle_caves(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_cave_in_chart(fl_arr_CaveShaft fl_a0, fl_arr_CaveBall fl_a1, int64_t fl_a2) {
	if (TN_LIKELY(tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_ok(); // a short call
		uint8_t x = f_is_in_chart_caves(&s0, &s1, (int64_t)(fl_a2));
		return ((x) != 0);
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_field_CaveShaft));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_field_CaveBall));
		uint8_t x = f_is_in_chart_caves(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_arr_CaveBall nemi_fdg_cave_edit(fl_arr_CaveBall fl_a0, fl_arr_CaveEdit fl_a1, int32_t fl_a2, fl_arr_u64 fl_a3, fl_arr_long fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_cave_field_CaveBall));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_cave_plan_CaveEdit));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * x = f_edit_caves(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_CaveBall r = (fl_arr_CaveBall){ (CaveBall *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CaveBall r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) CaveEdit nemi_fdg_cave_read(fl_arr_long fl_a0, fl_arr_u64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint64_t));
		S_cave_plan_CaveEdit x = f_read_caves(q0, q1);
		tn_lib_ok();
		CaveEdit r = fl_out_CaveEdit(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	CaveEdit r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_long nemi_fdg_cave_pieces(CaveForm fl_a0, fl_arr_CaveShaft fl_a1, int64_t fl_a2, int64_t fl_a3, int64_t fl_a4, int64_t fl_a5, int32_t fl_a6, int32_t fl_a7, int32_t fl_a8, int64_t fl_a9, bool fl_a10, fl_fn_long__long fl_a11) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CaveForm q0 = fl_in_CaveForm(fl_a0);
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		int64_t q5 = (int64_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int32_t q8 = (int32_t)(fl_a8);
		int64_t q9 = (int64_t)(fl_a9);
		uint8_t q10 = (uint8_t)((fl_a10) != 0);
		void * q11 = tn_lib_closure((void *)fl_tramp_64a0e887, (void *)(fl_a11).fn, (fl_a11).ctx);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_cave_field_CaveShaft));
		tn_arr * x = f_pieces_caves(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11);
		tn_lib_ok();
		fl_arr_long r = (fl_arr_long){ (int64_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_long r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_cave_chart_axes(int32_t fl_a0, fl_arr_Fix fl_a1, fl_arr_Fix fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Fix));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Fix));
		uint8_t x = f_chart_axes(q0, q1, q2);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_chart_axes_float(int32_t fl_a0, fl_arr_Float fl_a1, fl_arr_Float fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Float));
		uint8_t x = f_chart_axes_float(q0, q1, q2);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_moving_axes(fl_arr_Fix fl_a0, fl_arr_Fix fl_a1, fl_arr_Fix fl_a2, fl_arr_Fix fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Fix));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Fix));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Fix));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_real_Fix));
		uint8_t x = f_moving_axes(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_moving_axes_float(fl_arr_Float fl_a0, fl_arr_Float fl_a1, fl_arr_Float fl_a2, fl_arr_Float fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_real_Float));
		uint8_t x = f_moving_axes_float(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_may_touch(fl_arr_Fix fl_a0, fl_arr_Fix fl_a1, int32_t fl_a2, int32_t fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_may_touch(&s0, &s1, (int32_t)(fl_a2), (int32_t)(fl_a3));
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
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Fix));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Fix));
		uint8_t x = f_may_touch(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_may_touch_float(fl_arr_Float fl_a0, fl_arr_Float fl_a1, int32_t fl_a2, int32_t fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_may_touch_float(&s0, &s1, (int32_t)(fl_a2), (int32_t)(fl_a3));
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
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Float));
		uint8_t x = f_may_touch_float(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) void nemi_fdg_cave_nearest(fl_arr_Fix fl_a0, fl_arr_Fix fl_a1, int32_t fl_a2, fl_arr_Fix fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Fix));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Fix));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_real_Fix));
		f_nearest_caves(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_cave_nearest_float(fl_arr_Float fl_a0, fl_arr_Float fl_a1, int32_t fl_a2, fl_arr_Float fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_real_Float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_real_Float));
		f_nearest_float(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int64_t nemi_fdg_cave_cell_size(int32_t fl_a0, int32_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int64_t x = f_cell_size_caves((int32_t)(fl_a0), (int32_t)(fl_a1));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (int64_t)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		int64_t none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int64_t x = f_cell_size_caves(q0, q1);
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
__attribute__((visibility("default"))) fl_arr_CavePoint nemi_fdg_cave_inner(int32_t fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3, fl_arr_int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * x = f_inner_blocks_caves(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_CavePoint r = (fl_arr_CavePoint){ (CavePoint *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_CavePoint r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_cave_chosen(fl_arr_CaveWish fl_a0, int32_t fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_planet_CaveWish));
		tn_arr * x = f_chosen_caves(q0, q1, q2);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_is_leaf(CaveLeaf fl_a0) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_is_leaf_caves(fl_in_CaveLeaf(fl_a0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) int32_t nemi_fdg_cave_over(fl_arr_CaveLeaf fl_a0, CaveLeaf fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_leaf_over(&s0, fl_in_CaveLeaf(fl_a1));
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
		S_cave_planet_CaveLeaf q1 = fl_in_CaveLeaf(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_planet_CaveLeaf));
		int32_t x = f_leaf_over(q0, q1);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_cave_cost(int64_t fl_a0, int64_t fl_a1, int64_t fl_a2, int64_t fl_a3) {
	{
		tn_lib_ok(); // a short call
		int64_t x = f_place_cost_caves((int64_t)(fl_a0), (int64_t)(fl_a1), (int64_t)(fl_a2), (int64_t)(fl_a3));
		return (int64_t)(x);
	}
}
__attribute__((visibility("default"))) bool nemi_fdg_cave_has_place(fl_arr_CaveLoad fl_a0, CaveLoadLimits fl_a1, uint64_t fl_a2, uint64_t fl_a3, uint64_t fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_show_CaveLoadLimits q1 = fl_in_CaveLoadLimits(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		uint64_t q4 = (uint64_t)(fl_a4);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_show_CaveLoad));
		uint8_t x = f_has_place_caves(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_may_bring(fl_arr_CaveLoad fl_a0, CaveLoadLimits fl_a1, uint64_t fl_a2, uint64_t fl_a3, uint64_t fl_a4, bool fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_show_CaveLoadLimits q1 = fl_in_CaveLoadLimits(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		uint64_t q4 = (uint64_t)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_show_CaveLoad));
		uint8_t x = f_may_bring_caves(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_cave_may_try(CavePace fl_a0, uint64_t fl_a1, uint64_t fl_a2) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_may_try_caves(fl_in_CavePace(fl_a0), (uint64_t)(fl_a1), (uint64_t)(fl_a2));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) CavePace nemi_fdg_cave_after(CavePace fl_a0, uint64_t fl_a1, bool fl_a2) {
	{
		tn_lib_ok(); // a short call
		S_cave_show_CavePace x = f_after_try(fl_in_CavePace(fl_a0), (uint64_t)(fl_a1), (uint8_t)((fl_a2) != 0));
		return fl_out_CavePace(x);
	}
}
__attribute__((visibility("default"))) CaveDrawn nemi_fdg_cave_begun(CaveDrawn fl_a0, uint64_t fl_a1, uint64_t fl_a2, uint64_t fl_a3) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_cave_show_CaveDrawn x = f_begun_caves(fl_in_CaveDrawn(fl_a0), (uint64_t)(fl_a1), (uint64_t)(fl_a2), (uint64_t)(fl_a3));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_CaveDrawn(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		CaveDrawn none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_show_CaveDrawn q0 = fl_in_CaveDrawn(fl_a0);
		uint64_t q1 = (uint64_t)(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		S_cave_show_CaveDrawn x = f_begun_caves(q0, q1, q2, q3);
		tn_lib_ok();
		CaveDrawn r = fl_out_CaveDrawn(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	CaveDrawn r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_cave_happened(fl_arr_CaveDrawn fl_a0, int32_t fl_a1, bool fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_cave_show_CaveDrawn));
		uint8_t x = f_happened_caves(q0, q1, q2);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_cave_begins(fl_arr_u32 fl_a0, fl_arr_u32 fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int64_t x = f_begins_caves(&s0, &s1);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (int64_t)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		int64_t none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		int64_t x = f_begins_caves(q0, q1);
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
__attribute__((visibility("default"))) fl_arr_u32 nemi_fdg_cave_edge_table(fl_arr_u32 fl_a0, fl_arr_u32 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * x = f_edges_caves(q0, q1);
		tn_lib_ok();
		fl_arr_u32 r = (fl_arr_u32){ (uint32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_u32 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_fdg_cave_between_cm(fl_arr_int fl_a0, fl_arr_int fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		int64_t x = f_between_cm(q0, q1);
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
__attribute__((visibility("default"))) fl_arr_f64 nemi_fdg_cave_shaft_wall(CaveShaft fl_a0, int32_t fl_a1, int32_t fl_a2, fl_fn_long_long__f64 fl_a3, fl_arr_int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_cave_field_CaveShaft q0 = fl_in_CaveShaft(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp_de338ff0, (void *)(fl_a3).fn, (fl_a3).ctx);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * x = f_shaft_wall(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_f64 r = (fl_arr_f64){ (double *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_f64 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_f32 nemi_fdg_cave_ground(fl_arr_f64 fl_a0, double fl_a1, double fl_a2, float fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q1 = (double)(fl_a1);
		double q2 = (double)(fl_a2);
		float q3 = (float)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(double));
		tn_arr * x = f_drawn_ground(q0, q1, q2, q3);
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
