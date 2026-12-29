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
typedef struct S_ui_reader_Element S_ui_reader_Element;
typedef struct S_ui_reader_Reader S_ui_reader_Reader;
typedef struct S_ui_fit_Tight S_ui_fit_Tight;
typedef struct S_0globals S_0globals;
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
struct S_ui_reader_Element { tn_str * f0; tn_str * f1; tn_str * f2; tn_str * f3; int32_t f4; uint8_t f5; uint8_t f6; uint8_t f7; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_reader_Element) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Element, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Element, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Element, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Element, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Element, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Element, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Element, f6) == 37, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Element, f7) == 38, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Element, f8) == 39, "layout");
struct S_ui_reader_Reader { int64_t f5; int64_t f6; int64_t f7; tn_arr * f8; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; int32_t f9; int32_t f10; int32_t f15; uint8_t f0; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; };
_Static_assert((sizeof(struct S_ui_reader_Reader) + 7) / 8 == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f5) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f6) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f7) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f8) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f11) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f12) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f13) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f14) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f9) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f10) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f15) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f0) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f1) == 77, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f2) == 78, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f3) == 79, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_reader_Reader, f4) == 80, "layout");
#else
struct S_ui_reader_Reader { int64_t f5; int64_t f6; int64_t f7; tn_arr * f8; int32_t f9; int32_t f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; int32_t f15; uint8_t f0; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; };
#endif
struct S_ui_fit_Tight { tn_str * f0; tn_str * f1; tn_str * f2; float f3; float f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_fit_Tight) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_fit_Tight, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_fit_Tight, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_fit_Tight, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_fit_Tight, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_fit_Tight, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_fit_Tight, f5) == 32, "layout");
struct S_0globals { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; tn_map * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f52; S_city_CityTold f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; tn_arr * f88; S_replica_layout_ReplicaValue f89; S_replica_server_ReplicaThing f90; S_replica_host_ReplicaMore f91; S_replica_server_ReplicaTrack f92; S_replica_host_ReplicaPeerCounts f93; S_replica_server_ReplicaPick f95; S_replica_server_ReplicaEvent f97; S_replica_layout_ReplicaValue f98; tn_arr * f99; tn_arr * f100; tn_arr * f101; S_sound_mixer_MixField f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; tn_arr * f140; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; tn_arr * f153; double f157; double f158; double f159; double f160; double f161; tn_str * f163; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_arr * f170; tn_str * f171; double f172; tn_arr * f173; tn_arr * f174; tn_arr * f175; int64_t f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; tn_arr * f185; tn_arr * f188; S_trees_Spot f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f201; S_real_Float f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_arr * f209; tn_map * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_map * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_arr * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; int64_t f247; tn_u128 f249 TN_WIDE_MEMBER; tn_u128 f250 TN_WIDE_MEMBER; tn_arr * f251; tn_arr * f252; tn_arr * f253; tn_arr * f254; tn_arr * f255; tn_arr * f256; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_map * f266; tn_map * f267; tn_map * f268; tn_map * f269; tn_arr * f270; tn_arr * f271; S_replica_server_ReplicaSpot f94; S_replica_server_ReplicaRank f96; S_sound_space_SoundGrid f102; int32_t f141; int32_t f154; int32_t f155; int32_t f156; int32_t f162; int32_t f164; int32_t f186; int32_t f187; int32_t f248; float f272; };
_Static_assert((sizeof(struct S_0globals) + 7) / 8 == 320, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f53) == 424, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f89) == 728, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f90) == 760, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f91) == 808, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f92) == 848, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f93) == 904, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f95) == 952, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f97) == 992, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f98) == 1008, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f99) == 1040, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f100) == 1048, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f101) == 1056, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f103) == 1064, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f140) == 1432, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f153) == 1528, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f157) == 1536, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f158) == 1544, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f159) == 1552, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f160) == 1560, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f161) == 1568, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f163) == 1576, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f185) == 1744, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f188) == 1752, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f189) == 1760, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f249) == 2248, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f250) == 2264, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f251) == 2280, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f252) == 2288, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f253) == 2296, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f254) == 2304, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f255) == 2312, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f256) == 2320, "layout");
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
_Static_assert(__builtin_offsetof(struct S_0globals, f94) == 2448, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f96) == 2480, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f102) == 2492, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f141) == 2520, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f154) == 2524, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f155) == 2528, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f156) == 2532, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f162) == 2536, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f164) == 2540, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f186) == 2544, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f187) == 2548, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f248) == 2552, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f272) == 2556, "layout");
#else
struct S_0globals { S_city_CityTold f53; S_replica_layout_ReplicaValue f89; S_replica_server_ReplicaThing f90; S_replica_host_ReplicaMore f91; S_replica_server_ReplicaTrack f92; S_replica_host_ReplicaPeerCounts f93; S_replica_server_ReplicaPick f95; S_replica_server_ReplicaEvent f97; S_replica_layout_ReplicaValue f98; S_sound_mixer_MixField f103; double f157; double f158; double f159; double f160; double f161; double f172; int64_t f176; S_trees_Spot f189; S_real_Float f202; int64_t f247; tn_u128 f249 TN_WIDE_MEMBER; tn_u128 f250 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; tn_map * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f52; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; tn_arr * f88; S_replica_server_ReplicaSpot f94; S_replica_server_ReplicaRank f96; tn_arr * f99; tn_arr * f100; tn_arr * f101; S_sound_space_SoundGrid f102; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; tn_arr * f140; int32_t f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; tn_arr * f153; int32_t f154; int32_t f155; int32_t f156; int32_t f162; tn_str * f163; int32_t f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_arr * f170; tn_str * f171; tn_arr * f173; tn_arr * f174; tn_arr * f175; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; tn_arr * f185; int32_t f186; int32_t f187; tn_arr * f188; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f201; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_arr * f209; tn_map * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_map * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_arr * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; int32_t f248; tn_arr * f251; tn_arr * f252; tn_arr * f253; tn_arr * f254; tn_arr * f255; tn_arr * f256; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_map * f266; tn_map * f267; tn_map * f268; tn_map * f269; tn_arr * f270; tn_arr * f271; float f272; };
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_fdg_c_offset fdg_c_offset
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static void * f_reader_of(void * v0);
static void f_tight(void * v0, void * v1);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static void * f_inside_floats(tn_arr * v0, int64_t v1);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline uint8_t f__russian_in(tn_str * v0);
static tn_str * f_role_word(tn_str * v0, tn_str * v1);
static tn_str * f_describe_ui_reader(S_ui_reader_Element * v0, tn_str * v1);
static tn_str * f_collapse(tn_str * v0);
static inline uint8_t f_is_hidden(void * v0, int64_t v1);
static void f__collect_ui_reader(void * v0, int64_t v1, tn_arr * v2);
static tn_str * f_text_of_ui_reader(void * v0, int64_t v1);
static tn_str * f_role_of_ui_reader(void * v0, int64_t v1);
static inline int32_t f__number_ui_reader(tn_str * v0);
static inline int64_t f__named_ui_reader(void * v0, int64_t v1, tn_str * v2);
static S_ui_reader_Element * f_element(void * v0, int64_t v1);
static S_ui_reader_Reader * f_reader_ui_reader(void);
static tn_str * f__language(S_ui_reader_Reader * v0);
static inline int64_t f__sum_ui_reader(tn_str * v0);
static void f__keep_ui_reader(S_ui_reader_Reader * v0, tn_str * v1);
static void f__read_out(S_ui_reader_Reader * v0, void * v1, tn_str * v2, uint8_t v3);
static inline int64_t f__focus_ui_reader(S_ui_reader_Reader * v0, void * v1);
static inline int64_t f__pointed_ui_reader(S_ui_reader_Reader * v0, void * v1);
static inline int64_t f__hover_ui_reader(S_ui_reader_Reader * v0, void * v1);
static tn_arr * f__live_in(void * v0, int32_t v1);
static inline int32_t f__live_count(void * v0);
static inline int64_t f__words_before(S_ui_reader_Reader * v0, int64_t v1);
static void f__live_ui_reader(S_ui_reader_Reader * v0, void * v1);
static void f__again_ui_reader(S_ui_reader_Reader * v0, void * v1, int64_t v2);
static void f__screen_ui_reader(void * v0);
static void f__forget_all_ui_reader(S_ui_reader_Reader * v0);
static void f__update_ui_reader(S_ui_reader_Reader * v0, void * v1);
static void f_call_ui_reader(S_ui_reader_Reader * v0, void * v1, uint8_t v2, int64_t v3);
static tn_str * f__described_ui_fit(void * v0, int64_t v1);
static tn_str * f__path_ui_fit(void * v0, int64_t v1);
static tn_str * f__words_ui_fit(void * v0, int64_t v1, tn_str * v2);
static tn_str * f_shortened(tn_str * v0);
static inline uint8_t f__sticks_out(tn_arr * v0, float v1, float v2, float v3, float v4, float v5, float v6, uint8_t v7, uint8_t v8);
static inline uint8_t f__is_cut(void * v0, int64_t v1, tn_arr * v2, float v3, float v4, tn_arr * v5);
static void f__check_ui_fit(void * v0, int64_t v1, int64_t v2, tn_arr * v3, tn_arr * v4);
static void f__boxes_ui_fit(void * v0, int64_t v1, int64_t v2, tn_arr * v3);
static tn_arr * f_tight_texts(void * v0);
static tn_str * f__name_ui_tree(void * v0, int32_t v1, int64_t v2, int64_t v3);
static tn_str * f__word_ui_tree(void * v0, int32_t v1, int64_t v2, tn_str * v3);
static inline int64_t f__tell_ui_tree(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_str * v4);
static inline int32_t f_documents_ui_tree(void * v0);
static inline int64_t f_document_ui_tree(void * v0, int32_t v1);
static inline int64_t f_focus_ui_tree(void * v0);
static inline int64_t f_hover(void * v0);
static inline int64_t f_parent_ui_tree(void * v0, int64_t v1);
static inline int32_t f_children_ui_tree(void * v0, int64_t v1);
static inline int64_t f_child_ui_tree(void * v0, int64_t v1, int32_t v2);
static inline int64_t f_owner_ui_tree(void * v0, int64_t v1);
static inline int64_t f_by_id(void * v0, int64_t v1, tn_str * v2);
static inline uint8_t f_is_text_ui_tree(void * v0, int64_t v1);
static inline uint8_t f_is_inline(void * v0, int64_t v1);
static tn_str * f_tag(void * v0, int64_t v1);
static tn_str * f_id_ui_tree(void * v0, int64_t v1);
static tn_str * f_classes(void * v0, int64_t v1);
static tn_str * f_source_ui_tree(void * v0, int64_t v1);
static tn_str * f_words_ui_tree(void * v0, int64_t v1);
static tn_str * f_attribute_ui_tree(void * v0, int64_t v1, tn_str * v2);
static inline uint8_t f_has_ui_tree(void * v0, int64_t v1, tn_str * v2);
static inline uint8_t f_is_shown_ui_tree(void * v0, int64_t v1, uint8_t v2);
static inline int32_t f_flows_ui_tree(void * v0, int64_t v1);
static inline uint8_t f_scrolls(int32_t v0);
static void f_places_ui_tree(void * v0, int64_t v1, tn_arr * v2);
static void f_screen_ui_tree(void * v0, tn_arr * v1);
static inline int32_t f_form_ui_tree(void * v0, int64_t v1);
static inline uint8_t f_is_off(void * v0, int64_t v1);
static tn_str * f_value_ui_tree(void * v0, int64_t v1);
static tn_str * f_amount_ui_tree(void * v0, int64_t v1);
static inline int64_t f_chosen_ui_tree(void * v0, int64_t v1);
static tn_arr * f_find_all(void * v0, int64_t v1, tn_str * v2);
static void f_say_ui_tree(void * v0, tn_str * v1, uint8_t v2);
static void f_reader_of_lambda(void * v0, uint8_t v1, int64_t v2);
struct c_mesh_reduce_921 { tn_str * * p_236; tn_str * *o_236; };
static void w_mesh_reduce_827(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_921 *c = c_;
tn_str * * p_236 = c->p_236; tn_str * *o_236 = c->o_236;
tn_str * v5;
int64_t k_236 = base + *acc;
for (int64_t i_236 = lo; i_236 < hi; i_236++) {
v5 = p_236[i_236];
static const struct { int32_t len; char d[1]; } s_237 = { 0, { 0 } };
o_236[k_236] = v5; k_236 += ((uint8_t)!tn_streq(v5, ((tn_str *)&s_237)));
}
*acc = k_236 - base;
}
struct c_mesh_reduce_922 { tn_str * * p_238; tn_str * *o_238; };
static void w_mesh_reduce_828(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_922 *c = c_;
tn_str * * p_238 = c->p_238; tn_str * *o_238 = c->o_238;
tn_str * v1;
int64_t k_238 = base + *acc;
for (int64_t i_238 = lo; i_238 < hi; i_238++) {
v1 = p_238[i_238];
static const struct { int32_t len; char d[1]; } s_239 = { 0, { 0 } };
o_238[k_238] = v1; k_238 += ((uint8_t)!tn_streq(v1, ((tn_str *)&s_239)));
}
*acc = k_238 - base;
}
struct c_mesh_reduce_936 { tn_str * * p_305; tn_str * *o_305; };
static void w_mesh_reduce_842(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_936 *c = c_;
tn_str * * p_305 = c->p_305; tn_str * *o_305 = c->o_305;
tn_str * v3;
int64_t k_305 = base + *acc;
for (int64_t i_305 = lo; i_305 < hi; i_305++) {
v3 = p_305[i_305];
static const struct { int32_t len; char d[1]; } s_306 = { 0, { 0 } };
o_305[k_305] = v3; k_305 += ((uint8_t)!tn_streq(v3, ((tn_str *)&s_306)));
}
*acc = k_305 - base;
}
struct c_mesh_reduce_937 { tn_str * * p_307; tn_str * *o_307; };
static void w_mesh_reduce_843(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_937 *c = c_;
tn_str * * p_307 = c->p_307; tn_str * *o_307 = c->o_307;
tn_str * v5;
for (int64_t i_307 = lo; i_307 < hi; i_307++) {
v5 = p_307[i_307];
static const struct { int32_t len; char d[2]; } s_308 = { 1, { 46,0 } };
tn_str * t_309 = tn_concat(((tn_str *)&s_308), v5);
o_307[i_307] = t_309;
}
}
struct c_mesh_reduce_938 { tn_str * * p_310; tn_str * *o_310; };
static void w_mesh_reduce_844(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_938 *c = c_;
tn_str * * p_310 = c->p_310; tn_str * *o_310 = c->o_310;
tn_str * v2;
int64_t k_310 = base + *acc;
for (int64_t i_310 = lo; i_310 < hi; i_310++) {
v2 = p_310[i_310];
static const struct { int32_t len; char d[1]; } s_311 = { 0, { 0 } };
o_310[k_310] = v2; k_310 += ((uint8_t)!tn_streq(v2, ((tn_str *)&s_311)));
}
*acc = k_310 - base;
}
static void * f_reader_of(void * v0) {
S_ui_reader_Reader * v1;
uint8_t v2;
int64_t v3;
S_ui_reader_Reader * t_1 = f_reader_ui_reader();
v1 = t_1;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(24);
#else
void * t_2 = tn_alloc(16);
#endif
*(void **)t_2 = (void *)f_reader_of_lambda;
*(S_ui_reader_Reader * *)((char *)t_2 + 8) = v1;
#if __SIZEOF_POINTER__ == 8
*(void * *)((char *)t_2 + 16) = v0;
#else
*(void * *)((char *)t_2 + 12) = v0;
#endif
return t_2;
}
static void f_tight(void * v0, void * v1) {
S_ui_fit_Tight * v2;
tn_arr * t_1 = f_tight_texts(v0);
tn_arr * t_2 = t_1;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { 
v2 = ((S_ui_fit_Tight * *)t_2->p)[it_2];
tn_str * t_3 = v2->f0;
tn_str * t_4 = v2->f1;
tn_str * t_5 = v2->f2;
float t_6 = v2->f3;
float t_7 = v2->f4;
uint8_t t_8 = v2->f5;
((void (*)(void *, tn_str *, tn_str *, tn_str *, float, float, uint8_t))*(void **)v1)(v1, t_3, t_4, t_5, t_6, t_7, t_8);
}


}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline void * f_inside_floats(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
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
static inline uint8_t f__russian_in(tn_str * v0) {
static const struct { int32_t len; char d[3]; } s_1 = { 2, { 114,117,0 } };
uint8_t t_2 = tn_starts(v0, ((tn_str *)&s_1));
return t_2;
}
static tn_str * f_role_word(tn_str * v0, tn_str * v1) {
int32_t v2;
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f216;
int32_t t_3 = (int32_t)tn_index_str(t_2, (int64_t)v0);
v2 = t_3;
if ((v2 < 0)) {
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
return ((tn_str *)&s_4);
}
tn_str * t_5;
uint8_t t_6 = f__russian_in(v1);
uint8_t t_7 = t_6;
switch (t_7) {
case INT64_C(1):
{
S_0globals * t_8 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_9 = t_8->f218;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 15921578003, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
t_5 = t_11;
break;
}
default: {
S_0globals * t_12 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_13 = t_12->f217;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 15921578003, t_14, t_13->len);
tn_str * t_15 = ((tn_str * *)t_13->p)[t_14];
t_5 = t_15;
break;
}
}
return t_5;
}
static tn_str * f_describe_ui_reader(S_ui_reader_Element * v0, tn_str * v1) {
uint8_t v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
uint8_t t_1 = f__russian_in(v1);
v2 = t_1;
tn_str * t_2;
tn_str * t_3 = v0->f0;
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 104,101,97,100,105,110,103,0 } };
uint8_t t_5 = ((uint8_t)tn_streq(t_3, ((tn_str *)&s_4)));
if (t_5) {
int32_t t_6 = v0->f4;
t_5 = (t_6 > 0);
}
uint8_t t_7 = t_5;
switch (t_7) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 32,0 } };
int32_t t_9 = v0->f4;
_Alignas(8) char b_10[72];
tn_str * t_11 = tn_str_int_at(b_10, t_9);
tn_str * t_12 = tn_concat(((tn_str *)&s_8), t_11);
t_2 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_2 = ((tn_str *)&s_13);
break;
}
}
v3 = t_2;
tn_str * t_14 = v0->f1;
tn_str * t_15 = v0->f0;
tn_str * t_16 = f_role_word(t_15, v1);
tn_str * t_17 = tn_concat(t_16, v3);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_18 = tn_arr_new(2, 8, 15921578009);
#else
tn_arr * t_18 = tn_arr_new(2, 4, 15921578009);
#endif
((tn_str * *)t_18->p)[0] = t_14;
((tn_str * *)t_18->p)[1] = t_17;
v4 = t_18;
uint8_t t_19 = v0->f5;
if (t_19) {
tn_str * t_20;
uint8_t t_21 = v0->f6;
uint8_t t_22 = t_21;
switch (t_22) {
case INT64_C(1):
{
tn_str * t_23;
uint8_t t_24 = v2;
switch (t_24) {
case INT64_C(1):
{
static const struct { int32_t len; char d[15]; } s_25 = { 14, { -48,-66,-47,-126,-48,-68,-48,-75,-47,-121,-48,-75,-48,-67,0 } };
t_23 = ((tn_str *)&s_25);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_26 = { 7, { 99,104,101,99,107,101,100,0 } };
t_23 = ((tn_str *)&s_26);
break;
}
}
t_20 = t_23;
break;
}
default: {
tn_str * t_27;
uint8_t t_28 = v2;
switch (t_28) {
case INT64_C(1):
{
static const struct { int32_t len; char d[20]; } s_29 = { 19, { -48,-67,-48,-75,32,-48,-66,-47,-126,-48,-68,-48,-75,-47,-121,-48,-75,-48,-67,0 } };
t_27 = ((tn_str *)&s_29);
break;
}
default: {
static const struct { int32_t len; char d[12]; } s_30 = { 11, { 110,111,116,32,99,104,101,99,107,101,100,0 } };
t_27 = ((tn_str *)&s_30);
break;
}
}
t_20 = t_27;
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_20;
}
uint8_t t_31 = v0->f8;
if (t_31) {
tn_str * t_32 = v0->f2;
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_32, ((tn_str *)&s_33)))) {
tn_str * t_34;
uint8_t t_35 = v2;
switch (t_35) {
case INT64_C(1):
{
static const struct { int32_t len; char d[26]; } s_36 = { 25, { -47,-127,-48,-70,-47,-128,-47,-117,-47,-126,-47,-117,-48,-71,32,-47,-126,-48,-75,-48,-70,-47,-127,-47,-126,0 } };
t_34 = ((tn_str *)&s_36);
break;
}
default: {
static const struct { int32_t len; char d[12]; } s_37 = { 11, { 104,105,100,100,101,110,32,116,101,120,116,0 } };
t_34 = ((tn_str *)&s_37);
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_34;
}
} else {
tn_str * t_38 = v0->f2;
tn_str * t_39 = v0->f1;
if (((uint8_t)!tn_streq(t_38, t_39))) {
tn_str * t_40 = v0->f2;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_40;
}
}
uint8_t t_41 = v0->f7;
if (t_41) {
tn_str * t_42;
uint8_t t_43 = v2;
switch (t_43) {
case INT64_C(1):
{
static const struct { int32_t len; char d[21]; } s_44 = { 20, { -48,-67,-48,-75,-48,-76,-48,-66,-47,-127,-47,-126,-47,-125,-48,-65,-48,-67,-48,-66,0 } };
t_42 = ((tn_str *)&s_44);
break;
}
default: {
static const struct { int32_t len; char d[12]; } s_45 = { 11, { 117,110,97,118,97,105,108,97,98,108,101,0 } };
t_42 = ((tn_str *)&s_45);
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_42;
}
tn_str * t_46 = v0->f3;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_46;
tn_arr *x_47 = v4;
int64_t n_47 = x_47->len;
tn_str * *p_47 = x_47->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_47 = tn_arr_new(n_47, 8, 15921578018);
#else
tn_arr *t_47 = tn_arr_new(n_47, 4, 15921578018);
#endif
tn_str * *o_47 = t_47->p;
struct c_mesh_reduce_921 c_mesh_reduce_921 = { p_47, o_47 };
if (tn_par(w_mesh_reduce_827, &c_mesh_reduce_921, sizeof c_mesh_reduce_921, n_47, 24, 0)) {
#if __SIZEOF_POINTER__ == 8
t_47->len = tn_par_pack(o_47, 8);
#else
t_47->len = tn_par_pack(o_47, 4);
#endif
} else {
int64_t k_47 = 0;
for (int64_t i_47 = 0; i_47 < n_47; i_47++) {
v5 = p_47[i_47];
static const struct { int32_t len; char d[1]; } s_48 = { 0, { 0 } };
o_47[k_47] = v5; k_47 += ((uint8_t)!tn_streq(v5, ((tn_str *)&s_48)));
}
t_47->len = k_47;
}
static const struct { int32_t len; char d[3]; } s_49 = { 2, { 44,32,0 } };
tn_str * t_50 = tn_join(t_47, ((tn_str *)&s_49));
return t_50;
}
static tn_str * f_collapse(tn_str * v0) {
tn_str * v1;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 10,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 32,0 } };
tn_str * t_3 = tn_replace(v0, ((tn_str *)&s_1), ((tn_str *)&s_2), 15921578022);
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 9,0 } };
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 32,0 } };
tn_str * t_6 = tn_replace(t_3, ((tn_str *)&s_4), ((tn_str *)&s_5), 15921578022);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 13,0 } };
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 32,0 } };
tn_str * t_9 = tn_replace(t_6, ((tn_str *)&s_7), ((tn_str *)&s_8), 15921578022);
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 32,0 } };
tn_arr * t_11 = tn_split(t_9, ((tn_str *)&s_10), 15921578022);
tn_arr *x_12 = t_11;
int64_t n_12 = x_12->len;
tn_str * *p_12 = x_12->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_12 = tn_arr_new(n_12, 8, 15921578022);
#else
tn_arr *t_12 = tn_arr_new(n_12, 4, 15921578022);
#endif
tn_str * *o_12 = t_12->p;
struct c_mesh_reduce_922 c_mesh_reduce_922 = { p_12, o_12 };
if (tn_par(w_mesh_reduce_828, &c_mesh_reduce_922, sizeof c_mesh_reduce_922, n_12, 24, 0)) {
#if __SIZEOF_POINTER__ == 8
t_12->len = tn_par_pack(o_12, 8);
#else
t_12->len = tn_par_pack(o_12, 4);
#endif
} else {
int64_t k_12 = 0;
for (int64_t i_12 = 0; i_12 < n_12; i_12++) {
v1 = p_12[i_12];
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
o_12[k_12] = v1; k_12 += ((uint8_t)!tn_streq(v1, ((tn_str *)&s_13)));
}
t_12->len = k_12;
}
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 32,0 } };
tn_str * t_15 = tn_join(t_12, ((tn_str *)&s_14));
return t_15;
}
static inline uint8_t f_is_hidden(void * v0, int64_t v1) {
int64_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v2 = v1;
char *m_2 = tn_mark();
int64_t dr_3 = tn_del_in();
for (;;) { tn_release(m_2); tn_del_round(dr_3);
if (!(v2 != INT64_C(0))) break;
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 97,114,105,97,45,104,105,100,100,101,110,0 } };
tn_str * t_5 = f_attribute_ui_tree(v0, v2, ((tn_str *)&s_4));
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 116,114,117,101,0 } };
if (((uint8_t)tn_streq(t_5, ((tn_str *)&s_6)))) {
uint8_t t_7 = 1;
tn_release(mark); tn_del_out(dr_1); return t_7;
}
int64_t t_8 = f_parent_ui_tree(v0, v2);
v2 = t_8;
}
tn_release(m_2); tn_del_round(dr_3);
 tn_del_out(dr_3);
