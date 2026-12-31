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
typedef struct S_gpu_Gpu S_gpu_Gpu;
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
typedef struct S_gpu_draw_TextureDesc S_gpu_draw_TextureDesc;
typedef struct S_gpu_draw_Region S_gpu_draw_Region;
typedef struct S_trees_Spot S_trees_Spot;
typedef struct S_image_upload_PictureFacts S_image_upload_PictureFacts;
typedef struct S_ktx2_check_Ktx2Source S_ktx2_check_Ktx2Source;
typedef struct S_model_batching_TechniqueRule S_model_batching_TechniqueRule;
typedef struct S_model_batching_CardWish S_model_batching_CardWish;
typedef struct S_model_batching_BatchingRules S_model_batching_BatchingRules;
typedef struct S_model_batching_BatchingHost S_model_batching_BatchingHost;
typedef struct S_model_upload_ModelFaces S_model_upload_ModelFaces;
typedef struct S_model_upload_PictureUses S_model_upload_PictureUses;
typedef struct S_model_upload_PictureKeeps S_model_upload_PictureKeeps;
typedef struct S_model_upload_HeightRoom S_model_upload_HeightRoom;
typedef struct S_0globals S_0globals;
typedef struct { int32_t tag; } tn_enum;
struct S_real_Float { double f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Float) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Float, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Float) == 8, "layout");
#endif
struct S_gpu_draw_Region { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; uint8_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_Region) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Region, f10) == 40, "layout");
_Static_assert(sizeof(struct S_gpu_draw_Region) == 44, "layout");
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
struct S_image_upload_PictureFacts { int64_t f0; int64_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; uint8_t f8; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f13; uint8_t f14; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_image_upload_PictureFacts) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f9) == 41, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f10) == 42, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f11) == 43, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f12) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f13) == 45, "layout");
_Static_assert(__builtin_offsetof(struct S_image_upload_PictureFacts, f14) == 46, "layout");
_Static_assert(sizeof(struct S_image_upload_PictureFacts) == 48, "layout");
#endif
struct S_ktx2_check_Ktx2Source { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; uint8_t f6; uint8_t f7; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ktx2_check_Ktx2Source) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ktx2_check_Ktx2Source, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ktx2_check_Ktx2Source, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ktx2_check_Ktx2Source, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ktx2_check_Ktx2Source, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ktx2_check_Ktx2Source, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ktx2_check_Ktx2Source, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_ktx2_check_Ktx2Source, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ktx2_check_Ktx2Source, f7) == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_ktx2_check_Ktx2Source, f8) == 26, "layout");
_Static_assert(sizeof(struct S_ktx2_check_Ktx2Source) == 28, "layout");
#endif
struct S_model_batching_TechniqueRule { double f0; double f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_batching_TechniqueRule) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_TechniqueRule, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_TechniqueRule, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_TechniqueRule, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_TechniqueRule, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_TechniqueRule, f4) == 24, "layout");
_Static_assert(sizeof(struct S_model_batching_TechniqueRule) == 32, "layout");
#endif
struct S_model_batching_CardWish { float f0; int32_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_batching_CardWish) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_CardWish, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_CardWish, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_CardWish, f2) == 8, "layout");
_Static_assert(sizeof(struct S_model_batching_CardWish) == 12, "layout");
#endif
struct S_model_batching_BatchingRules { float f0; float f1; uint8_t f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_batching_BatchingRules) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingRules, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingRules, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingRules, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingRules, f3) == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingRules, f4) == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingRules, f5) == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingRules, f6) == 12, "layout");
_Static_assert(sizeof(struct S_model_batching_BatchingRules) == 16, "layout");
#endif
struct S_model_upload_ModelFaces { int64_t f0; int64_t f1; int64_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_upload_ModelFaces) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_ModelFaces, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_ModelFaces, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_ModelFaces, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_ModelFaces, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_ModelFaces, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_ModelFaces, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_ModelFaces, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_ModelFaces, f7) == 40, "layout");
_Static_assert(sizeof(struct S_model_upload_ModelFaces) == 48, "layout");
#endif
struct S_model_upload_PictureUses { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; float f13; float f14; int32_t f15; uint8_t f12; uint8_t f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_upload_PictureUses) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f13) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f14) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f15) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f12) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureUses, f16) == 61, "layout");
_Static_assert(sizeof(struct S_model_upload_PictureUses) == 64, "layout");
#endif
struct S_model_upload_HeightRoom { int64_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_upload_HeightRoom) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_HeightRoom, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_HeightRoom, f1) == 8, "layout");
_Static_assert(sizeof(struct S_model_upload_HeightRoom) == 16, "layout");
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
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
struct S_gpu_draw_TextureDesc { tn_arr * f9; tn_str * f10; int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; };
_Static_assert((sizeof(struct S_gpu_draw_TextureDesc) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f9) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f10) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f8) == 48, "layout");
#else
struct S_json_Reader { tn_str * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; uint8_t f5; };
struct S_gpu_draw_TextureDesc { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; tn_arr * f9; tn_str * f10; };
#endif
struct S_model_batching_BatchingHost { void * f0; void * f1; void * f2; void * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_batching_BatchingHost) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingHost, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingHost, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingHost, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_model_batching_BatchingHost, f3) == 24, "layout");
#endif
struct S_model_upload_PictureKeeps { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_upload_PictureKeeps) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureKeeps, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureKeeps, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureKeeps, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_model_upload_PictureKeeps, f3) == 24, "layout");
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
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
#endif
typedef struct { int32_t tag; uint8_t f0; } V_a7381ed0;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_a7381ed0) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_a7381ed0, f0) == 4, "layout");
#endif
typedef struct { int32_t tag; double f0; } V_70b88fff;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_70b88fff) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_70b88fff, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc;
_Static_assert((sizeof(V_93a359bc) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69;
_Static_assert((sizeof(V_caa9cd69) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69, f0) == 8, "layout");
typedef struct { int32_t tag; tn_map * f0; } V_e977448d;
_Static_assert((sizeof(V_e977448d) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_e977448d, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad;
typedef struct { int32_t tag; tn_map * f0; } V_02b84698;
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
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_14;
_Static_assert((sizeof(V_caa9cd69_14) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_14, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_23;
_Static_assert((sizeof(V_93a359bc_23) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_23, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_11;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_13;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_14;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_23;
#endif
typedef struct { int32_t tag; S_model_batching_BatchingRules f0; } V_e7bed673;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_e7bed673) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(V_e7bed673, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_65;
_Static_assert((sizeof(V_93a359bc_65) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_65, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_65;
#endif
typedef struct { int32_t tag; S_ktx2_check_Ktx2Source f0; } V_fc950b28;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_fc950b28) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(V_fc950b28, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_66;
_Static_assert((sizeof(V_93a359bc_66) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_66, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_66;
#endif
typedef struct { int32_t tag; double f0; } V_70b88fff_2;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_70b88fff_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_70b88fff_2, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_97;
_Static_assert((sizeof(V_93a359bc_97) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_97, f0) == 8, "layout");
typedef struct { int32_t tag; tn_enum * f0; } V_3d7777c7_5;
_Static_assert((sizeof(V_3d7777c7_5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_3d7777c7_5, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_122;
_Static_assert((sizeof(V_93a359bc_122) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_122, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_97;
typedef struct { int32_t tag; tn_enum * f0; } V_96f672ca_5;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_122;
#endif
typedef struct { int32_t tag; uint8_t f0; } V_a7381ed0_13;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_a7381ed0_13) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_a7381ed0_13, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_270;
_Static_assert((sizeof(V_93a359bc_270) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_270, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_270;
#endif
typedef struct { int32_t tag; uint8_t f0; } V_a7381ed0_14;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_a7381ed0_14) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_a7381ed0_14, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_271;
_Static_assert((sizeof(V_93a359bc_271) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_271, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_271;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_fdg_c_offset fdg_c_offset
#define x_powf powf
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fdg_encoding_bget fdg_encoding_bget
#define x_fdg_json_plain fdg_json_plain
#define x_fdg_json_same fdg_json_same
#define x_fdg_json_slot fdg_json_slot
#define x_fdg_json_closing fdg_json_closing
#define x_fdg_json_unescape fdg_json_unescape
#define x_fdg_json_number fdg_json_number
static inline uint8_t f_picture_way(void * v0, S_image_upload_PictureFacts v1, uint8_t v2);
static inline int32_t f_picture_format(uint8_t v0, int32_t v1, uint8_t v2);
static inline uint8_t f_picture_covered(S_image_upload_PictureFacts v0);
static inline int64_t f_picture_below(int32_t v0, int32_t v1, int32_t v2);
static void f_picture_cover(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline int32_t f_picture_send(void * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_str * v4);
static inline int32_t f_picture_send_copies(void * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_str * v5);
static inline int32_t f_picture_send_levels(void * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_str * v5);
static inline int32_t f_picture_send_reduced(void * v0, S_image_upload_PictureFacts v1, tn_arr * v2, tn_str * v3);
static inline uint8_t f_faces_good(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline int64_t f_faces_place(tn_arr * v0, int64_t v1, tn_arr * v2);
static inline int64_t f_faces_room(tn_str * v0);
static void f_pictures_include(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_model_upload_PictureUses v4, uint8_t v5);
static inline S_model_upload_HeightRoom f_height_kept_uploads(S_model_upload_HeightRoom v0, int64_t v1);
static inline S_model_upload_HeightRoom f_height_wanted_uploads(S_model_upload_HeightRoom v0, int32_t v1, int32_t v2, int32_t v3);
static inline int32_t f_picture_place_uploads(int32_t v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_pictures_after_uploads(int32_t v0, tn_arr * v1);
static tn_enum * f_batching_read(tn_str * v0, tn_str * v1, tn_arr * v2, double v3, void * v4, void * v5, void * v6, void * v7);
static tn_enum * f_ktx2_inspect(tn_arr * v0);
static tn_enum * f_ktx2_check_image(S_ktx2_check_Ktx2Source v0, uint8_t v1, uint8_t v2, tn_arr * v3);
static inline float f_powf_math(float v0, float v1);
static inline uint64_t f_get_le(tn_arr * v0, int32_t v1, int32_t v2);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static void * f_nothing_gpu(void);
static void * f_inside_gpu(tn_arr * v0, int64_t v1);
static void * f_inside_ints(tn_arr * v0, int64_t v1);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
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
static inline double f_number_json(S_json_Reader * v0);
static inline uint8_t f_bool_of(S_json_Reader * v0);
static tn_enum * f_parse_json(tn_str * v0);
static tn_enum * f_value_json(S_json_Reader * v0);
static tn_enum * f_get_json(tn_enum * v0, tn_str * v1);
static tn_enum * f____json(tn_enum * v0, tn_str * v1);
static tn_enum * f_at_json(tn_enum * v0, int32_t v1);
static inline int32_t f_middle_video_colour(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static void f__middles_video_colour(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4, int32_t v5);
static void f_halve_video_colour(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3);
static S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2);
static inline int32_t f_create_texture_at(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, void * v2, int64_t v3);
static inline int32_t f_create_texture_apart(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2, tn_arr * v3);
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1);
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_update_region_at(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_Region v2, void * v3, int64_t v4);
static tn_arr * f__region_cells(S_gpu_draw_Region v0);
static inline int32_t f_bytes_of_texture_blocks(uint8_t v0);
static inline int32_t f_edge_texture_blocks(uint8_t v0);
static inline int64_t f_size_texture_blocks(uint8_t v0, int32_t v1, int32_t v2);
static inline int64_t f_low_first(tn_arr * v0, int32_t v1);
static inline int32_t f_chain_texture_files(int32_t v0);
static inline uint8_t f_is_ktx2(tn_arr * v0);
static inline uint64_t f_index_texture_files(tn_arr * v0, int32_t v1, int32_t v2);
static inline int32_t f_block_format(uint8_t v0, int32_t v1, uint8_t v2);
static inline uint8_t f__reads_image_upload(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f__exact_image_upload(S_image_upload_PictureFacts v0);
static inline uint8_t f_way_image_upload(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, uint8_t v2);
static inline uint8_t f_covered_image_upload(S_image_upload_PictureFacts v0);
static inline int64_t f_below_image_upload(int32_t v0, int32_t v1, int32_t v2);
static inline int32_t f__byte_image_upload(float v0);
static inline int32_t f__encoded(float v0);
static void f__keep_cover(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, double v4);
static void f_cover_image_upload(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static void f__smaller_image_upload(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6);
static void f__bleed(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3);
static inline int32_t f__flags_image_upload(S_image_upload_PictureFacts v0);
static S_gpu_draw_TextureDesc * f__desc_image_upload(S_image_upload_PictureFacts v0, int32_t v1, int32_t v2, tn_str * v3);
static inline int32_t f_send_image_upload(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_str * v4);
static inline int32_t f_send_copies(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_str * v5);
static inline int32_t f_send_levels(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_str * v5);
static inline int32_t f_send_reduced(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, tn_arr * v2, tn_str * v3);
static tn_enum * f_inspect_ktx2_check(tn_arr * v0);
static tn_enum * f_check_ktx2_check(S_ktx2_check_Ktx2Source v0, uint8_t v1, uint8_t v2, tn_arr * v3);
static tn_enum * f__material_model_batching(tn_enum * v0, tn_arr * v1);
static tn_enum * f__distance_model_batching(tn_enum * v0, tn_str * v1, double v2);
static inline uint8_t f__is_text_model_batching(tn_enum * v0);
static inline uint8_t f__is_flag_model_batching(tn_enum * v0);
static tn_enum * f__need_model_batching(tn_str * v0);
static tn_enum * f__fit_model_batching(tn_str * v0);
static tn_enum * f__place_model_batching(tn_str * v0, tn_str * v1);
static tn_enum * f__techniques(tn_enum * v0, tn_arr * v1, double v2, S_model_batching_BatchingHost * v3);
static tn_enum * f__cards_model_batching(tn_enum * v0, tn_str * v1, S_model_batching_BatchingHost * v2);
static tn_enum * f__names_model_batching(tn_enum * v0, tn_str * v1, tn_str * v2);
static tn_enum * f_read_model_batching(tn_str * v0, tn_str * v1, tn_arr * v2, double v3, S_model_batching_BatchingHost * v4);
static inline int32_t f__like_model_upload(tn_arr * v0, S_model_upload_ModelFaces v1);
static inline uint8_t f_good_faces(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline int64_t f_place_faces(tn_arr * v0, int64_t v1, tn_arr * v2);
static inline int64_t f_face_room(tn_str * v0);
static void f__set_model_upload(tn_arr * v0, int32_t v1);
static void f__no_holes_model_upload(S_model_upload_PictureKeeps * v0, int32_t v1);
static void f_include_model_upload(S_model_upload_PictureKeeps * v0, S_model_upload_PictureUses v1, uint8_t v2);
static inline uint8_t f__finite_model_upload(float v0);
static inline S_model_upload_HeightRoom f_height_kept_model_upload(S_model_upload_HeightRoom v0, int64_t v1);
static inline S_model_upload_HeightRoom f_height_wanted_model_upload(S_model_upload_HeightRoom v0, int32_t v1, int32_t v2, int32_t v3);
static inline int32_t f_picture_place_model_upload(int32_t v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_pictures_after_model_upload(int32_t v0, tn_arr * v1);
static inline uint64_t f_bget(tn_arr * v0, int64_t v1, int32_t v2, int32_t v3);
static inline uint8_t f_is_object_json_values(tn_enum * v0);
static inline uint8_t f_is_array(tn_enum * v0);
static inline uint8_t f_has_key_json_values(tn_enum * v0, tn_str * v1);
static inline double f_number_json_values(tn_enum * v0, double v1);
static inline float f_small_json_values(tn_enum * v0, float v1);
static inline int32_t f_integer_json_values(double v0);
static inline int32_t f_whole_json_values(tn_enum * v0, int32_t v1);
static tn_str * f_text_json_values(tn_enum * v0, tn_str * v1);
static inline uint8_t f_truth_json_values(tn_enum * v0);
static inline int32_t f_count_json_values(tn_enum * v0);
static inline int64_t f_plain_core(tn_str * v0, int64_t v1, int64_t v2);
static inline uint8_t f_same_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_str * v4, int64_t v5);
static inline int64_t f_slot_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f_closing_core(tn_str * v0, int64_t v1, int64_t v2);
static tn_str * f_unescape_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_number_core(tn_str * v0, int64_t v1, int64_t v2, tn_arr * v3, int64_t v4);
static void f_fail(S_json_Reader * v0, tn_str * v1);
static void f_expected(S_json_Reader * v0, tn_str * v1);
static inline uint8_t f_close_core(S_json_Reader * v0);
static tn_str * f_known_core(S_json_Reader * v0, int32_t v1, int32_t v2);
static inline int32_t f_hex4(tn_str * v0, int32_t v1, int32_t v2);
static tn_str * f_num_core(S_json_Reader * v0);
static inline uint8_t f_picture_way(void * v0, S_image_upload_PictureFacts v1, uint8_t v2) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
uint8_t t_2 = f_way_image_upload(t_1, v1, v2);
return t_2;
}
static inline int32_t f_picture_format(uint8_t v0, int32_t v1, uint8_t v2) {
int32_t t_1 = f_block_format(v0, v1, v2);
return t_1;
}
static inline uint8_t f_picture_covered(S_image_upload_PictureFacts v0) {
uint8_t t_1 = f_covered_image_upload(v0);
return t_1;
}
static inline int64_t f_picture_below(int32_t v0, int32_t v1, int32_t v2) {
int64_t t_1 = f_below_image_upload(v0, v1, v2);
return t_1;
}
static void f_picture_cover(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
f_cover_image_upload(v0, v1, v2, v3, v4);
}
static inline int32_t f_picture_send(void * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_str * v4) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_send_image_upload(t_1, v1, v2, v3, v4);
return t_2;
}
static inline int32_t f_picture_send_copies(void * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_str * v5) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_send_copies(t_1, v1, v2, v3, v4, v5);
return t_2;
}
static inline int32_t f_picture_send_levels(void * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_str * v5) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_send_levels(t_1, v1, v2, v3, v4, v5);
return t_2;
}
static inline int32_t f_picture_send_reduced(void * v0, S_image_upload_PictureFacts v1, tn_arr * v2, tn_str * v3) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_send_reduced(t_1, v1, v2, v3);
return t_2;
}
static inline uint8_t f_faces_good(tn_arr * v0, tn_arr * v1, uint8_t v2) {
uint8_t t_1 = f_good_faces(v0, v1, v2);
return t_1;
}
static inline int64_t f_faces_place(tn_arr * v0, int64_t v1, tn_arr * v2) {
int64_t t_1 = f_place_faces(v0, v1, v2);
return t_1;
}
static inline int64_t f_faces_room(tn_str * v0) {
int64_t t_1 = f_face_room(v0);
return t_1;
}
static void f_pictures_include(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, S_model_upload_PictureUses v4, uint8_t v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_model_upload_PictureKeeps * t_2 = tn_alloc(sizeof(S_model_upload_PictureKeeps));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
t_2->f3 = v3;
f_include_model_upload(t_2, v4, v5);
tn_release(mark); tn_del_out(dr_1);
}
static inline S_model_upload_HeightRoom f_height_kept_uploads(S_model_upload_HeightRoom v0, int64_t v1) {
S_model_upload_HeightRoom t_1 = f_height_kept_model_upload(v0, v1);
return t_1;
}
static inline S_model_upload_HeightRoom f_height_wanted_uploads(S_model_upload_HeightRoom v0, int32_t v1, int32_t v2, int32_t v3) {
S_model_upload_HeightRoom t_1 = f_height_wanted_model_upload(v0, v1, v2, v3);
return t_1;
}
static inline int32_t f_picture_place_uploads(int32_t v0, tn_arr * v1, tn_arr * v2) {
int32_t t_1 = f_picture_place_model_upload(v0, v1, v2);
return t_1;
}
static inline int32_t f_pictures_after_uploads(int32_t v0, tn_arr * v1) {
int32_t t_1 = f_pictures_after_model_upload(v0, v1);
return t_1;
}
static tn_enum * f_batching_read(tn_str * v0, tn_str * v1, tn_arr * v2, double v3, void * v4, void * v5, void * v6, void * v7) {
tn_str * v8;
S_model_batching_BatchingRules v9;
tn_enum * t_1;
S_model_batching_BatchingHost * t_2 = tn_alloc(sizeof(S_model_batching_BatchingHost));
t_2->f0 = v4;
t_2->f1 = v5;
t_2->f2 = v6;
t_2->f3 = v7;
tn_enum * t_3 = f_read_model_batching(v0, v1, v2, v3, t_2);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
v9 = ((V_e7bed673 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_e7bed673));
t_5->tag = 0;
((V_e7bed673 *)t_5)->f0 = v9;
t_1 = t_5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_65 *)t_4)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_65));
#else
v8 = ((V_ea9277c9_65 *)t_4)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_6)->f0 = v8;
#else
((V_ea9277c9_65 *)t_6)->f0 = v8;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
return t_1;
}
static tn_enum * f_ktx2_inspect(tn_arr * v0) {
tn_str * v1;
S_ktx2_check_Ktx2Source v2;
tn_enum * t_1;
tn_enum * t_2 = f_inspect_ktx2_check(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
v2 = ((V_fc950b28 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_fc950b28));
t_4->tag = 0;
((V_fc950b28 *)t_4)->f0 = v2;
t_1 = t_4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_93a359bc_66 *)t_3)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_66));
#else
v1 = ((V_ea9277c9_66 *)t_3)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_66));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_66 *)t_5)->f0 = v1;
#else
((V_ea9277c9_66 *)t_5)->f0 = v1;
#endif
return t_5;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
return t_1;
}
static tn_enum * f_ktx2_check_image(S_ktx2_check_Ktx2Source v0, uint8_t v1, uint8_t v2, tn_arr * v3) {
tn_str * v4;
tn_enum * t_1 = f_check_ktx2_check(v0, v1, v2, v3);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_13 *)t_2)->f0;
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_13));
#else
v4 = ((V_ea9277c9_13 *)t_2)->f0;
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_3)->f0 = v4;
#else
((V_ea9277c9_13 *)t_3)->f0 = v4;
#endif
return t_3;
break;
}
default: __builtin_unreachable();
}
return ((tn_enum *)&tags[0]);
}
static inline float f_powf_math(float v0, float v1) { return x_powf(v0, v1); }
static inline uint64_t f_get_le(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
uint8_t t_1 = (v2 >= 1);
if (t_1) {
t_1 = (v2 <= 8);
}
if (__builtin_expect(!t_1, 0)) tn_panic(8, 41607495728, 0, 0);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 41607495729, t_2, v0->len);
int32_t t_3 = ((tn_u8 *)v0->p)[t_2];
v3 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_4), 0)) tn_panic(217, 41607495730, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 41607495730, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 41607495730, t_6, v0->len);
int32_t t_7 = ((tn_u8 *)v0->p)[t_6];
v4 = t_7;
uint64_t t_8 = f_bget(v0, ((int64_t)((int64_t)v1)), v2, 0);
return t_8;
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
static inline void * f_inside_gpu(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f_inside_ints(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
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
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1) {
return ((v0 & INT64_C(4294967295)) | ((int64_t)((uint64_t)v1 << (32 & 63))));
}
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v2), ((int64_t)v3));
int64_t t_3 = f_ask_gpu(t_1, 38, ((int64_t)v1), t_2);
return (t_3 != INT64_C(0));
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
static inline double f_number_json(S_json_Reader * v0) {
int64_t v1;
tn_str * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f7;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_1, ((tn_str *)&s_2)))) {
f_space_json(v0);
tn_str * t_3 = v0->f0;
tn_str * t_4 = v0->f0;
int32_t t_5 = t_4->len;
int32_t t_6 = v0->f1;
tn_arr * t_7 = v0->f8;
tn_arr * t_8 = v0->f8;
int32_t t_9 = t_8->len;
int64_t t_10 = f_number_core(t_3, ((int64_t)t_5), ((int64_t)t_6), t_7, ((int64_t)t_9));
v1 = t_10;
if ((v1 > INT64_C(0))) {
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 27581743367, v1, 4);
v0->f1 = ((int32_t)v1);
tn_arr * t_11 = v0->f8;
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 27581743368, t_12, t_11->len);
double t_13 = ((double *)t_11->p)[t_12];
return t_13;
}
}
tn_ks = ks; tn_ksd = ksd;
tn_str * t_14 = f_num_core(v0);
v2 = t_14;
uint8_t t_15 = tn_is_float(v2, 27581743372);
if ((!t_15)) {
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 96,0 } };
static const struct { int32_t len; char d[18]; } s_17 = { 17, { 96,32,105,115,32,110,111,116,32,97,32,110,117,109,98,101,114,0 } };
tn_str * t_18 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_16), v2, ((tn_str *)&s_17) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_18);
return (0.0);
}
double t_19 = tn_parse_float(v2, 27581743376);
return t_19;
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
static tn_enum * f_parse_json(tn_str * v0) {
S_json_Reader * v1;
tn_enum * v2;
S_json_Reader * t_1 = f_reader_json(v0);
v1 = t_1;
tn_enum * t_2 = f_value_json(v1);
v2 = t_2;
f_done_json(v1);
tn_str * t_3 = v1->f3;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_3, ((tn_str *)&s_4)))) {
tn_str * t_5 = v1->f3;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_122));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_122));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_122 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_122 *)t_6)->f0 = t_5;
#endif
return t_6;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_3d7777c7_5));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_96f672ca_5));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_3d7777c7_5 *)t_7)->f0 = v2;
#else
((V_96f672ca_5 *)t_7)->f0 = v2;
#endif
return t_7;
}
static __attribute__((always_inline)) inline tn_enum * f_value_json__2(S_json_Reader * v0) {
int32_t v1;
tn_map * v2;
tn_arr * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 97,32,118,97,108,117,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_3));
return ((tn_enum *)&tags[0]);
}
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743536, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
v1 = t_7;
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_8 = f_string(v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9));
#endif
t_9->tag = 3;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc *)t_9)->f0 = t_8;
#else
((V_ea9277c9 *)t_9)->f0 = t_8;
#endif
return t_9;
}
if ((v1 == 123)) {
tn_map * t_10 = tn_map_new(0);
v2 = t_10;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_11 = f_open_json(v0, 123);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_12 = f_next_key(v0);
if (!t_12) break;
tn_str * t_13 = v0->f6;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_14 = f_value_json(v0);
*(tn_enum * *)tn_map_put(v2, (int64_t)t_13, 1) = t_14;
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_e977448d));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_02b84698));
#endif
t_15->tag = 5;
#if __SIZEOF_POINTER__ == 8
((V_e977448d *)t_15)->f0 = v2;
#else
((V_02b84698 *)t_15)->f0 = v2;
#endif
return t_15;
}
if ((v1 == 91)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_16 = tn_arr_new(0, 8, 27581743547);
#else
tn_arr * t_16 = tn_arr_new(0, 4, 27581743547);
#endif
v3 = t_16;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_17 = f_open_json(v0, 91);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_18 = f_next_item(v0);
if (!t_18) break;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_19 = f_value_json(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((tn_enum * *)v3->p)[v3->len++] = t_19;
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_caa9cd69));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_9cbc26ad));
#endif
t_20->tag = 4;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69 *)t_20)->f0 = v3;
#else
((V_9cbc26ad *)t_20)->f0 = v3;
#endif
return t_20;
}
uint8_t t_21 = (v1 == 116);
if (!t_21) {
t_21 = (v1 == 102);
}
if (t_21) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_22 = f_bool_of(v0);
tn_enum * t_23 = tn_alloc(sizeof(V_a7381ed0));
t_23->tag = 1;
((V_a7381ed0 *)t_23)->f0 = t_22;
return t_23;
}
if ((v1 == 110)) {
uint8_t t_24 = f_null_json(v0);
if (t_24) {
return ((tn_enum *)&tags[0]);
}
static const struct { int32_t len; char d[8]; } s_25 = { 7, { 97,32,118,97,108,117,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_25));
return ((tn_enum *)&tags[0]);
}
tn_ks = ks; tn_ksd = ksd;
double t_26 = f_number_json(v0);
tn_enum * t_27 = tn_alloc(sizeof(V_70b88fff));
t_27->tag = 2;
((V_70b88fff *)t_27)->f0 = t_26;
return t_27;
}
static __attribute__((always_inline)) inline tn_enum * f_value_json__1(S_json_Reader * v0) {
int32_t v1;
tn_map * v2;
tn_arr * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 97,32,118,97,108,117,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_3));
return ((tn_enum *)&tags[0]);
}
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743536, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
v1 = t_7;
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_8 = f_string(v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9));
#endif
t_9->tag = 3;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc *)t_9)->f0 = t_8;
#else
((V_ea9277c9 *)t_9)->f0 = t_8;
#endif
return t_9;
}
if ((v1 == 123)) {
tn_map * t_10 = tn_map_new(0);
v2 = t_10;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_11 = f_open_json(v0, 123);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_12 = f_next_key(v0);
if (!t_12) break;
tn_str * t_13 = v0->f6;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_14 = f_value_json__2(v0);
*(tn_enum * *)tn_map_put(v2, (int64_t)t_13, 1) = t_14;
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_e977448d));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_02b84698));
#endif
t_15->tag = 5;
#if __SIZEOF_POINTER__ == 8
((V_e977448d *)t_15)->f0 = v2;
#else
((V_02b84698 *)t_15)->f0 = v2;
#endif
return t_15;
}
if ((v1 == 91)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_16 = tn_arr_new(0, 8, 27581743547);
#else
tn_arr * t_16 = tn_arr_new(0, 4, 27581743547);
#endif
v3 = t_16;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_17 = f_open_json(v0, 91);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_18 = f_next_item(v0);
if (!t_18) break;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_19 = f_value_json__2(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((tn_enum * *)v3->p)[v3->len++] = t_19;
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_caa9cd69));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_9cbc26ad));
#endif
t_20->tag = 4;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69 *)t_20)->f0 = v3;
#else
((V_9cbc26ad *)t_20)->f0 = v3;
#endif
return t_20;
}
uint8_t t_21 = (v1 == 116);
if (!t_21) {
t_21 = (v1 == 102);
}
if (t_21) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_22 = f_bool_of(v0);
tn_enum * t_23 = tn_alloc(sizeof(V_a7381ed0));
t_23->tag = 1;
((V_a7381ed0 *)t_23)->f0 = t_22;
return t_23;
}
if ((v1 == 110)) {
uint8_t t_24 = f_null_json(v0);
if (t_24) {
return ((tn_enum *)&tags[0]);
}
static const struct { int32_t len; char d[8]; } s_25 = { 7, { 97,32,118,97,108,117,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_25));
return ((tn_enum *)&tags[0]);
}
tn_ks = ks; tn_ksd = ksd;
double t_26 = f_number_json(v0);
tn_enum * t_27 = tn_alloc(sizeof(V_70b88fff));
t_27->tag = 2;
((V_70b88fff *)t_27)->f0 = t_26;
return t_27;
}
static tn_enum * f_value_json(S_json_Reader * v0) {
int32_t v1;
tn_map * v2;
tn_arr * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 97,32,118,97,108,117,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_3));
return ((tn_enum *)&tags[0]);
}
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743536, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
v1 = t_7;
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_8 = f_string(v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9));
#endif
t_9->tag = 3;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc *)t_9)->f0 = t_8;
#else
((V_ea9277c9 *)t_9)->f0 = t_8;
#endif
return t_9;
}
if ((v1 == 123)) {
tn_map * t_10 = tn_map_new(0);
v2 = t_10;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_11 = f_open_json(v0, 123);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_12 = f_next_key(v0);
if (!t_12) break;
tn_str * t_13 = v0->f6;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_14 = f_value_json__1(v0);
*(tn_enum * *)tn_map_put(v2, (int64_t)t_13, 1) = t_14;
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_e977448d));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_02b84698));
#endif
t_15->tag = 5;
#if __SIZEOF_POINTER__ == 8
((V_e977448d *)t_15)->f0 = v2;
#else
((V_02b84698 *)t_15)->f0 = v2;
#endif
return t_15;
}
if ((v1 == 91)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_16 = tn_arr_new(0, 8, 27581743547);
#else
tn_arr * t_16 = tn_arr_new(0, 4, 27581743547);
#endif
v3 = t_16;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_17 = f_open_json(v0, 91);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_18 = f_next_item(v0);
if (!t_18) break;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_19 = f_value_json__1(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((tn_enum * *)v3->p)[v3->len++] = t_19;
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_caa9cd69));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_9cbc26ad));
#endif
t_20->tag = 4;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69 *)t_20)->f0 = v3;
#else
((V_9cbc26ad *)t_20)->f0 = v3;
#endif
return t_20;
}
uint8_t t_21 = (v1 == 116);
if (!t_21) {
t_21 = (v1 == 102);
}
if (t_21) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_22 = f_bool_of(v0);
tn_enum * t_23 = tn_alloc(sizeof(V_a7381ed0));
t_23->tag = 1;
((V_a7381ed0 *)t_23)->f0 = t_22;
return t_23;
}
if ((v1 == 110)) {
uint8_t t_24 = f_null_json(v0);
if (t_24) {
return ((tn_enum *)&tags[0]);
}
static const struct { int32_t len; char d[8]; } s_25 = { 7, { 97,32,118,97,108,117,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_25));
return ((tn_enum *)&tags[0]);
}
tn_ks = ks; tn_ksd = ksd;
double t_26 = f_number_json(v0);
tn_enum * t_27 = tn_alloc(sizeof(V_70b88fff));
t_27->tag = 2;
((V_70b88fff *)t_27)->f0 = t_26;
return t_27;
}
static inline tn_enum * f_get_json(tn_enum * v0, tn_str * v1) {
tn_map * v2;
tn_enum * t_1 = v0;
switch (t_1->tag) {
case INT64_C(5):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_e977448d *)t_1)->f0;
#else
v2 = ((V_02b84698 *)t_1)->f0;
#endif
uint8_t t_2 = tn_map_find(v2, (int64_t)v1, 1) != 0;
if (t_2) {
tn_enum * t_3 = *(tn_enum * *)tn_map_at(v2, (int64_t)v1, 1, 27581743735);
return t_3;
}
return ((tn_enum *)&tags[0]);
break;
}
default: {
return ((tn_enum *)&tags[0]);
break;
}
}
}
static tn_enum * f____json(tn_enum * v0, tn_str * v1) {
tn_enum * t_1 = f_get_json(v0, v1);
return t_1;
}
static inline tn_enum * f_at_json(tn_enum * v0, int32_t v1) {
tn_arr * v2;
tn_enum * t_1 = v0;
switch (t_1->tag) {
case INT64_C(4):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_caa9cd69 *)t_1)->f0;
#else
v2 = ((V_9cbc26ad *)t_1)->f0;
#endif
uint8_t t_2 = (v1 >= 0);
if (t_2) {
int32_t t_3 = v2->len;
t_2 = (v1 < t_3);
}
if (t_2) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743749, t_4, v2->len);
tn_enum * t_5 = ((tn_enum * *)v2->p)[t_4];
return t_5;
}
return ((tn_enum *)&tags[0]);
break;
}
default: {
return ((tn_enum *)&tags[0]);
break;
}
}
}
static inline int32_t f_middle_video_colour(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
if (1) {
v4 = (((((((v0 & 16711935) + (v1 & 16711935)) + (v2 & 16711935)) + (v3 & 16711935)) + 131074) >> (2 & 31)) & 16711935);
int32_t t_1 = ((((v0 >> (8 & 31)) & 16711935) + ((v1 >> (8 & 31)) & 16711935)) + ((v2 >> (8 & 31)) & 16711935)) + ((v3 >> (8 & 31)) & 16711935);
v5 = (((t_1 + 131074) >> (2 & 31)) & 16711935);
return (v4 | ((int32_t)((uint32_t)v5 << (8 & 31))));
}
}
static void f__middles_video_colour(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4, int32_t v5) {
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
if (1) {
int32_t t_1 = v3;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v4->len; void *d_3 = (void *)v4->p;
{
for (v6 = 0; v6 < t_1; v6++) {
int64_t t_4 = (int64_t)((int32_t)((((int64_t)v1) + (((int64_t)v6) * INT64_C(2)))));
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_2, 0)) tn_panic(1, 108045271226, t_4, l_2);
int32_t t_5 = ((int32_t *)d_2)[t_4];
v7 = t_5;
int64_t t_6 = (int64_t)((int32_t)(((((int64_t)v1) + (((int64_t)v6) * INT64_C(2))) + INT64_C(1))));
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 108045271227, t_6, l_2);
int32_t t_7 = ((int32_t *)d_2)[t_6];
v8 = t_7;
int64_t t_8 = (int64_t)((int32_t)((((int64_t)v2) + (((int64_t)v6) * INT64_C(2)))));
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_2, 0)) tn_panic(1, 108045271228, t_8, l_2);
int32_t t_9 = ((int32_t *)d_2)[t_8];
v9 = t_9;
int64_t t_10 = (int64_t)((int32_t)(((((int64_t)v2) + (((int64_t)v6) * INT64_C(2))) + INT64_C(1))));
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_2, 0)) tn_panic(1, 108045271229, t_10, l_2);
int32_t t_11 = ((int32_t *)d_2)[t_10];
v10 = t_11;
v11 = (((((((v7 & 16711935) + (v8 & 16711935)) + (v9 & 16711935)) + (v10 & 16711935)) + 131074) >> (2 & 31)) & 16711935);
int32_t t_12 = ((((v7 >> (8 & 31)) & 16711935) + ((v8 >> (8 & 31)) & 16711935)) + ((v9 >> (8 & 31)) & 16711935)) + ((v10 >> (8 & 31)) & 16711935);
v12 = (((t_12 + 131074) >> (2 & 31)) & 16711935);
int64_t t_13 = (int64_t)((int32_t)((((int64_t)v5) + ((int64_t)v6))));
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 108045271232, t_13, l_3);
((int32_t *)d_3)[t_13] = (v11 | ((int32_t)((uint32_t)v12 << (8 & 31))));
}

}

}
}
static void f_halve_video_colour(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_1), 0)) tn_panic(217, 108045271238, 0, 0);
v4 = (t_1 / 2);
v5 = (v1 / 2);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_2), 0)) tn_panic(217, 108045271240, 0, 0);
int32_t t_3 = (t_2 / 2);
int64_t l_4 = v3->len; void *d_4 = (void *)v3->p;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
{
for (v6 = 0; v6 < t_3; v6++) {
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow((v6 * 2), v1, &t_6), 0)) tn_panic(217, 108045271241, 0, 0);
v7 = t_6;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_7), 0)) tn_panic(217, 108045271242, 0, 0);
int32_t t_8 = ((v6 * 2) + 1);
int32_t t_9 = t_7 < t_8 ? t_7 : t_8;
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(t_9, v1, &t_10), 0)) tn_panic(217, 108045271242, 0, 0);
v8 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v6, v4, &t_11), 0)) tn_panic(217, 108045271243, 0, 0);
f__middles_video_colour(v0, v7, v8, v5, v3, t_11);
if ((v4 > v5)) {
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v6, v4, &t_12), 0)) tn_panic(217, 108045271244, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v5, &t_13), 0)) tn_panic(217, 108045271244, 0, 0);
int64_t t_14 = (int64_t)t_13;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v7, v1, &t_15), 0)) tn_panic(217, 108045271244, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 108045271244, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_5, 0)) tn_panic(1, 108045271244, t_17, l_5);
int32_t t_18 = ((int32_t *)d_5)[t_17];
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v7, v1, &t_19), 0)) tn_panic(217, 108045271244, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_sub_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 108045271244, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_5, 0)) tn_panic(1, 108045271244, t_21, l_5);
int32_t t_22 = ((int32_t *)d_5)[t_21];
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v8, v1, &t_23), 0)) tn_panic(217, 108045271244, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 108045271244, 0, 0);
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_5, 0)) tn_panic(1, 108045271244, t_25, l_5);
int32_t t_26 = ((int32_t *)d_5)[t_25];
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v8, v1, &t_27), 0)) tn_panic(217, 108045271244, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_sub_overflow(t_27, 1, &t_28), 0)) tn_panic(217, 108045271244, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_5, 0)) tn_panic(1, 108045271244, t_29, l_5);
int32_t t_30 = ((int32_t *)d_5)[t_29];
int32_t t_31 = f_middle_video_colour(t_18, t_22, t_26, t_30);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_4, 0)) tn_panic(1, 108045271244, t_14, l_4);
((int32_t *)d_4)[t_14] = t_31;
}
}

}

}
static inline S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5177, 95126814836);
S_gpu_draw_TextureDesc * t_2 = tn_alloc(sizeof(S_gpu_draw_TextureDesc));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
t_2->f3 = v3;
t_2->f4 = 1;
t_2->f5 = 1;
t_2->f6 = 1;
t_2->f7 = 0;
t_2->f8 = 1;
t_2->f9 = t_1;
t_2->f10 = v4;
return t_2;
}
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int32_t t_3 = v2->len;
tn_arr * t_4 = f__texture_cells(v1, ((int64_t)t_3));
int32_t t_5 = v2->len;
tn_str * t_6 = v1->f10;
int64_t t_7 = f_make_of(t_2, 64, INT64_C(0), t_4, v2, ((int64_t)t_5), t_6);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 95126814840, t_7, 4);
int32_t t_8 = ((int32_t)t_7);
tn_release(mark); tn_del_out(dr_1); return t_8;
}
static inline int32_t f_create_texture_at(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, void * v2, int64_t v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = f__texture_cells(v1, v3);
tn_str * t_4 = v1->f10;
int64_t t_5 = f_make_gpu(t_2, 64, INT64_C(0), t_3, v2, v3, t_4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 95126814845, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f_create_texture_apart(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2, tn_arr * v3) {
tn_arr * v4;
int64_t v5;
int64_t v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v2->len;
int32_t t_3 = v3->len;
if (__builtin_expect(!(t_2 == t_3), 0)) tn_assert_cmp(95126814850, tn_str_int(t_2), tn_str_int(t_3));
int32_t t_4 = v1->f0;
int32_t t_5 = v1->f1;
int32_t t_6 = v1->f2;
int32_t t_7 = v1->f3;
int32_t t_8 = v1->f4;
int32_t t_9 = v1->f5;
int32_t t_10 = v1->f6;
int32_t t_11 = v1->f7;
int32_t t_12 = v1->f8;
int32_t t_13 = v2->len;
tn_arr * t_14 = tn_del_arr_new(0, 10, 8, 5181, 95126814851);
((int64_t *)t_14->p)[0] = ((int64_t)t_4);
((int64_t *)t_14->p)[1] = ((int64_t)t_5);
((int64_t *)t_14->p)[2] = ((int64_t)t_6);
((int64_t *)t_14->p)[3] = ((int64_t)t_7);
((int64_t *)t_14->p)[4] = ((int64_t)t_8);
((int64_t *)t_14->p)[5] = ((int64_t)t_9);
((int64_t *)t_14->p)[6] = ((int64_t)t_10);
((int64_t *)t_14->p)[7] = ((int64_t)t_11);
((int64_t *)t_14->p)[8] = ((int64_t)t_12);
((int64_t *)t_14->p)[9] = (- ((int64_t)t_13));
v4 = t_14;
tn_arr * t_15 = v3;
for (int64_t it_15 = 0; it_15 < t_15->len; it_15++) {
v5 = ((int64_t *)t_15->p)[it_15];
tn_del_alive(v4, 0, 95126814852);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
((int64_t *)v4->p)[v4->len++] = v5;
}


tn_arr * t_16 = v2;
for (int64_t it_16 = 0; it_16 < t_16->len; it_16++) {
v6 = ((int64_t *)t_16->p)[it_16];
tn_del_alive(v4, 0, 95126814853);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
((int64_t *)v4->p)[v4->len++] = v6;
}


void * t_17 = v0->f0;
void * t_18 = f_nothing_gpu();
tn_str * t_19 = v1->f10;
int64_t t_20 = f_make_gpu(t_17, 64, INT64_C(0), v4, t_18, INT64_C(0), t_19);
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 95126814854, t_20, 4);
int32_t t_21 = ((int32_t)t_20);
tn_release(mark); tn_del_out(dr_1); return t_21;
}
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1) {
tn_arr * v2;
int64_t v3;
int32_t v4;
int32_t t_1 = v0->f0;
int32_t t_2 = v0->f1;
int32_t t_3 = v0->f2;
int32_t t_4 = v0->f3;
int32_t t_5 = v0->f4;
int32_t t_6 = v0->f5;
int32_t t_7 = v0->f6;
int32_t t_8 = v0->f7;
int32_t t_9 = v0->f8;
tn_arr * t_10 = v0->f9;
int32_t t_11 = t_10->len;
tn_arr * t_12 = tn_del_arr_new(0, 10, 8, 5181, 95126814858);
((int64_t *)t_12->p)[0] = ((int64_t)t_1);
((int64_t *)t_12->p)[1] = ((int64_t)t_2);
((int64_t *)t_12->p)[2] = ((int64_t)t_3);
((int64_t *)t_12->p)[3] = ((int64_t)t_4);
((int64_t *)t_12->p)[4] = ((int64_t)t_5);
((int64_t *)t_12->p)[5] = ((int64_t)t_6);
((int64_t *)t_12->p)[6] = ((int64_t)t_7);
((int64_t *)t_12->p)[7] = ((int64_t)t_8);
((int64_t *)t_12->p)[8] = ((int64_t)t_9);
((int64_t *)t_12->p)[9] = ((int64_t)t_11);
v2 = t_12;
v3 = INT64_C(0);
tn_arr * t_13 = v0->f9;
tn_arr * t_14 = t_13;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) {
v4 = ((int32_t *)t_14->p)[it_14];
tn_del_alive(v2, 0, 95126814861);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((int64_t *)v2->p)[v2->len++] = ((int64_t)v4);
v3 = (v3 + ((int64_t)v4));
}


if (__builtin_expect(!(v3 <= v1), 0)) tn_assert_cmp(95126814864, tn_str_int(v3), tn_str_int(v1));
return v2;
}
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 66, ((int64_t)v1), INT64_C(0));
}
static inline uint8_t f_update_region_at(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_Region v2, void * v3, int64_t v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = f__region_cells(v2);
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
int64_t t_5 = f_make_gpu(t_2, 65, ((int64_t)v1), t_3, v3, v4, ((tn_str *)&s_4));
uint8_t t_6 = (t_5 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static tn_arr * f__region_cells(S_gpu_draw_Region v0) {
int32_t t_1 = v0.f2;
int32_t t_2 = v0.f3;
int32_t t_3 = v0.f5;
int32_t t_4 = v0.f6;
int32_t t_5 = v0.f8;
int32_t t_6 = v0.f0;
int32_t t_7 = v0.f1;
int32_t t_8 = v0.f4;
int32_t t_9 = v0.f7;
int32_t t_10 = v0.f9;
uint8_t t_11 = v0.f10;
int64_t t_12 = f_yes_gpu(t_11);
tn_arr * t_13 = tn_del_arr_new(0, 12, 8, 5181, 95126814928);
((int64_t *)t_13->p)[0] = INT64_C(1);
((int64_t *)t_13->p)[1] = ((int64_t)t_1);
((int64_t *)t_13->p)[2] = ((int64_t)t_2);
((int64_t *)t_13->p)[3] = ((int64_t)t_3);
((int64_t *)t_13->p)[4] = ((int64_t)t_4);
((int64_t *)t_13->p)[5] = ((int64_t)t_5);
((int64_t *)t_13->p)[6] = ((int64_t)t_6);
((int64_t *)t_13->p)[7] = ((int64_t)t_7);
((int64_t *)t_13->p)[8] = ((int64_t)t_8);
((int64_t *)t_13->p)[9] = ((int64_t)t_9);
((int64_t *)t_13->p)[10] = ((int64_t)t_10);
((int64_t *)t_13->p)[11] = t_12;
return t_13;
}
static inline int32_t f_bytes_of_texture_blocks(uint8_t v0) {
int32_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(0):
{
t_1 = 4;
break;
}
case INT64_C(1):
case INT64_C(3):
case INT64_C(4):
case INT64_C(6):
{
t_1 = 8;
break;
}
default: {
t_1 = 16;
break;
}
}
return t_1;
}
static inline int32_t f_edge_texture_blocks(uint8_t v0) {
int32_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(0):
{
t_1 = 1;
break;
}
case INT64_C(9):
{
t_1 = 6;
break;
}
default: {
t_1 = 4;
break;
}
}
return t_1;
}
static inline int64_t f_size_texture_blocks(uint8_t v0, int32_t v1, int32_t v2) {
int32_t v3;
uint8_t t_1 = (v1 <= 0);
if (!t_1) {
t_1 = (v2 <= 0);
}
if (t_1) {
return INT64_C(0);
}
int32_t t_2 = f_edge_texture_blocks(v0);
v3 = t_2;
int64_t t_3 = ((((int64_t)v1) + ((int64_t)v3)) - INT64_C(1));
int64_t t_4 = ((int64_t)v3);
if (__builtin_expect(t_4 == 0, 0)) tn_panic(2, 10552868891, 0, 0);
int64_t t_5 = ((((int64_t)v2) + ((int64_t)v3)) - INT64_C(1));
int64_t t_6 = ((int64_t)v3);
if (__builtin_expect(t_6 == 0, 0)) tn_panic(2, 10552868891, 0, 0);
int32_t t_7 = f_bytes_of_texture_blocks(v0);
return ((((int64_t)(t_3 / t_4)) * ((int64_t)(t_5 / t_6))) * ((int64_t)((int64_t)t_7)));
}
static inline int64_t f_low_first(tn_arr * v0, int32_t v1) {
uint64_t t_1 = f_get_le(v0, v1, 4);
return ((int64_t)t_1);
}
static inline int32_t f_chain_texture_files(int32_t v0) {
int32_t v1;
v1 = 1;
for (;;) {
if (!((v0 >> (v1 & 31)) > 0)) break;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_1), 0)) tn_panic(217, 10636754989, 0, 0);
v1 = t_1;
}