uint8_t t_9 = 0;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
static __attribute__((always_inline)) inline void f__collect_ui_reader__6(void * v0, int64_t v1, tn_arr * v2) {
tn_str * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 97,114,105,97,45,104,105,100,100,101,110,0 } };
tn_str * t_2 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_1));
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,114,117,101,0 } };
if (((uint8_t)tn_streq(t_2, ((tn_str *)&s_3)))) {
return;
}
uint8_t t_4 = f_is_text_ui_tree(v0, v1);
if (t_4) {
tn_str * t_5 = f_words_ui_tree(v0, v1);
tn_str * t_6 = tn_keep_ks(t_5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_15;
return;
}
int32_t t_16 = f_children_ui_tree(v0, v1);
int32_t t_17 = t_16;
tn_side sv0; tn_side_enter(&sv0);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
{
for (v4 = 0; v4 < t_17; v4++) { tn_release(m_18); tn_del_round(dr_19);
int64_t t_20 = f_child_ui_tree(v0, v1, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_ui_reader(v0, t_20, v2);
}
tn_release(m_18); tn_del_round(dr_19);
}
tn_side_exit(&sv0); tn_del_out(dr_19);
}
static __attribute__((always_inline)) inline void f__collect_ui_reader__5(void * v0, int64_t v1, tn_arr * v2) {
tn_str * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 97,114,105,97,45,104,105,100,100,101,110,0 } };
tn_str * t_2 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_1));
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,114,117,101,0 } };
if (((uint8_t)tn_streq(t_2, ((tn_str *)&s_3)))) {
return;
}
uint8_t t_4 = f_is_text_ui_tree(v0, v1);
if (t_4) {
tn_str * t_5 = f_words_ui_tree(v0, v1);
tn_str * t_6 = tn_keep_ks(t_5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_15;
return;
}
int32_t t_16 = f_children_ui_tree(v0, v1);
int32_t t_17 = t_16;
tn_side sv0; tn_side_enter(&sv0);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
{
for (v4 = 0; v4 < t_17; v4++) { tn_release(m_18); tn_del_round(dr_19);
int64_t t_20 = f_child_ui_tree(v0, v1, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_ui_reader__6(v0, t_20, v2);
}
tn_release(m_18); tn_del_round(dr_19);
}
tn_side_exit(&sv0); tn_del_out(dr_19);
}
static __attribute__((always_inline)) inline void f__collect_ui_reader__4(void * v0, int64_t v1, tn_arr * v2) {
tn_str * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 97,114,105,97,45,104,105,100,100,101,110,0 } };
tn_str * t_2 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_1));
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,114,117,101,0 } };
if (((uint8_t)tn_streq(t_2, ((tn_str *)&s_3)))) {
return;
}
uint8_t t_4 = f_is_text_ui_tree(v0, v1);
if (t_4) {
tn_str * t_5 = f_words_ui_tree(v0, v1);
tn_str * t_6 = tn_keep_ks(t_5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_15;
return;
}
int32_t t_16 = f_children_ui_tree(v0, v1);
int32_t t_17 = t_16;
tn_side sv0; tn_side_enter(&sv0);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
{
for (v4 = 0; v4 < t_17; v4++) { tn_release(m_18); tn_del_round(dr_19);
int64_t t_20 = f_child_ui_tree(v0, v1, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_ui_reader__5(v0, t_20, v2);
}
tn_release(m_18); tn_del_round(dr_19);
}
tn_side_exit(&sv0); tn_del_out(dr_19);
}
static __attribute__((always_inline)) inline void f__collect_ui_reader__3(void * v0, int64_t v1, tn_arr * v2) {
tn_str * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 97,114,105,97,45,104,105,100,100,101,110,0 } };
tn_str * t_2 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_1));
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,114,117,101,0 } };
if (((uint8_t)tn_streq(t_2, ((tn_str *)&s_3)))) {
return;
}
uint8_t t_4 = f_is_text_ui_tree(v0, v1);
if (t_4) {
tn_str * t_5 = f_words_ui_tree(v0, v1);
tn_str * t_6 = tn_keep_ks(t_5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_15;
return;
}
int32_t t_16 = f_children_ui_tree(v0, v1);
int32_t t_17 = t_16;
tn_side sv0; tn_side_enter(&sv0);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
{
for (v4 = 0; v4 < t_17; v4++) { tn_release(m_18); tn_del_round(dr_19);
int64_t t_20 = f_child_ui_tree(v0, v1, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_ui_reader__4(v0, t_20, v2);
}
tn_release(m_18); tn_del_round(dr_19);
}
tn_side_exit(&sv0); tn_del_out(dr_19);
}
static __attribute__((always_inline)) inline void f__collect_ui_reader__2(void * v0, int64_t v1, tn_arr * v2) {
tn_str * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 97,114,105,97,45,104,105,100,100,101,110,0 } };
tn_str * t_2 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_1));
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,114,117,101,0 } };
if (((uint8_t)tn_streq(t_2, ((tn_str *)&s_3)))) {
return;
}
uint8_t t_4 = f_is_text_ui_tree(v0, v1);
if (t_4) {
tn_str * t_5 = f_words_ui_tree(v0, v1);
tn_str * t_6 = tn_keep_ks(t_5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_15;
return;
}
int32_t t_16 = f_children_ui_tree(v0, v1);
int32_t t_17 = t_16;
tn_side sv0; tn_side_enter(&sv0);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
{
for (v4 = 0; v4 < t_17; v4++) { tn_release(m_18); tn_del_round(dr_19);
int64_t t_20 = f_child_ui_tree(v0, v1, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_ui_reader__3(v0, t_20, v2);
}
tn_release(m_18); tn_del_round(dr_19);
}
tn_side_exit(&sv0); tn_del_out(dr_19);
}
static __attribute__((always_inline)) inline void f__collect_ui_reader__1(void * v0, int64_t v1, tn_arr * v2) {
tn_str * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 97,114,105,97,45,104,105,100,100,101,110,0 } };
tn_str * t_2 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_1));
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,114,117,101,0 } };
if (((uint8_t)tn_streq(t_2, ((tn_str *)&s_3)))) {
return;
}
uint8_t t_4 = f_is_text_ui_tree(v0, v1);
if (t_4) {
tn_str * t_5 = f_words_ui_tree(v0, v1);
tn_str * t_6 = tn_keep_ks(t_5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_15;
return;
}
int32_t t_16 = f_children_ui_tree(v0, v1);
int32_t t_17 = t_16;
tn_side sv0; tn_side_enter(&sv0);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
{
for (v4 = 0; v4 < t_17; v4++) { tn_release(m_18); tn_del_round(dr_19);
int64_t t_20 = f_child_ui_tree(v0, v1, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_ui_reader__2(v0, t_20, v2);
}
tn_release(m_18); tn_del_round(dr_19);
}
tn_side_exit(&sv0); tn_del_out(dr_19);
}
static void f__collect_ui_reader(void * v0, int64_t v1, tn_arr * v2) {
tn_str * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[12]; } s_1 = { 11, { 97,114,105,97,45,104,105,100,100,101,110,0 } };
tn_str * t_2 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_1));
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,114,117,101,0 } };
if (((uint8_t)tn_streq(t_2, ((tn_str *)&s_3)))) {
return;
}
uint8_t t_4 = f_is_text_ui_tree(v0, v1);
if (t_4) {
tn_str * t_5 = f_words_ui_tree(v0, v1);
tn_str * t_6 = tn_keep_ks(t_5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, ks);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
((tn_str * *)v2->p)[v2->len++] = t_6;
return;
}
tn_str * t_7;
tn_str * t_8 = f_tag(v0, v1);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 105,109,103,0 } };
uint8_t t_10 = ((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 97,108,116,0 } };
tn_str * t_12 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_11));
t_7 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_7 = ((tn_str *)&s_13);
break;
}
}
v3 = t_7;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_14)))) {
tn_str * t_15 = tn_keep_ks(v3, ks);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, ks);
#endif
((tn_str * *)v2->p)[v2->len++] = t_15;
return;
}
int32_t t_16 = f_children_ui_tree(v0, v1);
int32_t t_17 = t_16;
tn_side sv0; tn_side_enter(&sv0);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
{
for (v4 = 0; v4 < t_17; v4++) { tn_release(m_18); tn_del_round(dr_19);
int64_t t_20 = f_child_ui_tree(v0, v1, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__collect_ui_reader__1(v0, t_20, v2);
}
tn_release(m_18); tn_del_round(dr_19);
}
tn_side_exit(&sv0); tn_del_out(dr_19);
}
static tn_str * f_text_of_ui_reader(void * v0, int64_t v1) {
tn_arr * v2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15921578051);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15921578051);
#endif
v2 = t_1;
uint8_t t_2 = f_is_hidden(v0, v1);
if ((!t_2)) {
f__collect_ui_reader(v0, v1, v2);
}
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 32,0 } };
tn_str * t_4 = tn_join(v2, ((tn_str *)&s_3));
tn_str * t_5 = f_collapse(t_4);
return t_5;
}
static tn_str * f_role_of_ui_reader(void * v0, int64_t v1) {
tn_str * v2;
tn_str * v3;
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 114,111,108,101,0 } };
tn_str * t_2 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_1));
v2 = t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v2, ((tn_str *)&s_3)))) {
return v2;
}
tn_str * t_4 = f_tag(v0, v1);
v3 = t_4;
tn_str * t_5 = v3;
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 98,117,116,116,111,110,0 } };
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 97,0 } };
static const struct { int32_t len; char d[4]; } s_8 = { 3, { 105,109,103,0 } };
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 115,101,108,101,99,116,0 } };
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 111,112,116,105,111,110,0 } };
static const struct { int32_t len; char d[9]; } s_11 = { 8, { 112,114,111,103,114,101,115,115,0 } };
static const struct { int32_t len; char d[12]; } s_12 = { 11, { 112,114,111,103,114,101,115,115,98,97,114,0 } };
static const struct { int32_t len; char d[9]; } s_13 = { 8, { 116,101,120,116,97,114,101,97,0 } };
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 105,110,112,117,116,0 } };
if (tn_streq(t_5, ((tn_str *)&s_6))) {
static const struct { int32_t len; char d[7]; } s_15 = { 6, { 98,117,116,116,111,110,0 } };
return ((tn_str *)&s_15);
} else
if (tn_streq(t_5, ((tn_str *)&s_7))) {
static const struct { int32_t len; char d[5]; } s_16 = { 4, { 108,105,110,107,0 } };
return ((tn_str *)&s_16);
} else
if (tn_streq(t_5, ((tn_str *)&s_8))) {
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 105,109,97,103,101,0 } };
return ((tn_str *)&s_17);
} else
if (tn_streq(t_5, ((tn_str *)&s_9))) {
static const struct { int32_t len; char d[9]; } s_18 = { 8, { 99,111,109,98,111,98,111,120,0 } };
return ((tn_str *)&s_18);
} else
if (tn_streq(t_5, ((tn_str *)&s_10))) {
static const struct { int32_t len; char d[7]; } s_19 = { 6, { 111,112,116,105,111,110,0 } };
return ((tn_str *)&s_19);
} else
if (tn_streq(t_5, ((tn_str *)&s_11))) {
static const struct { int32_t len; char d[12]; } s_20 = { 11, { 112,114,111,103,114,101,115,115,98,97,114,0 } };
return ((tn_str *)&s_20);
} else
if (tn_streq(t_5, ((tn_str *)&s_12))) {
static const struct { int32_t len; char d[12]; } s_21 = { 11, { 112,114,111,103,114,101,115,115,98,97,114,0 } };
return ((tn_str *)&s_21);
} else
if (tn_streq(t_5, ((tn_str *)&s_13))) {
static const struct { int32_t len; char d[8]; } s_22 = { 7, { 116,101,120,116,98,111,120,0 } };
return ((tn_str *)&s_22);
} else
if (tn_streq(t_5, ((tn_str *)&s_14))) {
static const struct { int32_t len; char d[5]; } s_23 = { 4, { 116,121,112,101,0 } };
tn_str * t_24 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_23));
tn_str * t_25 = t_24;
static const struct { int32_t len; char d[9]; } s_26 = { 8, { 99,104,101,99,107,98,111,120,0 } };
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 114,97,100,105,111,0 } };
static const struct { int32_t len; char d[6]; } s_28 = { 5, { 114,97,110,103,101,0 } };
static const struct { int32_t len; char d[7]; } s_29 = { 6, { 98,117,116,116,111,110,0 } };
static const struct { int32_t len; char d[7]; } s_30 = { 6, { 115,117,98,109,105,116,0 } };
if (tn_streq(t_25, ((tn_str *)&s_26))) {
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 99,104,101,99,107,98,111,120,0 } };
return ((tn_str *)&s_31);
} else
if (tn_streq(t_25, ((tn_str *)&s_27))) {
static const struct { int32_t len; char d[6]; } s_32 = { 5, { 114,97,100,105,111,0 } };
return ((tn_str *)&s_32);
} else
if (tn_streq(t_25, ((tn_str *)&s_28))) {
static const struct { int32_t len; char d[7]; } s_33 = { 6, { 115,108,105,100,101,114,0 } };
return ((tn_str *)&s_33);
} else
if (tn_streq(t_25, ((tn_str *)&s_29))) {
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 98,117,116,116,111,110,0 } };
return ((tn_str *)&s_34);
} else
if (tn_streq(t_25, ((tn_str *)&s_30))) {
static const struct { int32_t len; char d[7]; } s_35 = { 6, { 98,117,116,116,111,110,0 } };
return ((tn_str *)&s_35);
} else
if (1) {
static const struct { int32_t len; char d[8]; } s_36 = { 7, { 116,101,120,116,98,111,120,0 } };
return ((tn_str *)&s_36);
} else
__builtin_unreachable();
} else
if (1) {
} else
__builtin_unreachable();
int32_t t_37 = v3->len;
uint8_t t_38 = (t_37 == 2);
if (t_38) {
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 15921578081, t_39, v3->len);
int32_t t_40 = (uint8_t)v3->d[t_39];
t_38 = (t_40 == 104);
}
uint8_t t_41 = t_38;
if (t_41) {
int64_t t_42 = (int64_t)1;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 15921578081, t_42, v3->len);
int32_t t_43 = (uint8_t)v3->d[t_42];
t_41 = (t_43 >= 49);
}
uint8_t t_44 = t_41;
if (t_44) {
int64_t t_45 = (int64_t)1;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v3->len, 0)) tn_panic(1, 15921578081, t_45, v3->len);
int32_t t_46 = (uint8_t)v3->d[t_45];
t_44 = (t_46 <= 54);
}
if (t_44) {
static const struct { int32_t len; char d[8]; } s_47 = { 7, { 104,101,97,100,105,110,103,0 } };
return ((tn_str *)&s_47);
}
tn_str * t_48;
static const struct { int32_t len; char d[8]; } s_49 = { 7, { 111,110,99,108,105,99,107,0 } };
uint8_t t_50 = f_has_ui_tree(v0, v1, ((tn_str *)&s_49));
uint8_t t_51 = t_50;
if (!t_51) {
static const struct { int32_t len; char d[17]; } s_52 = { 16, { 100,97,116,97,45,101,118,101,110,116,45,99,108,105,99,107,0 } };
uint8_t t_53 = f_has_ui_tree(v0, v1, ((tn_str *)&s_52));
t_51 = t_53;
}
uint8_t t_54 = t_51;
switch (t_54) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_55 = { 6, { 98,117,116,116,111,110,0 } };
t_48 = ((tn_str *)&s_55);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_56 = { 4, { 116,101,120,116,0 } };
t_48 = ((tn_str *)&s_56);
break;
}
}
return t_48;
}
static inline int32_t f__number_ui_reader(tn_str * v0) {
int32_t v1;
int32_t v2;
v1 = 0;
int32_t t_1 = v0->len;
int32_t t_2 = 6 < t_1 ? 6 : t_1;
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
{
for (v2 = 0; v2 < t_3; v2++) { 
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 15921578088, t_5, l_4);
int32_t t_6 = (uint8_t)((char *)d_4)[t_5];
uint8_t t_7 = (t_6 < 48);
if (!t_7) {
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 15921578088, t_8, l_4);
int32_t t_9 = (uint8_t)((char *)d_4)[t_8];
t_7 = (t_9 > 57);
}
if (t_7) {
break;
}
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(10, v1, &t_10), 0)) tn_panic(217, 15921578089, 0, 0);
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 15921578089, t_11, l_4);
int32_t t_12 = (uint8_t)((char *)d_4)[t_11];
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_10, t_12, &t_13), 0)) tn_panic(217, 15921578089, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(t_13, 48, &t_14), 0)) tn_panic(217, 15921578089, 0, 0);
v1 = t_14;
}

}