return v1;
}
static inline uint8_t f_is_ktx2(tn_arr * v0) {
int32_t v1;
int32_t t_1 = v0->len;
if ((t_1 < 12)) {
return 0;
}
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 12, l_2), 1), 1, 1.0)) {
for (v1 = 0; v1 < 12; v1++) {
int32_t t_3 = ((tn_u8 *)d_2)[(int64_t)v1];
S_0globals * t_4 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_5 = t_4->f184;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 10636755013, t_6, t_5->len);
int32_t t_7 = ((int32_t *)t_5->p)[t_6];
if ((t_3 != t_7)) {
return 0;
}
}
} else {
for (v1 = 0; v1 < 12; v1++) {
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_2, 0)) tn_panic(1, 10636755013, t_8, l_2);
int32_t t_9 = ((tn_u8 *)d_2)[t_8];
S_0globals * t_10 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_11 = t_10->f184;
int64_t t_12 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 10636755013, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
if ((t_9 != t_13)) {
return 0;
}
}

}

return 1;
}
static inline uint64_t f_index_texture_files(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 24, &t_1), 0)) tn_panic(217, 10636755046, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(80, t_1, &t_2), 0)) tn_panic(217, 10636755046, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v2, 8, &t_3), 0)) tn_panic(217, 10636755046, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_2, t_3, &t_4), 0)) tn_panic(217, 10636755046, 0, 0);
v3 = t_4;
int64_t t_5 = f_low_first(v0, v3);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_6), 0)) tn_panic(217, 10636755047, 0, 0);
int64_t t_7 = f_low_first(v0, t_6);
return (((uint64_t)t_5) | ((uint64_t)((uint64_t)((uint64_t)t_7) << (32 & 63))));
}
static inline int32_t f_block_format(uint8_t v0, int32_t v1, uint8_t v2) {
int32_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = 4;
break;
}
case INT64_C(2):
{
t_1 = 5;
break;
}
case INT64_C(4):
{
int32_t t_3;
uint8_t t_4 = (v1 == 131);
if (!t_4) {
t_4 = (v1 == 132);
}
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
t_3 = 0;
break;
}
default: {
t_3 = 6;
break;
}
}
t_1 = t_3;
break;
}
case INT64_C(5):
{
t_1 = 7;
break;
}
case INT64_C(6):
{
t_1 = 13;
break;
}
case INT64_C(11):
{
t_1 = 21;
break;
}
case INT64_C(12):
{
t_1 = 22;
break;
}
case INT64_C(3):
{
t_1 = 15;
break;
}
case INT64_C(7):
{
t_1 = 8;
break;
}
case INT64_C(8):
{
t_1 = 9;
break;
}
case INT64_C(9):
{
t_1 = 10;
break;
}
case INT64_C(10):
{
int32_t t_6;
uint8_t t_7 = v2;
switch (t_7) {
case INT64_C(1):
{
t_6 = 14;
break;
}
default: {
t_6 = 0;
break;
}
}
t_1 = t_6;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline uint8_t f__reads_image_upload(S_gpu_Gpu * v0, int32_t v1) {
uint8_t t_1 = f_can_with(v0, 10, v1, 0);
return t_1;
}
static inline uint8_t f__exact_image_upload(S_image_upload_PictureFacts v0) {
int32_t t_1 = v0.f2;
uint8_t t_2 = (t_1 > 0);
if (t_2) {
int32_t t_3 = v0.f3;
t_2 = (t_3 > 0);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v0.f2;
t_4 = (t_5 <= 1048576);
}
uint8_t t_6 = t_4;
if (t_6) {
int32_t t_7 = v0.f3;
t_6 = (t_7 <= 1048576);
}
uint8_t t_8 = t_6;
if (t_8) {
int64_t t_9 = v0.f0;
int32_t t_10 = v0.f2;
int32_t t_11 = v0.f3;
t_8 = (t_9 == ((((int64_t)((int64_t)t_10)) * ((int64_t)((int64_t)t_11))) * INT64_C(4)));
}
return t_8;
}
static inline uint8_t f_way_image_upload(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, uint8_t v2) {
uint8_t v3;
uint8_t v4;
int32_t v5;
v3 = (v2 == 0);
uint8_t t_1 = v1.f9;
uint8_t t_2 = t_1;
if (t_2) {
int32_t t_3 = v1.f5;
t_2 = (t_3 < 0);
}
if (t_2) {
uint8_t t_4 = v3;
if (t_4) {
int32_t t_5 = v1.f2;
t_4 = (t_5 > 0);
}
uint8_t t_6 = t_4;
if (t_6) {
int32_t t_7 = v1.f3;
t_6 = (t_7 > 0);
}
uint8_t t_8 = t_6;
if (t_8) {
int64_t t_9 = v1.f1;
int32_t t_10 = v1.f2;
int32_t t_11 = v1.f3;
t_8 = (t_9 == ((((int64_t)((int64_t)t_10)) * ((int64_t)((int64_t)t_11))) * INT64_C(4)));
}
uint8_t t_12 = t_8;
if (t_12) {
uint8_t t_13 = f__reads_image_upload(v0, 12);
t_12 = t_13;
}
uint8_t t_14 = t_12;
if (t_14) {
int32_t t_15 = v1.f4;
t_14 = (t_15 <= 0);
}
v4 = t_14;
uint8_t t_16;
uint8_t t_17 = v4;
switch (t_17) {
case INT64_C(1):
{
t_16 = 1;
break;
}
default: {
t_16 = 0;
break;
}
}
return t_16;
}
int32_t t_18 = v1.f4;
if ((t_18 > 0)) {
uint8_t t_19;
uint8_t t_20 = v3;
if (t_20) {
uint8_t t_21 = v1.f9;
t_20 = (!t_21);
}
uint8_t t_22 = t_20;
if (t_22) {
uint8_t t_23 = f__exact_image_upload(v1);
t_22 = t_23;
}
uint8_t t_24 = t_22;
if (t_24) {
uint8_t t_25 = v1.f12;
uint8_t t_26 = (!t_25);
if (!t_26) {
uint8_t t_27 = f__reads_image_upload(v0, 1);
t_26 = t_27;
}
t_24 = t_26;
}
uint8_t t_28 = t_24;
switch (t_28) {
case INT64_C(1):
{
t_19 = 2;
break;
}
default: {
t_19 = 0;
break;
}
}
return t_19;
}
uint8_t t_29 = v3;
if (t_29) {
int32_t t_30 = v1.f5;
t_29 = (t_30 > 0);
}
if (t_29) {
uint8_t t_31 = v1.f8;
int32_t t_32 = v1.f6;
uint8_t t_33 = v1.f14;
int32_t t_34 = f_block_format(t_31, t_32, t_33);
v5 = t_34;
uint8_t t_35 = (v5 != 0);
if (t_35) {
uint8_t t_36 = f__reads_image_upload(v0, v5);
t_35 = t_36;
}
if (t_35) {
return 3;
}
}
uint8_t t_37 = v1.f9;
if (t_37) {
return 0;
}
uint8_t t_38 = v3;
if (!t_38) {
t_38 = (v2 == 3);
}
uint8_t t_39 = t_38;
if (t_39) {
int32_t t_40 = v1.f5;
t_39 = (t_40 > 1);
}
uint8_t t_41 = t_39;
if (t_41) {
uint8_t t_42 = v1.f10;
t_41 = (!t_42);
}
if (t_41) {
return 4;
}
int64_t t_43 = v1.f0;
uint8_t t_44 = (t_43 == INT64_C(0));
if (!t_44) {
t_44 = (v2 == 5);
}
if (t_44) {
return 0;
}
uint8_t t_45 = (v2 != 6);
if (t_45) {
int32_t t_46 = v1.f7;
t_45 = (t_46 > 0);
}
uint8_t t_47 = t_45;
if (t_47) {
uint8_t t_48 = v1.f13;
t_47 = t_48;
}
uint8_t t_49 = t_47;
if (t_49) {
uint8_t t_50 = v1.f10;
t_49 = (!t_50);
}
uint8_t t_51 = t_49;
if (t_51) {
int32_t t_52 = v1.f5;
t_51 = (t_52 < 0);
}
uint8_t t_53 = t_51;
if (t_53) {
uint8_t t_54 = f_covered_image_upload(v1);
t_53 = t_54;
}
if (t_53) {
return 6;
}
return 5;
}
static inline uint8_t f_covered_image_upload(S_image_upload_PictureFacts v0) {
int32_t t_1 = v0.f2;
uint8_t t_2 = (t_1 > 0);
if (t_2) {
int32_t t_3 = v0.f3;
t_2 = (t_3 > 0);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v0.f2;
t_4 = (t_5 <= 4096);
}
uint8_t t_6 = t_4;
if (t_6) {
int32_t t_7 = v0.f3;
t_6 = (t_7 <= 4096);
}
uint8_t t_8 = t_6;
if (t_8) {
int32_t t_9 = v0.f7;
t_8 = (t_9 > 0);
}
uint8_t t_10 = t_8;
if (t_10) {
int32_t t_11 = v0.f2;
int32_t t_12 = v0.f3;
t_10 = ((((int64_t)((int64_t)t_11)) * ((int64_t)t_12)) <= INT64_C(4194304));
}
uint8_t t_13 = t_10;
if (t_13) {
int64_t t_14 = v0.f0;
int32_t t_15 = v0.f2;
int32_t t_16 = v0.f3;
t_13 = (t_14 == ((((int64_t)((int64_t)t_15)) * ((int64_t)t_16)) * INT64_C(4)));
}
return t_13;
}
static inline int64_t f_below_image_upload(int32_t v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int64_t v5;
v3 = v0;
v4 = v1;
v5 = INT64_C(0);
for (;;) {
uint8_t t_1 = (v3 > 1);
if (!t_1) {
t_1 = (v4 > 1);
}
if (!t_1) break;
int32_t t_2 = (v3 / 2);
int32_t t_3 = t_2 > 1 ? t_2 : 1;
v3 = t_3;
int32_t t_4 = (v4 / 2);
int32_t t_5 = t_4 > 1 ? t_4 : 1;
v4 = t_5;
v5 = (v5 + ((((int64_t)((int64_t)v3)) * ((int64_t)v4)) * ((int64_t)v2)));
}


return v5;
}
static inline int32_t f__byte_image_upload(float v0) {
float t_1 = floorf(v0);
int32_t t_2 = tn_f2i32(t_1);
int32_t t_3 = 0 > t_2 ? 0 : t_2;
int32_t t_4 = 255 < t_3 ? 255 : t_3;
return t_4;
}
static inline int32_t f__encoded(float v0) {
float v1;
float v2;
float t_1 = tn_max_f32(v0, (0.0f));
float t_2 = tn_min_f32(t_1, (1.0f));
v1 = t_2;
float t_3;
uint8_t t_4 = (v1 <= (0.0031308f));
switch (t_4) {
case INT64_C(1):
{
t_3 = (v1 * (12.92f));
break;
}
default: {
t_3 = (((1.055f) * (f_powf_math(v1, ((1.0f) / (2.4f))))) - (0.055f));
break;
}
}
v2 = t_3;
int32_t t_5 = f__byte_image_upload(((v2 * (255.0f)) + (0.5f)));
return t_5;
}
static void f__keep_cover(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, double v4) {
tn_arr * v5;
int32_t v6;
double v7;
int32_t v8;
int32_t v9;
double v10;
float v11;
int32_t v12;
int32_t v13;
int32_t v14;
float v15;
double v16;
tn_arr * v17;
int32_t v18;
int32_t v19;
int32_t v20;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_fill(256, &(int32_t){ 0 }, 4, 5177, 15267266668);
v5 = t_2;
if (1) {
int32_t t_3 = v2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v5->len; void *d_5 = (void *)v5->p;
{
for (v6 = 0; v6 < t_3; v6++) {
int64_t t_6 = (int64_t)((int32_t)(((((int64_t)v1) + (((int64_t)v6) * INT64_C(4))) + INT64_C(3))));
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 15267266670, t_6, l_4);
int32_t t_7 = ((tn_u8 *)d_4)[t_6];
v20 = t_7;
int64_t t_8 = (int64_t)v20;
int64_t t_9 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 15267266670, t_9, l_5);
int32_t t_10 = ((int32_t *)d_5)[t_9];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_5, 0)) tn_panic(1, 15267266670, t_8, l_5);
((int32_t *)d_5)[t_8] = ((int32_t)((((int64_t)t_10) + INT64_C(1))));
}

}

}
v7 = (v4 * ((double)v2));
v8 = 0;
int64_t l_11 = v5->len; void *d_11 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v3, 256, l_11), 1), 1, 1.0)) {
for (v9 = v3; v9 < 256; v9++) {
int32_t t_12 = ((int32_t *)d_11)[(int64_t)v9];
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v8, t_12, &t_13), 0)) tn_panic(217, 15267266674, 0, 0);
v8 = t_13;
}
} else {
for (v9 = v3; v9 < 256; v9++) {
int64_t t_14 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_11, 0)) tn_panic(1, 15267266674, t_14, l_11);
int32_t t_15 = ((int32_t *)d_11)[t_14];
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v8, t_15, &t_16), 0)) tn_panic(217, 15267266674, 0, 0);
v8 = t_16;
}

}

double t_17 = (((double)v8) - v7);
double t_18 = fabs(t_17);
v10 = t_18;
v11 = (1.0f);
if (((uint8_t)tn_lt_f64(v7, v10))) {
v10 = v7;
v11 = (0.0f);
}
v12 = 0;
int64_t l_19 = v5->len; void *d_19 = (void *)v5->p;
{
for (v13 = 0; v13 < 255; v13++) {
v14 = (255 - v13);
int64_t t_20 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_19, 0)) tn_panic(1, 15267266684, t_20, l_19);
int32_t t_21 = ((int32_t *)d_19)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v12, t_21, &t_22), 0)) tn_panic(217, 15267266684, 0, 0);
v12 = t_22;
int64_t t_23 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_19, 0)) tn_panic(1, 15267266685, t_23, l_19);
int32_t t_24 = ((int32_t *)d_19)[t_23];
if ((t_24 == 0)) {
continue;
}
v15 = ((((float)v3) - (0.499f)) / ((float)v14));
double t_25 = (((double)v12) - v7);
double t_26 = fabs(t_25);
v16 = t_26;
uint8_t t_27 = ((uint8_t)tn_lt_f64(v16, v10));
if (!t_27) {
uint8_t t_28 = (v16 == v10);
if (t_28) {
float t_29 = (v15 - (1.0f));
float t_30 = fabsf(t_29);
float t_31 = (v11 - (1.0f));
float t_32 = fabsf(t_31);
t_28 = ((uint8_t)tn_lt_f32(t_30, t_32));
}
t_27 = t_28;
}
if (t_27) {
v10 = v16;
v11 = v15;
}
}

}

if ((v11 == (1.0f))) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
tn_arr * t_33 = tn_del_arr_fill(256, &(int32_t){ 0 }, 4, 5177, 15267266694);
v17 = t_33;
int64_t l_34 = v17->len; void *d_34 = (void *)v17->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 256, l_34), 1), 1, 1.0)) {
for (v18 = 0; v18 < 256; v18++) {
int64_t t_35 = (int64_t)v18;
int32_t t_36 = f__byte_image_upload(((((float)v18) * v11) + (0.5f)));
((int32_t *)d_34)[t_35] = t_36;
}
} else {
for (v18 = 0; v18 < 256; v18++) {
int64_t t_37 = (int64_t)v18;
int32_t t_38 = f__byte_image_upload(((((float)v18) * v11) + (0.5f)));
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_34, 0)) tn_panic(1, 15267266695, t_37, l_34);
((int32_t *)d_34)[t_37] = t_38;
}

}

if (1) {
int32_t t_39 = v2;
int64_t l_40 = v0->len; void *d_40 = (void *)v0->p;
int64_t l_41 = v17->len; void *d_41 = (void *)v17->p;
{
for (v19 = 0; v19 < t_39; v19++) {
int64_t t_42 = (int64_t)((int32_t)(((((int64_t)v1) + (((int64_t)v19) * INT64_C(4))) + INT64_C(3))));
int64_t t_43 = (int64_t)((int32_t)(((((int64_t)v1) + (((int64_t)v19) * INT64_C(4))) + INT64_C(3))));
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_40, 0)) tn_panic(1, 15267266697, t_43, l_40);
int32_t t_44 = ((tn_u8 *)d_40)[t_43];
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_41, 0)) tn_panic(1, 15267266697, t_45, l_41);
int32_t t_46 = ((int32_t *)d_41)[t_45];
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_40, 0)) tn_panic(1, 15267266697, t_42, l_40);
((tn_u8 *)d_40)[t_42] = ((int32_t)(uint8_t)(t_46));
}

}

}
tn_release(mark); tn_del_out(dr_1);
}
static void f_cover_image_upload(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
int32_t v6;
tn_arr * v7;
int32_t v8;
float v9;
int32_t v10;
int32_t v11;
double v12;
tn_arr * v13;
tn_arr * v14;
tn_arr * v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
tn_arr * v21;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v5 = v1;
v6 = v2;
int32_t t_2 = v0->len;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v5, v6, &t_3), 0)) tn_panic(217, 15267266706, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(t_3, 4, &t_4), 0)) tn_panic(217, 15267266706, 0, 0);
uint8_t t_5 = (t_2 == t_4);
if (t_5) {
int32_t t_6 = v4->len;
int64_t t_7 = f_below_image_upload(v5, v6, 4);
t_5 = (((int64_t)((int64_t)t_6)) == t_7);
}
if (__builtin_expect(!t_5, 0)) tn_panic(8, 15267266706, 0, 0);
tn_arr * t_8 = tn_del_arr_fill(256, &(float){ (0.0f) }, 4, 5180, 15267266707);
v7 = t_8;
int64_t l_9 = v7->len; void *d_9 = (void *)v7->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 256, l_9), 1), 1, 1.0)) {
for (v8 = 0; v8 < 256; v8++) {
v9 = (((float)v8) / (255.0f));
int64_t t_10 = (int64_t)v8;
float t_11;
uint8_t t_12 = (v9 <= (0.04045f));
switch (t_12) {
case INT64_C(1):
{
t_11 = (v9 / (12.92f));
break;
}
default: {
t_11 = (f_powf_math(((v9 + (0.055f)) / (1.055f)), (2.4f)));
break;
}
}
((float *)d_9)[t_10] = t_11;
}
} else {
for (v8 = 0; v8 < 256; v8++) {
v9 = (((float)v8) / (255.0f));
int64_t t_13 = (int64_t)v8;
float t_14;
uint8_t t_15 = (v9 <= (0.04045f));
switch (t_15) {
case INT64_C(1):
{
t_14 = (v9 / (12.92f));
break;
}
default: {
t_14 = (f_powf_math(((v9 + (0.055f)) / (1.055f)), (2.4f)));
break;
}
}
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_9, 0)) tn_panic(1, 15267266710, t_13, l_9);
((float *)d_9)[t_13] = t_14;
}

}

v10 = 0;
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v5, v6, &t_16), 0)) tn_panic(217, 15267266713, 0, 0);
int32_t t_17 = t_16;
int64_t l_18 = v0->len; void *d_18 = (void *)v0->p;
int64_t t_19 = INT64_C(0) * 4;
int64_t t_20 = 3;
int64_t t_21 = t_19 + t_20;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_19, (int64_t)(0) * 4, ((int64_t)(t_17) - 1) * 4 + 1) && tn_fits_int(t_21, (int64_t)(0) * 4, ((int64_t)(t_17) - 1) * 4 + 1) && tn_fits(t_21, (int64_t)(0) * 4, ((int64_t)(t_17) - 1) * 4 + 1, l_18), 1), 1, 1.0)) {
for (v11 = 0; v11 < t_17; v11++) {
int32_t t_22;
int32_t t_23 = ((tn_u8 *)d_18)[(((int64_t)v11 * (int64_t)4) + (int64_t)3)];
uint8_t t_24 = (t_23 >= v3);
switch (t_24) {
case INT64_C(1):
{
t_22 = 1;
break;
}
default: {
t_22 = 0;
break;
}
}
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v10, t_22, &t_25), 0)) tn_panic(217, 15267266713, 0, 0);
v10 = t_25;
}
} else {
for (v11 = 0; v11 < t_17; v11++) {
int32_t t_26;
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(v11, 4, &t_27), 0)) tn_panic(217, 15267266713, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, 3, &t_28), 0)) tn_panic(217, 15267266713, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_18, 0)) tn_panic(1, 15267266713, t_29, l_18);
int32_t t_30 = ((tn_u8 *)d_18)[t_29];
uint8_t t_31 = (t_30 >= v3);
switch (t_31) {
case INT64_C(1):
{
t_26 = 1;
break;
}
default: {
t_26 = 0;
break;
}
}
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v10, t_26, &t_32), 0)) tn_panic(217, 15267266713, 0, 0);
v10 = t_32;
}

}

int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(v5, v6, &t_33), 0)) tn_panic(217, 15267266714, 0, 0);
v12 = (((double)v10) / ((double)t_33));
v13 = v0;
int32_t t_34 = (v5 / 2);
int32_t t_35 = t_34 > 1 ? t_34 : 1;
int32_t t_36 = (v6 / 2);
int32_t t_37 = t_36 > 1 ? t_36 : 1;
int32_t t_38; if (__builtin_expect(__builtin_mul_overflow(t_35, t_37, &t_38), 0)) tn_panic(217, 15267266717, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_mul_overflow(t_38, 4, &t_39), 0)) tn_panic(217, 15267266717, 0, 0);
tn_arr * t_40 = tn_del_arr_fill(t_39, &(uint8_t){ 0 }, 1, 5172, 15267266717);
v14 = t_40;
int32_t t_41 = v14->len;
tn_arr * t_42 = tn_del_arr_fill(t_41, &(uint8_t){ 0 }, 1, 5172, 15267266718);
v15 = t_42;
v16 = 0;
int64_t l_43 = v4->len; void *d_43 = (void *)v4->p;
for (;;) {
uint8_t t_44 = (v5 > 1);
if (!t_44) {
t_44 = (v6 > 1);
}
if (!t_44) break;
int32_t t_45 = (v5 / 2);
int32_t t_46 = t_45 > 1 ? t_45 : 1;
v17 = t_46;
int32_t t_47 = (v6 / 2);
int32_t t_48 = t_47 > 1 ? t_47 : 1;
v18 = t_48;
f__smaller_image_upload(v13, v5, v6, v7, v14, v17, v18);
f__bleed(v14, v17, v18, v7);
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(v17, v18, &t_49), 0)) tn_panic(217, 15267266725, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_mul_overflow(t_49, 4, &t_50), 0)) tn_panic(217, 15267266725, 0, 0);
v19 = t_50;
if (1) {
int32_t t_51 = v19;
int64_t l_52 = v14->len; void *d_52 = (void *)v14->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_51, l_52), 1), 1, 1.0)) {
for (v20 = 0; v20 < t_51; v20++) {
int64_t t_53 = (int64_t)((int32_t)((((int64_t)v16) + ((int64_t)v20))));
int32_t t_54 = ((tn_u8 *)d_52)[(int64_t)v20];
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_43, 0)) tn_panic(1, 15267266727, t_53, l_43);
((tn_u8 *)d_43)[t_53] = t_54;
}
} else {
for (v20 = 0; v20 < t_51; v20++) {
int64_t t_55 = (int64_t)((int32_t)((((int64_t)v16) + ((int64_t)v20))));
int64_t t_56 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_52, 0)) tn_panic(1, 15267266727, t_56, l_52);
int32_t t_57 = ((tn_u8 *)d_52)[t_56];
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_43, 0)) tn_panic(1, 15267266727, t_55, l_43);
((tn_u8 *)d_43)[t_55] = t_57;
}

}

}
int32_t t_58; if (__builtin_expect(__builtin_mul_overflow(v17, v18, &t_58), 0)) tn_panic(217, 15267266729, 0, 0);
f__keep_cover(v4, v16, t_58, v3, v12);
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(v16, v19, &t_59), 0)) tn_panic(217, 15267266730, 0, 0);
v16 = t_59;
v21 = v14;
v14 = v15;
v15 = v21;
v13 = v21;
v5 = v17;
v6 = v18;
}


tn_release(mark); tn_del_out(dr_1);
}
static void f__smaller_image_upload(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6) {
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
float v13;
float v14;
float v15;
float v16;
int32_t v17;
int32_t v18;
int32_t v19;
float v20;
int32_t v21;
uint8_t v22;
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v1, v2, &t_2), 0)) tn_panic(217, 15267266741, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_2, 4, &t_3), 0)) tn_panic(217, 15267266741, 0, 0);
uint8_t t_4 = (t_1 >= t_3);
if (t_4) {
int32_t t_5 = v4->len;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v5, v6, &t_6), 0)) tn_panic(217, 15267266741, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(t_6, 4, &t_7), 0)) tn_panic(217, 15267266741, 0, 0);
t_4 = (t_5 >= t_7);
}
uint8_t t_8 = t_4;
if (t_8) {
int32_t t_9 = v3->len;
t_8 = (t_9 == 256);
}
if (__builtin_expect(!t_8, 0)) tn_panic(8, 15267266741, 0, 0);
int32_t t_10 = v6;
int64_t l_11 = v0->len; void *d_11 = (void *)v0->p;
int64_t l_12 = v3->len; void *d_12 = (void *)v3->p;
int64_t l_13 = v4->len; void *d_13 = (void *)v4->p;
{
for (v7 = 0; v7 < t_10; v7++) {
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v7, v2, &t_14), 0)) tn_panic(217, 15267266743, 0, 0);
if (__builtin_expect(v6 == 0, 0)) tn_panic(2, 15267266743, 0, 0);
if (__builtin_expect(v6 == -1 && t_14 == INT32_MIN, 0)) tn_panic(3, 15267266743, 0, 0);
v8 = (t_14 / v6);
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow((v7 + 1), v2, &t_15), 0)) tn_panic(217, 15267266744, 0, 0);
if (__builtin_expect(v6 == 0, 0)) tn_panic(2, 15267266744, 0, 0);
if (__builtin_expect(v6 == -1 && t_15 == INT32_MIN, 0)) tn_panic(3, 15267266744, 0, 0);
v9 = (t_15 / v6);
int32_t t_16 = v5;
{
for (v10 = 0; v10 < t_16; v10++) {
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(v10, v1, &t_17), 0)) tn_panic(217, 15267266746, 0, 0);
if (__builtin_expect(v5 == 0, 0)) tn_panic(2, 15267266746, 0, 0);
if (__builtin_expect(v5 == -1 && t_17 == INT32_MIN, 0)) tn_panic(3, 15267266746, 0, 0);
v11 = (t_17 / v5);
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow((v10 + 1), v1, &t_18), 0)) tn_panic(217, 15267266747, 0, 0);
if (__builtin_expect(v5 == 0, 0)) tn_panic(2, 15267266747, 0, 0);
if (__builtin_expect(v5 == -1 && t_18 == INT32_MIN, 0)) tn_panic(3, 15267266747, 0, 0);
v12 = (t_18 / v5);
v13 = (0.0f);
v14 = (0.0f);
v15 = (0.0f);
v16 = (0.0f);
if (1) {
int32_t t_19 = v9;
{
for (v17 = v8; v17 < t_19; v17++) {
int32_t t_20 = v12;
{
for (v18 = v11; v18 < t_20; v18++) {
v19 = ((int32_t)((((((int64_t)v17) * ((int64_t)v1)) + ((int64_t)v18)) * INT64_C(4))));
int64_t t_21 = (int64_t)((int32_t)((((int64_t)v19) + INT64_C(3))));
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_11, 0)) tn_panic(1, 15267266756, t_21, l_11);
int32_t t_22 = ((tn_u8 *)d_11)[t_21];
v20 = ((float)t_22);
v13 = (v13 + v20);
int64_t t_23 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_11, 0)) tn_panic(1, 15267266758, t_23, l_11);
int32_t t_24 = ((tn_u8 *)d_11)[t_23];
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_12, 0)) tn_panic(1, 15267266758, t_25, l_12);
float t_26 = ((float *)d_12)[t_25];
v14 = (v14 + (t_26 * v20));
int64_t t_27 = (int64_t)((int32_t)((((int64_t)v19) + INT64_C(1))));
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_11, 0)) tn_panic(1, 15267266759, t_27, l_11);
int32_t t_28 = ((tn_u8 *)d_11)[t_27];
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_12, 0)) tn_panic(1, 15267266759, t_29, l_12);
float t_30 = ((float *)d_12)[t_29];
v15 = (v15 + (t_30 * v20));
int64_t t_31 = (int64_t)((int32_t)((((int64_t)v19) + INT64_C(2))));
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_11, 0)) tn_panic(1, 15267266760, t_31, l_11);
int32_t t_32 = ((tn_u8 *)d_11)[t_31];
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_12, 0)) tn_panic(1, 15267266760, t_33, l_12);
float t_34 = ((float *)d_12)[t_33];
v16 = (v16 + (t_34 * v20));
}

}

}

}

v21 = ((int32_t)((((((int64_t)v7) * ((int64_t)v5)) + ((int64_t)v10)) * INT64_C(4))));
v22 = ((uint8_t)tn_lt_f32((0.0f), v13));
int64_t t_35 = (int64_t)v21;
int32_t t_36;
uint8_t t_37 = v22;
switch (t_37) {
case INT64_C(1):
{
int32_t t_38 = f__encoded((v14 / v13));
t_36 = t_38;
break;
}
default: {
t_36 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_13, 0)) tn_panic(1, 15267266765, t_35, l_13);
((tn_u8 *)d_13)[t_35] = ((int32_t)(uint8_t)(t_36));
int64_t t_39 = (int64_t)((int32_t)((((int64_t)v21) + INT64_C(1))));
int32_t t_40;
uint8_t t_41 = v22;
switch (t_41) {
case INT64_C(1):
{
int32_t t_42 = f__encoded((v15 / v13));
t_40 = t_42;
break;
}
default: {
t_40 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_13, 0)) tn_panic(1, 15267266766, t_39, l_13);
((tn_u8 *)d_13)[t_39] = ((int32_t)(uint8_t)(t_40));
int64_t t_43 = (int64_t)((int32_t)((((int64_t)v21) + INT64_C(2))));
int32_t t_44;
uint8_t t_45 = v22;
switch (t_45) {
case INT64_C(1):
{
int32_t t_46 = f__encoded((v16 / v13));
t_44 = t_46;
break;
}
default: {
t_44 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_13, 0)) tn_panic(1, 15267266767, t_43, l_13);
((tn_u8 *)d_13)[t_43] = ((int32_t)(uint8_t)(t_44));
int64_t t_47 = (int64_t)((int32_t)((((int64_t)v21) + INT64_C(3))));
int32_t t_48 = f__byte_image_upload(((v13 / ((float)((int32_t)(((((int64_t)v12) - ((int64_t)v11)) * (((int64_t)v9) - ((int64_t)v8))))))) + (0.5f)));
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_13, 0)) tn_panic(1, 15267266768, t_47, l_13);
((tn_u8 *)d_13)[t_47] = ((int32_t)(uint8_t)(t_48));
}
}

}

}

}

}
static void f__bleed(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
int32_t v6;
float v7;
float v8;
float v9;
float v10;
int32_t v11;
int32_t v12;
int32_t v13;
float v14;
int32_t t_1 = v2;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v3->len; void *d_3 = (void *)v3->p;
{
for (v4 = 0; v4 < t_1; v4++) {
int32_t t_4 = v1;
{
for (v5 = 0; v5 < t_4; v5++) {
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v4, v1, &t_5), 0)) tn_panic(217, 15267266778, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, v5, &t_6), 0)) tn_panic(217, 15267266778, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(t_6, 4, &t_7), 0)) tn_panic(217, 15267266778, 0, 0);
v6 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_8), 0)) tn_panic(217, 15267266779, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_2, 0)) tn_panic(1, 15267266779, t_9, l_2);
int32_t t_10 = ((tn_u8 *)d_2)[t_9];
if ((t_10 != 0)) {
continue;
}
v7 = (0.0f);
v8 = (0.0f);
v9 = (0.0f);
v10 = (0.0f);
if (1) {
int32_t t_11 = (v4 - 1);
int32_t t_12 = t_11 > 0 ? t_11 : 0;
int32_t t_13 = ((int32_t)((((int64_t)v4) + INT64_C(2))));
int32_t t_14 = t_13 < v2 ? t_13 : v2;
int32_t t_15 = t_14;
{
for (v11 = t_12; v11 < t_15; v11++) {
int32_t t_16 = (v5 - 1);
int32_t t_17 = t_16 > 0 ? t_16 : 0;
int32_t t_18 = ((int32_t)((((int64_t)v5) + INT64_C(2))));
int32_t t_19 = t_18 < v1 ? t_18 : v1;
int32_t t_20 = t_19;
{
for (v12 = t_17; v12 < t_20; v12++) {
v13 = ((int32_t)((((((int64_t)v11) * ((int64_t)v1)) + ((int64_t)v12)) * INT64_C(4))));
int64_t t_21 = (int64_t)((int32_t)((((int64_t)v13) + INT64_C(3))));
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_2, 0)) tn_panic(1, 15267266788, t_21, l_2);
int32_t t_22 = ((tn_u8 *)d_2)[t_21];
v14 = ((float)t_22);
v7 = (v7 + v14);
int64_t t_23 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_2, 0)) tn_panic(1, 15267266790, t_23, l_2);
int32_t t_24 = ((tn_u8 *)d_2)[t_23];
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_3, 0)) tn_panic(1, 15267266790, t_25, l_3);
float t_26 = ((float *)d_3)[t_25];
v8 = (v8 + (t_26 * v14));
int64_t t_27 = (int64_t)((int32_t)((((int64_t)v13) + INT64_C(1))));
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_2, 0)) tn_panic(1, 15267266791, t_27, l_2);
int32_t t_28 = ((tn_u8 *)d_2)[t_27];
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_3, 0)) tn_panic(1, 15267266791, t_29, l_3);
float t_30 = ((float *)d_3)[t_29];
v9 = (v9 + (t_30 * v14));
int64_t t_31 = (int64_t)((int32_t)((((int64_t)v13) + INT64_C(2))));
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_2, 0)) tn_panic(1, 15267266792, t_31, l_2);
int32_t t_32 = ((tn_u8 *)d_2)[t_31];
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_3, 0)) tn_panic(1, 15267266792, t_33, l_3);
float t_34 = ((float *)d_3)[t_33];
v10 = (v10 + (t_34 * v14));
}

}

}

}

}
if (((uint8_t)tn_lt_f32((0.0f), v7))) {
int64_t t_35 = (int64_t)v6;
int32_t t_36 = f__encoded((v8 / v7));
if (__builtin_expect((uint8_t)t_36 != t_36, 0)) tn_panic(17, 15267266797, t_36, 1);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_2, 0)) tn_panic(1, 15267266797, t_35, l_2);
((tn_u8 *)d_2)[t_35] = t_36;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_37), 0)) tn_panic(217, 15267266798, 0, 0);
int64_t t_38 = (int64_t)t_37;
int32_t t_39 = f__encoded((v9 / v7));
if (__builtin_expect((uint8_t)t_39 != t_39, 0)) tn_panic(17, 15267266798, t_39, 1);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_2, 0)) tn_panic(1, 15267266798, t_38, l_2);
((tn_u8 *)d_2)[t_38] = t_39;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_40), 0)) tn_panic(217, 15267266799, 0, 0);
int64_t t_41 = (int64_t)t_40;
int32_t t_42 = f__encoded((v10 / v7));
if (__builtin_expect((uint8_t)t_42 != t_42, 0)) tn_panic(17, 15267266799, t_42, 1);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_2, 0)) tn_panic(1, 15267266799, t_41, l_2);
((tn_u8 *)d_2)[t_41] = t_42;
}
}

}

}

}

}
static inline int32_t f__flags_image_upload(S_image_upload_PictureFacts v0) {
int32_t t_1;
uint8_t t_2 = v0.f10;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
t_1 = 1;
break;
}
}
int32_t t_4;
uint8_t t_5 = v0.f11;
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = 2;
break;
}
default: {
t_4 = 0;
break;
}
}
return (t_1 | t_4);
}
static S_gpu_draw_TextureDesc * f__desc_image_upload(S_image_upload_PictureFacts v0, int32_t v1, int32_t v2, tn_str * v3) {
int32_t t_1 = v0.f2;
int32_t t_2 = v0.f3;
int32_t t_3 = f__flags_image_upload(v0);
S_gpu_draw_TextureDesc * t_4 = f_texture_desc(t_1, t_2, v1, (t_3 | v2), v3);
return t_4;
}
static inline int32_t f_send_image_upload(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_str * v4) {
int32_t t_1;
uint8_t t_2 = (v2 != 12);
if (t_2) {
uint8_t t_3 = v1.f10;
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
switch (t_4) {
case INT64_C(1):
{
t_1 = 16;
break;
}
default: {
t_1 = 0;
break;
}
}
S_gpu_draw_TextureDesc * t_5 = f__desc_image_upload(v1, v2, t_1, v4);
int32_t t_6 = f_create_texture(v0, t_5, v3);
return t_6;
}
static inline int32_t f_send_copies(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_str * v5) {
int32_t v6;
S_gpu_draw_TextureDesc * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int64_t v11;
int32_t v12;
int64_t v13;
S_gpu_draw_Region v14;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2;
uint8_t t_3 = (v2 == 1);
switch (t_3) {
case INT64_C(1):
{
t_2 = 1;
break;
}
default: {
t_2 = 4;
break;
}
}
v6 = t_2;
int32_t t_4 = v4->len;
int64_t t_5 = ((int64_t)((int64_t)t_4));
int32_t t_6 = v1.f2;
int32_t t_7 = v1.f3;
int64_t t_8 = f_below_image_upload(t_6, t_7, v6);
if (__builtin_expect(!(t_5 == t_8), 0)) tn_assert_cmp(15267266817, tn_str_int(t_5), tn_str_int(t_8));
S_gpu_draw_TextureDesc * t_9 = f__desc_image_upload(v1, v2, 0, v5);
v7 = t_9;
int32_t t_10 = v1.f2;
v8 = t_10;
int32_t t_11 = v1.f3;
v9 = t_11;
v7->f7 = 1;
for (;;) {
uint8_t t_12 = (v8 > 1);
if (!t_12) {
t_12 = (v9 > 1);
}
if (!t_12) break;
int32_t t_13 = (v8 / 2);
int32_t t_14 = t_13 > 1 ? t_13 : 1;
v8 = t_14;
int32_t t_15 = (v9 / 2);
int32_t t_16 = t_15 > 1 ? t_15 : 1;
v9 = t_16;
int32_t t_17 = v7->f7;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, 1, &t_18), 0)) tn_panic(217, 15267266825, 0, 0);
v7->f7 = t_18;
}


int32_t t_19 = f_create_texture(v0, v7, v3);
v10 = t_19;
if ((v10 == 0)) {
int32_t t_20 = 0;
tn_release(mark); tn_del_out(dr_1); return t_20;
}
v11 = INT64_C(0);
int32_t t_21 = v1.f2;
v8 = t_21;
int32_t t_22 = v1.f3;
v9 = t_22;
int32_t t_23 = v7->f7;
int32_t t_24 = t_23;
{
for (v12 = 1; v12 < t_24; v12++) {
int32_t t_25 = (v8 / 2);
int32_t t_26 = t_25 > 1 ? t_25 : 1;
v8 = t_26;
int32_t t_27 = (v9 / 2);
int32_t t_28 = t_27 > 1 ? t_27 : 1;
v9 = t_28;
v13 = ((((int64_t)((int64_t)v8)) * ((int64_t)v9)) * ((int64_t)v6));
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(v8, v6, &t_29), 0)) tn_panic(217, 15267266836, 0, 0);
S_gpu_draw_Region t_30 = (S_gpu_draw_Region){ .f0 = v12, .f1 = 0, .f2 = 0, .f3 = 0, .f4 = 0, .f5 = v8, .f6 = v9, .f7 = 1, .f8 = t_29, .f9 = 0, .f10 = 0 };
v14 = t_30;
void * t_31 = f_inside_gpu(v4, v11);
uint8_t t_32 = f_update_region_at(v0, v10, v14, t_31, v13);
if ((!t_32)) {
f_destroy_texture(v0, v10);
int32_t t_33 = 0;
tn_release(mark); tn_del_out(dr_1); return t_33;
}
v11 = (v11 + v13);
}

}

int32_t t_34 = v10;
tn_release(mark); tn_del_out(dr_1); return t_34;
}
static inline int32_t f_send_levels(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_str * v5) {
S_gpu_draw_TextureDesc * t_1 = f__desc_image_upload(v1, v2, 0, v5);
int32_t t_2 = f_create_texture_apart(v0, t_1, v3, v4);
return t_2;
}
static inline int32_t f_send_reduced(S_gpu_Gpu * v0, S_image_upload_PictureFacts v1, tn_arr * v2, tn_str * v3) {
tn_arr * v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_arr * v9;
S_gpu_draw_TextureDesc * v10;
v4 = v2;
int32_t t_1 = v1.f2;
v5 = t_1;
int32_t t_2 = v1.f3;
v6 = t_2;
for (;;) {
int32_t t_3 = v6 > v5 ? v6 : v5;
int32_t t_4 = v1.f4;
if (!(t_3 > t_4)) break;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_5), 0)) tn_panic(217, 15267266857, 0, 0);
v7 = (t_5 / 2);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_6), 0)) tn_panic(217, 15267266858, 0, 0);
v8 = (t_6 / 2);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v7, v8, &t_7), 0)) tn_panic(217, 15267266859, 0, 0);
tn_arr * t_8 = tn_del_arr_fill(t_7, &(int32_t){ 0 }, 4, 5177, 15267266859);
v9 = t_8;
f_halve_video_colour(v4, v5, v6, v9);
v4 = v9;
v5 = v7;
v6 = v8;
}


int32_t t_9 = f__flags_image_upload(v1);
int32_t t_10;
uint8_t t_11 = v1.f10;
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = 0;
break;
}
default: {
t_10 = 16;
break;
}
}
S_gpu_draw_TextureDesc * t_13 = f_texture_desc(v5, v6, 0, (t_9 | t_10), v3);
v10 = t_13;
void * t_14 = f_inside_ints(v4, INT64_C(0));
int32_t t_15 = v4->len;
int32_t t_16 = f_create_texture_at(v0, v10, t_14, (((int64_t)((int64_t)t_15)) * INT64_C(4)));
return t_16;
}
static tn_enum * f_inspect_ktx2_check(tn_arr * v0) {
int64_t v1;
int64_t v2;
int64_t v3;
int64_t v4;
int64_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
uint8_t v9;
uint8_t v10;
int32_t v11;
int64_t v12;
uint64_t v13;
int32_t v14;
uint64_t v15;
uint64_t v16;
uint64_t v17;
int32_t t_1 = v0->len;
uint8_t t_2 = (t_1 < 80);
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = (((int64_t)((int64_t)t_3)) > INT64_C(536870912));
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f_is_ktx2(v0);
t_4 = (!t_5);
}
if (t_4) {
static const struct { int32_t len; char d[49]; } s_6 = { 48, { 75,84,88,50,58,32,105,110,118,97,108,105,100,32,115,105,103,110,97,116,117,114,101,32,111,114,32,99,111,110,116,97,105,110,101,114,32,115,105,122,101,32,98,117,100,103,101,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_66));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_66));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_66 *)t_7)->f0 = ((tn_str *)&s_6);
#else
((V_ea9277c9_66 *)t_7)->f0 = ((tn_str *)&s_6);
#endif
return t_7;
}
int64_t t_8 = f_low_first(v0, 12);
v1 = t_8;
int64_t t_9 = f_low_first(v0, 20);
v2 = t_9;
int64_t t_10 = f_low_first(v0, 24);
v3 = t_10;
int64_t t_11 = f_low_first(v0, 28);
v4 = t_11;
int64_t t_12 = f_low_first(v0, 32);
v5 = t_12;
int64_t t_13 = f_low_first(v0, 36);
v6 = t_13;
int64_t t_14 = f_low_first(v0, 40);
int64_t t_15 = ((int64_t)INT64_C(1));
int64_t t_16 = t_15 > t_14 ? t_15 : t_14;
v7 = t_16;
int64_t t_17 = f_low_first(v0, 44);
v8 = t_17;
v9 = (v3 == INT64_C(0));
v10 = (v4 > INT64_C(0));
uint8_t t_18 = (v8 > INT64_C(2));
if (!t_18) {
uint8_t t_19 = (v8 == INT64_C(1));
if (t_19) {
t_19 = (v1 != INT64_C(0));
}
t_18 = t_19;
}
if (t_18) {
static const struct { int32_t len; char d[52]; } s_20 = { 51, { 75,84,88,50,58,32,99,111,110,116,114,97,100,105,99,116,111,114,121,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,115,117,112,101,114,99,111,109,112,114,101,115,115,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_21 = tn_alloc(sizeof(V_93a359bc_66));
#else
tn_enum * t_21 = tn_alloc(sizeof(V_ea9277c9_66));
#endif
t_21->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_66 *)t_21)->f0 = ((tn_str *)&s_20);
#else
((V_ea9277c9_66 *)t_21)->f0 = ((tn_str *)&s_20);
#endif
return t_21;
}
v11 = 16384;
uint8_t t_22 = (v2 < INT64_C(1));
if (!t_22) {
t_22 = (v2 > ((int64_t)v11));
}
uint8_t t_23 = t_22;
if (!t_23) {
t_23 = (v3 > ((int64_t)v11));
}
uint8_t t_24 = t_23;
if (!t_24) {
t_24 = (v4 > ((int64_t)v11));
}
uint8_t t_25 = t_24;
if (!t_25) {
t_25 = (v5 > INT64_C(2048));
}
uint8_t t_26 = t_25;
if (!t_26) {
uint8_t t_27 = (v6 != INT64_C(1));
if (t_27) {
t_27 = (v6 != INT64_C(6));
}
t_26 = t_27;
}
uint8_t t_28 = t_26;
if (!t_28) {
uint8_t t_29 = v9;
if (t_29) {
uint8_t t_30 = v10;
if (!t_30) {
t_30 = (v6 != INT64_C(1));
}
uint8_t t_31 = t_30;
if (!t_31) {
t_31 = (v5 > INT64_C(1));
}
t_29 = t_31;
}
t_28 = t_29;
}
uint8_t t_32 = t_28;
if (!t_32) {
uint8_t t_33 = v10;
if (t_33) {
uint8_t t_34 = (v6 != INT64_C(1));
if (!t_34) {
t_34 = (v5 > INT64_C(1));
}
t_33 = t_34;
}
t_32 = t_33;
}
uint8_t t_35 = t_32;
if (!t_35) {
uint8_t t_36 = (v6 == INT64_C(6));
if (t_36) {
uint8_t t_37 = v9;
if (!t_37) {
t_37 = (v2 != v3);
}
t_36 = t_37;
}
t_35 = t_36;
}
if (t_35) {
static const struct { int32_t len; char d[49]; } s_38 = { 48, { 75,84,88,50,58,32,105,110,118,97,108,105,100,32,104,101,97,100,101,114,32,100,105,109,101,110,115,105,111,110,115,47,116,101,120,116,117,114,101,32,116,111,112,111,108,111,103,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_39 = tn_alloc(sizeof(V_93a359bc_66));
#else
tn_enum * t_39 = tn_alloc(sizeof(V_ea9277c9_66));
#endif
t_39->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_66 *)t_39)->f0 = ((tn_str *)&s_38);
#else
((V_ea9277c9_66 *)t_39)->f0 = ((tn_str *)&s_38);
#endif
return t_39;
}
v12 = (INT64_C(80) + (v7 * INT64_C(24)));
int64_t t_40 = v4 > v3 ? v4 : v3;
int64_t t_41 = t_40 > v2 ? t_40 : v2;
int32_t t_42 = f_chain_texture_files(((int32_t)t_41));
uint8_t t_43 = (v7 > ((int64_t)t_42));
if (!t_43) {
int32_t t_44 = v0->len;
t_43 = (v12 > ((int64_t)t_44));
}
if (t_43) {
static const struct { int32_t len; char d[39]; } s_45 = { 38, { 75,84,88,50,58,32,105,110,118,97,108,105,100,32,111,114,32,116,114,117,110,99,97,116,101,100,32,108,101,118,101,108,32,105,110,100,101,120,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_66));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_66));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_66 *)t_46)->f0 = ((tn_str *)&s_45);
#else
((V_ea9277c9_66 *)t_46)->f0 = ((tn_str *)&s_45);
#endif
return t_46;
}
int32_t t_47 = v0->len;
v13 = ((uint64_t)((int64_t)t_47));
int32_t t_48 = ((int32_t)v7);
char *m_49 = tn_mark();
int64_t dr_50 = tn_del_in();
{
for (v14 = 0; v14 < t_48; v14++) { tn_release(m_49); tn_del_round(dr_50);
uint64_t t_51 = f_index_texture_files(v0, v14, 0);
v15 = t_51;
uint64_t t_52 = f_index_texture_files(v0, v14, 1);
v16 = t_52;
uint64_t t_53 = f_index_texture_files(v0, v14, 2);
v17 = t_53;
uint8_t t_54 = (v15 < ((uint64_t)v12));
if (!t_54) {
t_54 = (v15 > v13);
}
uint8_t t_55 = t_54;
if (!t_55) {
t_55 = (v16 == ((uint64_t)UINT64_C(0)));
}
uint8_t t_56 = t_55;
if (!t_56) {
t_56 = (v16 > (v13 - v15));
}
uint8_t t_57 = t_56;
if (!t_57) {
t_57 = (v17 == ((uint64_t)UINT64_C(0)));
}
uint8_t t_58 = t_57;
if (!t_58) {
t_58 = (v17 > ((uint64_t)INT64_C(536870912)));
}
if (t_58) {
static const struct { int32_t len; char d[40]; } s_59 = { 39, { 75,84,88,50,58,32,108,101,118,101,108,32,112,97,121,108,111,97,100,47,105,110,100,101,120,32,111,117,116,32,111,102,32,98,111,117,110,100,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_60 = tn_alloc(sizeof(V_93a359bc_66));
#else
tn_enum * t_60 = tn_alloc(sizeof(V_ea9277c9_66));
#endif
t_60->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_66 *)t_60)->f0 = ((tn_str *)&s_59);
#else
((V_ea9277c9_66 *)t_60)->f0 = ((tn_str *)&s_59);
#endif
tn_enum * t_61 = t_60;
tn_del_out(dr_50);
return t_61;
}
}
tn_release(m_49); tn_del_round(dr_50);
}
 tn_del_out(dr_50);