return v1;
}
static inline int64_t f__named_ui_reader(void * v0, int64_t v1, tn_str * v2) {
tn_str * v3;
tn_str * t_1 = f_attribute_ui_tree(v0, v1, v2);
v3 = t_1;
int64_t t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_3)));
switch (t_4) {
case INT64_C(1):
{
t_2 = ((int64_t)INT64_C(0));
break;
}
default: {
int64_t t_5 = f_owner_ui_tree(v0, v1);
int64_t t_6 = f_by_id(v0, t_5, v3);
t_2 = t_6;
break;
}
}
return t_2;
}
static S_ui_reader_Element * f_element(void * v0, int64_t v1) {
tn_str * v2;
uint8_t v3;
tn_str * v4;
int64_t v5;
tn_str * v6;
int64_t v7;
int32_t v8;
tn_str * v9;
int32_t v10;
int32_t v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
uint8_t v15;
tn_str * v16;
uint8_t v17;
int64_t v18;
tn_str * t_1 = f_role_of_ui_reader(v0, v1);
v2 = t_1;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 116,101,120,116,98,111,120,0 } };
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 115,108,105,100,101,114,0 } };
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 99,111,109,98,111,98,111,120,0 } };
static const struct { int32_t len; char d[9]; } s_5 = { 8, { 99,104,101,99,107,98,111,120,0 } };
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 114,97,100,105,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(5, 8, 15921578102);
#else
tn_arr * t_7 = tn_arr_new(5, 4, 15921578102);
#endif
((tn_str * *)t_7->p)[0] = ((tn_str *)&s_2);
((tn_str * *)t_7->p)[1] = ((tn_str *)&s_3);
((tn_str * *)t_7->p)[2] = ((tn_str *)&s_4);
((tn_str * *)t_7->p)[3] = ((tn_str *)&s_5);
((tn_str * *)t_7->p)[4] = ((tn_str *)&s_6);
int32_t t_8 = (int32_t)tn_index_str(t_7, (int64_t)v2);
v3 = (t_8 >= 0);
static const struct { int32_t len; char d[11]; } s_9 = { 10, { 97,114,105,97,45,108,97,98,101,108,0 } };
tn_str * t_10 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_9));
tn_str * t_11 = f_collapse(t_10);
v4 = t_11;
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_12)))) {
static const struct { int32_t len; char d[16]; } s_13 = { 15, { 97,114,105,97,45,108,97,98,101,108,108,101,100,98,121,0 } };
int64_t t_14 = f__named_ui_reader(v0, v1, ((tn_str *)&s_13));
v5 = t_14;
if ((v5 != INT64_C(0))) {
tn_str * t_15 = f_text_of_ui_reader(v0, v5);
v4 = t_15;
}
}
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_16)))) {
static const struct { int32_t len; char d[4]; } s_17 = { 3, { 97,108,116,0 } };
tn_str * t_18 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_17));
tn_str * t_19 = f_collapse(t_18);
v4 = t_19;
}
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_20)))) {
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 116,105,116,108,101,0 } };
tn_str * t_22 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_21));
tn_str * t_23 = f_collapse(t_22);
v4 = t_23;
}
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_24)))) {
tn_str * t_25;
uint8_t t_26 = v3;
switch (t_26) {
case INT64_C(1):
{
static const struct { int32_t len; char d[12]; } s_27 = { 11, { 112,108,97,99,101,104,111,108,100,101,114,0 } };
tn_str * t_28 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_27));
tn_str * t_29 = f_collapse(t_28);
t_25 = t_29;
break;
}
default: {
tn_str * t_30 = f_text_of_ui_reader(v0, v1);
t_25 = t_30;
break;
}
}
v4 = t_25;
}
static const struct { int32_t len; char d[1]; } s_31 = { 0, { 0 } };
v6 = ((tn_str *)&s_31);
static const struct { int32_t len; char d[17]; } s_32 = { 16, { 97,114,105,97,45,100,101,115,99,114,105,98,101,100,98,121,0 } };
int64_t t_33 = f__named_ui_reader(v0, v1, ((tn_str *)&s_32));
v7 = t_33;
if ((v7 != INT64_C(0))) {
tn_str * t_34 = f_text_of_ui_reader(v0, v7);
v6 = t_34;
int32_t t_35 = v6->len;
v8 = t_35;
for (;;) { 
uint8_t t_36 = (v8 > 0);
if (t_36) {
int64_t t_37 = ((int64_t)v8 - (int64_t)1);
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v6->len, 0)) tn_panic(1, 15921578116, t_37, v6->len);
int32_t t_38 = (uint8_t)v6->d[t_37];
uint8_t t_39 = (t_38 == 58);
if (!t_39) {
int64_t t_40 = ((int64_t)v8 - (int64_t)1);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v6->len, 0)) tn_panic(1, 15921578116, t_40, v6->len);
int32_t t_41 = (uint8_t)v6->d[t_40];
t_39 = (t_41 == 32);
}
t_36 = t_39;
}
if (!t_36) break;
v8 = (v8 - 1);
}