int64_t t_62 = ((int64_t)INT64_C(1));
int64_t t_63 = t_62 > v3 ? t_62 : v3;
int64_t t_64 = ((int64_t)INT64_C(1));
int64_t t_65 = t_64 > v4 ? t_64 : v4;
int64_t t_66 = ((int64_t)INT64_C(1));
int64_t t_67 = t_66 > v5 ? t_66 : v5;
if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 15284043819, v6, 4);
uint8_t t_68 = (v1 == INT64_C(0));
if (!t_68) {
t_68 = (v8 == INT64_C(1));
}
S_ktx2_check_Ktx2Source t_69 = (S_ktx2_check_Ktx2Source){ .f0 = ((int32_t)v2), .f1 = ((int32_t)t_63), .f2 = ((int32_t)t_65), .f3 = ((int32_t)t_67), .f4 = ((int32_t)v6), .f5 = ((int32_t)v7), .f6 = v9, .f7 = v10, .f8 = t_68 };
tn_enum * t_70 = tn_alloc(sizeof(V_fc950b28));
t_70->tag = 0;
((V_fc950b28 *)t_70)->f0 = t_69;
return t_70;
}
static tn_enum * f_check_ktx2_check(S_ktx2_check_Ktx2Source v0, uint8_t v1, uint8_t v2, tn_arr * v3) {
int32_t v4;
uint8_t v5;
uint8_t v6;
int64_t v7;
int32_t v8;
int64_t v9;
int64_t v10;
int64_t v11;
v4 = 16384;
int32_t t_1 = v0.f0;
uint8_t t_2 = (t_1 >= 1);
if (t_2) {
int32_t t_3 = v0.f1;
t_2 = (t_3 >= 1);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v0.f2;
t_4 = (t_5 >= 1);
}
uint8_t t_6 = t_4;
if (t_6) {
int32_t t_7 = v0.f0;
t_6 = (t_7 <= v4);
}
uint8_t t_8 = t_6;
if (t_8) {
int32_t t_9 = v0.f1;
t_8 = (t_9 <= v4);
}
uint8_t t_10 = t_8;
if (t_10) {
int32_t t_11 = v0.f2;
t_10 = (t_11 <= v4);
}
v5 = t_10;
int32_t t_12 = v0.f4;
uint8_t t_13 = (t_12 == 1);
if (t_13) {
int32_t t_14 = v0.f3;
t_13 = (t_14 == 1);
}
v6 = t_13;
uint8_t t_15 = (!v2);
if (!t_15) {
t_15 = (!v5);
}
uint8_t t_16 = t_15;
if (!t_16) {
int32_t t_17 = v0.f3;
t_16 = (t_17 < 1);
}
uint8_t t_18 = t_16;
if (!t_18) {
int32_t t_19 = v0.f3;
t_18 = (t_19 > 2048);
}
uint8_t t_20 = t_18;
if (!t_20) {
int32_t t_21 = v0.f4;
uint8_t t_22 = (t_21 != 1);
if (t_22) {
int32_t t_23 = v0.f4;
t_22 = (t_23 != 6);
}
t_20 = t_22;
}
uint8_t t_24 = t_20;
if (!t_24) {
uint8_t t_25 = v0.f7;
uint8_t t_26 = t_25;
if (t_26) {
uint8_t t_27 = v0.f6;
uint8_t t_28 = t_27;
if (!t_28) {
t_28 = (!v6);
}
t_26 = t_28;
}
t_24 = t_26;
}
uint8_t t_29 = t_24;
if (!t_29) {
uint8_t t_30 = v0.f6;
uint8_t t_31 = t_30;
if (t_31) {
int32_t t_32 = v0.f1;
uint8_t t_33 = (t_32 != 1);
if (!t_33) {
int32_t t_34 = v0.f2;
t_33 = (t_34 != 1);
}
uint8_t t_35 = t_33;
if (!t_35) {
t_35 = (!v6);
}
t_31 = t_35;
}
t_29 = t_31;
}
uint8_t t_36 = t_29;
if (!t_36) {
int32_t t_37 = v0.f2;
uint8_t t_38 = (t_37 > 1);
if (t_38) {
t_38 = (!v6);
}
t_36 = t_38;
}
uint8_t t_39 = t_36;
if (!t_39) {
int32_t t_40 = v0.f4;
uint8_t t_41 = (t_40 == 6);
if (t_41) {
int32_t t_42 = v0.f0;
int32_t t_43 = v0.f1;
uint8_t t_44 = (t_42 != t_43);
if (!t_44) {
int32_t t_45 = v0.f2;
t_44 = (t_45 != 1);
}
t_41 = t_44;
}
t_39 = t_41;
}
uint8_t t_46 = t_39;
if (!t_46) {
int32_t t_47 = v3->len;
t_46 = (t_47 == 0);
}
if (t_46) {
static const struct { int32_t len; char d[56]; } s_48 = { 55, { 75,84,88,50,32,116,114,97,110,115,99,111,100,101,114,58,32,105,110,118,97,108,105,100,32,100,105,109,101,110,115,105,111,110,115,44,32,116,111,112,111,108,111,103,121,32,111,114,32,102,111,114,109,97,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_49 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_49 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_49->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_49)->f0 = ((tn_str *)&s_48);
#else
((V_ea9277c9_13 *)t_49)->f0 = ((tn_str *)&s_48);
#endif
return t_49;
}
int32_t t_50 = v3->len;
int32_t t_51 = v0.f0;
int32_t t_52 = v0.f1;
int32_t t_53 = v0.f2;
int32_t t_54 = t_53 > t_52 ? t_53 : t_52;
int32_t t_55 = t_54 > t_51 ? t_54 : t_51;
int32_t t_56 = f_chain_texture_files(t_55);
if ((t_50 > t_56)) {
static const struct { int32_t len; char d[35]; } s_57 = { 34, { 75,84,88,50,32,116,114,97,110,115,99,111,100,101,114,58,32,105,110,118,97,108,105,100,32,109,105,112,32,99,104,97,105,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_58 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_58 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_58->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_58)->f0 = ((tn_str *)&s_57);
#else
((V_ea9277c9_13 *)t_58)->f0 = ((tn_str *)&s_57);
#endif
return t_58;
}
v7 = INT64_C(0);
int32_t t_59 = v3->len;
int32_t t_60 = t_59;
int64_t l_61 = v3->len; void *d_61 = (void *)v3->p;
char *m_62 = tn_mark();
int64_t dr_63 = tn_del_in();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_60, l_61), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_60; v8++) { tn_release(m_62); tn_del_round(dr_63);
int32_t t_64 = v0.f0;
int32_t t_65 = (t_64 >> (v8 & 31));
int32_t t_66 = t_65 > 1 ? t_65 : 1;
int32_t t_67 = v0.f1;
int32_t t_68 = (t_67 >> (v8 & 31));
int32_t t_69 = t_68 > 1 ? t_68 : 1;
int64_t t_70 = f_size_texture_blocks(v1, t_66, t_69);
v9 = t_70;
int32_t t_71 = v0.f3;
int32_t t_72 = v0.f4;
int32_t t_73 = v0.f2;
int64_t t_74 = INT64_C(1);
int64_t t_75 = (((int64_t)t_73) >> (v8 & 63));
int64_t t_76 = t_75 > t_74 ? t_75 : t_74;
v10 = ((((int64_t)((int64_t)t_71)) * ((int64_t)t_72)) * t_76);
int64_t t_77 = INT64_C(536870912);
if (__builtin_expect(v10 == 0, 0)) tn_panic(2, 15284043836, 0, 0);
if ((v9 > (t_77 / v10))) {
static const struct { int32_t len; char d[41]; } s_78 = { 40, { 75,84,88,50,32,116,114,97,110,115,99,111,100,101,114,58,32,105,110,118,97,108,105,100,32,109,105,112,32,98,121,116,101,32,115,116,114,105,100,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_79 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_79 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_79->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_79)->f0 = ((tn_str *)&s_78);
#else
((V_ea9277c9_13 *)t_79)->f0 = ((tn_str *)&s_78);
#endif
tn_enum * t_80 = t_79;
tn_del_out(dr_63);
return t_80;
}
v11 = (v9 * v10);
int64_t t_81 = ((int64_t *)d_61)[(int64_t)v8];
uint8_t t_82 = (t_81 != v11);
if (!t_82) {
t_82 = (v7 > (INT64_C(536870912) - v11));
}
if (t_82) {
static const struct { int32_t len; char d[50]; } s_83 = { 49, { 75,84,88,50,32,116,114,97,110,115,99,111,100,101,114,58,32,109,105,112,32,112,97,121,108,111,97,100,32,115,105,122,101,47,98,117,100,103,101,116,32,109,105,115,109,97,116,99,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_84 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_84 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_84->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_84)->f0 = ((tn_str *)&s_83);
#else
((V_ea9277c9_13 *)t_84)->f0 = ((tn_str *)&s_83);
#endif
tn_enum * t_85 = t_84;
tn_del_out(dr_63);
return t_85;
}
v7 = (v7 + v11);
}
} else {
for (v8 = 0; v8 < t_60; v8++) { tn_release(m_62); tn_del_round(dr_63);
int32_t t_86 = v0.f0;
int32_t t_87 = (t_86 >> (v8 & 31));
int32_t t_88 = t_87 > 1 ? t_87 : 1;
int32_t t_89 = v0.f1;
int32_t t_90 = (t_89 >> (v8 & 31));
int32_t t_91 = t_90 > 1 ? t_90 : 1;
int64_t t_92 = f_size_texture_blocks(v1, t_88, t_91);
v9 = t_92;
int32_t t_93 = v0.f3;
int32_t t_94 = v0.f4;
int32_t t_95 = v0.f2;
int64_t t_96 = INT64_C(1);
int64_t t_97 = (((int64_t)t_95) >> (v8 & 63));
int64_t t_98 = t_97 > t_96 ? t_97 : t_96;
v10 = ((((int64_t)((int64_t)t_93)) * ((int64_t)t_94)) * t_98);
int64_t t_99 = INT64_C(536870912);
if (__builtin_expect(v10 == 0, 0)) tn_panic(2, 15284043836, 0, 0);
if ((v9 > (t_99 / v10))) {
static const struct { int32_t len; char d[41]; } s_100 = { 40, { 75,84,88,50,32,116,114,97,110,115,99,111,100,101,114,58,32,105,110,118,97,108,105,100,32,109,105,112,32,98,121,116,101,32,115,116,114,105,100,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_101 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_101 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_101->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_101)->f0 = ((tn_str *)&s_100);
#else
((V_ea9277c9_13 *)t_101)->f0 = ((tn_str *)&s_100);
#endif
tn_enum * t_102 = t_101;
tn_del_out(dr_63);
return t_102;
}
v11 = (v9 * v10);
int64_t t_103 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_61, 0)) tn_panic(1, 15284043838, t_103, l_61);
int64_t t_104 = ((int64_t *)d_61)[t_103];
uint8_t t_105 = (t_104 != v11);
if (!t_105) {
t_105 = (v7 > (INT64_C(536870912) - v11));
}
if (t_105) {
static const struct { int32_t len; char d[50]; } s_106 = { 49, { 75,84,88,50,32,116,114,97,110,115,99,111,100,101,114,58,32,109,105,112,32,112,97,121,108,111,97,100,32,115,105,122,101,47,98,117,100,103,101,116,32,109,105,115,109,97,116,99,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_107 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_107 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_107->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_107)->f0 = ((tn_str *)&s_106);
#else
((V_ea9277c9_13 *)t_107)->f0 = ((tn_str *)&s_106);
#endif
tn_enum * t_108 = t_107;
tn_del_out(dr_63);
return t_108;
}
v7 = (v7 + v11);
}
tn_release(m_62); tn_del_round(dr_63);
}
 tn_del_out(dr_63);
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__material_model_batching(tn_enum * v0, tn_arr * v1) {
tn_str * v2;
int32_t v3;
int32_t v4;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
tn_str * t_2 = f_text_json_values(v0, ((tn_str *)&s_1));
v2 = t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_3)))) {
static const struct { int32_t len; char d[25]; } s_4 = { 24, { 101,120,112,101,99,116,101,100,32,97,32,109,97,116,101,114,105,97,108,32,110,97,109,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_5)->f0 = ((tn_str *)&s_4);
#else
((V_ea9277c9_11 *)t_5)->f0 = ((tn_str *)&s_4);
#endif
return t_5;
}
v3 = (-1);
int32_t t_6 = v1->len;
int32_t t_7 = t_6;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_7, l_8), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_7; v4++) { tn_release(m_9); tn_del_round(dr_10);
tn_str * t_11 = ((tn_str * *)d_8)[(int64_t)v4];
if (((uint8_t)!tn_streq(t_11, v2))) {
continue;
}
if ((v3 >= 0)) {
static const struct { int32_t len; char d[21]; } s_12 = { 20, { 97,109,98,105,103,117,111,117,115,32,109,97,116,101,114,105,97,108,58,32,0 } };
tn_str * t_13 = tn_concat(((tn_str *)&s_12), v2);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_11 *)t_14)->f0 = t_13;
#endif
tn_enum * t_15 = t_14;
tn_del_out(dr_10);
return t_15;
}
v3 = v4;
}
} else {
for (v4 = 0; v4 < t_7; v4++) { tn_release(m_9); tn_del_round(dr_10);
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_8, 0)) tn_panic(1, 15300821038, t_16, l_8);
tn_str * t_17 = ((tn_str * *)d_8)[t_16];
if (((uint8_t)!tn_streq(t_17, v2))) {
continue;
}
if ((v3 >= 0)) {
static const struct { int32_t len; char d[21]; } s_18 = { 20, { 97,109,98,105,103,117,111,117,115,32,109,97,116,101,114,105,97,108,58,32,0 } };
tn_str * t_19 = tn_concat(((tn_str *)&s_18), v2);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_20)->f0 = t_19;
#else
((V_ea9277c9_11 *)t_20)->f0 = t_19;
#endif
tn_enum * t_21 = t_20;
tn_del_out(dr_10);
return t_21;
}
v3 = v4;
}
tn_release(m_9); tn_del_round(dr_10);
}
 tn_del_out(dr_10);
if ((v3 < 0)) {
static const struct { int32_t len; char d[19]; } s_22 = { 18, { 117,110,107,110,111,119,110,32,109,97,116,101,114,105,97,108,58,32,0 } };
tn_str * t_23 = tn_concat(((tn_str *)&s_22), v2);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_24 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_24 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_24->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_24)->f0 = t_23;
#else
((V_ea9277c9_11 *)t_24)->f0 = t_23;
#endif
return t_24;
}
tn_enum * t_25 = tn_alloc(sizeof(V_c7488975));
t_25->tag = 0;
((V_c7488975 *)t_25)->f0 = v3;
return t_25;
}
static tn_enum * f__distance_model_batching(tn_enum * v0, tn_str * v1, double v2) {
double v3;
uint8_t t_1 = f_has_key_json_values(v0, v1);
if ((!t_1)) {
tn_enum * t_2 = tn_alloc(sizeof(V_70b88fff_2));
t_2->tag = 0;
((V_70b88fff_2 *)t_2)->f0 = v2;
return t_2;
}
tn_enum * t_3 = f____json(v0, v1);
double t_4 = f_number_json_values(t_3, (-1.0));
v3 = t_4;
uint8_t t_5 = (v3 >= (0.0));
if (t_5) {
t_5 = ((v3 - v3) == (0.0));
}
if ((!t_5)) {
static const struct { int32_t len; char d[32]; } s_6 = { 31, { 32,109,117,115,116,32,98,101,32,102,105,110,105,116,101,32,97,110,100,32,110,111,110,110,101,103,97,116,105,118,101,0 } };
tn_str * t_7 = tn_concat(v1, ((tn_str *)&s_6));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_97));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_97));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_97 *)t_8)->f0 = t_7;
#else
((V_ea9277c9_97 *)t_8)->f0 = t_7;
#endif
return t_8;
}
tn_enum * t_9 = tn_alloc(sizeof(V_70b88fff_2));
t_9->tag = 0;
((V_70b88fff_2 *)t_9)->f0 = v3;
return t_9;
}
static inline uint8_t f__is_text_model_batching(tn_enum * v0) {
uint8_t t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
case INT64_C(3):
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
static inline uint8_t f__is_flag_model_batching(tn_enum * v0) {
uint8_t t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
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
static inline tn_enum * f__need_model_batching(tn_str * v0) {
tn_str * t_1 = v0;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 99,111,109,112,117,116,101,0 } };
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 114,103,98,97,49,54,102,0 } };
static const struct { int32_t len; char d[15]; } s_4 = { 14, { 116,101,120,116,117,114,101,50,100,65,114,114,97,121,0 } };
if (tn_streq(t_1, ((tn_str *)&s_2))) {
tn_enum * t_5 = tn_alloc(sizeof(V_c7488975));
t_5->tag = 0;
((V_c7488975 *)t_5)->f0 = 1;
return t_5;
} else
if (tn_streq(t_1, ((tn_str *)&s_3))) {
tn_enum * t_6 = tn_alloc(sizeof(V_c7488975));
t_6->tag = 0;
((V_c7488975 *)t_6)->f0 = 2;
return t_6;
} else
if (tn_streq(t_1, ((tn_str *)&s_4))) {
tn_enum * t_7 = tn_alloc(sizeof(V_c7488975));
t_7->tag = 0;
((V_c7488975 *)t_7)->f0 = 4;
return t_7;
} else
if (1) {
static const struct { int32_t len; char d[40]; } s_8 = { 39, { 117,110,107,110,111,119,110,32,109,97,116,101,114,105,97,108,32,116,101,99,104,110,105,113,117,101,32,99,97,112,97,98,105,108,105,116,121,58,32,0 } };
tn_str * t_9 = tn_concat(((tn_str *)&s_8), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_10 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_10 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_10->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_10)->f0 = t_9;
#else
((V_ea9277c9_11 *)t_10)->f0 = t_9;
#endif
return t_10;
} else
__builtin_unreachable();
}
static inline tn_enum * f__fit_model_batching(tn_str * v0) {
tn_str * t_1 = v0;
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 97,117,116,111,0 } };
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 102,117,108,108,0 } };
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 116,114,105,109,0 } };
if (tn_streq(t_1, ((tn_str *)&s_2))) {
tn_enum * t_5 = tn_alloc(sizeof(V_a7381ed0_13));
t_5->tag = 0;
((V_a7381ed0_13 *)t_5)->f0 = 0;
return t_5;
} else
if (tn_streq(t_1, ((tn_str *)&s_3))) {
tn_enum * t_6 = tn_alloc(sizeof(V_a7381ed0_13));
t_6->tag = 0;
((V_a7381ed0_13 *)t_6)->f0 = 1;
return t_6;
} else
if (tn_streq(t_1, ((tn_str *)&s_4))) {
tn_enum * t_7 = tn_alloc(sizeof(V_a7381ed0_13));
t_7->tag = 0;
((V_a7381ed0_13 *)t_7)->f0 = 2;
return t_7;
} else
if (1) {
static const struct { int32_t len; char d[40]; } s_8 = { 39, { 105,109,112,111,115,116,111,114,32,102,105,116,32,109,117,115,116,32,98,101,32,97,117,116,111,44,32,102,117,108,108,32,111,114,32,116,114,105,109,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_270));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_270));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_270 *)t_9)->f0 = ((tn_str *)&s_8);
#else
((V_ea9277c9_270 *)t_9)->f0 = ((tn_str *)&s_8);
#endif
return t_9;
} else
__builtin_unreachable();
}
static inline tn_enum * f__place_model_batching(tn_str * v0, tn_str * v1) {
tn_str * t_1 = v0;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 105,110,104,101,114,105,116,0 } };
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 100,101,100,105,99,97,116,101,100,0 } };
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 114,105,103,105,100,76,111,100,0 } };
if (tn_streq(t_1, ((tn_str *)&s_2))) {
tn_enum * t_5 = tn_alloc(sizeof(V_a7381ed0_14));
t_5->tag = 0;
((V_a7381ed0_14 *)t_5)->f0 = 1;
return t_5;
} else
if (tn_streq(t_1, ((tn_str *)&s_3))) {
tn_enum * t_6 = tn_alloc(sizeof(V_a7381ed0_14));
t_6->tag = 0;
((V_a7381ed0_14 *)t_6)->f0 = 2;
return t_6;
} else
if (tn_streq(t_1, ((tn_str *)&s_4))) {
tn_enum * t_7 = tn_alloc(sizeof(V_a7381ed0_14));
t_7->tag = 0;
((V_a7381ed0_14 *)t_7)->f0 = 3;
return t_7;
} else
if (1) {
static const struct { int32_t len; char d[52]; } s_8 = { 51, { 103,101,111,109,101,116,114,121,80,111,111,108,32,109,117,115,116,32,98,101,32,105,110,104,101,114,105,116,44,32,100,101,100,105,99,97,116,101,100,32,111,114,32,114,105,103,105,100,76,111,100,0 } };
tn_str * t_9 = tn_concat(v1, ((tn_str *)&s_8));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_10 = tn_alloc(sizeof(V_93a359bc_271));
#else
tn_enum * t_10 = tn_alloc(sizeof(V_ea9277c9_271));
#endif
t_10->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_271 *)t_10)->f0 = t_9;
#else
((V_ea9277c9_271 *)t_10)->f0 = t_9;
#endif
return t_10;
} else
__builtin_unreachable();
}
static tn_enum * f__techniques(tn_enum * v0, tn_arr * v1, double v2, S_model_batching_BatchingHost * v3) {
tn_arr * v4;
int32_t v5;
tn_enum * v6;
tn_map * v7;
tn_str * v8;
tn_str * v9;
int32_t v10;
int32_t v11;
tn_str * v12;
int32_t v13;
int32_t v14;
tn_str * v15;
double v16;
double v17;
tn_str * v18;
double v19;
double v20;
tn_enum * v21;
int32_t v22;
int32_t v23;
tn_str * v24;
int32_t v25;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 115,111,117,114,99,101,0 } };
static const struct { int32_t len; char d[4]; } s_2 = { 3, { 117,115,101,0 } };
static const struct { int32_t len; char d[12]; } s_3 = { 11, { 109,105,110,68,105,115,116,97,110,99,101,0 } };
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 109,97,120,68,105,115,116,97,110,99,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 115,99,104,101,109,101,0 } };
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 114,101,113,117,105,114,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(6, 8, 15300821096);
#else
tn_arr * t_7 = tn_arr_new(6, 4, 15300821096);
#endif
((tn_str * *)t_7->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_7->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_7->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_7->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_7->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_7->p)[5] = ((tn_str *)&s_6);
v4 = t_7;
uint8_t t_8 = f_is_array(v0);
uint8_t t_9 = (!t_8);
if (!t_9) {
int32_t t_10 = f_count_json_values(v0);
t_9 = (t_10 > 256);
}
if (t_9) {
static const struct { int32_t len; char d[55]; } s_11 = { 54, { 109,97,116,101,114,105,97,108,84,101,99,104,110,105,113,117,101,115,32,101,120,112,101,99,116,115,32,97,110,32,97,114,114,97,121,32,111,102,32,117,112,32,116,111,32,50,53,54,32,114,117,108,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_12->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_12)->f0 = ((tn_str *)&s_11);
#else
((V_ea9277c9_13 *)t_12)->f0 = ((tn_str *)&s_11);
#endif
return t_12;
}
int32_t t_13 = f_count_json_values(v0);
int32_t t_14 = t_13;
{
for (v5 = 0; v5 < t_14; v5++) {
tn_enum * t_15 = f_at_json(v0, v5);
v6 = t_15;
tn_enum * t_16 = v6;
switch (t_16->tag) {
case INT64_C(5):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_e977448d *)t_16)->f0;
#else
v7 = ((V_02b84698 *)t_16)->f0;
#endif
tn_arr * t_17 = tn_map_keys(v7, 10, 15300821102);
tn_arr * t_18 = t_17;
int32_t t_19 = t_18->len;
char *m_20 = tn_mark();
int64_t dr_21 = tn_del_in();
for (int64_t it_18 = 0; it_18 < t_19; it_18++) { tn_release(m_20); tn_del_round(dr_21);
v8 = ((tn_str * *)t_18->p)[it_18];
uint8_t t_22 = tn_index_str(v4, (int64_t)v8) >= 0;
if ((!t_22)) {
static const struct { int32_t len; char d[26]; } s_23 = { 25, { 117,110,107,110,111,119,110,32,116,101,99,104,110,105,113,117,101,32,102,105,101,108,100,58,32,0 } };
tn_str * t_24 = tn_concat(((tn_str *)&s_23), v8);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_25 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_25 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_25->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_25)->f0 = t_24;
#else
((V_ea9277c9_13 *)t_25)->f0 = t_24;
#endif
tn_enum * t_26 = t_25;
tn_del_out(dr_21);
return t_26;
}
}
tn_release(m_20); tn_del_round(dr_21);
 tn_del_out(dr_21);
break;
}
default: {
break;
}
}
int32_t t_27;
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 115,111,117,114,99,101,0 } };
tn_enum * t_29 = f____json(v6, ((tn_str *)&s_28));
tn_enum * t_30 = f__material_model_batching(t_29, v1);
tn_enum * t_31 = t_30;
switch (t_31->tag) {
case INT64_C(0):
{
v10 = ((V_c7488975 *)t_31)->f0;
t_27 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_11 *)t_31)->f0;
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_13));
#else
v9 = ((V_ea9277c9_11 *)t_31)->f0;
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_32->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_32)->f0 = v9;
#else
((V_ea9277c9_13 *)t_32)->f0 = v9;
#endif
return t_32;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v11 = t_27;
int32_t t_33;
static const struct { int32_t len; char d[4]; } s_34 = { 3, { 117,115,101,0 } };
tn_enum * t_35 = f____json(v6, ((tn_str *)&s_34));
tn_enum * t_36 = f__material_model_batching(t_35, v1);
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
v13 = ((V_c7488975 *)t_37)->f0;
t_33 = v13;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_11 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_13));
#else
v12 = ((V_ea9277c9_11 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_38)->f0 = v12;
#else
((V_ea9277c9_13 *)t_38)->f0 = v12;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v14 = t_33;
double t_39;
static const struct { int32_t len; char d[12]; } s_40 = { 11, { 109,105,110,68,105,115,116,97,110,99,101,0 } };
tn_enum * t_41 = f__distance_model_batching(v6, ((tn_str *)&s_40), (0.0));
tn_enum * t_42 = t_41;
switch (t_42->tag) {
case INT64_C(0):
{
v16 = ((V_70b88fff_2 *)t_42)->f0;
t_39 = v16;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_93a359bc_97 *)t_42)->f0;
tn_enum * t_43 = tn_alloc(sizeof(V_93a359bc_13));
#else
v15 = ((V_ea9277c9_97 *)t_42)->f0;
tn_enum * t_43 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_43->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_43)->f0 = v15;
#else
((V_ea9277c9_13 *)t_43)->f0 = v15;
#endif
return t_43;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v17 = t_39;
double t_44;
static const struct { int32_t len; char d[12]; } s_45 = { 11, { 109,97,120,68,105,115,116,97,110,99,101,0 } };
tn_enum * t_46 = f__distance_model_batching(v6, ((tn_str *)&s_45), v2);
tn_enum * t_47 = t_46;
switch (t_47->tag) {
case INT64_C(0):
{
v19 = ((V_70b88fff_2 *)t_47)->f0;
t_44 = v19;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v18 = ((V_93a359bc_97 *)t_47)->f0;
tn_enum * t_48 = tn_alloc(sizeof(V_93a359bc_13));
#else
v18 = ((V_ea9277c9_97 *)t_47)->f0;
tn_enum * t_48 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_48->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_48)->f0 = v18;
#else
((V_ea9277c9_13 *)t_48)->f0 = v18;
#endif
return t_48;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v20 = t_44;
if ((v17 >= v20)) {
static const struct { int32_t len; char d[40]; } s_49 = { 39, { 101,109,112,116,121,32,109,97,116,101,114,105,97,108,32,116,101,99,104,110,105,113,117,101,32,100,105,115,116,97,110,99,101,32,114,97,110,103,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_50 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_50 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_50->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_50)->f0 = ((tn_str *)&s_49);
#else
((V_ea9277c9_13 *)t_50)->f0 = ((tn_str *)&s_49);
#endif
return t_50;
}
static const struct { int32_t len; char d[7]; } s_51 = { 6, { 115,99,104,101,109,101,0 } };
uint8_t t_52 = f_has_key_json_values(v6, ((tn_str *)&s_51));
uint8_t t_53 = t_52;
if (t_53) {
static const struct { int32_t len; char d[7]; } s_54 = { 6, { 115,99,104,101,109,101,0 } };
tn_enum * t_55 = f____json(v6, ((tn_str *)&s_54));
uint8_t t_56 = f__is_text_model_batching(t_55);
t_53 = (!t_56);
}
if (t_53) {
static const struct { int32_t len; char d[24]; } s_57 = { 23, { 115,99,104,101,109,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_58 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_58 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_58->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_58)->f0 = ((tn_str *)&s_57);
#else
((V_ea9277c9_13 *)t_58)->f0 = ((tn_str *)&s_57);
#endif
return t_58;
}
static const struct { int32_t len; char d[9]; } s_59 = { 8, { 114,101,113,117,105,114,101,115,0 } };
tn_enum * t_60 = f____json(v6, ((tn_str *)&s_59));
v21 = t_60;
static const struct { int32_t len; char d[9]; } s_61 = { 8, { 114,101,113,117,105,114,101,115,0 } };
uint8_t t_62 = f_has_key_json_values(v6, ((tn_str *)&s_61));
uint8_t t_63 = t_62;
if (t_63) {
uint8_t t_64 = f_is_array(v21);
t_63 = (!t_64);
}
if (t_63) {
static const struct { int32_t len; char d[26]; } s_65 = { 25, { 114,101,113,117,105,114,101,115,32,109,117,115,116,32,98,101,32,97,110,32,97,114,114,97,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_66 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_66 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_66->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_66)->f0 = ((tn_str *)&s_65);
#else
((V_ea9277c9_13 *)t_66)->f0 = ((tn_str *)&s_65);
#endif
return t_66;
}
v22 = 0;
int32_t t_67 = f_count_json_values(v21);
int32_t t_68 = t_67;
char *m_69 = tn_mark();
int64_t dr_70 = tn_del_in();
{
for (v23 = 0; v23 < t_68; v23++) { tn_release(m_69); tn_del_round(dr_70);
int32_t t_71;
tn_enum * t_72 = f_at_json(v21, v23);
static const struct { int32_t len; char d[1]; } s_73 = { 0, { 0 } };
tn_str * t_74 = f_text_json_values(t_72, ((tn_str *)&s_73));
tn_enum * t_75 = f__need_model_batching(t_74);
tn_enum * t_76 = t_75;
switch (t_76->tag) {
case INT64_C(0):
{
v25 = ((V_c7488975 *)t_76)->f0;
t_71 = v25;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v24 = ((V_93a359bc_11 *)t_76)->f0;
tn_enum * t_77 = tn_alloc(sizeof(V_93a359bc_13));
#else
v24 = ((V_ea9277c9_11 *)t_76)->f0;
tn_enum * t_77 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_77->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_77)->f0 = v24;
#else
((V_ea9277c9_13 *)t_77)->f0 = v24;
#endif
tn_enum * t_78 = t_77;
tn_del_out(dr_70);
return t_78;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v22 = (v22 | t_71);
}
tn_release(m_69); tn_del_round(dr_70);
}
 tn_del_out(dr_70);
void * t_79 = v3->f0;
static const struct { int32_t len; char d[7]; } s_80 = { 6, { 115,99,104,101,109,101,0 } };
tn_enum * t_81 = f____json(v6, ((tn_str *)&s_80));
static const struct { int32_t len; char d[1]; } s_82 = { 0, { 0 } };
tn_str * t_83 = f_text_json_values(t_81, ((tn_str *)&s_82));
((void (*)(void *, S_model_batching_TechniqueRule, tn_str *))*(void **)t_79)(t_79, ((S_model_batching_TechniqueRule){ .f0 = v17, .f1 = v20, .f2 = v11, .f3 = v14, .f4 = v22 }), t_83);
}

}

return ((tn_enum *)&tags[0]);
}
static tn_enum * f__cards_model_batching(tn_enum * v0, tn_str * v1, S_model_batching_BatchingHost * v2) {
uint8_t v3;
tn_str * v4;
uint8_t v5;
uint8_t t_1 = f_is_object_json_values(v0);
if ((!t_1)) {
static const struct { int32_t len; char d[27]; } s_2 = { 26, { 105,109,112,111,115,116,111,114,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
tn_str * t_3 = tn_concat(v1, ((tn_str *)&s_2));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_4)->f0 = t_3;
#else
((V_ea9277c9_13 *)t_4)->f0 = t_3;
#endif
return t_4;
}
v3 = 0;
static const struct { int32_t len; char d[4]; } s_5 = { 3, { 102,105,116,0 } };
uint8_t t_6 = f_has_key_json_values(v0, ((tn_str *)&s_5));
if (t_6) {
static const struct { int32_t len; char d[4]; } s_7 = { 3, { 102,105,116,0 } };
tn_enum * t_8 = f____json(v0, ((tn_str *)&s_7));
uint8_t t_9 = f__is_text_model_batching(t_8);
if ((!t_9)) {
static const struct { int32_t len; char d[30]; } s_10 = { 29, { 105,109,112,111,115,116,111,114,46,102,105,116,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = ((tn_str *)&s_10);
#else
((V_ea9277c9_13 *)t_11)->f0 = ((tn_str *)&s_10);
#endif
return t_11;
}
uint8_t t_12;
static const struct { int32_t len; char d[4]; } s_13 = { 3, { 102,105,116,0 } };
tn_enum * t_14 = f____json(v0, ((tn_str *)&s_13));
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
tn_str * t_16 = f_text_json_values(t_14, ((tn_str *)&s_15));
tn_enum * t_17 = f__fit_model_batching(t_16);
tn_enum * t_18 = t_17;
switch (t_18->tag) {
case INT64_C(0):
{
v5 = ((V_a7381ed0_13 *)t_18)->f0;
t_12 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_270 *)t_18)->f0;
tn_enum * t_19 = tn_alloc(sizeof(V_93a359bc_13));
#else
v4 = ((V_ea9277c9_270 *)t_18)->f0;
tn_enum * t_19 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_19->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_19)->f0 = v4;
#else
((V_ea9277c9_13 *)t_19)->f0 = v4;
#endif
return t_19;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v3 = t_12;
}
void * t_20 = v2->f1;
static const struct { int32_t len; char d[10]; } s_21 = { 9, { 109,97,120,80,105,120,101,108,115,0 } };
tn_enum * t_22 = f____json(v0, ((tn_str *)&s_21));
float t_23 = f_small_json_values(t_22, (20.0f));
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 116,105,108,101,0 } };
tn_enum * t_25 = f____json(v0, ((tn_str *)&s_24));
int32_t t_26 = f_whole_json_values(t_25, 256);
((void (*)(void *, S_model_batching_CardWish))*(void **)t_20)(t_20, ((S_model_batching_CardWish){ .f0 = t_23, .f1 = t_26, .f2 = v3 }));
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__names_model_batching(tn_enum * v0, tn_str * v1, tn_str * v2) {
tn_arr * v3;
int32_t v4;
tn_str * v5;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15300821136);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15300821136);
#endif
v3 = t_1;
uint8_t t_2 = f_has_key_json_values(v0, v1);
if ((!t_2)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_caa9cd69_14));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_9cbc26ad_14));
#endif
t_3->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_14 *)t_3)->f0 = v3;
#else
((V_9cbc26ad_14 *)t_3)->f0 = v3;
#endif
return t_3;
}
tn_enum * t_4 = f____json(v0, v1);
uint8_t t_5 = f_is_array(t_4);
if ((!t_5)) {
static const struct { int32_t len; char d[18]; } s_6 = { 17, { 32,109,117,115,116,32,98,101,32,97,110,32,97,114,114,97,121,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ v2, v1, ((tn_str *)&s_6) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_23));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_8)->f0 = t_7;
#else
((V_ea9277c9_23 *)t_8)->f0 = t_7;
#endif
return t_8;
}
tn_enum * t_9 = f____json(v0, v1);
int32_t t_10 = f_count_json_values(t_9);
int32_t t_11 = t_10;
tn_side sv0; tn_side_enter(&sv0);
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
{
for (v4 = 0; v4 < t_11; v4++) { tn_release(m_12); tn_del_round(dr_13);
tn_enum * t_14 = f____json(v0, v1);
tn_enum * t_15 = f_at_json(t_14, v4);
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
tn_str * t_17 = f_text_json_values(t_15, ((tn_str *)&s_16));
v5 = t_17;
static const struct { int32_t len; char d[1]; } s_18 = { 0, { 0 } };
if (((uint8_t)tn_streq(v5, ((tn_str *)&s_18)))) {
static const struct { int32_t len; char d[32]; } s_19 = { 31, { 32,101,110,116,114,105,101,115,32,109,117,115,116,32,98,101,32,110,111,110,101,109,112,116,121,32,110,97,109,101,115,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ v2, v1, ((tn_str *)&s_19) }, 3);
tn_str * t_21 = tn_keep_str(t_20, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc_in(&sv0, sizeof(V_93a359bc_23));
#else
tn_enum * t_22 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_23));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_23 *)t_22)->f0 = t_21;
#endif
tn_enum * t_23 = t_22;
tn_side_exit(&sv0);
tn_enum * t_24 = t_23;
tn_del_out(dr_13);
return t_24;
}
tn_str * t_25 = tn_keep_str(v5, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_25;
}
tn_release(m_12); tn_del_round(dr_13);
}
tn_side_exit(&sv0); tn_del_out(dr_13);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_caa9cd69_14));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_9cbc26ad_14));
#endif
t_26->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_14 *)t_26)->f0 = v3;
#else
((V_9cbc26ad_14 *)t_26)->f0 = v3;
#endif
return t_26;
}
static tn_enum * f_read_model_batching(tn_str * v0, tn_str * v1, tn_arr * v2, double v3, S_model_batching_BatchingHost * v4) {
tn_str * v5;
tn_enum * v6;
tn_enum * v7;
tn_str * v8;
tn_str * v9;
tn_str * v10;
uint8_t v11;
tn_str * v12;
uint8_t v13;
float v14;
float v15;
tn_str * v16;
tn_arr * v17;
tn_str * v18;
tn_str * v19;
tn_arr * v20;
tn_str * v21;
tn_str * t_1 = tn_strip(v0);
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 123,0 } };
uint8_t t_3 = tn_starts(t_1, ((tn_str *)&s_2));
if ((!t_3)) {
tn_enum * t_4 = tn_alloc(sizeof(V_e7bed673));
t_4->tag = 0;
((V_e7bed673 *)t_4)->f0 = ((S_model_batching_BatchingRules){ .f0 = (-1.0f), .f1 = (-1.0f), .f2 = 0, .f3 = 0, .f4 = 0, .f5 = 1, .f6 = 0 });
return t_4;
}
tn_enum * t_5;
tn_enum * t_6 = f_parse_json(v0);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_3d7777c7_5 *)t_7)->f0;
#else
v6 = ((V_96f672ca_5 *)t_7)->f0;
#endif
t_5 = v6;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_122 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_65));
#else
v5 = ((V_ea9277c9_122 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_8)->f0 = v5;
#else
((V_ea9277c9_65 *)t_8)->f0 = v5;
#endif
return t_8;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t_5;
static const struct { int32_t len; char d[19]; } s_9 = { 18, { 109,97,116,101,114,105,97,108,84,101,99,104,110,105,113,117,101,115,0 } };
uint8_t t_10 = f_has_key_json_values(v7, ((tn_str *)&s_9));
if (t_10) {
static const struct { int32_t len; char d[19]; } s_11 = { 18, { 109,97,116,101,114,105,97,108,84,101,99,104,110,105,113,117,101,115,0 } };
tn_enum * t_12 = f____json(v7, ((tn_str *)&s_11));
tn_enum * t_13 = f__techniques(t_12, v2, v3, v4);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_13 *)t_14)->f0;
#else
v8 = ((V_ea9277c9_13 *)t_14)->f0;
#endif
tn_str * t_15 = tn_concat(v1, v8);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_16 = tn_alloc(sizeof(V_93a359bc_65));
#else
tn_enum * t_16 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_16->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_16)->f0 = t_15;
#else
((V_ea9277c9_65 *)t_16)->f0 = t_15;
#endif
return t_16;
break;
}
default: __builtin_unreachable();
}
}
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 105,109,112,111,115,116,111,114,0 } };
uint8_t t_18 = f_has_key_json_values(v7, ((tn_str *)&s_17));
if (t_18) {
static const struct { int32_t len; char d[9]; } s_19 = { 8, { 105,109,112,111,115,116,111,114,0 } };
tn_enum * t_20 = f____json(v7, ((tn_str *)&s_19));
tn_enum * t_21 = f__cards_model_batching(t_20, v1, v4);
tn_enum * t_22 = t_21;
switch (t_22->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_13 *)t_22)->f0;
tn_enum * t_23 = tn_alloc(sizeof(V_93a359bc_65));
#else
v9 = ((V_ea9277c9_13 *)t_22)->f0;
tn_enum * t_23 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_23->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_23)->f0 = v9;
#else
((V_ea9277c9_65 *)t_23)->f0 = v9;
#endif
return t_23;
break;
}
default: __builtin_unreachable();
}
}
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 97,117,116,111,76,111,100,0 } };
static const struct { int32_t len; char d[21]; } s_25 = { 20, { 105,110,100,101,112,101,110,100,101,110,116,83,104,97,100,111,119,76,111,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_26 = tn_arr_new(2, 8, 15300821159);
#else
tn_arr * t_26 = tn_arr_new(2, 4, 15300821159);
#endif
((tn_str * *)t_26->p)[0] = ((tn_str *)&s_24);
((tn_str * *)t_26->p)[1] = ((tn_str *)&s_25);
tn_arr * t_27 = t_26;
int32_t t_28 = t_27->len;
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_27 = 0; it_27 < t_28; it_27++) { tn_release(m_29); tn_del_round(dr_30);
v10 = ((tn_str * *)t_27->p)[it_27];
uint8_t t_31 = f_has_key_json_values(v7, v10);
uint8_t t_32 = t_31;
if (t_32) {
tn_enum * t_33 = f____json(v7, v10);
uint8_t t_34 = f__is_flag_model_batching(t_33);
t_32 = (!t_34);
}
if (t_32) {
static const struct { int32_t len; char d[17]; } s_35 = { 16, { 32,109,117,115,116,32,98,101,32,98,111,111,108,101,97,110,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ v1, v10, ((tn_str *)&s_35) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_37 = tn_alloc(sizeof(V_93a359bc_65));
#else
tn_enum * t_37 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_37->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_37)->f0 = t_36;
#else
((V_ea9277c9_65 *)t_37)->f0 = t_36;
#endif
tn_enum * t_38 = t_37;
tn_del_out(dr_30);
return t_38;
}
}
tn_release(m_29); tn_del_round(dr_30);
 tn_del_out(dr_30);
v11 = 0;
static const struct { int32_t len; char d[13]; } s_39 = { 12, { 103,101,111,109,101,116,114,121,80,111,111,108,0 } };
uint8_t t_40 = f_has_key_json_values(v7, ((tn_str *)&s_39));
if (t_40) {
static const struct { int32_t len; char d[13]; } s_41 = { 12, { 103,101,111,109,101,116,114,121,80,111,111,108,0 } };
tn_enum * t_42 = f____json(v7, ((tn_str *)&s_41));
uint8_t t_43 = f__is_text_model_batching(t_42);
if ((!t_43)) {
static const struct { int32_t len; char d[30]; } s_44 = { 29, { 103,101,111,109,101,116,114,121,80,111,111,108,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_45 = tn_concat(v1, ((tn_str *)&s_44));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_65));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_46)->f0 = t_45;
#else
((V_ea9277c9_65 *)t_46)->f0 = t_45;
#endif
return t_46;
}
uint8_t t_47;
static const struct { int32_t len; char d[13]; } s_48 = { 12, { 103,101,111,109,101,116,114,121,80,111,111,108,0 } };
tn_enum * t_49 = f____json(v7, ((tn_str *)&s_48));
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
tn_str * t_51 = f_text_json_values(t_49, ((tn_str *)&s_50));
tn_enum * t_52 = f__place_model_batching(t_51, v1);
tn_enum * t_53 = t_52;
switch (t_53->tag) {
case INT64_C(0):
{
v13 = ((V_a7381ed0_14 *)t_53)->f0;
t_47 = v13;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_271 *)t_53)->f0;
tn_enum * t_54 = tn_alloc(sizeof(V_93a359bc_65));
#else
v12 = ((V_ea9277c9_271 *)t_53)->f0;
tn_enum * t_54 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_54->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_54)->f0 = v12;
#else
((V_ea9277c9_65 *)t_54)->f0 = v12;
#endif
return t_54;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v11 = t_47;
}
v14 = (-1.0f);
static const struct { int32_t len; char d[11]; } s_55 = { 10, { 99,117,108,108,80,105,120,101,108,115,0 } };
uint8_t t_56 = f_has_key_json_values(v7, ((tn_str *)&s_55));
if (t_56) {
static const struct { int32_t len; char d[11]; } s_57 = { 10, { 99,117,108,108,80,105,120,101,108,115,0 } };
tn_enum * t_58 = f____json(v7, ((tn_str *)&s_57));
float t_59 = f_small_json_values(t_58, (0.0f));
v14 = t_59;
uint8_t t_60 = (v14 >= (0.0f));
if (t_60) {
t_60 = (v14 <= (4096.0f));
}
if ((!t_60)) {
static const struct { int32_t len; char d[32]; } s_61 = { 31, { 99,117,108,108,80,105,120,101,108,115,32,109,117,115,116,32,98,101,32,105,110,32,91,48,44,32,52,48,57,54,93,0 } };
tn_str * t_62 = tn_concat(v1, ((tn_str *)&s_61));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_63 = tn_alloc(sizeof(V_93a359bc_65));
#else
tn_enum * t_63 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_63->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_63)->f0 = t_62;
#else
((V_ea9277c9_65 *)t_63)->f0 = t_62;
#endif
return t_63;
}
}
v15 = (-1.0f);
static const struct { int32_t len; char d[10]; } s_64 = { 9, { 109,97,120,69,120,116,101,110,116,0 } };
uint8_t t_65 = f_has_key_json_values(v7, ((tn_str *)&s_64));
if (t_65) {
static const struct { int32_t len; char d[10]; } s_66 = { 9, { 109,97,120,69,120,116,101,110,116,0 } };
tn_enum * t_67 = f____json(v7, ((tn_str *)&s_66));
float t_68 = f_small_json_values(t_67, (0.0f));
v15 = t_68;
uint8_t t_69 = ((uint8_t)tn_lt_f32((0.0f), v15));
if (t_69) {
t_69 = (v15 <= (1000000.0f));
}
if ((!t_69)) {
static const struct { int32_t len; char d[33]; } s_70 = { 32, { 109,97,120,69,120,116,101,110,116,32,109,117,115,116,32,98,101,32,102,105,110,105,116,101,32,97,110,100,32,62,32,48,0 } };
tn_str * t_71 = tn_concat(v1, ((tn_str *)&s_70));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_72 = tn_alloc(sizeof(V_93a359bc_65));
#else
tn_enum * t_72 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_72->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_72)->f0 = t_71;
#else
((V_ea9277c9_65 *)t_72)->f0 = t_71;
#endif
return t_72;
}
}
tn_arr * t_73;
static const struct { int32_t len; char d[14]; } s_74 = { 13, { 112,114,101,115,101,114,118,101,78,111,100,101,115,0 } };
tn_enum * t_75 = f__names_model_batching(v7, ((tn_str *)&s_74), v1);
tn_enum * t_76 = t_75;
switch (t_76->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v17 = ((V_caa9cd69_14 *)t_76)->f0;
#else
v17 = ((V_9cbc26ad_14 *)t_76)->f0;
#endif
t_73 = v17;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v16 = ((V_93a359bc_23 *)t_76)->f0;
tn_enum * t_77 = tn_alloc(sizeof(V_93a359bc_65));
#else
v16 = ((V_ea9277c9_23 *)t_76)->f0;
tn_enum * t_77 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_77->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_77)->f0 = v16;
#else
((V_ea9277c9_65 *)t_77)->f0 = v16;
#endif
return t_77;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_78 = t_73;
for (int64_t it_78 = 0; it_78 < t_78->len; it_78++) {
v18 = ((tn_str * *)t_78->p)[it_78];
void * t_79 = v4->f2;
((void (*)(void *, tn_str *))*(void **)t_79)(t_79, v18);
}