tn_str * t_42 = tn_slice(v6, 0, (int64_t)v8, 15921578117);
v6 = t_42;
}
tn_str * t_43 = f_tag(v0, v1);
v9 = t_43;
int32_t t_44;
static const struct { int32_t len; char d[8]; } s_45 = { 7, { 104,101,97,100,105,110,103,0 } };
uint8_t t_46 = ((uint8_t)!tn_streq(v2, ((tn_str *)&s_45)));
switch (t_46) {
case INT64_C(1):
{
t_44 = 0;
break;
}
default: {
int32_t t_47;
int32_t t_48 = v9->len;
uint8_t t_49 = (t_48 == 2);
switch (t_49) {
case INT64_C(1):
{
int64_t t_50 = (int64_t)1;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v9->len, 0)) tn_panic(1, 15921578120, t_50, v9->len);
int32_t t_51 = (uint8_t)v9->d[t_50];
t_47 = (t_51 - 48);
break;
}
default: {
static const struct { int32_t len; char d[11]; } s_52 = { 10, { 97,114,105,97,45,108,101,118,101,108,0 } };
tn_str * t_53 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_52));
int32_t t_54 = f__number_ui_reader(t_53);
t_47 = t_54;
break;
}
}
t_44 = t_47;
break;
}
}
v10 = t_44;
int32_t t_55 = f_form_ui_tree(v0, v1);
v11 = t_55;
if ((v11 == 0)) {
static const struct { int32_t len; char d[13]; } s_56 = { 12, { 97,114,105,97,45,99,104,101,99,107,101,100,0 } };
tn_str * t_57 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_56));
v12 = t_57;
static const struct { int32_t len; char d[14]; } s_58 = { 13, { 97,114,105,97,45,118,97,108,117,101,110,111,119,0 } };
tn_str * t_59 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_58));
v13 = t_59;
static const struct { int32_t len; char d[15]; } s_60 = { 14, { 97,114,105,97,45,118,97,108,117,101,116,101,120,116,0 } };
tn_str * t_61 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_60));
v14 = t_61;
tn_str * t_62;
static const struct { int32_t len; char d[1]; } s_63 = { 0, { 0 } };
uint8_t t_64 = ((uint8_t)tn_streq(v13, ((tn_str *)&s_63)));
if (!t_64) {
static const struct { int32_t len; char d[1]; } s_65 = { 0, { 0 } };
t_64 = ((uint8_t)tn_streq(v14, ((tn_str *)&s_65)));
}
uint8_t t_66 = t_64;
switch (t_66) {
case INT64_C(1):
{
t_62 = v13;
break;
}
default: {
t_62 = v14;
break;
}
}
static const struct { int32_t len; char d[1]; } s_67 = { 0, { 0 } };
static const struct { int32_t len; char d[5]; } s_68 = { 4, { 116,114,117,101,0 } };
static const struct { int32_t len; char d[9]; } s_69 = { 8, { 100,105,115,97,98,108,101,100,0 } };
uint8_t t_70 = f_has_ui_tree(v0, v1, ((tn_str *)&s_69));
uint8_t t_71 = t_70;
if (!t_71) {
static const struct { int32_t len; char d[14]; } s_72 = { 13, { 97,114,105,97,45,100,105,115,97,98,108,101,100,0 } };
tn_str * t_73 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_72));
static const struct { int32_t len; char d[5]; } s_74 = { 4, { 116,114,117,101,0 } };
t_71 = ((uint8_t)tn_streq(t_73, ((tn_str *)&s_74)));
}
S_ui_reader_Element * t_75 = tn_alloc(sizeof(S_ui_reader_Element));
t_75->f0 = v2;
t_75->f1 = v4;
t_75->f2 = t_62;
t_75->f3 = v6;
t_75->f4 = v10;
t_75->f5 = ((uint8_t)!tn_streq(v12, ((tn_str *)&s_67)));
t_75->f6 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_68)));
t_75->f7 = t_71;
t_75->f8 = 0;
return t_75;
}
static const struct { int32_t len; char d[9]; } s_76 = { 8, { 99,104,101,99,107,98,111,120,0 } };
uint8_t t_77 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_76)));
if (!t_77) {
static const struct { int32_t len; char d[6]; } s_78 = { 5, { 114,97,100,105,111,0 } };
t_77 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_78)));
}
v15 = t_77;
static const struct { int32_t len; char d[1]; } s_79 = { 0, { 0 } };
v16 = ((tn_str *)&s_79);
v17 = 0;
uint8_t t_80 = (v11 == 2);
if (t_80) {
t_80 = (!v15);
}
if (t_80) {
int64_t t_81 = f_chosen_ui_tree(v0, v1);
v18 = t_81;
if ((v18 != INT64_C(0))) {
tn_str * t_82 = f_text_of_ui_reader(v0, v18);
v16 = t_82;
}
} else {
static const struct { int32_t len; char d[7]; } s_83 = { 6, { 115,108,105,100,101,114,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_83)))) {
tn_str * t_84 = f_amount_ui_tree(v0, v1);
v16 = t_84;
} else {
if ((!v15)) {
tn_str * t_85 = f_value_ui_tree(v0, v1);
tn_str * t_86 = f_collapse(t_85);
v16 = t_86;
static const struct { int32_t len; char d[5]; } s_87 = { 4, { 116,121,112,101,0 } };
tn_str * t_88 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_87));
static const struct { int32_t len; char d[9]; } s_89 = { 8, { 112,97,115,115,119,111,114,100,0 } };
v17 = ((uint8_t)tn_streq(t_88, ((tn_str *)&s_89)));
}
}
}
uint8_t t_90 = v15;
if (t_90) {
static const struct { int32_t len; char d[8]; } s_91 = { 7, { 99,104,101,99,107,101,100,0 } };
uint8_t t_92 = f_has_ui_tree(v0, v1, ((tn_str *)&s_91));
t_90 = t_92;
}
uint8_t t_93 = f_is_off(v0, v1);
S_ui_reader_Element * t_94 = tn_alloc(sizeof(S_ui_reader_Element));
t_94->f0 = v2;
t_94->f1 = v4;
t_94->f2 = v16;
t_94->f3 = v6;
t_94->f4 = v10;
t_94->f5 = v15;
t_94->f6 = t_90;
t_94->f7 = t_93;
t_94->f8 = v17;
return t_94;
}
static inline S_ui_reader_Reader * f_reader_ui_reader(void) {
tn_arr * t_1 = tn_arr_fill(256, &(uint8_t){ 0 }, 1, 15921578157);
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5140, 15921578157);
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 5140, 15921578157);
tn_arr * t_4 = tn_del_arr_new(0, 0, 8, 5140, 15921578157);
tn_arr * t_5 = tn_del_arr_new(0, 0, 8, 5140, 15921578157);
S_ui_reader_Reader * t_6 = tn_alloc(sizeof(S_ui_reader_Reader));
t_6->f0 = 0;
t_6->f1 = 1;
t_6->f2 = 1;
t_6->f3 = 0;
t_6->f4 = 0;
t_6->f5 = INT64_C(0);
t_6->f6 = INT64_C(0);
t_6->f7 = INT64_C(0);
t_6->f8 = t_1;
t_6->f9 = 0;
t_6->f10 = 0;
t_6->f11 = t_2;
t_6->f12 = t_3;
t_6->f13 = t_4;
t_6->f14 = t_5;
t_6->f15 = 0;
return t_6;
}
static inline tn_str * f__language(S_ui_reader_Reader * v0) {
tn_str * t_1;
uint8_t t_2 = v0->f3;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
static const struct { int32_t len; char d[3]; } s_4 = { 2, { 114,117,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
default: {
static const struct { int32_t len; char d[3]; } s_5 = { 2, { 101,110,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
}
return t_1;
}
static inline int64_t f__sum_ui_reader(tn_str * v0) {
int64_t v1;
int32_t v2;
v1 = ((int64_t)INT64_C(5472609002491880229));
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->d;
{
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 15921578163, t_4, l_3);
int32_t t_5 = (uint8_t)((char *)d_3)[t_4];
v1 = ((v1 ^ ((int64_t)((int64_t)t_5))) * INT64_C(1099511628211));
}

}

int64_t t_6;
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
uint8_t t_8 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_7)));
switch (t_8) {
case INT64_C(1):
{
t_6 = ((int64_t)INT64_C(0));
break;
}
default: {
t_6 = (v1 | INT64_C(1));
break;
}
}
return t_6;
}
static void f__keep_ui_reader(S_ui_reader_Reader * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = v1->len;
tn_arr * t_2 = v0->f8;
int32_t t_3 = t_2->len;
if ((t_1 > t_3)) {
int32_t t_4 = v1->len;
v0->f10 = t_4;
return;
}
int32_t t_5 = v1->len;
int32_t t_6 = t_5;
int64_t l_7 = v1->len; void *d_7 = (void *)v1->d;
tn_arr *r_8 = v0->f8; int64_t l_8 = r_8 ? r_8->len : 0; void *d_8 = r_8 ? r_8->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_8), 1, 1.0)) {
for (v2 = 0; v2 < t_6; v2++) { 
int64_t t_9 = (int64_t)v2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 15921578172, t_10, l_7);
int32_t t_11 = (uint8_t)((char *)d_7)[t_10];
((tn_u8 *)d_8)[t_9] = t_11;
}
} else {
for (v2 = 0; v2 < t_6; v2++) { 
tn_arr * t_12 = v0->f8;
int64_t t_13 = (int64_t)v2;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 15921578172, t_14, l_7);
int32_t t_15 = (uint8_t)((char *)d_7)[t_14];
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 15921578172, t_13, t_12->len);
((tn_u8 *)t_12->p)[t_13] = t_15;
}

}

int32_t t_16 = v1->len;
v0->f9 = t_16;
}
static void f__read_out(S_ui_reader_Reader * v0, void * v1, tn_str * v2, uint8_t v3) {
f__keep_ui_reader(v0, v2);
f_say_ui_tree(v1, v2, v3);
}
static inline int64_t f__focus_ui_reader(S_ui_reader_Reader * v0, void * v1) {
int64_t v2;
tn_str * v3;
uint8_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f_focus_ui_tree(v1);
v2 = t_2;
uint8_t t_3 = (v2 != INT64_C(0));
if (t_3) {
int64_t t_4 = f_owner_ui_tree(v1, v2);
uint8_t t_5 = (v2 == t_4);
if (!t_5) {
uint8_t t_6 = f_is_hidden(v1, v2);
t_5 = t_6;
}
t_3 = t_5;
}
if (t_3) {
v2 = INT64_C(0);
}
tn_str * t_7;
uint8_t t_8 = (v2 != INT64_C(0));
switch (t_8) {
case INT64_C(1):
{
S_ui_reader_Element * t_9 = f_element(v1, v2);
tn_str * t_10 = f__language(v0);
tn_str * t_11 = f_describe_ui_reader(t_9, t_10);
t_7 = t_11;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
t_7 = ((tn_str *)&s_12);
break;
}
}
v3 = t_7;
int64_t t_13 = v0->f5;
v4 = (v2 != t_13);
uint8_t t_14 = (!v4);
if (t_14) {
uint8_t t_15 = (v2 == INT64_C(0));
if (!t_15) {
int64_t t_16 = f__sum_ui_reader(v3);
int64_t t_17 = v0->f7;
t_15 = (t_16 == t_17);
}
t_14 = t_15;
}
if (t_14) {
int64_t t_18 = INT64_C(0);
tn_release(mark); tn_del_out(dr_1); return t_18;
}
v0->f5 = v2;
int64_t t_19 = f__sum_ui_reader(v3);
v0->f7 = t_19;
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
uint8_t t_21 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_20)));
if (!t_21) {
uint8_t t_22 = (!v4);
if (t_22) {
tn_str * t_23 = f_role_of_ui_reader(v1, v2);
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 116,101,120,116,98,111,120,0 } };
t_22 = ((uint8_t)tn_streq(t_23, ((tn_str *)&s_24)));
}
t_21 = t_22;
}
if (t_21) {
int64_t t_25 = INT64_C(0);
tn_release(mark); tn_del_out(dr_1); return t_25;
}
f__read_out(v0, v1, v3, v4);
int64_t t_26 = v2;
tn_release(mark); tn_del_out(dr_1); return t_26;
}
static inline int64_t f__pointed_ui_reader(S_ui_reader_Reader * v0, void * v1) {
int64_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2;
uint8_t t_3 = v0->f1;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
int64_t t_5 = f_hover(v1);
t_2 = t_5;
break;
}
default: {
t_2 = ((int64_t)INT64_C(0));
break;
}
}
v2 = t_2;
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
for (;;) { tn_release(m_6); tn_del_round(dr_7);
uint8_t t_8 = (v2 != INT64_C(0));
if (t_8) {
int64_t t_9 = f_owner_ui_tree(v1, v2);
t_8 = (v2 != t_9);
}
if (!t_8) break;
uint8_t t_10 = f_is_hidden(v1, v2);
if (t_10) {
int64_t t_11 = INT64_C(0);
tn_release(mark); tn_del_out(dr_1); return t_11;
}
tn_str * t_12 = f_role_of_ui_reader(v1, v2);
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 116,101,120,116,0 } };
uint8_t t_14 = ((uint8_t)!tn_streq(t_12, ((tn_str *)&s_13)));
if (!t_14) {
static const struct { int32_t len; char d[11]; } s_15 = { 10, { 97,114,105,97,45,108,97,98,101,108,0 } };
uint8_t t_16 = f_has_ui_tree(v1, v2, ((tn_str *)&s_15));
t_14 = t_16;
}
uint8_t t_17 = t_14;
if (!t_17) {
static const struct { int32_t len; char d[6]; } s_18 = { 5, { 116,105,116,108,101,0 } };
uint8_t t_19 = f_has_ui_tree(v1, v2, ((tn_str *)&s_18));
t_17 = t_19;
}
if (t_17) {
int64_t t_20 = v2;
tn_release(mark); tn_del_out(dr_1); return t_20;
}
int64_t t_21 = f_parent_ui_tree(v1, v2);
v2 = t_21;
}
tn_release(m_6); tn_del_round(dr_7);
 tn_del_out(dr_7);
int64_t t_22 = INT64_C(0);
tn_release(mark); tn_del_out(dr_1); return t_22;
}
static inline int64_t f__hover_ui_reader(S_ui_reader_Reader * v0, void * v1) {
int64_t v2;
tn_str * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f__pointed_ui_reader(v0, v1);
v2 = t_2;
int64_t t_3 = v0->f6;
if ((v2 == t_3)) {
int64_t t_4 = INT64_C(0);
tn_release(mark); tn_del_out(dr_1); return t_4;
}
v0->f6 = v2;
uint8_t t_5 = (v2 == INT64_C(0));
if (!t_5) {
int64_t t_6 = v0->f5;
t_5 = (v2 == t_6);
}
if (t_5) {
int64_t t_7 = INT64_C(0);
tn_release(mark); tn_del_out(dr_1); return t_7;
}
S_ui_reader_Element * t_8 = f_element(v1, v2);
tn_str * t_9 = f__language(v0);
tn_str * t_10 = f_describe_ui_reader(t_8, t_9);
v3 = t_10;
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
if (((uint8_t)tn_streq(v3, ((tn_str *)&s_11)))) {
int64_t t_12 = INT64_C(0);
tn_release(mark); tn_del_out(dr_1); return t_12;
}
f__read_out(v0, v1, v3, 1);
int64_t t_13 = v2;
tn_release(mark); tn_del_out(dr_1); return t_13;
}
static tn_arr * f__live_in(void * v0, int32_t v1) {
int64_t v2;
int64_t t_1 = f_document_ui_tree(v0, v1);
v2 = t_1;
tn_arr * t_2;
uint8_t t_3 = (v2 != INT64_C(0));
if (t_3) {
uint8_t t_4 = f_is_shown_ui_tree(v0, v2, 0);
t_3 = t_4;
}
uint8_t t_5 = t_3;
switch (t_5) {
case INT64_C(1):
{
static const struct { int32_t len; char d[12]; } s_6 = { 11, { 91,97,114,105,97,45,108,105,118,101,93,0 } };
tn_arr * t_7 = f_find_all(v0, v2, ((tn_str *)&s_6));
t_2 = t_7;
break;
}
default: {
tn_arr * t_8 = tn_del_arr_new(0, 0, 8, 5140, 15921578219);
t_2 = t_8;
break;
}
}
return t_2;
}
static inline int32_t f__live_count(void * v0) {
int32_t v1;
int32_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v1 = 0;
int32_t t_2 = f_documents_ui_tree(v0);
int32_t t_3 = t_2;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v2 = 0; v2 < t_3; v2++) { tn_release(m_4); tn_del_round(dr_5);
tn_arr * t_6 = f__live_in(v0, v2);
int32_t t_7 = t_6->len;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, t_7, &t_8), 0)) tn_panic(217, 15921578224, 0, 0);
v1 = t_8;
}
tn_release(m_4); tn_del_round(dr_5);
}
 tn_del_out(dr_5);
int32_t t_9 = v1;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
static inline int64_t f__words_before(S_ui_reader_Reader * v0, int64_t v1) {
int32_t v2;
int32_t t_1 = v0->f15;
int32_t t_2 = t_1;
tn_arr *r_3 = v0->f11; int64_t l_3 = r_3 ? r_3->len : 0; void *d_3 = r_3 ? r_3->p : 0;
tn_arr *r_4 = v0->f12; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_5 = ((int64_t *)d_3)[(int64_t)v2];
if ((t_5 == v1)) {
int64_t t_6 = ((int64_t *)d_4)[(int64_t)v2];
return t_6;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
tn_arr * t_7 = v0->f11;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 15921578229, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if ((t_9 == v1)) {
tn_arr * t_10 = v0->f12;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 15921578229, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
return t_12;
}
}

}

return INT64_C(-1);
}
static void f__live_ui_reader(S_ui_reader_Reader * v0, void * v1) {
int32_t v2;
int32_t v3;
tn_arr * v4;
int32_t v5;
int64_t v6;
tn_str * v7;
tn_str * v8;
int64_t v9;
int32_t v10;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v2 = 0;
int32_t t_2 = f_documents_ui_tree(v1);
int32_t t_3 = t_2;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v3 = 0; v3 < t_3; v3++) { tn_release(m_4); tn_del_round(dr_5);
tn_arr * t_6 = f__live_in(v1, v3);
v4 = t_6;
int32_t t_7 = v4->len;
int32_t t_8 = t_7;
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v5 = 0; v5 < t_8; v5++) { tn_release(m_9); tn_del_round(dr_10);
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 15921578238, t_11, v4->len);
int64_t t_12 = ((int64_t *)v4->p)[t_11];
v6 = t_12;
static const struct { int32_t len; char d[10]; } s_13 = { 9, { 97,114,105,97,45,108,105,118,101,0 } };
tn_str * t_14 = f_attribute_ui_tree(v1, v6, ((tn_str *)&s_13));
v7 = t_14;
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 111,102,102,0 } };
uint8_t t_16 = ((uint8_t)tn_streq(v7, ((tn_str *)&s_15)));
if (!t_16) {
tn_arr * t_17 = v0->f13;
int32_t t_18 = t_17->len;
t_16 = (v2 == t_18);
}
uint8_t t_19 = t_16;
if (!t_19) {
uint8_t t_20 = f_is_hidden(v1, v6);
t_19 = t_20;
}
if (t_19) {
continue;
}
tn_str * t_21 = f_text_of_ui_reader(v1, v6);
v8 = t_21;
int64_t t_22 = f__sum_ui_reader(v8);
v9 = t_22;
uint8_t t_23 = v0->f4;
uint8_t t_24 = t_23;
if (t_24) {
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
t_24 = ((uint8_t)!tn_streq(v8, ((tn_str *)&s_25)));
}
uint8_t t_26 = t_24;
if (t_26) {
int64_t t_27 = f__words_before(v0, v6);
t_26 = (t_27 != v9);
}
if (t_26) {
static const struct { int32_t len; char d[10]; } s_28 = { 9, { 97,115,115,101,114,116,105,118,101,0 } };
f_say_ui_tree(v1, v8, ((uint8_t)tn_streq(v7, ((tn_str *)&s_28))));
}
tn_arr * t_29 = v0->f13;
int64_t t_30 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 15921578244, t_30, t_29->len);
((int64_t *)t_29->p)[t_30] = v6;
tn_arr * t_31 = v0->f14;
int64_t t_32 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 15921578245, t_32, t_31->len);
((int64_t *)t_31->p)[t_32] = v9;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_33), 0)) tn_panic(217, 15921578246, 0, 0);
v2 = t_33;
}
tn_release(m_9); tn_del_round(dr_10);
}
 tn_del_out(dr_10);
}
tn_release(m_4); tn_del_round(dr_5);
}
 tn_del_out(dr_5);
int32_t t_34 = v2;
tn_arr *r_35 = v0->f11; int64_t l_35 = r_35 ? r_35->len : 0; void *d_35 = r_35 ? r_35->p : 0;
tn_arr *r_36 = v0->f13; int64_t l_36 = r_36 ? r_36->len : 0; void *d_36 = r_36 ? r_36->p : 0;
tn_arr *r_37 = v0->f12; int64_t l_37 = r_37 ? r_37->len : 0; void *d_37 = r_37 ? r_37->p : 0;
tn_arr *r_38 = v0->f14; int64_t l_38 = r_38 ? r_38->len : 0; void *d_38 = r_38 ? r_38->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_34, l_35) && tn_fits(INT64_C(0), 0, t_34, l_36) && tn_fits(INT64_C(0), 0, t_34, l_37) && tn_fits(INT64_C(0), 0, t_34, l_38), 1, 1.0)) {
for (v10 = 0; v10 < t_34; v10++) { 
int64_t t_39 = (int64_t)v10;
int64_t t_40 = ((int64_t *)d_36)[(int64_t)v10];
((int64_t *)d_35)[t_39] = t_40;
int64_t t_41 = (int64_t)v10;
int64_t t_42 = ((int64_t *)d_38)[(int64_t)v10];
((int64_t *)d_37)[t_41] = t_42;
}
} else {
for (v10 = 0; v10 < t_34; v10++) { 
tn_arr * t_43 = v0->f11;
int64_t t_44 = (int64_t)v10;
tn_arr * t_45 = v0->f13;
int64_t t_46 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 15921578250, t_46, t_45->len);
int64_t t_47 = ((int64_t *)t_45->p)[t_46];
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 15921578250, t_44, t_43->len);
((int64_t *)t_43->p)[t_44] = t_47;
tn_arr * t_48 = v0->f12;
int64_t t_49 = (int64_t)v10;
tn_arr * t_50 = v0->f14;
int64_t t_51 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 15921578251, t_51, t_50->len);
int64_t t_52 = ((int64_t *)t_50->p)[t_51];
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 15921578251, t_49, t_48->len);
((int64_t *)t_48->p)[t_49] = t_52;
}

}

v0->f15 = v2;
v0->f4 = 1;
tn_release(mark); tn_del_out(dr_1);
}
static void f__again_ui_reader(S_ui_reader_Reader * v0, void * v1, int64_t v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_ui_reader_Element * t_2 = f_element(v1, v2);
tn_str * t_3 = f__language(v0);
tn_str * t_4 = f_describe_ui_reader(t_2, t_3);
f__keep_ui_reader(v0, t_4);
tn_release(mark); tn_del_out(dr_1);
}
static void f__screen_ui_reader(void * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
int64_t v4;
tn_str * v5;
uint8_t v6;
int own1 = 0;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
v1 = ((tn_str *)&s_2);
own1 = 0;
v6 = 0;
int32_t t_3 = f_documents_ui_tree(v0);
v2 = t_3;
int32_t t_4 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
{
for (v3 = 0; v3 < t_4; v3++) { tn_release(m_5); tn_del_round(dr_6);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_7), 0)) tn_panic(217, 15921578263, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, v3, &t_8), 0)) tn_panic(217, 15921578263, 0, 0);
int64_t t_9 = f_document_ui_tree(v0, t_8);
v4 = t_9;
uint8_t t_10 = (v4 == INT64_C(0));
if (!t_10) {
uint8_t t_11 = f_is_shown_ui_tree(v0, v4, 0);
t_10 = (!t_11);
}
if (t_10) {
continue;
}
tn_str * t_12 = f_text_of_ui_reader(v0, v4);
v5 = t_12;
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v5, ((tn_str *)&s_13)))) {
if (1) {
if (v6) {
static const struct { int32_t len; char d[3]; } s_14 = { 2, { 46,32,0 } };
v1 = tn_append_in(v1, own1, ((tn_str *)&s_14), &sv0); own1 = 1;
}
v1 = tn_append_in(v1, own1, v5, &sv0); own1 = 1;
v6 = 1;
}
}
}
tn_release(m_5); tn_del_round(dr_6);
}
tn_side_exit(&sv0); tn_del_out(dr_6);
own1 = 0;
f_say_ui_tree(v0, v1, 1);
tn_release(mark); tn_del_out(dr_1);
}
static inline void f__forget_all_ui_reader(S_ui_reader_Reader * v0) {
v0->f5 = INT64_C(0);
v0->f6 = INT64_C(0);
v0->f15 = 0;
v0->f4 = 0;
}
static void f__update_ui_reader(S_ui_reader_Reader * v0, void * v1) {
int32_t v2;
int64_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
tn_arr * v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_side sv0; tn_side_enter(&sv0);
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
{
for (v2 = 0; v2 < 2; v2++) { tn_release(m_1); tn_del_round(dr_2);
v3 = INT64_C(0);
{
for (v4 = 0; v4 < 1; v4++) { 
int64_t t_3;
uint8_t t_4 = (v2 == 0);
switch (t_4) {
case INT64_C(1):
{
int64_t t_5 = f__focus_ui_reader(v0, v1);
t_3 = t_5;
break;
}
default: {
int64_t t_6 = f__hover_ui_reader(v0, v1);
t_3 = t_6;
break;
}
}
v3 = t_3;
}

}

uint8_t t_7 = (v3 != INT64_C(0));
if (t_7) {
int32_t t_8 = v0->f10;
t_7 = (t_8 > 0);
}
if (t_7) {
int32_t t_9 = v0->f10;
int32_t t_10 = v0->f10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_9, (t_10 / 2), &t_11), 0)) tn_panic(217, 15921578284, 0, 0);
tn_arr * t_12 = tn_arr_fill(t_11, &(uint8_t){ 0 }, 1, 15921578284);
static const int32_t D_13[] = { 0, 2, 1, 0 };
tn_arr * t_14 = tn_keep_made(t_12, (ks ? ks : &sv0), D_13);
v0->f8 = t_14;
v0->f10 = 0;
{
for (v5 = 0; v5 < 1; v5++) { 
f__again_ui_reader(v0, v1, v3);
}

}

}
}
tn_release(m_1); tn_del_round(dr_2);
}
tn_side_exit(&sv0); tn_del_out(dr_2);
uint8_t t_15 = v0->f2;
if ((!t_15)) {
return;
}
v6 = 0;
{
for (v7 = 0; v7 < 1; v7++) { 
int32_t t_16 = f__live_count(v1);
v6 = t_16;
}

}

tn_arr * t_17 = v0->f11;
int32_t t_18 = t_17->len;
if ((v6 > t_18)) {
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(2, v6, &t_19), 0)) tn_panic(217, 15921578293, 0, 0);
tn_arr * t_20 = tn_arr_fill(t_19, &(int64_t){ INT64_C(0) }, 8, 15921578293);
static const int32_t D_21[] = { 0, 2, 8, 0 };
tn_arr * t_22 = tn_keep_made(t_20, ks, D_21);
v8 = t_22;
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(2, v6, &t_23), 0)) tn_panic(217, 15921578294, 0, 0);
tn_arr * t_24 = tn_arr_fill(t_23, &(int64_t){ INT64_C(0) }, 8, 15921578294);
static const int32_t D_25[] = { 0, 2, 8, 0 };
tn_arr * t_26 = tn_keep_made(t_24, ks, D_25);
v9 = t_26;
int32_t t_27 = v0->f15;
int32_t t_28 = t_27;
int64_t l_29 = v8->len; void *d_29 = (void *)v8->p;
int64_t l_30 = v9->len; void *d_30 = (void *)v9->p;
tn_arr *r_31 = v0->f11; int64_t l_31 = r_31 ? r_31->len : 0; void *d_31 = r_31 ? r_31->p : 0;
tn_arr *r_32 = v0->f12; int64_t l_32 = r_32 ? r_32->len : 0; void *d_32 = r_32 ? r_32->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_28, l_29) && tn_fits(INT64_C(0), 0, t_28, l_31) && tn_fits(INT64_C(0), 0, t_28, l_30) && tn_fits(INT64_C(0), 0, t_28, l_32), 1, 1.0)) {
for (v10 = 0; v10 < t_28; v10++) { 
int64_t t_33 = (int64_t)v10;
int64_t t_34 = ((int64_t *)d_31)[(int64_t)v10];
((int64_t *)d_29)[t_33] = t_34;
int64_t t_35 = (int64_t)v10;
int64_t t_36 = ((int64_t *)d_32)[(int64_t)v10];
((int64_t *)d_30)[t_35] = t_36;
}
} else {
for (v10 = 0; v10 < t_28; v10++) { 
int64_t t_37 = (int64_t)v10;
tn_arr * t_38 = v0->f11;
int64_t t_39 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 15921578296, t_39, t_38->len);
int64_t t_40 = ((int64_t *)t_38->p)[t_39];
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_29, 0)) tn_panic(1, 15921578296, t_37, l_29);
((int64_t *)d_29)[t_37] = t_40;
int64_t t_41 = (int64_t)v10;
tn_arr * t_42 = v0->f12;
int64_t t_43 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 15921578297, t_43, t_42->len);
int64_t t_44 = ((int64_t *)t_42->p)[t_43];
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_30, 0)) tn_panic(1, 15921578297, t_41, l_30);
((int64_t *)d_30)[t_41] = t_44;
}

}