tn_arr * t_80;
static const struct { int32_t len; char d[13]; } s_81 = { 12, { 109,117,116,97,98,108,101,78,111,100,101,115,0 } };
tn_enum * t_82 = f__names_model_batching(v7, ((tn_str *)&s_81), v1);
tn_enum * t_83 = t_82;
switch (t_83->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v20 = ((V_caa9cd69_14 *)t_83)->f0;
#else
v20 = ((V_9cbc26ad_14 *)t_83)->f0;
#endif
t_80 = v20;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v19 = ((V_93a359bc_23 *)t_83)->f0;
tn_enum * t_84 = tn_alloc(sizeof(V_93a359bc_65));
#else
v19 = ((V_ea9277c9_23 *)t_83)->f0;
tn_enum * t_84 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_84->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_84)->f0 = v19;
#else
((V_ea9277c9_65 *)t_84)->f0 = v19;
#endif
return t_84;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_arr * t_85 = t_80;
for (int64_t it_85 = 0; it_85 < t_85->len; it_85++) {
v21 = ((tn_str * *)t_85->p)[it_85];
void * t_86 = v4->f3;
uint8_t t_87 = ((uint8_t (*)(void *, tn_str *))*(void **)t_86)(t_86, v21);
if ((!t_87)) {
static const struct { int32_t len; char d[22]; } s_88 = { 21, { 117,110,107,110,111,119,110,32,109,117,116,97,98,108,101,32,110,111,100,101,32,0 } };
tn_str * t_89 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_88), v21 }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_90 = tn_alloc(sizeof(V_93a359bc_65));
#else
tn_enum * t_90 = tn_alloc(sizeof(V_ea9277c9_65));
#endif
t_90->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_65 *)t_90)->f0 = t_89;
#else
((V_ea9277c9_65 *)t_90)->f0 = t_89;
#endif
return t_90;
}
}


static const struct { int32_t len; char d[11]; } s_91 = { 10, { 109,101,114,103,101,82,105,103,105,100,0 } };
tn_enum * t_92 = f____json(v7, ((tn_str *)&s_91));
uint8_t t_93 = f_truth_json_values(t_92);
static const struct { int32_t len; char d[8]; } s_94 = { 7, { 97,117,116,111,76,111,100,0 } };
uint8_t t_95 = f_has_key_json_values(v7, ((tn_str *)&s_94));
uint8_t t_96 = (!t_95);
if (!t_96) {
static const struct { int32_t len; char d[8]; } s_97 = { 7, { 97,117,116,111,76,111,100,0 } };
tn_enum * t_98 = f____json(v7, ((tn_str *)&s_97));
uint8_t t_99 = f_truth_json_values(t_98);
t_96 = t_99;
}
static const struct { int32_t len; char d[21]; } s_100 = { 20, { 105,110,100,101,112,101,110,100,101,110,116,83,104,97,100,111,119,76,111,100,0 } };
tn_enum * t_101 = f____json(v7, ((tn_str *)&s_100));
uint8_t t_102 = f_truth_json_values(t_101);
tn_enum * t_103 = tn_alloc(sizeof(V_e7bed673));
t_103->tag = 0;
((V_e7bed673 *)t_103)->f0 = ((S_model_batching_BatchingRules){ .f0 = v14, .f1 = v15, .f2 = v11, .f3 = 1, .f4 = t_93, .f5 = t_96, .f6 = t_102 });
return t_103;
}
static inline int32_t f__like_model_upload(tn_arr * v0, S_model_upload_ModelFaces v1) {
int64_t v2;
int32_t t_1 = v1.f6;
uint8_t t_2 = (t_1 < 0);
if (!t_2) {
int32_t t_3 = v1.f5;
t_2 = (t_3 < 0);
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v1.f5;
int32_t t_6 = v0->len;
t_4 = (t_5 >= (t_6 - 1));
}
if (t_4) {
return (-1);
}
int32_t t_7 = v1.f5;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 15317598230, t_8, v0->len);
int32_t t_9 = ((int32_t *)v0->p)[t_8];
int32_t t_10 = v1.f6;
v2 = (((int64_t)((int64_t)t_9)) + ((int64_t)t_10));
int32_t t_11;
int32_t t_12 = v1.f5;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 15317598231, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 15317598231, t_14, v0->len);
int32_t t_15 = ((int32_t *)v0->p)[t_14];
uint8_t t_16 = (v2 < ((int64_t)t_15));
switch (t_16) {
case INT64_C(1):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 15317598231, v2, 4);
t_11 = ((int32_t)v2);
break;
}
default: {
t_11 = (-1);
break;
}
}
return t_11;
}
static inline uint8_t f_good_faces(tn_arr * v0, tn_arr * v1, uint8_t v2) {
S_model_upload_ModelFaces v3;
int32_t v4;
S_model_upload_ModelFaces v5;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v3 = ((S_model_upload_ModelFaces *)t_1->p)[it_1];
int32_t t_4 = v3.f5;
if ((t_4 >= 0)) {
int32_t t_5 = f__like_model_upload(v1, v3);
v4 = t_5;
uint8_t t_6 = (v4 < 0);
if (!t_6) {
int64_t t_7 = v3.f0;
t_6 = (t_7 != INT64_C(0));
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = v3.f7;
t_8 = (!t_9);
}
if (t_8) {
return 0;
}
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 15317598240, t_10, l_3);
S_model_upload_ModelFaces t_11 = ((S_model_upload_ModelFaces *)d_3)[t_10];
v5 = t_11;
int32_t t_12 = v5.f5;
uint8_t t_13 = (t_12 >= 0);
if (!t_13) {
int32_t t_14 = v5.f4;
t_13 = (t_14 <= 0);
}
uint8_t t_15 = t_13;
if (!t_15) {
int32_t t_16 = v5.f4;
int32_t t_17 = v3.f4;
t_15 = (t_16 != t_17);
}
uint8_t t_18 = t_15;
if (!t_18) {
int64_t t_19 = v5.f1;
int64_t t_20 = v3.f1;
t_18 = (t_19 != t_20);
}
uint8_t t_21 = t_18;
if (!t_21) {
int64_t t_22 = v5.f2;
int64_t t_23 = v3.f2;
t_21 = (t_22 != t_23);
}
uint8_t t_24 = t_21;
if (!t_24) {
int64_t t_25 = v5.f0;
uint8_t t_26 = (t_25 == INT64_C(0));
if (t_26) {
t_26 = (!v2);
}
t_24 = t_26;
}
if (t_24) {
return 0;
}
continue;
}
int32_t t_27 = v3.f6;
uint8_t t_28 = (t_27 >= 0);
if (!t_28) {
int32_t t_29 = v3.f4;
t_28 = (t_29 < 0);
}
uint8_t t_30 = t_28;
if (!t_30) {
int32_t t_31 = v3.f4;
t_30 = (t_31 > 64);
}
if (t_30) {
return 0;
}
int32_t t_32 = v3.f4;
if ((t_32 == 0)) {
int64_t t_33 = v3.f0;
if ((t_33 != INT64_C(0))) {
return 0;
}
continue;
}
int64_t t_34 = v3.f2;
uint8_t t_35 = (t_34 == INT64_C(0));
if (!t_35) {
int64_t t_36 = v3.f0;
uint8_t t_37 = (t_36 == INT64_C(0));
if (t_37) {
t_37 = (!v2);
}
t_35 = t_37;
}
uint8_t t_38 = t_35;
if (!t_38) {
int64_t t_39 = v3.f0;
uint8_t t_40 = (t_39 != INT64_C(0));
if (t_40) {
int64_t t_41 = v3.f0;
int64_t t_42 = v3.f2;
int32_t t_43 = v3.f4;
t_40 = (t_41 != ((t_42 * ((int64_t)t_43)) * INT64_C(6)));
}
t_38 = t_40;
}
if (t_38) {
return 0;
}
}


return 1;
}
static inline int64_t f_place_faces(tn_arr * v0, int64_t v1, tn_arr * v2) {
int64_t v3;
int32_t v4;
int64_t v5;
v3 = INT64_C(0);
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_5 = (int64_t)v4;
((int64_t *)d_3)[t_5] = INT64_C(-1);
int64_t t_6 = (int64_t)v4;
int32_t t_7 = ((S_model_upload_ModelFaces *)d_4)[t_6].f4;
uint8_t t_8 = (t_7 <= 0);
if (!t_8) {
int64_t t_9 = (int64_t)v4;
int64_t t_10 = ((S_model_upload_ModelFaces *)d_4)[t_9].f0;
t_8 = (t_10 == INT64_C(0));
}
if (t_8) {
continue;
}
int64_t t_11 = (int64_t)v4;
int64_t t_12 = ((S_model_upload_ModelFaces *)d_4)[t_11].f0;
int64_t t_13 = INT64_C(3);
v5 = (t_12 / t_13);
if ((v5 > (v1 - v3))) {
return INT64_C(-1);
}
int64_t t_14 = (int64_t)v4;
((int64_t *)d_3)[t_14] = v3;
v3 = (v3 + v5);
}
} else {
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_3, 0)) tn_panic(1, 15317598258, t_15, l_3);
((int64_t *)d_3)[t_15] = INT64_C(-1);
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_4, 0)) tn_panic(1, 15317598259, t_16, l_4);
int32_t t_17 = ((S_model_upload_ModelFaces *)d_4)[t_16].f4;
uint8_t t_18 = (t_17 <= 0);
if (!t_18) {
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_4, 0)) tn_panic(1, 15317598259, t_19, l_4);
int64_t t_20 = ((S_model_upload_ModelFaces *)d_4)[t_19].f0;
t_18 = (t_20 == INT64_C(0));
}
if (t_18) {
continue;
}
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_4, 0)) tn_panic(1, 15317598260, t_21, l_4);
int64_t t_22 = ((S_model_upload_ModelFaces *)d_4)[t_21].f0;
int64_t t_23 = INT64_C(3);
v5 = (t_22 / t_23);
if ((v5 > (v1 - v3))) {
return INT64_C(-1);
}
int64_t t_24 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_3, 0)) tn_panic(1, 15317598262, t_24, l_3);
((int64_t *)d_3)[t_24] = v3;
v3 = (v3 + v5);
}

}

return v3;
}
static inline int64_t f_face_room(tn_str * v0) {
tn_str * v1;
int64_t v2;
int32_t v3;
tn_str * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_str * t_2 = tn_strip(v0);
v1 = t_2;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
if (!t_4) {
int32_t t_5 = v1->len;
t_4 = (t_5 > 9);
}
if (t_4) {
int64_t t_6 = INT64_C(-1);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
v2 = INT64_C(0);
int32_t t_7 = v1->len;
int32_t t_8 = t_7;
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
{
for (v3 = 0; v3 < t_8; v3++) { tn_release(m_9); tn_del_round(dr_10);
tn_str * t_11 = tn_slice(v1, v3, (int64_t)(v3 + 1), 15317598274);
v4 = t_11;
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 48,0 } };
uint8_t t_13 = ((uint8_t)(tn_strcmp(v4, ((tn_str *)&s_12)) >= 0));
if (t_13) {
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 57,0 } };
t_13 = ((uint8_t)(tn_strcmp(v4, ((tn_str *)&s_14)) <= 0));
}
if ((!t_13)) {
int64_t t_15 = INT64_C(-1);
tn_release(mark); tn_del_out(dr_1); return t_15;
}
int32_t t_16 = tn_parse_int(v4, 0, 15317598276);
v2 = ((v2 * INT64_C(10)) + ((int64_t)t_16));
}
tn_release(m_9); tn_del_round(dr_10);
}
 tn_del_out(dr_10);
int64_t t_17;
uint8_t t_18 = (v2 < INT64_C(1));
if (!t_18) {
t_18 = (v2 > INT64_C(256));
}
uint8_t t_19 = t_18;
switch (t_19) {
case INT64_C(1):
{
t_17 = ((int64_t)INT64_C(-1));
break;
}
default: {
int64_t t_20 = ((int64_t)INT64_C(16777216));
int64_t t_21 = (v2 * INT64_C(65536));
int64_t t_22 = t_21 < t_20 ? t_21 : t_20;
t_17 = t_22;
break;
}
}
int64_t t_23 = t_17;
tn_release(mark); tn_del_out(dr_1); return t_23;
}
static inline void f__set_model_upload(tn_arr * v0, int32_t v1) {
uint8_t t_1 = (v1 >= 0);
if (t_1) {
int32_t t_2 = v0->len;
t_1 = (v1 < t_2);
}
if (t_1) {
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 15317598304, t_3, v0->len);
((tn_u8 *)v0->p)[t_3] = 1;
}
}
static inline void f__no_holes_model_upload(S_model_upload_PictureKeeps * v0, int32_t v1) {
uint8_t t_1 = (v1 >= 0);
if (t_1) {
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
t_1 = (v1 < t_3);
}
if (t_1) {
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 15317598312, t_5, t_4->len);
((int32_t *)t_4->p)[t_5] = (-1);
}
}
static void f_include_model_upload(S_model_upload_PictureKeeps * v0, S_model_upload_PictureUses v1, uint8_t v2) {
int32_t v3;
uint8_t v4;
int32_t v5;
float v6;
int32_t v7;
int32_t v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1.f1;
int32_t t_3 = v1.f2;
int32_t t_4 = v1.f3;
int32_t t_5 = v1.f4;
int32_t t_6 = v1.f5;
int32_t t_7 = v1.f6;
int32_t t_8 = v1.f7;
tn_arr * t_9 = tn_del_arr_new(0, 7, 4, 5177, 15317598317);
((int32_t *)t_9->p)[0] = t_2;
((int32_t *)t_9->p)[1] = t_3;
((int32_t *)t_9->p)[2] = t_4;
((int32_t *)t_9->p)[3] = t_5;
((int32_t *)t_9->p)[4] = t_6;
((int32_t *)t_9->p)[5] = t_7;
((int32_t *)t_9->p)[6] = t_8;
tn_arr * t_10 = t_9;
int32_t t_11 = t_10->len;
for (int64_t it_10 = 0; it_10 < t_11; it_10++) {
v3 = ((int32_t *)t_10->p)[it_10];
f__no_holes_model_upload(v0, v3);
}


uint8_t t_12 = v1.f12;
v4 = (t_12 == 1);
if ((!v4)) {
int32_t t_13 = v1.f0;
f__no_holes_model_upload(v0, t_13);
}
int32_t t_14 = v1.f8;
int32_t t_15 = v1.f9;
int32_t t_16 = v1.f10;
int32_t t_17 = v1.f11;
tn_arr * t_18 = tn_del_arr_new(0, 4, 4, 5177, 15317598320);
((int32_t *)t_18->p)[0] = t_14;
((int32_t *)t_18->p)[1] = t_15;
((int32_t *)t_18->p)[2] = t_16;
((int32_t *)t_18->p)[3] = t_17;
tn_arr * t_19 = t_18;
int32_t t_20 = t_19->len;
for (int64_t it_19 = 0; it_19 < t_20; it_19++) {
v5 = ((int32_t *)t_19->p)[it_19];
f__no_holes_model_upload(v0, v5);
}


uint8_t t_21 = v4;
if (t_21) {
int32_t t_22 = v1.f0;
t_21 = (t_22 >= 0);
}
uint8_t t_23 = t_21;
if (t_23) {
int32_t t_24 = v1.f0;
tn_arr * t_25 = v0->f0;
int32_t t_26 = t_25->len;
t_23 = (t_24 < t_26);
}
uint8_t t_27 = t_23;
if (t_27) {
float t_28 = v1.f13;
uint8_t t_29 = f__finite_model_upload(t_28);
t_27 = t_29;
}
uint8_t t_30 = t_27;
if (t_30) {
float t_31 = v1.f13;
t_30 = ((uint8_t)tn_lt_f32((0.0f), t_31));
}
uint8_t t_32 = t_30;
if (t_32) {
float t_33 = v1.f14;
uint8_t t_34 = f__finite_model_upload(t_33);
t_32 = t_34;
}
uint8_t t_35 = t_32;
if (t_35) {
float t_36 = v1.f14;
t_35 = ((uint8_t)tn_lt_f32((0.0f), t_36));
}
uint8_t t_37 = t_35;
if (t_37) {
float t_38 = v1.f13;
float t_39 = v1.f14;
t_37 = (t_38 <= t_39);
}
if (t_37) {
float t_40 = v1.f13;
float t_41 = v1.f14;
v6 = ((t_40 / t_41) * (255.0f));
int32_t t_42;
int32_t t_43 = tn_f2i32(v6);
uint8_t t_44 = ((uint8_t)tn_lt_f32(((float)t_43), v6));
switch (t_44) {
case INT64_C(1):
{
int32_t t_45 = tn_f2i32(v6);
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(t_45, 1, &t_46), 0)) tn_panic(217, 15317598323, 0, 0);
t_42 = t_46;
break;
}
default: {
int32_t t_47 = tn_f2i32(v6);
t_42 = t_47;
break;
}
}
int32_t t_48 = 1 > t_42 ? 1 : t_42;
int32_t t_49 = 255 < t_48 ? 255 : t_48;
v7 = t_49;
tn_arr * t_50 = v0->f0;
int32_t t_51 = v1.f0;
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_50->len, 0)) tn_panic(1, 15317598324, t_52, t_50->len);
int32_t t_53 = ((int32_t *)t_50->p)[t_52];
v8 = t_53;
tn_arr * t_54 = v0->f0;
int32_t t_55 = v1.f0;
int64_t t_56 = (int64_t)t_55;
int32_t t_57;
uint8_t t_58 = (v8 == 0);
switch (t_58) {
case INT64_C(1):
{
t_57 = v7;
break;
}
default: {
int32_t t_59;
uint8_t t_60 = (v8 == v7);
switch (t_60) {
case INT64_C(1):
{
t_59 = v7;
break;
}
default: {
t_59 = (-1);
break;
}
}
t_57 = t_59;
break;
}
}
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_54->len, 0)) tn_panic(1, 15317598325, t_56, t_54->len);
((int32_t *)t_54->p)[t_56] = t_57;
}
if ((!v2)) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
int32_t t_61 = v1.f15;
if ((t_61 > 0)) {
tn_arr * t_62 = v0->f3;
int32_t t_63;
int32_t t_64 = v1.f15;
uint8_t t_65 = (t_64 == 1);
switch (t_65) {
case INT64_C(1):
{
int32_t t_66 = v1.f6;
t_63 = t_66;
break;
}
default: {
int32_t t_67 = v1.f7;
t_63 = t_67;
break;
}
}
f__set_model_upload(t_62, t_63);
}
uint8_t t_68 = v1.f12;
if ((t_68 != 0)) {
tn_arr * t_69 = v0->f1;
int32_t t_70 = v1.f0;
f__set_model_upload(t_69, t_70);
if (v4) {
tn_arr * t_71 = v0->f2;
int32_t t_72 = v1.f0;
f__set_model_upload(t_71, t_72);
}
}
uint8_t t_73 = v1.f16;
if (t_73) {
tn_arr * t_74 = v0->f1;
int32_t t_75 = v1.f8;
f__set_model_upload(t_74, t_75);
tn_arr * t_76 = v0->f1;
int32_t t_77 = v1.f9;
f__set_model_upload(t_76, t_77);
}
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f__finite_model_upload(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline S_model_upload_HeightRoom f_height_kept_model_upload(S_model_upload_HeightRoom v0, int64_t v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v0.f0;
int64_t t_3 = (INT64_C(8388608) - t_2);
int64_t t_4 = t_3 < v1 ? t_3 : v1;
int32_t t_5 = v0.f1;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 15317598353, 0, 0);
int32_t t_7 = 32 < t_6 ? 32 : t_6;
return ((S_model_upload_HeightRoom){ .f0 = (t_1 + t_4), .f1 = t_7 });
}
static inline S_model_upload_HeightRoom f_height_wanted_model_upload(S_model_upload_HeightRoom v0, int32_t v1, int32_t v2, int32_t v3) {
int64_t v4;
uint8_t t_1 = (v1 < 2);
if (!t_1) {
t_1 = (v2 < 2);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v1 > 512);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v2 > 512);
}
if (t_3) {
return v0;
}
v4 = ((((int64_t)((int64_t)v1)) * ((int64_t)v2)) * ((int64_t)v3));
int32_t t_4 = v0.f1;
uint8_t t_5 = (t_4 >= 32);
if (!t_5) {
int64_t t_6 = v0.f0;
t_5 = (v4 > (INT64_C(8388608) - t_6));
}
if (t_5) {
return v0;
}
int64_t t_7 = v0.f0;
int32_t t_8 = v0.f1;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 15317598361, 0, 0);
return ((S_model_upload_HeightRoom){ .f0 = (t_7 + v4), .f1 = t_9 });
}
static inline int32_t f_picture_place_model_upload(int32_t v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v3 = ((int32_t *)t_1->p)[it_1];
uint8_t t_3 = (v3 < v0);
if (t_3) {
uint8_t t_4 = tn_index_i32(v2, (int64_t)((int64_t)v3)) >= 0;
t_3 = (!t_4);
}
if (t_3) {
return v3;
}
}


v4 = v0;
tn_arr * t_5 = v2;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v5 = ((int32_t *)t_5->p)[it_5];
int32_t t_7;
uint8_t t_8 = (v5 >= v0);
switch (t_8) {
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
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v4, t_7, &t_9), 0)) tn_panic(217, 15317598372, 0, 0);
v4 = t_9;
}


return v4;
}
static inline int32_t f_pictures_after_model_upload(int32_t v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
v2 = v0;
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
if (tn_counts(v2, INT64_C(1), t_2)) {
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v3 = ((int32_t *)t_1->p)[it_1];
if ((v3 < v0)) {
continue;
}
if ((v3 != v2)) {
return (-1);
}
v2 = (v2 + 1);
}

} else
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v3 = ((int32_t *)t_1->p)[it_1];
if ((v3 < v0)) {
continue;
}
if ((v3 != v2)) {
return (-1);
}
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_3), 0)) tn_panic(217, 15317598382, 0, 0);
v2 = t_3;
}