v0->f11 = v8;
v0->f12 = v9;
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(2, v6, &t_45), 0)) tn_panic(217, 15921578301, 0, 0);
tn_arr * t_46 = tn_arr_fill(t_45, &(int64_t){ INT64_C(0) }, 8, 15921578301);
static const int32_t D_47[] = { 0, 2, 8, 0 };
tn_arr * t_48 = tn_keep_made(t_46, ks, D_47);
v0->f13 = t_48;
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(2, v6, &t_49), 0)) tn_panic(217, 15921578302, 0, 0);
tn_arr * t_50 = tn_arr_fill(t_49, &(int64_t){ INT64_C(0) }, 8, 15921578302);
static const int32_t D_51[] = { 0, 2, 8, 0 };
tn_arr * t_52 = tn_keep_made(t_50, ks, D_51);
v0->f14 = t_52;
}
{
for (v11 = 0; v11 < 1; v11++) { 
f__live_ui_reader(v0, v1);
}

}

}
static void f_call_ui_reader(S_ui_reader_Reader * v0, void * v1, uint8_t v2, int64_t v3) {
uint8_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v2;
switch (t_1) {
case INT64_C(0):
{
uint8_t t_2 = ((v3 & INT64_C(1)) != INT64_C(0));
if (t_2) {
uint8_t t_3 = v0->f0;
t_2 = (!t_3);
}
v4 = t_2;
v0->f0 = ((v3 & INT64_C(1)) != INT64_C(0));
v0->f1 = ((v3 & INT64_C(2)) != INT64_C(0));
v0->f2 = ((v3 & INT64_C(4)) != INT64_C(0));
v0->f3 = ((v3 & INT64_C(8)) != INT64_C(0));
if (v4) {
v0->f4 = 0;
tn_str * t_4;
uint8_t t_5 = v0->f3;
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[45]; } s_7 = { 44, { -48,-83,-48,-70,-47,-128,-48,-80,-48,-67,-48,-67,-47,-117,-48,-71,32,-48,-76,-48,-72,-48,-70,-47,-126,-48,-66,-47,-128,32,-48,-78,-48,-70,-48,-69,-47,-114,-47,-121,-47,-111,-48,-67,0 } };
t_4 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[17]; } s_8 = { 16, { 83,99,114,101,101,110,32,114,101,97,100,101,114,32,111,110,0 } };
t_4 = ((tn_str *)&s_8);
break;
}
}
f_say_ui_tree(v1, t_4, 1);
}
break;
}
case INT64_C(1):
{
uint8_t t_9 = v0->f0;
if (t_9) {
tn_ks = ks; tn_ksd = 0;
f__update_ui_reader(v0, v1);
}
break;
}
case INT64_C(2):
{
uint8_t t_10 = v0->f0;
uint8_t t_11 = t_10;
if (t_11) {
int32_t t_12 = v0->f9;
t_11 = (t_12 > 0);
}
if (t_11) {
char *m_13 = tn_mark();
int64_t dr_14 = tn_del_in();
{
for (v5 = 0; v5 < 1; v5++) { tn_release(m_13); tn_del_round(dr_14);
tn_arr * t_15 = v0->f8;
int32_t t_16 = v0->f9;
tn_arr * t_17 = tn_arr_slice(t_15, 0, (int64_t)t_16, 1, 15921578324);
tn_str * t_18 = tn_str_bytes(t_17);
f_say_ui_tree(v1, t_18, 1);
}
tn_release(m_13); tn_del_round(dr_14);
}
 tn_del_out(dr_14);
}
break;
}
case INT64_C(3):
{
uint8_t t_19 = v0->f0;
if (t_19) {
{
for (v6 = 0; v6 < 1; v6++) { 
f__screen_ui_reader(v1);
}

}

}
break;
}
case INT64_C(4):
{
int64_t t_20 = v0->f5;
if ((v3 == t_20)) {
v0->f5 = INT64_C(0);
}
int64_t t_21 = v0->f6;
if ((v3 == t_21)) {
v0->f6 = INT64_C(0);
}
int32_t t_22 = v0->f15;
int32_t t_23 = t_22;
tn_arr *r_24 = v0->f11; int64_t l_24 = r_24 ? r_24->len : 0; void *d_24 = r_24 ? r_24->p : 0;
tn_arr *r_25 = v0->f11; int64_t l_25 = r_25 ? r_25->len : 0; void *d_25 = r_25 ? r_25->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_23, l_24) && tn_fits(INT64_C(0), 0, t_23, l_25), 1, 1.0)) {
for (v7 = 0; v7 < t_23; v7++) { 
int64_t t_26 = ((int64_t *)d_24)[(int64_t)v7];
if ((t_26 == v3)) {
int64_t t_27 = (int64_t)v7;
((int64_t *)d_25)[t_27] = INT64_C(0);
}
}
} else {
for (v7 = 0; v7 < t_23; v7++) { 
tn_arr * t_28 = v0->f11;
int64_t t_29 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 15921578329, t_29, t_28->len);
int64_t t_30 = ((int64_t *)t_28->p)[t_29];
if ((t_30 == v3)) {
tn_arr * t_31 = v0->f11;
int64_t t_32 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 15921578329, t_32, t_31->len);
((int64_t *)t_31->p)[t_32] = INT64_C(0);
}
}

}

break;
}
case INT64_C(5):
{
f__forget_all_ui_reader(v0);
break;
}
default: __builtin_unreachable();
}
}
static tn_str * f__described_ui_fit(void * v0, int64_t v1) {
tn_str * v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * t_1 = f_id_ui_tree(v0, v1);
v2 = t_1;
tn_str * t_2 = f_classes(v0, v1);
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 32,0 } };
tn_arr * t_4 = tn_split(t_2, ((tn_str *)&s_3), 16173236236);
tn_arr *x_5 = t_4;
int64_t n_5 = x_5->len;
tn_str * *p_5 = x_5->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_5 = tn_arr_new(n_5, 8, 16173236236);
#else
tn_arr *t_5 = tn_arr_new(n_5, 4, 16173236236);
#endif
tn_str * *o_5 = t_5->p;
struct c_mesh_reduce_936 c_mesh_reduce_936 = { p_5, o_5 };
if (tn_par(w_mesh_reduce_842, &c_mesh_reduce_936, sizeof c_mesh_reduce_936, n_5, 24, 0)) {
#if __SIZEOF_POINTER__ == 8
t_5->len = tn_par_pack(o_5, 8);
#else
t_5->len = tn_par_pack(o_5, 4);
#endif
} else {
int64_t k_5 = 0;
for (int64_t i_5 = 0; i_5 < n_5; i_5++) {
v3 = p_5[i_5];
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
o_5[k_5] = v3; k_5 += ((uint8_t)!tn_streq(v3, ((tn_str *)&s_6)));
}
t_5->len = k_5;
}
v4 = t_5;
tn_str * t_7 = f_tag(v0, v1);
tn_str * t_8;
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
uint8_t t_10 = ((uint8_t)!tn_streq(v2, ((tn_str *)&s_9)));
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 35,0 } };
tn_str * t_12 = tn_concat(((tn_str *)&s_11), v2);
t_8 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_8 = ((tn_str *)&s_13);
break;
}
}
tn_arr *x_14 = v4;
int64_t n_14 = x_14->len;
tn_str * *p_14 = x_14->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_14 = tn_arr_new(n_14, 8, 16173236237);
#else
tn_arr *t_14 = tn_arr_new(n_14, 4, 16173236237);
#endif
tn_str * *o_14 = t_14->p;
struct c_mesh_reduce_937 c_mesh_reduce_937 = { p_14, o_14 };
if (tn_par(w_mesh_reduce_843, &c_mesh_reduce_937, sizeof c_mesh_reduce_937, n_14, 84, 0)) {
} else {
for (int64_t i_14 = 0; i_14 < n_14; i_14++) {
v5 = p_14[i_14];
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 46,0 } };
tn_str * t_16 = tn_concat(((tn_str *)&s_15), v5);
o_14[i_14] = t_16;
}
}
static const struct { int32_t len; char d[1]; } s_17 = { 0, { 0 } };
tn_str * t_18 = tn_join(t_14, ((tn_str *)&s_17));
tn_str * t_19 = tn_concat_n((tn_str *[]){ t_7, t_8, t_18 }, 3);
return t_19;
}
static tn_str * f__path_ui_fit(void * v0, int64_t v1) {
int64_t v2;
int64_t t_1 = f_parent_ui_tree(v0, v1);
v2 = t_1;
tn_str * t_2;
uint8_t t_3 = (v2 != INT64_C(0));
if (t_3) {
tn_str * t_4 = f_tag(v0, v2);
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 98,111,100,121,0 } };
t_3 = ((uint8_t)!tn_streq(t_4, ((tn_str *)&s_5)));
}
uint8_t t_6 = t_3;
switch (t_6) {
case INT64_C(1):
{
tn_str * t_7 = f__described_ui_fit(v0, v2);
static const struct { int32_t len; char d[4]; } s_8 = { 3, { 32,62,32,0 } };
tn_str * t_9 = tn_concat(t_7, ((tn_str *)&s_8));
t_2 = t_9;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
t_2 = ((tn_str *)&s_10);
break;
}
}
tn_str * t_11 = f__described_ui_fit(v0, v1);
tn_str * t_12 = tn_concat(t_2, t_11);
return t_12;
}
static __attribute__((always_inline)) inline tn_str * f__words_ui_fit__6(void * v0, int64_t v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int own3 = 0;
int32_t t_1 = v2->len;
if ((t_1 >= 120)) {
return v2;
}
uint8_t t_2 = f_is_text_ui_tree(v0, v1);
if (t_2) {
tn_str * t_3 = f_words_ui_tree(v0, v1);
tn_str * t_4 = tn_concat(v2, t_3);
return t_4;
}
v3 = v2;
own3 = 0;
int32_t t_5 = f_children_ui_tree(v0, v1);
int32_t t_6 = t_5;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v4 = 0; v4 < t_6; v4++) { tn_release(m_7); tn_del_round(dr_8);
int64_t t_9 = f_child_ui_tree(v0, v1, v4);
own3 = 0;
tn_str * t_10 = f__words_ui_fit(v0, t_9, v3);
v3 = tn_set_in(v3, own3, t_10, &sv0); own3 = 1;
}
tn_release(m_7); tn_del_round(dr_8);
}
tn_side_exit(&sv0); tn_del_out(dr_8);
own3 = 0;
return v3;
}
static __attribute__((always_inline)) inline tn_str * f__words_ui_fit__5(void * v0, int64_t v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int own3 = 0;
int32_t t_1 = v2->len;
if ((t_1 >= 120)) {
return v2;
}
uint8_t t_2 = f_is_text_ui_tree(v0, v1);
if (t_2) {
tn_str * t_3 = f_words_ui_tree(v0, v1);
tn_str * t_4 = tn_concat(v2, t_3);
return t_4;
}
v3 = v2;
own3 = 0;
int32_t t_5 = f_children_ui_tree(v0, v1);
int32_t t_6 = t_5;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v4 = 0; v4 < t_6; v4++) { tn_release(m_7); tn_del_round(dr_8);
int64_t t_9 = f_child_ui_tree(v0, v1, v4);
own3 = 0;
tn_str * t_10 = f__words_ui_fit__6(v0, t_9, v3);
v3 = tn_set_in(v3, own3, t_10, &sv0); own3 = 1;
}
tn_release(m_7); tn_del_round(dr_8);
}
tn_side_exit(&sv0); tn_del_out(dr_8);
own3 = 0;
return v3;
}
static __attribute__((always_inline)) inline tn_str * f__words_ui_fit__4(void * v0, int64_t v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int own3 = 0;
int32_t t_1 = v2->len;
if ((t_1 >= 120)) {
return v2;
}
uint8_t t_2 = f_is_text_ui_tree(v0, v1);
if (t_2) {
tn_str * t_3 = f_words_ui_tree(v0, v1);
tn_str * t_4 = tn_concat(v2, t_3);
return t_4;
}
v3 = v2;
own3 = 0;
int32_t t_5 = f_children_ui_tree(v0, v1);
int32_t t_6 = t_5;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v4 = 0; v4 < t_6; v4++) { tn_release(m_7); tn_del_round(dr_8);
int64_t t_9 = f_child_ui_tree(v0, v1, v4);
own3 = 0;
tn_str * t_10 = f__words_ui_fit__5(v0, t_9, v3);
v3 = tn_set_in(v3, own3, t_10, &sv0); own3 = 1;
}
tn_release(m_7); tn_del_round(dr_8);
}
tn_side_exit(&sv0); tn_del_out(dr_8);
own3 = 0;
return v3;
}
static __attribute__((always_inline)) inline tn_str * f__words_ui_fit__3(void * v0, int64_t v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int own3 = 0;
int32_t t_1 = v2->len;
if ((t_1 >= 120)) {
return v2;
}
uint8_t t_2 = f_is_text_ui_tree(v0, v1);
if (t_2) {
tn_str * t_3 = f_words_ui_tree(v0, v1);
tn_str * t_4 = tn_concat(v2, t_3);
return t_4;
}
v3 = v2;
own3 = 0;
int32_t t_5 = f_children_ui_tree(v0, v1);
int32_t t_6 = t_5;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v4 = 0; v4 < t_6; v4++) { tn_release(m_7); tn_del_round(dr_8);
int64_t t_9 = f_child_ui_tree(v0, v1, v4);
own3 = 0;
tn_str * t_10 = f__words_ui_fit__4(v0, t_9, v3);
v3 = tn_set_in(v3, own3, t_10, &sv0); own3 = 1;
}
tn_release(m_7); tn_del_round(dr_8);
}
tn_side_exit(&sv0); tn_del_out(dr_8);
own3 = 0;
return v3;
}
static __attribute__((always_inline)) inline tn_str * f__words_ui_fit__2(void * v0, int64_t v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int own3 = 0;
int32_t t_1 = v2->len;
if ((t_1 >= 120)) {
return v2;
}
uint8_t t_2 = f_is_text_ui_tree(v0, v1);
if (t_2) {
tn_str * t_3 = f_words_ui_tree(v0, v1);
tn_str * t_4 = tn_concat(v2, t_3);
return t_4;
}
v3 = v2;
own3 = 0;
int32_t t_5 = f_children_ui_tree(v0, v1);
int32_t t_6 = t_5;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v4 = 0; v4 < t_6; v4++) { tn_release(m_7); tn_del_round(dr_8);
int64_t t_9 = f_child_ui_tree(v0, v1, v4);
own3 = 0;
tn_str * t_10 = f__words_ui_fit__3(v0, t_9, v3);
v3 = tn_set_in(v3, own3, t_10, &sv0); own3 = 1;
}
tn_release(m_7); tn_del_round(dr_8);
}
tn_side_exit(&sv0); tn_del_out(dr_8);
own3 = 0;
return v3;
}
static __attribute__((always_inline)) inline tn_str * f__words_ui_fit__1(void * v0, int64_t v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int own3 = 0;
int32_t t_1 = v2->len;
if ((t_1 >= 120)) {
return v2;
}
uint8_t t_2 = f_is_text_ui_tree(v0, v1);
if (t_2) {
tn_str * t_3 = f_words_ui_tree(v0, v1);
tn_str * t_4 = tn_concat(v2, t_3);
return t_4;
}
v3 = v2;
own3 = 0;
int32_t t_5 = f_children_ui_tree(v0, v1);
int32_t t_6 = t_5;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v4 = 0; v4 < t_6; v4++) { tn_release(m_7); tn_del_round(dr_8);
int64_t t_9 = f_child_ui_tree(v0, v1, v4);
own3 = 0;
tn_str * t_10 = f__words_ui_fit__2(v0, t_9, v3);
v3 = tn_set_in(v3, own3, t_10, &sv0); own3 = 1;
}
tn_release(m_7); tn_del_round(dr_8);
}
tn_side_exit(&sv0); tn_del_out(dr_8);
own3 = 0;
return v3;
}
static tn_str * f__words_ui_fit(void * v0, int64_t v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int own3 = 0;
int32_t t_1 = v2->len;
if ((t_1 >= 120)) {
return v2;
}
uint8_t t_2 = f_is_text_ui_tree(v0, v1);
if (t_2) {
tn_str * t_3 = f_words_ui_tree(v0, v1);
tn_str * t_4 = tn_concat(v2, t_3);
return t_4;
}
v3 = v2;
own3 = 0;
int32_t t_5 = f_children_ui_tree(v0, v1);
int32_t t_6 = t_5;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v4 = 0; v4 < t_6; v4++) { tn_release(m_7); tn_del_round(dr_8);
int64_t t_9 = f_child_ui_tree(v0, v1, v4);
own3 = 0;
tn_str * t_10 = f__words_ui_fit__1(v0, t_9, v3);
v3 = tn_set_in(v3, own3, t_10, &sv0); own3 = 1;
}
tn_release(m_7); tn_del_round(dr_8);
}
tn_side_exit(&sv0); tn_del_out(dr_8);
own3 = 0;
return v3;
}
static tn_str * f_shortened(tn_str * v0) {
tn_str * v1;
tn_str * v2;
tn_str * v3;
int32_t v4;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 10,0 } };
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 32,0 } };
tn_str * t_3 = tn_replace(v0, ((tn_str *)&s_1), ((tn_str *)&s_2), 16173236258);
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 9,0 } };
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 32,0 } };
tn_str * t_6 = tn_replace(t_3, ((tn_str *)&s_4), ((tn_str *)&s_5), 16173236258);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 13,0 } };
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 32,0 } };
tn_str * t_9 = tn_replace(t_6, ((tn_str *)&s_7), ((tn_str *)&s_8), 16173236258);
v1 = t_9;
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 32,0 } };
tn_arr * t_11 = tn_split(v1, ((tn_str *)&s_10), 16173236259);
tn_arr *x_12 = t_11;
int64_t n_12 = x_12->len;
tn_str * *p_12 = x_12->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_12 = tn_arr_new(n_12, 8, 16173236259);
#else
tn_arr *t_12 = tn_arr_new(n_12, 4, 16173236259);
#endif
tn_str * *o_12 = t_12->p;
struct c_mesh_reduce_938 c_mesh_reduce_938 = { p_12, o_12 };
if (tn_par(w_mesh_reduce_844, &c_mesh_reduce_938, sizeof c_mesh_reduce_938, n_12, 24, 0)) {
#if __SIZEOF_POINTER__ == 8
t_12->len = tn_par_pack(o_12, 8);
#else
t_12->len = tn_par_pack(o_12, 4);
#endif
} else {
int64_t k_12 = 0;
for (int64_t i_12 = 0; i_12 < n_12; i_12++) {
v2 = p_12[i_12];
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
o_12[k_12] = v2; k_12 += ((uint8_t)!tn_streq(v2, ((tn_str *)&s_13)));
}
t_12->len = k_12;
}
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 32,0 } };
tn_str * t_15 = tn_join(t_12, ((tn_str *)&s_14));
v3 = t_15;
int32_t t_16 = v3->len;
if ((t_16 <= 100)) {
return v3;
}
v4 = (100 - 3);
for (;;) { 
uint8_t t_17 = (v4 > 0);
if (t_17) {
int64_t t_18 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 16173236262, t_18, v3->len);
int32_t t_19 = (uint8_t)v3->d[t_18];
t_17 = ((t_19 & 192) == 128);
}
if (!t_17) break;
v4 = (v4 - 1);
}


tn_str * t_20 = tn_slice(v3, 0, (int64_t)v4, 16173236263);
static const struct { int32_t len; char d[4]; } s_21 = { 3, { 46,46,46,0 } };
tn_str * t_22 = tn_concat(t_20, ((tn_str *)&s_21));
return t_22;
}
static inline uint8_t f__sticks_out(tn_arr * v0, float v1, float v2, float v3, float v4, float v5, float v6, uint8_t v7, uint8_t v8) {
uint8_t t_1 = v7;
if (t_1) {
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16173236268, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
uint8_t t_4 = ((uint8_t)tn_lt_f32(t_3, (v3 - (1.0f))));
if (!t_4) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16173236268, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16173236268, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
t_4 = ((uint8_t)tn_lt_f32((v5 + (1.0f)), ((t_6 + t_8) + v1)));
}
t_1 = t_4;
}
uint8_t t_9 = t_1;
if (!t_9) {
uint8_t t_10 = v8;
if (t_10) {
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 16173236268, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
uint8_t t_13 = ((uint8_t)tn_lt_f32(t_12, (v4 - (1.0f))));
if (!t_13) {
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 16173236268, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
int64_t t_16 = (int64_t)3;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 16173236268, t_16, v0->len);
float t_17 = ((float *)v0->p)[t_16];
t_13 = ((uint8_t)tn_lt_f32((v6 + (1.0f)), ((t_15 + t_17) + v2)));
}
t_10 = t_13;
}
t_9 = t_10;
}
return t_9;
}
static inline uint8_t f__is_cut(void * v0, int64_t v1, tn_arr * v2, float v3, float v4, tn_arr * v5) {
uint8_t v6;
uint8_t v7;
int64_t v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
float v12;
float v13;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16173236272, t_2, v2->len);
float t_3 = ((float *)v2->p)[t_2];
uint8_t t_4 = ((uint8_t)tn_lt_f32((0.0f), t_3));
if (t_4) {
int64_t t_5 = (int64_t)3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16173236272, t_5, v2->len);
float t_6 = ((float *)v2->p)[t_5];
t_4 = ((uint8_t)tn_lt_f32((0.0f), t_6));
}
if ((!t_4)) {
uint8_t t_7 = 0;
tn_release(mark); tn_del_out(dr_1); return t_7;
}
v6 = 1;
v7 = 1;
int64_t t_8 = f_parent_ui_tree(v0, v1);
v8 = t_8;
for (;;) { 
if (!(v8 != INT64_C(0))) break;
int32_t t_9 = f_flows_ui_tree(v0, v8);
v9 = t_9;
uint8_t t_10 = v6;
if (t_10) {
uint8_t t_11 = f_scrolls((v9 % 4));
t_10 = (!t_11);
}
v6 = t_10;
uint8_t t_12 = v7;
if (t_12) {
uint8_t t_13 = f_scrolls((v9 / 4));
t_12 = (!t_13);
}
v7 = t_12;
int64_t t_14 = f_parent_ui_tree(v0, v8);
v8 = t_14;
}


int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v5->len, 0)) tn_panic(1, 16173236283, t_15, v5->len);
float t_16 = ((float *)v5->p)[t_15];
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v5->len, 0)) tn_panic(1, 16173236283, t_17, v5->len);
float t_18 = ((float *)v5->p)[t_17];
uint8_t t_19 = f__sticks_out(v2, v3, v4, (0.0f), (0.0f), t_16, t_18, v6, v7);
if (t_19) {
uint8_t t_20 = 1;
tn_release(mark); tn_del_out(dr_1); return t_20;
}
tn_arr * t_21 = tn_arr_fill(12, &(float){ (0.0f) }, 4, 16173236284);
v10 = t_21;
int64_t t_22 = f_parent_ui_tree(v0, v1);
v8 = t_22;
int64_t l_23 = v10->len; void *d_23 = (void *)v10->p;
for (;;) { 
if (!(v8 != INT64_C(0))) break;
int32_t t_24 = f_flows_ui_tree(v0, v8);
v11 = t_24;
if ((v11 != 0)) {
f_places_ui_tree(v0, v8, v10);
int64_t t_25 = (int64_t)4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_23, 0)) tn_panic(1, 16173236290, t_25, l_23);
float t_26 = ((float *)d_23)[t_25];
v12 = t_26;
int64_t t_27 = (int64_t)5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_23, 0)) tn_panic(1, 16173236291, t_27, l_23);
float t_28 = ((float *)d_23)[t_27];
v13 = t_28;
int64_t t_29 = (int64_t)6;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_23, 0)) tn_panic(1, 16173236292, t_29, l_23);
float t_30 = ((float *)d_23)[t_29];
int64_t t_31 = (int64_t)7;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_23, 0)) tn_panic(1, 16173236292, t_31, l_23);
float t_32 = ((float *)d_23)[t_31];
uint8_t t_33 = f_scrolls((v11 % 4));
uint8_t t_34 = f_scrolls((v11 / 4));
uint8_t t_35 = f__sticks_out(v2, v3, v4, v12, v13, (v12 + t_30), (v13 + t_32), (!t_33), (!t_34));
if (t_35) {
uint8_t t_36 = 1;
tn_release(mark); tn_del_out(dr_1); return t_36;
}
}
int64_t t_37 = f_parent_ui_tree(v0, v8);
v8 = t_37;
}


uint8_t t_38 = 0;
tn_release(mark); tn_del_out(dr_1); return t_38;
}
static void f__check_ui_fit(void * v0, int64_t v1, int64_t v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
tn_arr * v6;
float v7;
float v8;
uint8_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_shown_ui_tree(v0, v2, 1);
if ((!t_1)) {
return;
}
int32_t t_2 = f_flows_ui_tree(v0, v2);
v5 = t_2;
tn_arr * t_3 = tn_arr_fill(12, &(float){ (0.0f) }, 4, 16173236302);
v6 = t_3;
f_places_ui_tree(v0, v2, v6);
float t_4;
uint8_t t_5 = f_scrolls((v5 % 4));
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = (0.0f);
break;
}
default: {
int64_t t_7 = (int64_t)10;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v6->len, 0)) tn_panic(1, 16173236304, t_7, v6->len);
float t_8 = ((float *)v6->p)[t_7];
int64_t t_9 = (int64_t)8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v6->len, 0)) tn_panic(1, 16173236304, t_9, v6->len);
float t_10 = ((float *)v6->p)[t_9];
float t_11 = tn_max_f32((t_8 - t_10), (0.0f));
t_4 = t_11;
break;
}
}
v7 = t_4;
float t_12;
uint8_t t_13 = f_scrolls((v5 / 4));
uint8_t t_14 = t_13;
switch (t_14) {
case INT64_C(1):
{
t_12 = (0.0f);
break;
}
default: {
int64_t t_15 = (int64_t)11;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v6->len, 0)) tn_panic(1, 16173236305, t_15, v6->len);
float t_16 = ((float *)v6->p)[t_15];
int64_t t_17 = (int64_t)9;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v6->len, 0)) tn_panic(1, 16173236305, t_17, v6->len);
float t_18 = ((float *)v6->p)[t_17];
float t_19 = tn_max_f32((t_16 - t_18), (0.0f));
t_12 = t_19;
break;
}
}
v8 = t_12;
uint8_t t_20 = f__is_cut(v0, v2, v6, v7, v8, v3);
v9 = t_20;
uint8_t t_21 = (v7 <= (1.0f));
if (t_21) {
t_21 = (v8 <= (1.0f));
}
uint8_t t_22 = t_21;
if (t_22) {
t_22 = (!v9);
}
if (t_22) {
return;
}
tn_str * t_23 = f_source_ui_tree(v0, v1);
tn_str * t_24 = tn_keep_ks(t_23, ks);
tn_str * t_25 = f__path_ui_fit(v0, v2);
tn_str * t_26 = tn_keep_ks(t_25, ks);
static const struct { int32_t len; char d[1]; } s_27 = { 0, { 0 } };
tn_str * t_28 = f__words_ui_fit(v0, v2, ((tn_str *)&s_27));
tn_str * t_29 = f_shortened(t_28);
tn_str * t_30 = tn_keep_ks(t_29, ks);
float t_31;
uint8_t t_32 = (v7 > (1.0f));
switch (t_32) {
case INT64_C(1):
{
t_31 = v7;
break;
}
default: {
t_31 = (0.0f);
break;
}
}
float t_33;
uint8_t t_34 = (v8 > (1.0f));
switch (t_34) {
case INT64_C(1):
{
t_33 = v8;
break;
}
default: {
t_33 = (0.0f);
break;
}
}
S_ui_fit_Tight * t_35 = tn_alloc_in(ks, sizeof(S_ui_fit_Tight));
t_35->f0 = t_24;
t_35->f1 = t_26;
t_35->f2 = t_30;
t_35->f3 = t_31;
t_35->f4 = t_33;
t_35->f5 = v9;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, ks);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, ks);
#endif
((S_ui_fit_Tight * *)v4->p)[v4->len++] = t_35;
}
static __attribute__((always_inline)) inline void f__boxes_ui_fit__6(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_text_ui_tree(v0, v2);
if ((!t_1)) {
int32_t t_2 = f_children_ui_tree(v0, v2);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = f_child_ui_tree(v0, v2, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__boxes_ui_fit(v0, v1, t_6, v3);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return;
}
tn_str * t_7 = f_words_ui_tree(v0, v2);
tn_str * t_8 = f_shortened(t_7);
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)))) {
return;
}
int64_t t_10 = f_parent_ui_tree(v0, v2);
v5 = t_10;
for (;;) { 
uint8_t t_11 = (v5 != INT64_C(0));
if (t_11) {
t_11 = (v5 != v1);
}
uint8_t t_12 = t_11;
if (t_12) {
uint8_t t_13 = f_is_inline(v0, v5);
t_12 = t_13;
}
if (!t_12) break;
int64_t t_14 = f_parent_ui_tree(v0, v5);
v5 = t_14;
}


uint8_t t_15 = (v5 != INT64_C(0));
if (t_15) {
t_15 = (v5 != v1);
}
uint8_t t_16 = t_15;
if (t_16) {
int32_t t_17 = (int32_t)tn_index_i64(v3, (int64_t)v5);
t_16 = (t_17 < 0);
}
if (t_16) {
tn_del_alive(v3, 0, 16173236320);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
((int64_t *)v3->p)[v3->len++] = v5;
}
}
static __attribute__((always_inline)) inline void f__boxes_ui_fit__5(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_text_ui_tree(v0, v2);
if ((!t_1)) {
int32_t t_2 = f_children_ui_tree(v0, v2);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = f_child_ui_tree(v0, v2, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__boxes_ui_fit__6(v0, v1, t_6, v3);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return;
}
tn_str * t_7 = f_words_ui_tree(v0, v2);
tn_str * t_8 = f_shortened(t_7);
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)))) {
return;
}
int64_t t_10 = f_parent_ui_tree(v0, v2);
v5 = t_10;
for (;;) { 
uint8_t t_11 = (v5 != INT64_C(0));
if (t_11) {
t_11 = (v5 != v1);
}
uint8_t t_12 = t_11;
if (t_12) {
uint8_t t_13 = f_is_inline(v0, v5);
t_12 = t_13;
}
if (!t_12) break;
int64_t t_14 = f_parent_ui_tree(v0, v5);
v5 = t_14;
}


uint8_t t_15 = (v5 != INT64_C(0));
if (t_15) {
t_15 = (v5 != v1);
}
uint8_t t_16 = t_15;
if (t_16) {
int32_t t_17 = (int32_t)tn_index_i64(v3, (int64_t)v5);
t_16 = (t_17 < 0);
}
if (t_16) {
tn_del_alive(v3, 0, 16173236320);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
((int64_t *)v3->p)[v3->len++] = v5;
}
}
static __attribute__((always_inline)) inline void f__boxes_ui_fit__4(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_text_ui_tree(v0, v2);
if ((!t_1)) {
int32_t t_2 = f_children_ui_tree(v0, v2);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = f_child_ui_tree(v0, v2, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__boxes_ui_fit__5(v0, v1, t_6, v3);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return;
}
tn_str * t_7 = f_words_ui_tree(v0, v2);
tn_str * t_8 = f_shortened(t_7);
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)))) {
return;
}
int64_t t_10 = f_parent_ui_tree(v0, v2);
v5 = t_10;
for (;;) { 
uint8_t t_11 = (v5 != INT64_C(0));
if (t_11) {
t_11 = (v5 != v1);
}
uint8_t t_12 = t_11;
if (t_12) {
uint8_t t_13 = f_is_inline(v0, v5);
t_12 = t_13;
}
if (!t_12) break;
int64_t t_14 = f_parent_ui_tree(v0, v5);
v5 = t_14;
}


uint8_t t_15 = (v5 != INT64_C(0));
if (t_15) {
t_15 = (v5 != v1);
}
uint8_t t_16 = t_15;
if (t_16) {
int32_t t_17 = (int32_t)tn_index_i64(v3, (int64_t)v5);
t_16 = (t_17 < 0);
}
if (t_16) {
tn_del_alive(v3, 0, 16173236320);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
((int64_t *)v3->p)[v3->len++] = v5;
}
}
static __attribute__((always_inline)) inline void f__boxes_ui_fit__3(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_text_ui_tree(v0, v2);
if ((!t_1)) {
int32_t t_2 = f_children_ui_tree(v0, v2);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = f_child_ui_tree(v0, v2, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__boxes_ui_fit__4(v0, v1, t_6, v3);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return;
}
tn_str * t_7 = f_words_ui_tree(v0, v2);
tn_str * t_8 = f_shortened(t_7);
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)))) {
return;
}
int64_t t_10 = f_parent_ui_tree(v0, v2);
v5 = t_10;
for (;;) { 
uint8_t t_11 = (v5 != INT64_C(0));
if (t_11) {
t_11 = (v5 != v1);
}
uint8_t t_12 = t_11;
if (t_12) {
uint8_t t_13 = f_is_inline(v0, v5);
t_12 = t_13;
}
if (!t_12) break;
int64_t t_14 = f_parent_ui_tree(v0, v5);
v5 = t_14;
}


uint8_t t_15 = (v5 != INT64_C(0));
if (t_15) {
t_15 = (v5 != v1);
}
uint8_t t_16 = t_15;
if (t_16) {
int32_t t_17 = (int32_t)tn_index_i64(v3, (int64_t)v5);
t_16 = (t_17 < 0);
}
if (t_16) {
tn_del_alive(v3, 0, 16173236320);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
((int64_t *)v3->p)[v3->len++] = v5;
}
}
static __attribute__((always_inline)) inline void f__boxes_ui_fit__2(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_text_ui_tree(v0, v2);
if ((!t_1)) {
int32_t t_2 = f_children_ui_tree(v0, v2);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = f_child_ui_tree(v0, v2, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__boxes_ui_fit__3(v0, v1, t_6, v3);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return;
}
tn_str * t_7 = f_words_ui_tree(v0, v2);
tn_str * t_8 = f_shortened(t_7);
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)))) {
return;
}
int64_t t_10 = f_parent_ui_tree(v0, v2);
v5 = t_10;
for (;;) { 
uint8_t t_11 = (v5 != INT64_C(0));
if (t_11) {
t_11 = (v5 != v1);
}
uint8_t t_12 = t_11;
if (t_12) {
uint8_t t_13 = f_is_inline(v0, v5);
t_12 = t_13;
}
if (!t_12) break;
int64_t t_14 = f_parent_ui_tree(v0, v5);
v5 = t_14;
}