return v2;
}
static inline uint64_t f_bget(tn_arr * v0, int64_t v1, int32_t v2, int32_t v3) { return x_fdg_encoding_bget(v0->p, v1, v2, v3); }
static inline uint8_t f_is_object_json_values(tn_enum * v0) {
tn_map * v1;
uint8_t t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
case INT64_C(5):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_e977448d *)t_2)->f0;
#else
v1 = ((V_02b84698 *)t_2)->f0;
#endif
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
static inline uint8_t f_is_array(tn_enum * v0) {
tn_arr * v1;
uint8_t t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
case INT64_C(4):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_caa9cd69 *)t_2)->f0;
#else
v1 = ((V_9cbc26ad *)t_2)->f0;
#endif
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
static inline uint8_t f_has_key_json_values(tn_enum * v0, tn_str * v1) {
tn_map * v2;
uint8_t t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
case INT64_C(5):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_e977448d *)t_2)->f0;
#else
v2 = ((V_02b84698 *)t_2)->f0;
#endif
uint8_t t_3 = tn_map_find(v2, (int64_t)v1, 1) != 0;
t_1 = t_3;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline double f_number_json_values(tn_enum * v0, double v1) {
double v2;
double t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
case INT64_C(2):
{
v2 = ((V_70b88fff *)t_2)->f0;
t_1 = v2;
break;
}
default: {
t_1 = v1;
break;
}
}
return t_1;
}
static inline float f_small_json_values(tn_enum * v0, float v1) {
double t_1 = f_number_json_values(v0, ((double)v1));
return ((float)t_1);
}
static inline int32_t f_integer_json_values(double v0) {
double t_1 = tn_max_f64(v0, (-2147483648.0));
double t_2 = tn_min_f64(t_1, (2147483647.0));
int32_t t_3 = tn_f2i32(t_2);
return t_3;
}
static inline int32_t f_whole_json_values(tn_enum * v0, int32_t v1) {
double t_1 = f_number_json_values(v0, ((double)v1));
int32_t t_2 = f_integer_json_values(t_1);
return t_2;
}
static inline tn_str * f_text_json_values(tn_enum * v0, tn_str * v1) {
tn_str * v2;
tn_str * t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
case INT64_C(3):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_93a359bc *)t_2)->f0;
#else
v2 = ((V_ea9277c9 *)t_2)->f0;
#endif
t_1 = v2;
break;
}
default: {
t_1 = v1;
break;
}
}
return t_1;
}
static inline uint8_t f_truth_json_values(tn_enum * v0) {
uint8_t v1;
uint8_t t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
case INT64_C(1):
{
v1 = ((V_a7381ed0 *)t_2)->f0;
t_1 = v1;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline int32_t f_count_json_values(tn_enum * v0) {
tn_arr * v1;
tn_map * v2;
int32_t t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
case INT64_C(4):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_caa9cd69 *)t_2)->f0;
#else
v1 = ((V_9cbc26ad *)t_2)->f0;
#endif
int32_t t_3 = v1->len;
t_1 = t_3;
break;
}
case INT64_C(5):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_e977448d *)t_2)->f0;
#else
v2 = ((V_02b84698 *)t_2)->f0;
#endif
int32_t t_4 = v2->len;
t_1 = t_4;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline int64_t f_plain_core(tn_str * v0, int64_t v1, int64_t v2) { return x_fdg_json_plain((const char *)v0->d, v1, v2); }
static inline uint8_t f_same_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_str * v4, int64_t v5) { return x_fdg_json_same((const char *)v0->d, v1, v2, v3, (const char *)v4->d, v5) != 0; }
static inline int64_t f_slot_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3) { return x_fdg_json_slot((const char *)v0->d, v1, v2, v3); }
static inline int64_t f_closing_core(tn_str * v0, int64_t v1, int64_t v2) { return x_fdg_json_closing((const char *)v0->d, v1, v2); }
static inline tn_str * f_unescape_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return tn_from_cstr(x_fdg_json_unescape((const char *)v0->d, v1, v2, v3, v4->p, v5)); }
static inline int64_t f_number_core(tn_str * v0, int64_t v1, int64_t v2, tn_arr * v3, int64_t v4) { return x_fdg_json_number((const char *)v0->d, v1, v2, v3->p, v4); }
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
static tn_str * f_num_core(S_json_Reader * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f7;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_1, ((tn_str *)&s_2)))) {
f_space_json(v0);
int32_t t_3 = v0->f1;
int32_t t_4 = v0->f2;
uint8_t t_5 = (t_3 < t_4);
if (t_5) {
tn_str * t_6 = v0->f0;
int32_t t_7 = v0->f1;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 20250099809, t_8, t_6->len);
int32_t t_9 = (uint8_t)t_6->d[t_8];
t_5 = (t_9 == 34);
}
if (t_5) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_10 = f_string(v0);
tn_str * t_11 = tn_strip(t_10);
return t_11;
}
}
tn_ks = ks; tn_ksd = ksd;
tn_str * t_12 = f_number_text(v0);
return t_12;
}
typedef uint8_t Format;
enum { Format_Plain = 0, Format_Etc2Rgb = 1, Format_Etc2Rgba = 2, Format_EacR11 = 3, Format_Bc1 = 4, Format_Bc3 = 5, Format_Bc4 = 6, Format_Bc7 = 7, Format_Astc4 = 8, Format_Astc6 = 9, Format_Bc5 = 10, Format_Bc6Unsigned = 11, Format_Bc6Signed = 12, Format_Bc2 = 13 };
typedef uint8_t CardFit;
enum { CardFit_Auto = 0, CardFit_Full = 1, CardFit_Trim = 2 };
typedef uint8_t PictureWay;
enum { PictureWay_Nothing = 0, PictureWay_Radiance = 1, PictureWay_Reduced = 2, PictureWay_Blocks = 3, PictureWay_Unpacked = 4, PictureWay_Pixels = 5, PictureWay_Covered = 6 };
typedef uint8_t MaterialAlpha;
enum { MaterialAlpha_Opaque = 0, MaterialAlpha_Mask = 1, MaterialAlpha_Blend = 2, MaterialAlpha_Added = 3, MaterialAlpha_AddedWhole = 4 };
typedef uint8_t GeometryPlace;
enum { GeometryPlace_Unsaid = 0, GeometryPlace_Inherit = 1, GeometryPlace_Dedicated = 2, GeometryPlace_RigidLods = 3 };
typedef struct PictureFacts { int64_t bytes; int64_t radiance; int32_t width; int32_t height; int32_t most; int32_t levels; int32_t vulkan; int32_t threshold; Format format; bool linear; bool nearest; bool repeat; bool keep_alpha; bool keep_covered; bool normals; } PictureFacts; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PictureFacts) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(PictureFacts) == 8);
FL_STATIC_ASSERT(offsetof(PictureFacts, bytes) == 0);
FL_STATIC_ASSERT(offsetof(PictureFacts, radiance) == 8);
FL_STATIC_ASSERT(offsetof(PictureFacts, width) == 16);
FL_STATIC_ASSERT(offsetof(PictureFacts, height) == 20);
FL_STATIC_ASSERT(offsetof(PictureFacts, most) == 24);
FL_STATIC_ASSERT(offsetof(PictureFacts, levels) == 28);
FL_STATIC_ASSERT(offsetof(PictureFacts, vulkan) == 32);
FL_STATIC_ASSERT(offsetof(PictureFacts, threshold) == 36);
FL_STATIC_ASSERT(offsetof(PictureFacts, format) == 40);
FL_STATIC_ASSERT(offsetof(PictureFacts, linear) == 41);
FL_STATIC_ASSERT(offsetof(PictureFacts, nearest) == 42);
FL_STATIC_ASSERT(offsetof(PictureFacts, repeat) == 43);
FL_STATIC_ASSERT(offsetof(PictureFacts, keep_alpha) == 44);
FL_STATIC_ASSERT(offsetof(PictureFacts, keep_covered) == 45);
FL_STATIC_ASSERT(offsetof(PictureFacts, normals) == 46);
typedef struct ModelFaces { int64_t numbers; int64_t first_vertex; int64_t vertices; int32_t mesh; int32_t faces; int32_t like_mesh; int32_t like_part; bool same_names; } ModelFaces; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ModelFaces) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(ModelFaces) == 8);
FL_STATIC_ASSERT(offsetof(ModelFaces, numbers) == 0);
FL_STATIC_ASSERT(offsetof(ModelFaces, first_vertex) == 8);
FL_STATIC_ASSERT(offsetof(ModelFaces, vertices) == 16);
FL_STATIC_ASSERT(offsetof(ModelFaces, mesh) == 24);
FL_STATIC_ASSERT(offsetof(ModelFaces, faces) == 28);
FL_STATIC_ASSERT(offsetof(ModelFaces, like_mesh) == 32);
FL_STATIC_ASSERT(offsetof(ModelFaces, like_part) == 36);
FL_STATIC_ASSERT(offsetof(ModelFaces, same_names) == 40);
typedef struct PictureUses { int32_t base; int32_t metal; int32_t normal; int32_t occlusion; int32_t glow; int32_t team; int32_t height; int32_t made_height; int32_t graph0; int32_t graph1; int32_t graph2; int32_t graph3; float cutoff; float opacity; int32_t relief; MaterialAlpha alpha; bool sways; } PictureUses; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PictureUses) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(PictureUses) == 4);
FL_STATIC_ASSERT(offsetof(PictureUses, base) == 0);
FL_STATIC_ASSERT(offsetof(PictureUses, metal) == 4);
FL_STATIC_ASSERT(offsetof(PictureUses, normal) == 8);
FL_STATIC_ASSERT(offsetof(PictureUses, occlusion) == 12);
FL_STATIC_ASSERT(offsetof(PictureUses, glow) == 16);
FL_STATIC_ASSERT(offsetof(PictureUses, team) == 20);
FL_STATIC_ASSERT(offsetof(PictureUses, height) == 24);
FL_STATIC_ASSERT(offsetof(PictureUses, made_height) == 28);
FL_STATIC_ASSERT(offsetof(PictureUses, graph0) == 32);
FL_STATIC_ASSERT(offsetof(PictureUses, graph1) == 36);
FL_STATIC_ASSERT(offsetof(PictureUses, graph2) == 40);
FL_STATIC_ASSERT(offsetof(PictureUses, graph3) == 44);
FL_STATIC_ASSERT(offsetof(PictureUses, cutoff) == 48);
FL_STATIC_ASSERT(offsetof(PictureUses, opacity) == 52);
FL_STATIC_ASSERT(offsetof(PictureUses, relief) == 56);
FL_STATIC_ASSERT(offsetof(PictureUses, alpha) == 60);
FL_STATIC_ASSERT(offsetof(PictureUses, sways) == 61);
typedef struct HeightRoom { int64_t bytes; int32_t pictures; } HeightRoom; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeightRoom) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HeightRoom) == 8);
FL_STATIC_ASSERT(offsetof(HeightRoom, bytes) == 0);
FL_STATIC_ASSERT(offsetof(HeightRoom, pictures) == 8);
typedef struct BatchingRules { float least_pixels; float most_extent; GeometryPlace place; bool said; bool merge_rigid; bool auto_lod; bool own_shadow_lod; } BatchingRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BatchingRules) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BatchingRules) == 4);
FL_STATIC_ASSERT(offsetof(BatchingRules, least_pixels) == 0);
FL_STATIC_ASSERT(offsetof(BatchingRules, most_extent) == 4);
FL_STATIC_ASSERT(offsetof(BatchingRules, place) == 8);
FL_STATIC_ASSERT(offsetof(BatchingRules, said) == 9);
FL_STATIC_ASSERT(offsetof(BatchingRules, merge_rigid) == 10);
FL_STATIC_ASSERT(offsetof(BatchingRules, auto_lod) == 11);
FL_STATIC_ASSERT(offsetof(BatchingRules, own_shadow_lod) == 12);
typedef struct TechniqueRule { double nearest; double farthest; int32_t source; int32_t use; int32_t needs; } TechniqueRule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TechniqueRule) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(TechniqueRule) == 8);
FL_STATIC_ASSERT(offsetof(TechniqueRule, nearest) == 0);
FL_STATIC_ASSERT(offsetof(TechniqueRule, farthest) == 8);
FL_STATIC_ASSERT(offsetof(TechniqueRule, source) == 16);
FL_STATIC_ASSERT(offsetof(TechniqueRule, use) == 20);
FL_STATIC_ASSERT(offsetof(TechniqueRule, needs) == 24);
typedef struct CardWish { float pixels; int32_t tile; CardFit fit; } CardWish; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardWish) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(CardWish) == 4);
FL_STATIC_ASSERT(offsetof(CardWish, pixels) == 0);
FL_STATIC_ASSERT(offsetof(CardWish, tile) == 4);
FL_STATIC_ASSERT(offsetof(CardWish, fit) == 8);
typedef struct Ktx2Source { int32_t width; int32_t height; int32_t depth; int32_t layers; int32_t faces; int32_t levels; bool line; bool volume; bool basis; } Ktx2Source; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Ktx2Source) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Ktx2Source) == 4);
FL_STATIC_ASSERT(offsetof(Ktx2Source, width) == 0);
FL_STATIC_ASSERT(offsetof(Ktx2Source, height) == 4);
FL_STATIC_ASSERT(offsetof(Ktx2Source, depth) == 8);
FL_STATIC_ASSERT(offsetof(Ktx2Source, layers) == 12);
FL_STATIC_ASSERT(offsetof(Ktx2Source, faces) == 16);
FL_STATIC_ASSERT(offsetof(Ktx2Source, levels) == 20);
FL_STATIC_ASSERT(offsetof(Ktx2Source, line) == 24);
FL_STATIC_ASSERT(offsetof(Ktx2Source, volume) == 25);
FL_STATIC_ASSERT(offsetof(Ktx2Source, basis) == 26);
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__bool
#define FL_TYPE_fl_fn_str__bool
typedef struct { bool (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_ModelFaces
#define FL_TYPE_fl_arr_ModelFaces
typedef struct { ModelFaces *ptr; int64_t len; } fl_arr_ModelFaces;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ModelFaces) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_TechniqueRule_str__void
#define FL_TYPE_fl_fn_TechniqueRule_str__void
typedef struct { void (*fn)(void *ctx, TechniqueRule, fl_str); void *ctx; } fl_fn_TechniqueRule_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_TechniqueRule_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_CardWish__void
#define FL_TYPE_fl_fn_CardWish__void
typedef struct { void (*fn)(void *ctx, CardWish); void *ctx; } fl_fn_CardWish__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_CardWish__void) == FL_ALIGNOF(void *));
#endif
const char *nemi_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
PictureWay nemi_fdg_picture_way(void *door, PictureFacts f, PictureWay last);
int32_t nemi_fdg_picture_format(Format f, int32_t vulkan, bool normals);
bool nemi_fdg_picture_covered(PictureFacts f);
int64_t nemi_fdg_picture_below(int32_t width, int32_t height, int32_t pixel);
void nemi_fdg_picture_cover(fl_arr_u8 rgba, int32_t width, int32_t height, int32_t threshold, fl_arr_u8 a4);
int32_t nemi_fdg_picture_send(void *door, PictureFacts f, int32_t format, fl_arr_u8 px, fl_str label);
int32_t nemi_fdg_picture_send_copies(void *door, PictureFacts f, int32_t format, fl_arr_u8 px, fl_arr_u8 copies, fl_str label);
int32_t nemi_fdg_picture_send_levels(void *door, PictureFacts f, int32_t format, fl_arr_long at, fl_arr_long bytes, fl_str label);
int32_t nemi_fdg_picture_send_reduced(void *door, PictureFacts f, fl_arr_int rgba, fl_str label);
bool nemi_fdg_faces_good(fl_arr_ModelFaces parts, fl_arr_int starts, bool sent);
int64_t nemi_fdg_faces_place(fl_arr_ModelFaces parts, int64_t room, fl_arr_long places);
int64_t nemi_fdg_faces_room(fl_str megabytes);
void nemi_fdg_pictures_include(fl_arr_int threshold, fl_arr_bool clicks, fl_arr_bool holes, fl_arr_bool heights, PictureUses uses, bool for_clicks);
HeightRoom nemi_fdg_height_kept(HeightRoom r, int64_t bytes);
HeightRoom nemi_fdg_height_wanted(HeightRoom r, int32_t width, int32_t height, int32_t channels);
int32_t nemi_fdg_picture_place(int32_t count, fl_arr_int free, fl_arr_int taken);
int32_t nemi_fdg_pictures_after(int32_t count, fl_arr_int taken);
int32_t nemi_fdg_batching_read(fl_str text, fl_str path, fl_arr_str materials, double far, fl_fn_TechniqueRule_str__void technique, fl_fn_CardWish__void cards, fl_fn_str__void keep, fl_fn_str__bool moves, BatchingRules *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_ktx2_inspect(fl_arr_u8 b, Ktx2Source *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_ktx2_check(Ktx2Source t, Format format, bool known, fl_arr_long sizes); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
static inline S_image_upload_PictureFacts fl_in_PictureFacts(PictureFacts v) { S_image_upload_PictureFacts r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PictureFacts) == sizeof(S_image_upload_PictureFacts));
static inline S_model_upload_PictureUses fl_in_PictureUses(PictureUses v) { S_model_upload_PictureUses r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PictureUses) == sizeof(S_model_upload_PictureUses));
static inline HeightRoom fl_out_HeightRoom(S_model_upload_HeightRoom v) { HeightRoom r; memcpy(&r, &v, sizeof r); return r; }
static inline S_model_upload_HeightRoom fl_in_HeightRoom(HeightRoom v) { S_model_upload_HeightRoom r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(HeightRoom) == sizeof(S_model_upload_HeightRoom));
static inline BatchingRules fl_out_BatchingRules(S_model_batching_BatchingRules v) { BatchingRules r; memcpy(&r, &v, sizeof r); return r; }
static inline TechniqueRule fl_out_TechniqueRule(S_model_batching_TechniqueRule v) { TechniqueRule r; memcpy(&r, &v, sizeof r); return r; }
static inline CardWish fl_out_CardWish(S_model_batching_CardWish v) { CardWish r; memcpy(&r, &v, sizeof r); return r; }
static inline Ktx2Source fl_out_Ktx2Source(S_ktx2_check_Ktx2Source v) { Ktx2Source r; memcpy(&r, &v, sizeof r); return r; }
static inline S_ktx2_check_Ktx2Source fl_in_Ktx2Source(Ktx2Source v) { S_ktx2_check_Ktx2Source r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Ktx2Source) == sizeof(S_ktx2_check_Ktx2Source));
static void fl_tramp_92103f32(void *self, tn_str * b0) {
	((void (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
}
static uint8_t fl_tramp_5125fa28(void *self, tn_str * b0) {
	bool r = ((bool (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
	return (uint8_t)((r) != 0);
}
static void fl_tramp_e1f25188(void *self, S_model_batching_TechniqueRule b0, tn_str * b1) {
	((void (*)(void *, TechniqueRule, fl_str))((void **)self)[1])(((void **)self)[2], fl_out_TechniqueRule(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len });
}
static void fl_tramp_b1d26dbd(void *self, S_model_batching_CardWish b0) {
	((void (*)(void *, CardWish))((void **)self)[1])(((void **)self)[2], fl_out_CardWish(b0));
}
__attribute__((visibility("default"))) PictureWay nemi_fdg_picture_way(void *fl_a0, PictureFacts fl_a1, PictureWay fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_image_upload_PictureFacts q1 = fl_in_PictureFacts(fl_a1);
		uint8_t q2 = (uint8_t)(fl_a2);
		uint8_t x = f_picture_way(q0, q1, q2);
		tn_lib_ok();
		PictureWay r = (PictureWay)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	PictureWay r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_picture_format(Format fl_a0, int32_t fl_a1, bool fl_a2) {
	{
		tn_lib_ok(); // a short call
		int32_t x = f_picture_format((uint8_t)(fl_a0), (int32_t)(fl_a1), (uint8_t)((fl_a2) != 0));
		return (int32_t)(x);
	}
}
__attribute__((visibility("default"))) bool nemi_fdg_picture_covered(PictureFacts fl_a0) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_picture_covered(fl_in_PictureFacts(fl_a0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) int64_t nemi_fdg_picture_below(int32_t fl_a0, int32_t fl_a1, int32_t fl_a2) {
	{
		tn_lib_ok(); // a short call
		int64_t x = f_picture_below((int32_t)(fl_a0), (int32_t)(fl_a1), (int32_t)(fl_a2));
		return (int64_t)(x);
	}
}
__attribute__((visibility("default"))) void nemi_fdg_picture_cover(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3, fl_arr_u8 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		f_picture_cover(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_picture_send(void *fl_a0, PictureFacts fl_a1, int32_t fl_a2, fl_arr_u8 fl_a3, fl_str fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_image_upload_PictureFacts q1 = fl_in_PictureFacts(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_str * q4 = tn_lib_str((fl_a4).ptr, (fl_a4).len);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		int32_t x = f_picture_send(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_picture_send_copies(void *fl_a0, PictureFacts fl_a1, int32_t fl_a2, fl_arr_u8 fl_a3, fl_arr_u8 fl_a4, fl_str fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_image_upload_PictureFacts q1 = fl_in_PictureFacts(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_str * q5 = tn_lib_str((fl_a5).ptr, (fl_a5).len);
		int room = tn_lib_room(2);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		int32_t x = f_picture_send_copies(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_picture_send_levels(void *fl_a0, PictureFacts fl_a1, int32_t fl_a2, fl_arr_long fl_a3, fl_arr_long fl_a4, fl_str fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_image_upload_PictureFacts q1 = fl_in_PictureFacts(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_str * q5 = tn_lib_str((fl_a5).ptr, (fl_a5).len);
		int room = tn_lib_room(2);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		int32_t x = f_picture_send_levels(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_picture_send_reduced(void *fl_a0, PictureFacts fl_a1, fl_arr_int fl_a2, fl_str fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_image_upload_PictureFacts q1 = fl_in_PictureFacts(fl_a1);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		int32_t x = f_picture_send_reduced(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_faces_good(fl_arr_ModelFaces fl_a0, fl_arr_int fl_a1, bool fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_faces_good(&s0, &s1, (uint8_t)((fl_a2) != 0));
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
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_model_upload_ModelFaces));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		uint8_t x = f_faces_good(q0, q1, q2);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_faces_place(fl_arr_ModelFaces fl_a0, int64_t fl_a1, fl_arr_long fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int64_t x = f_faces_place(&s0, (int64_t)(fl_a1), &s2);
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
		int64_t q1 = (int64_t)(fl_a1);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_model_upload_ModelFaces));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		int64_t x = f_faces_place(q0, q1, q2);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_faces_room(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int64_t x = f_faces_room(q0);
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
__attribute__((visibility("default"))) void nemi_fdg_pictures_include(fl_arr_int fl_a0, fl_arr_bool fl_a1, fl_arr_bool fl_a2, fl_arr_bool fl_a3, PictureUses fl_a4, bool fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_model_upload_PictureUses q4 = fl_in_PictureUses(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(bool));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(bool));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(bool));
		f_pictures_include(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) HeightRoom nemi_fdg_height_kept(HeightRoom fl_a0, int64_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_model_upload_HeightRoom x = f_height_kept_uploads(fl_in_HeightRoom(fl_a0), (int64_t)(fl_a1));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_HeightRoom(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		HeightRoom none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_model_upload_HeightRoom q0 = fl_in_HeightRoom(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		S_model_upload_HeightRoom x = f_height_kept_uploads(q0, q1);
		tn_lib_ok();
		HeightRoom r = fl_out_HeightRoom(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	HeightRoom r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) HeightRoom nemi_fdg_height_wanted(HeightRoom fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			S_model_upload_HeightRoom x = f_height_wanted_uploads(fl_in_HeightRoom(fl_a0), (int32_t)(fl_a1), (int32_t)(fl_a2), (int32_t)(fl_a3));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return fl_out_HeightRoom(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		HeightRoom none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_model_upload_HeightRoom q0 = fl_in_HeightRoom(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		S_model_upload_HeightRoom x = f_height_wanted_uploads(q0, q1, q2, q3);
		tn_lib_ok();
		HeightRoom r = fl_out_HeightRoom(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	HeightRoom r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_picture_place(int32_t fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		int32_t x = f_picture_place_uploads(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_pictures_after(int32_t fl_a0, fl_arr_int fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		int32_t x = f_pictures_after_uploads(q0, q1);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_batching_read(fl_str fl_a0, fl_str fl_a1, fl_arr_str fl_a2, double fl_a3, fl_fn_TechniqueRule_str__void fl_a4, fl_fn_CardWish__void fl_a5, fl_fn_str__void fl_a6, fl_fn_str__bool fl_a7, BatchingRules *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		double q3 = (double)(fl_a3);
		void * q4 = tn_lib_closure((void *)fl_tramp_e1f25188, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp_b1d26dbd, (void *)(fl_a5).fn, (fl_a5).ctx);
		void * q6 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a6).fn, (fl_a6).ctx);
		void * q7 = tn_lib_closure((void *)fl_tramp_5125fa28, (void *)(fl_a7).fn, (fl_a7).ctx);
		int32_t r;
		tn_enum * x = f_batching_read(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = fl_out_BatchingRules(((V_e7bed673 *)x)->f0); r = 0; }
#if __SIZEOF_POINTER__ == 8
		else { tn_lib_fail((((V_93a359bc_65 *)x)->f0)->d, (((V_93a359bc_65 *)x)->f0)->len, -1); r = 1; }
#else
		else { tn_lib_fail((((V_ea9277c9_65 *)x)->f0)->d, (((V_ea9277c9_65 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_ktx2_inspect(fl_arr_u8 fl_a0, Ktx2Source *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		int32_t r;
		tn_enum * x = f_ktx2_inspect(q0);
		tn_lib_ok();
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = fl_out_Ktx2Source(((V_fc950b28 *)x)->f0); r = 0; }
#if __SIZEOF_POINTER__ == 8
		else { tn_lib_fail((((V_93a359bc_66 *)x)->f0)->d, (((V_93a359bc_66 *)x)->f0)->len, -1); r = 1; }
#else
		else { tn_lib_fail((((V_ea9277c9_66 *)x)->f0)->d, (((V_ea9277c9_66 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_ktx2_check(Ktx2Source fl_a0, Format fl_a1, bool fl_a2, fl_arr_long fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_ktx2_check_Ktx2Source q0 = fl_in_Ktx2Source(fl_a0);
		uint8_t q1 = (uint8_t)(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		int32_t r;
		tn_enum * x = f_ktx2_check_image(q0, q1, q2, q3);
		tn_lib_ok();
		if (((tn_enum *)x)->tag == 0) { r = 0; }
#if __SIZEOF_POINTER__ == 8
		else { tn_lib_fail((((V_93a359bc_13 *)x)->f0)->d, (((V_93a359bc_13 *)x)->f0)->len, -1); r = 1; }
#else
		else { tn_lib_fail((((V_ea9277c9_13 *)x)->f0)->d, (((V_ea9277c9_13 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