uint8_t t_15 = (v5 != INT64_C(0));
if (t_15) {
t_15 = (v5 != v1);
}
uint8_t t_16 = t_15;
if (t_16) {
int32_t t_17 = (int32_t)tn_index_i64(v3, (int64_t)v5);
t_16 = (t_17 < 0);
}
if (t_16) {
tn_del_alive(v3, 0, 16173236320);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
((int64_t *)v3->p)[v3->len++] = v5;
}
}
static __attribute__((always_inline)) inline void f__boxes_ui_fit__1(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_text_ui_tree(v0, v2);
if ((!t_1)) {
int32_t t_2 = f_children_ui_tree(v0, v2);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = f_child_ui_tree(v0, v2, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__boxes_ui_fit__2(v0, v1, t_6, v3);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return;
}
tn_str * t_7 = f_words_ui_tree(v0, v2);
tn_str * t_8 = f_shortened(t_7);
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)))) {
return;
}
int64_t t_10 = f_parent_ui_tree(v0, v2);
v5 = t_10;
for (;;) { 
uint8_t t_11 = (v5 != INT64_C(0));
if (t_11) {
t_11 = (v5 != v1);
}
uint8_t t_12 = t_11;
if (t_12) {
uint8_t t_13 = f_is_inline(v0, v5);
t_12 = t_13;
}
if (!t_12) break;
int64_t t_14 = f_parent_ui_tree(v0, v5);
v5 = t_14;
}


uint8_t t_15 = (v5 != INT64_C(0));
if (t_15) {
t_15 = (v5 != v1);
}
uint8_t t_16 = t_15;
if (t_16) {
int32_t t_17 = (int32_t)tn_index_i64(v3, (int64_t)v5);
t_16 = (t_17 < 0);
}
if (t_16) {
tn_del_alive(v3, 0, 16173236320);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
((int64_t *)v3->p)[v3->len++] = v5;
}
}
static void f__boxes_ui_fit(void * v0, int64_t v1, int64_t v2, tn_arr * v3) {
int32_t v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_text_ui_tree(v0, v2);
if ((!t_1)) {
int32_t t_2 = f_children_ui_tree(v0, v2);
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v4 = 0; v4 < t_3; v4++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_6 = f_child_ui_tree(v0, v2, v4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__boxes_ui_fit__1(v0, v1, t_6, v3);
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
return;
}
tn_str * t_7 = f_words_ui_tree(v0, v2);
tn_str * t_8 = f_shortened(t_7);
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_8, ((tn_str *)&s_9)))) {
return;
}
int64_t t_10 = f_parent_ui_tree(v0, v2);
v5 = t_10;
for (;;) { 
uint8_t t_11 = (v5 != INT64_C(0));
if (t_11) {
t_11 = (v5 != v1);
}
uint8_t t_12 = t_11;
if (t_12) {
uint8_t t_13 = f_is_inline(v0, v5);
t_12 = t_13;
}
if (!t_12) break;
int64_t t_14 = f_parent_ui_tree(v0, v5);
v5 = t_14;
}


uint8_t t_15 = (v5 != INT64_C(0));
if (t_15) {
t_15 = (v5 != v1);
}
uint8_t t_16 = t_15;
if (t_16) {
int32_t t_17 = (int32_t)tn_index_i64(v3, (int64_t)v5);
t_16 = (t_17 < 0);
}
if (t_16) {
tn_del_alive(v3, 0, 16173236320);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
((int64_t *)v3->p)[v3->len++] = v5;
}
}
static tn_arr * f_tight_texts(void * v0) {
tn_arr * v1;
tn_arr * v2;
int32_t v3;
int64_t v4;
tn_arr * v5;
int32_t v6;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 16173236324);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 16173236324);
#endif
v1 = t_1;
tn_arr * t_2 = tn_del_arr_new(0, 2, 4, 5139, 16173236325);
((float *)t_2->p)[0] = (0.0f);
((float *)t_2->p)[1] = (0.0f);
v2 = t_2;
f_screen_ui_tree(v0, v2);
int32_t t_3 = f_documents_ui_tree(v0);
int32_t t_4 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
{
for (v3 = 0; v3 < t_4; v3++) { tn_release(m_5); tn_del_round(dr_6);
int64_t t_7 = f_document_ui_tree(v0, v3);
v4 = t_7;
uint8_t t_8 = (v4 == INT64_C(0));
if (!t_8) {
uint8_t t_9 = f_is_shown_ui_tree(v0, v4, 0);
t_8 = (!t_9);
}
if (t_8) {
continue;
}
tn_arr * t_10 = tn_del_arr_new(0, 0, 8, 5140, 16173236330);
v5 = t_10;
f__boxes_ui_fit(v0, v4, v4, v5);
int32_t t_11 = v5->len;
int32_t t_12 = t_11;
tn_side sv1; tn_side_enter(&sv1);
char *m_13 = tn_mark();
int64_t dr_14 = tn_del_in();
{
for (v6 = 0; v6 < t_12; v6++) { tn_release(m_13); tn_del_round(dr_14);
int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v5->len, 0)) tn_panic(1, 16173236332, t_15, v5->len);
int64_t t_16 = ((int64_t *)v5->p)[t_15];
tn_ks = &sv0; tn_ksd = 0;
f__check_ui_fit(v0, v4, t_16, v2, v1);
}
tn_release(m_13); tn_del_round(dr_14);
}
tn_side_exit(&sv1); tn_del_out(dr_14);
}
tn_release(m_5); tn_del_round(dr_6);
}
tn_side_exit(&sv0); tn_del_out(dr_6);
return v1;
}
static inline tn_str * f__name_ui_tree(void * v0, int32_t v1, int64_t v2, int64_t v3) { return tn_from_cstr(x_nemi_gpu_name(v0, v1, v2, v3)); }
static inline tn_str * f__word_ui_tree(void * v0, int32_t v1, int64_t v2, tn_str * v3) { char b3[64]; char *s3 = tn_cstr_at(v3, b3, 3); return tn_from_cstr(x_nemi_gpu_word(v0, v1, v2, s3)); }
static inline int64_t f__tell_ui_tree(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_str * v4) { char b4[64]; char *s4 = tn_cstr_at(v4, b4, 4); return x_nemi_gpu_tell(v0, v1, v2, v3, s4); }
static inline int32_t f_documents_ui_tree(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 0, INT64_C(0), INT64_C(0));
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21256732710, t_1, 4);
return ((int32_t)t_1);
}
static inline int64_t f_document_ui_tree(void * v0, int32_t v1) {
int64_t t_1 = f_ask_gpu(v0, 1, ((int64_t)((int64_t)v1)), INT64_C(0));
return t_1;
}
static inline int64_t f_focus_ui_tree(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 2, INT64_C(0), INT64_C(0));
return t_1;
}
static inline int64_t f_hover(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 3, INT64_C(0), INT64_C(0));
return t_1;
}
static inline int64_t f_parent_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 5, v1, INT64_C(0));
return t_1;
}
static inline int32_t f_children_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 6, v1, INT64_C(0));
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21256732720, t_1, 4);
return ((int32_t)t_1);
}
static inline int64_t f_child_ui_tree(void * v0, int64_t v1, int32_t v2) {
int64_t t_1 = f_ask_gpu(v0, 7, v1, ((int64_t)((int64_t)v2)));
return t_1;
}
static inline int64_t f_owner_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 8, v1, INT64_C(0));
return t_1;
}
static inline int64_t f_by_id(void * v0, int64_t v1, tn_str * v2) {
int64_t t_1;
uint8_t t_2 = (v1 == INT64_C(0));
switch (t_2) {
case INT64_C(1):
{
t_1 = ((int64_t)INT64_C(0));
break;
}
default: {
int64_t t_3 = f__tell_ui_tree(v0, 9, v1, INT64_C(0), v2);
t_1 = t_3;
break;
}
}
return t_1;
}
static inline uint8_t f_is_text_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 10, v1, INT64_C(0));
return (t_1 != INT64_C(0));
}
static inline uint8_t f_is_inline(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 27, v1, INT64_C(0));
return (t_1 != INT64_C(0));
}
static tn_str * f_tag(void * v0, int64_t v1) {
tn_str * t_1 = f__name_ui_tree(v0, 11, v1, INT64_C(0));
return t_1;
}
static tn_str * f_id_ui_tree(void * v0, int64_t v1) {
tn_str * t_1 = f__name_ui_tree(v0, 12, v1, INT64_C(0));
return t_1;
}
static tn_str * f_classes(void * v0, int64_t v1) {
tn_str * t_1 = f__name_ui_tree(v0, 13, v1, INT64_C(0));
return t_1;
}
static tn_str * f_source_ui_tree(void * v0, int64_t v1) {
tn_str * t_1 = f__name_ui_tree(v0, 14, v1, INT64_C(0));
return t_1;
}
static tn_str * f_words_ui_tree(void * v0, int64_t v1) {
tn_str * t_1 = f__name_ui_tree(v0, 15, v1, INT64_C(0));
return t_1;
}
static tn_str * f_attribute_ui_tree(void * v0, int64_t v1, tn_str * v2) {
tn_str * t_1 = f__word_ui_tree(v0, 16, v1, v2);
return t_1;
}
static inline uint8_t f_has_ui_tree(void * v0, int64_t v1, tn_str * v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f__tell_ui_tree(v0, 17, v1, INT64_C(0), v2);
uint8_t t_3 = (t_2 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_3;
}
static inline uint8_t f_is_shown_ui_tree(void * v0, int64_t v1, uint8_t v2) {
int64_t t_1 = f_yes_gpu(v2);
int64_t t_2 = f_ask_gpu(v0, 18, v1, t_1);
return (t_2 != INT64_C(0));
}
static inline int32_t f_flows_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 19, v1, INT64_C(0));
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21256732754, t_1, 4);
return ((int32_t)t_1);
}
static inline uint8_t f_scrolls(int32_t v0) {
return (v0 > 1);
}
static void f_places_ui_tree(void * v0, int64_t v1, tn_arr * v2) {
void * t_1 = f_inside_floats(v2, INT64_C(0));
int64_t t_2 = f_data_at(v0, 20, v1, INT64_C(0), t_1, (INT64_C(4) * INT64_C(12)));
}
static void f_screen_ui_tree(void * v0, tn_arr * v1) {
void * t_1 = f_inside_floats(v1, INT64_C(0));
int64_t t_2 = f_data_at(v0, 4, INT64_C(0), INT64_C(0), t_1, INT64_C(8));
}
static inline int32_t f_form_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 21, v1, INT64_C(0));
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21256732777, t_1, 4);
return ((int32_t)t_1);
}
static inline uint8_t f_is_off(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 22, v1, INT64_C(0));
return (t_1 != INT64_C(0));
}
static tn_str * f_value_ui_tree(void * v0, int64_t v1) {
tn_str * t_1 = f__name_ui_tree(v0, 23, v1, INT64_C(0));
return t_1;
}
static tn_str * f_amount_ui_tree(void * v0, int64_t v1) {
tn_str * t_1 = f__name_ui_tree(v0, 23, v1, INT64_C(1));
return t_1;
}
static inline int64_t f_chosen_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 24, v1, INT64_C(0));
return t_1;
}
static tn_arr * f_find_all(void * v0, int64_t v1, tn_str * v2) {
int32_t v3;
tn_arr * v4;
int32_t v5;
int64_t t_1 = f__tell_ui_tree(v0, 25, v1, INT64_C(-1), v2);
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21256732790, t_1, 4);
v3 = ((int32_t)t_1);
tn_arr * t_2 = tn_arr_fill(v3, &(int64_t){ INT64_C(0) }, 8, 21256732791);
v4 = t_2;
int32_t t_3 = v3;
int64_t l_4 = v4->len; void *d_4 = (void *)v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
for (v5 = 0; v5 < t_3; v5++) { 
int64_t t_5 = (int64_t)v5;
int64_t t_6 = f_ask_gpu(v0, 25, INT64_C(0), ((int64_t)((int64_t)v5)));
((int64_t *)d_4)[t_5] = t_6;
}
} else {
for (v5 = 0; v5 < t_3; v5++) { 
int64_t t_7 = (int64_t)v5;
int64_t t_8 = f_ask_gpu(v0, 25, INT64_C(0), ((int64_t)((int64_t)v5)));
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_4, 0)) tn_panic(1, 21256732792, t_7, l_4);
((int64_t *)d_4)[t_7] = t_8;
}

}

return v4;
}
static void f_say_ui_tree(void * v0, tn_str * v1, uint8_t v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f_yes_gpu(v2);
int64_t t_3 = f__tell_ui_tree(v0, 26, INT64_C(0), t_2, v1);
tn_release(mark); tn_del_out(dr_1);
}
static void f_reader_of_lambda(void * v0, uint8_t v1, int64_t v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_ui_reader_Reader * t_1 = *(S_ui_reader_Reader * *)((char *)v0 + 8);
#if __SIZEOF_POINTER__ == 8
void * t_2 = *(void * *)((char *)v0 + 16);
#else
void * t_2 = *(void * *)((char *)v0 + 12);
#endif
tn_ks = ks; tn_ksd = 0;
f_call_ui_reader(t_1, t_2, v1, v2);
}
typedef uint8_t ReaderDo;
enum { ReaderDo_SET = 0, ReaderDo_UPDATE = 1, ReaderDo_AGAIN = 2, ReaderDo_SCREEN = 3, ReaderDo_FORGET = 4, ReaderDo_RESET = 5 };
#ifndef FL_TYPE_fl_fn_ReaderDo_long__void
#define FL_TYPE_fl_fn_ReaderDo_long__void
typedef struct { void (*fn)(void *ctx, ReaderDo, int64_t); void *ctx; } fl_fn_ReaderDo_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ReaderDo_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str_str_f32_f32_bool__void
#define FL_TYPE_fl_fn_str_str_str_f32_f32_bool__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str, fl_str, float, float, bool); void *ctx; } fl_fn_str_str_str_f32_f32_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_str_f32_f32_bool__void) == FL_ALIGNOF(void *));
#endif
fl_fn_ReaderDo_long__void nemi_fdg_ui_reader(void *tree);
void nemi_fdg_ui_tight(void *tree, fl_fn_str_str_str_f32_f32_bool__void tell);
static void fl_shim_fa8d340f(void *ctx, ReaderDo a0, int64_t a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		((void (*)(void *, uint8_t, int64_t))*(void **)ctx)(ctx, (uint8_t)(a0), (int64_t)(a1));
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
static void fl_tramp_0155cf11(void *self, tn_str * b0, tn_str * b1, tn_str * b2, float b3, float b4, uint8_t b5) {
	((void (*)(void *, fl_str, fl_str, fl_str, float, float, bool))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len }, (fl_str){ tn_lib_cstr(b1), (b1)->len }, (fl_str){ tn_lib_cstr(b2), (b2)->len }, (float)(b3), (float)(b4), ((b5) != 0));
}
__attribute__((visibility("default"))) fl_fn_ReaderDo_long__void nemi_fdg_ui_reader(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * x = f_reader_of(q0);
		tn_lib_ok();
		fl_fn_ReaderDo_long__void r = (fl_fn_ReaderDo_long__void){ fl_shim_fa8d340f, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_ReaderDo_long__void r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_ui_tight(void *fl_a0, fl_fn_str_str_str_f32_f32_bool__void fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q1 = tn_lib_closure((void *)fl_tramp_0155cf11, (void *)(fl_a1).fn, (fl_a1).ctx);
		f_tight(q0, q1);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
