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
typedef struct S_game_data_Node S_game_data_Node;
typedef struct S_game_data__Out S_game_data__Out;
typedef struct S_real_Float S_real_Float;
typedef struct S_markup_changes_MarkupChange S_markup_changes_MarkupChange;
typedef struct S_markup_paint_PaintPiece S_markup_paint_PaintPiece;
typedef struct S_markup_paint_Pen S_markup_paint_Pen;
typedef struct S_markup_picture_Sheet S_markup_picture_Sheet;
typedef struct S_markup_report_Seen S_markup_report_Seen;
typedef struct S_markup_report_FramePart S_markup_report_FramePart;
typedef struct S_markup_shapes_MarkBox S_markup_shapes_MarkBox;
typedef struct S_markup_shapes_Marks S_markup_shapes_Marks;
typedef struct S_markup_shapes_MarkOwner S_markup_shapes_MarkOwner;
typedef struct S_markup_shapes_MarkRegion S_markup_shapes_MarkRegion;
typedef struct S_markup_story__Row S_markup_story__Row;
typedef struct S_markup_window_MarkupRoom S_markup_window_MarkupRoom;
typedef struct S_markup_window_MarkupLayout S_markup_window_MarkupLayout;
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
typedef struct S_trees_Spot S_trees_Spot;
typedef struct S_places__Split S_places__Split;
typedef struct S_0globals S_0globals;
typedef struct { int32_t tag; } tn_enum;
struct S_real_Float { double f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Float) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Float, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Float) == 8, "layout");
#endif
struct S_markup_changes_MarkupChange { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; uint32_t f8; int32_t f9; int32_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_changes_MarkupChange) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_changes_MarkupChange, f10) == 40, "layout");
_Static_assert(sizeof(struct S_markup_changes_MarkupChange) == 44, "layout");
#endif
struct S_markup_paint_PaintPiece { int32_t f0; uint32_t f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; int32_t f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_paint_PaintPiece) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_PaintPiece, f12) == 48, "layout");
_Static_assert(sizeof(struct S_markup_paint_PaintPiece) == 52, "layout");
#endif
struct S_markup_shapes_MarkBox { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_shapes_MarkBox) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkBox, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkBox, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkBox, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkBox, f3) == 12, "layout");
_Static_assert(sizeof(struct S_markup_shapes_MarkBox) == 16, "layout");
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
typedef struct { int32_t tag; S_markup_shapes_MarkBox v0_0; } E_46efb9c3;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_46efb9c3) == 20, "layout");
_Static_assert(__builtin_offsetof(E_46efb9c3, v0_0) == 4, "layout");
struct S_game_data_Node { tn_str * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_game_data_Node) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_Node, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_Node, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_Node, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_Node, f0) == 24, "layout");
#else
struct S_game_data_Node { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
#endif
struct S_game_data__Out { tn_arr * f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data__Out) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Out, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data__Out, f1) == 8, "layout");
#endif
struct S_markup_paint_Pen { tn_arr * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_paint_Pen) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_paint_Pen, f0) == 0, "layout");
struct S_markup_picture_Sheet { tn_arr * f0; int64_t f4; int32_t f1; int32_t f2; int32_t f3; };
_Static_assert((sizeof(struct S_markup_picture_Sheet) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_picture_Sheet, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_picture_Sheet, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_picture_Sheet, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_picture_Sheet, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_picture_Sheet, f3) == 24, "layout");
#else
struct S_markup_picture_Sheet { int64_t f4; tn_arr * f0; int32_t f1; int32_t f2; int32_t f3; };
#endif
struct S_markup_report_Seen { uint64_t f0; tn_arr * f1; tn_arr * f4; tn_arr * f5; tn_arr * f6; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_report_Seen) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_report_Seen, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_report_Seen, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_report_Seen, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_report_Seen, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_report_Seen, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_report_Seen, f2) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_report_Seen, f3) == 41, "layout");
struct S_markup_report_FramePart { tn_str * f0; double f1; };
_Static_assert((sizeof(struct S_markup_report_FramePart) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_report_FramePart, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_report_FramePart, f1) == 8, "layout");
#else
struct S_markup_report_FramePart { double f1; tn_str * f0; };
#endif
struct S_markup_shapes_Marks { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_shapes_Marks) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_Marks, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_Marks, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_Marks, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_Marks, f3) == 24, "layout");
#endif
struct S_markup_shapes_MarkOwner { uint64_t f0; uint64_t f1; int64_t f2; int64_t f3; float f4; float f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_shapes_MarkOwner) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkOwner, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkOwner, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkOwner, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkOwner, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkOwner, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkOwner, f5) == 36, "layout");
struct S_markup_shapes_MarkRegion { int64_t f1; int64_t f2; int64_t f3; tn_arr * f6; int32_t f0; uint8_t f4; uint8_t f5; };
_Static_assert((sizeof(struct S_markup_shapes_MarkRegion) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkRegion, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkRegion, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkRegion, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkRegion, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkRegion, f0) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkRegion, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_shapes_MarkRegion, f5) == 37, "layout");
#else
struct S_markup_shapes_MarkRegion { int64_t f1; int64_t f2; int64_t f3; int32_t f0; tn_arr * f6; uint8_t f4; uint8_t f5; };
#endif
struct S_markup_story__Row { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_story__Row) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_story__Row, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_story__Row, f1) == 8, "layout");
#endif
struct S_markup_window_MarkupRoom { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; int32_t f11; int32_t f12; uint8_t f13; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_window_MarkupRoom) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupRoom, f13) == 52, "layout");
#endif
struct S_markup_window_MarkupLayout { float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; float f12; float f13; float f14; float f15; float f16; float f17; float f18; float f19; float f20; uint8_t f0; uint8_t f1; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_markup_window_MarkupLayout) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f4) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f5) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f6) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f7) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f8) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f9) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f10) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f11) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f12) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f13) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f14) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f15) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f16) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f17) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f18) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f19) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f20) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f0) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f1) == 69, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f2) == 70, "layout");
_Static_assert(__builtin_offsetof(struct S_markup_window_MarkupLayout, f3) == 71, "layout");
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
struct S_json_Reader { tn_str * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; uint8_t f5; };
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
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_14;
_Static_assert((sizeof(V_caa9cd69_14) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_14, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_23;
_Static_assert((sizeof(V_93a359bc_23) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_23, f0) == 8, "layout");
typedef struct { int32_t tag; S_markup_report_Seen * f0; } V_8606e4d2;
_Static_assert((sizeof(V_8606e4d2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_8606e4d2, f0) == 8, "layout");
typedef struct { int32_t tag; S_markup_shapes_MarkRegion * f0; } V_5efa76b8;
_Static_assert((sizeof(V_5efa76b8) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_5efa76b8, f0) == 8, "layout");
typedef struct { int32_t tag; tn_enum * f0; } V_3d7777c7_5;
_Static_assert((sizeof(V_3d7777c7_5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_3d7777c7_5, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_122;
_Static_assert((sizeof(V_93a359bc_122) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_122, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad;
typedef struct { int32_t tag; tn_map * f0; } V_02b84698;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_14;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_23;
typedef struct { int32_t tag; S_markup_report_Seen * f0; } V_867f73ed;
typedef struct { int32_t tag; S_markup_shapes_MarkRegion * f0; } V_185f21d0;
typedef struct { int32_t tag; tn_enum * f0; } V_96f672ca_5;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_122;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define x_pow pow
#define x_ceil ceil
#define x_round round
#define x_hypot hypot
#define x_fdg_math_sin2 fdg_math_sin2
#define x_fdg_math_cos2 fdg_math_cos2
#define x_fdg_encoding_f32_from fdg_encoding_f32_from
#define x_fdg_json_plain fdg_json_plain
#define x_fdg_json_same fdg_json_same
#define x_fdg_json_slot fdg_json_slot
#define x_fdg_json_closing fdg_json_closing
#define x_fdg_json_unescape fdg_json_unescape
#define x_fdg_json_number fdg_json_number
static S_markup_shapes_Marks * f__marks_markup(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_mark_point(tn_arr * v0, double v1, double v2, tn_arr * v3);
static inline uint8_t f__box_markup(E_46efb9c3 v0, tn_arr * v1);
static inline uint8_t f_mark_bounds(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_mark_reach(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_mark_owned_good(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, int32_t v6, int32_t v7);
static tn_arr * f_mark_region(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, void * v7);
static void f_mark_owned(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f_mark_mask_size(int64_t v0, int64_t v1);
static void f_mark_channel(tn_arr * v0, int32_t v1, tn_arr * v2);
static inline uint8_t f_mark_mask_region(int64_t v0, int64_t v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6, tn_arr * v7, tn_arr * v8);
static inline uint8_t f_mark_mask(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static inline int32_t f_mark_drawn(tn_arr * v0, double v1, double v2, double v3, double v4, uint8_t v5, uint8_t v6, tn_arr * v7);
static inline int32_t f_mark_overlaps(tn_arr * v0, int32_t v1, tn_arr * v2, uint8_t v3, tn_arr * v4);
static inline uint8_t f_mark_note_good(tn_str * v0);
static inline uint8_t f_mark_words_good(tn_str * v0);
static inline uint8_t f_mark_says(tn_str * v0);
static S_markup_report_Seen * f__seen_markup(uint64_t v0, tn_arr * v1, uint8_t v2, uint8_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static inline uint8_t f_mark_seen_good(tn_arr * v0, uint64_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static tn_str * f_mark_brief(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_str * v5, tn_arr * v6, tn_arr * v7, tn_str * v8, uint64_t v9, tn_arr * v10, uint8_t v11, uint8_t v12, tn_arr * v13, tn_arr * v14, tn_arr * v15);
static tn_str * f_mark_owners(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8);
static tn_str * f_mark_interface(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int64_t v4, uint8_t v5, tn_arr * v6, int32_t v7, tn_arr * v8);
static tn_str * f_mark_reactive(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6);
static inline uint8_t f_mark_effect_name(tn_str * v0);
static inline uint8_t f_mark_effects_good(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3, float v4, int32_t v5);
static tn_str * f_mark_effects(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, tn_arr * v4, tn_arr * v5);
static tn_str * f_mark_label(tn_str * v0);
static tn_arr * f_mark_parts(tn_arr * v0, tn_arr * v1);
static tn_str * f_mark_time(uint64_t v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, double v5, tn_arr * v6, tn_arr * v7);
static inline uint8_t f_mark_sheet_size(tn_arr * v0, int64_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6);
static inline uint8_t f_mark_sheet(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7);
static inline int32_t f_mark_small(int32_t v0, int32_t v1, int64_t v2, int32_t v3, tn_arr * v4);
static void f_mark_shrink(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline int32_t f_mark_room(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, uint64_t v5, uint64_t v6, double v7, double v8, uint64_t v9, uint64_t v10);
static inline uint8_t f_mark_name_good(tn_str * v0);
static inline uint8_t f_mark_values_good(int32_t v0, tn_arr * v1);
static tn_str * f_mark_decimal(double v0, uint8_t v1);
static tn_str * f_mark_set(int32_t v0, tn_str * v1, tn_str * v2, int32_t v3, tn_arr * v4);
static tn_str * f_mark_make(int32_t v0, tn_str * v1, int64_t v2, tn_arr * v3);
static tn_str * f_mark_payload(tn_arr * v0);
static inline uint8_t f_mark_may_keep(int32_t v0, tn_str * v1);
static inline uint8_t f_mark_may_add(int32_t v0, tn_str * v1, tn_str * v2, tn_str * v3, uint8_t v4, S_markup_changes_MarkupChange v5);
static inline uint8_t f_mark_may(S_markup_changes_MarkupChange v0, int32_t v1, int32_t v2, int64_t v3);
static inline uint8_t f_mark_may_compare(S_markup_changes_MarkupChange v0, tn_arr * v1);
static tn_str * f_mark_state_name(int32_t v0, int32_t v1);
static tn_str * f_mark_change_line(S_markup_changes_MarkupChange v0, tn_str * v1, tn_str * v2);
static inline int32_t f_mark_pause(tn_arr * v0, int32_t v1, uint64_t v2, uint8_t v3, uint8_t v4, tn_arr * v5);
static tn_str * f_mark_value(int32_t v0, tn_arr * v1);
static tn_str * f_mark_cause_name(uint8_t v0, int32_t v1);
static tn_str * f_mark_causes(tn_arr * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static inline uint8_t f_mark_path_good(tn_str * v0);
static tn_str * f_mark_trace(uint64_t v0, uint8_t v1, tn_arr * v2, int64_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, int64_t v8, tn_arr * v9);
static tn_str * f_mark_manifest(tn_arr * v0, tn_arr * v1, tn_str * v2, tn_str * v3);
static tn_arr * f_mark_trail(tn_arr * v0, tn_arr * v1, int32_t v2);
static tn_arr * f_mark_paint(int32_t v0, tn_arr * v1, float v2, float v3, float v4, float v5, float v6, int32_t v7);
static tn_arr * f_mark_paint_opener(float v0, float v1, float v2, float v3);
static tn_arr * f_mark_paint_icon(int32_t v0, uint8_t v1, uint8_t v2, float v3, float v4, float v5, float v6, float v7);
static tn_arr * f_mark_paint_fold(float v0, float v1, float v2, uint8_t v3, int64_t v4);
static void f_mark_shown(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static void f_mark_nearer(tn_arr * v0, tn_arr * v1, float v2, double v3, double v4);
static void f_mark_pull(tn_arr * v0, tn_arr * v1, double v2, double v3);
static S_markup_window_MarkupLayout * f_mark_layout(S_markup_window_MarkupRoom * v0);
static void f_mark_opener(float v0, float v1, float v2, float v3, float v4, tn_arr * v5);
static tn_arr * f_mark_evidence(tn_arr * v0);
static tn_arr * f_mark_bridge_edit(tn_str * v0);
static tn_str * f_mark_guide(uint8_t v0);
static S_game_data_Node * f__plain_game_data(int32_t v0, tn_str * v1);
static S_game_data_Node * f_text_of_game_data(tn_str * v0);
static tn_arr * f_bytes_of_game_data(tn_str * v0);
static void f__say_game_data(S_game_data__Out * v0, tn_str * v1);
static void f__say_byte(S_game_data__Out * v0, int32_t v1);
static void f__escape(S_game_data__Out * v0, int32_t v1);
static inline uint8_t f__is_marked(int32_t v0);
static inline uint8_t f__copy_plain(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4);
static void f__quote(S_game_data__Out * v0, tn_arr * v1, int32_t v2, int32_t v3);
static tn_str * f__written_game_data(void * v0);
static void f__quote_all(S_game_data__Out * v0, tn_str * v1);
static void f__write_game_data(S_game_data__Out * v0, S_game_data_Node * v1);
static tn_str * f_write_game_data(S_game_data_Node * v0);
static inline uint8_t f__blank_redact(int32_t v0);
static inline int32_t f__low_redact(int32_t v0);
static inline uint8_t f__letter_redact(int32_t v0);
static inline uint8_t f__ends_redact(int32_t v0);
static inline uint8_t f__starts_redact(tn_str * v0, int32_t v1);
static inline uint8_t f__is_redact(tn_str * v0, int32_t v1, tn_str * v2);
static inline uint8_t f__after_scheme(tn_str * v0, int32_t v1);
static inline uint8_t f__root_redact(tn_str * v0, int32_t v1);
static inline uint8_t f__path_at(tn_str * v0, int32_t v1);
static inline int32_t f__word_end_redact(tn_str * v0, int32_t v1);
static inline uint8_t f__address_redact(tn_str * v0, int32_t v1, int32_t v2);
static tn_str * f_text_redact(tn_str * v0, tn_arr * v1);
static inline double f_pow(double v0, double v1);
static inline double f_ceil(double v0);
static inline double f_round_math(double v0);
static inline double f_hypot_math(double v0, double v1);
static inline double f_f32_from_bits(uint64_t v0);
static inline uint8_t f_name_good(tn_str * v0);
static inline int32_t f__size_markup_changes(int32_t v0);
static inline uint8_t f__number_good(double v0, uint8_t v1);
static inline uint8_t f_values_good(int32_t v0, tn_arr * v1);
static tn_str * f_decimal_markup_changes(double v0, uint8_t v1);
static tn_str * f__numbers_markup_changes(tn_arr * v0, uint8_t v1);
static tn_str * f_set_markup_changes(int32_t v0, tn_str * v1, tn_str * v2, int32_t v3, tn_arr * v4);
static tn_str * f_make_markup_changes(int32_t v0, tn_str * v1, int64_t v2, tn_arr * v3);
static tn_str * f_payload(tn_arr * v0);
static inline uint8_t f__logic_markup_changes(S_markup_changes_MarkupChange v0);
static inline uint8_t f_may_keep_markup_changes(int32_t v0, tn_str * v1);
static inline uint8_t f_may_add(int32_t v0, tn_str * v1, tn_str * v2, tn_str * v3, uint8_t v4, S_markup_changes_MarkupChange v5);
static inline uint8_t f_may_become(S_markup_changes_MarkupChange v0, int32_t v1);
static inline uint8_t f_may_choose(S_markup_changes_MarkupChange v0, int32_t v1);
static inline uint8_t f_may_apply(S_markup_changes_MarkupChange v0, int32_t v1, int64_t v2);
static inline uint8_t f_may_compare(S_markup_changes_MarkupChange v0, tn_arr * v1);
static inline uint8_t f_may_carry(S_markup_changes_MarkupChange v0, int32_t v1, int32_t v2);
static tn_str * f_outcome_name(int32_t v0);
static tn_str * f_carry_name(int32_t v0);
static tn_str * f_apply_name(int32_t v0);
static tn_str * f_line_markup_changes(S_markup_changes_MarkupChange v0, tn_str * v1, tn_str * v2);
static inline int32_t f_pause_markup_changes(tn_arr * v0, int32_t v1, uint64_t v2, uint8_t v3, uint8_t v4, tn_arr * v5, uint8_t v6);
static tn_arr * f__looks_markup_guide(void);
static tn_arr * f__things_markup_guide(void);
static tn_str * f_looks_markup_guide(void);
static tn_str * f_things_markup_guide(void);
static inline int64_t f_colour_markup_paint(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static void f__put_markup_paint(S_markup_paint_Pen * v0, int32_t v1, int64_t v2, float v3, float v4, float v5, float v6, float v7, float v8, float v9, float v10, float v11, float v12, int32_t v13);
static void f__line_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6);
static void f__box_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, float v7);
static void f__three_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, float v7);
static void f__round_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, int32_t v7);
static tn_arr * f_mark_markup_paint(int32_t v0, tn_arr * v1, float v2, float v3, float v4, float v5, float v6, int32_t v7);
static void f__arrow_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, float v7);
static void f__badge(S_markup_paint_Pen * v0, float v1, float v2, float v3, int32_t v4);
static tn_arr * f_opener_markup_paint(float v0, float v1, float v2, float v3);
static inline float f__along_markup_paint(float v0, float v1, float v2);
static inline float f__across_markup_paint(float v0, float v1, float v2);
static void f__slab_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6);
static tn_arr * f_icon(int32_t v0, uint8_t v1, uint8_t v2, float v3, float v4, float v5, float v6, float v7);
static void f__ways_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4);
static tn_arr * f_fold_markup_paint(float v0, float v1, float v2, uint8_t v3, int64_t v4);
static inline uint8_t f_size_markup_picture(tn_arr * v0, int64_t v1, S_markup_shapes_Marks * v2, int32_t v3, tn_arr * v4);
static inline uint8_t f__dot_markup_picture(S_markup_picture_Sheet * v0, int32_t v1, int32_t v2);
static inline uint8_t f__line_markup_picture(S_markup_picture_Sheet * v0, double v1, double v2, double v3, double v4);
static inline uint8_t f_draw_markup_picture(tn_arr * v0, tn_arr * v1, S_markup_shapes_Marks * v2, int32_t v3, int32_t v4, tn_arr * v5);
static inline uint8_t f__mark_markup_picture(S_markup_picture_Sheet * v0, S_markup_shapes_Marks * v1, int32_t v2, int32_t v3);
static inline int32_t f_small_markup_picture(int32_t v0, int32_t v1, int64_t v2, int32_t v3, tn_arr * v4);
static void f_shrink_markup_picture(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline int32_t f_room_for_markup_picture(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, uint64_t v5, uint64_t v6, double v7, double v8, uint64_t v9, uint64_t v10);
static inline uint8_t f__blank_markup_report(int32_t v0);
static inline uint8_t f_says_markup_report(tn_str * v0);
static inline uint8_t f__has_zero(tn_str * v0);
static inline uint8_t f_words_good(tn_str * v0);
static inline uint8_t f_note_good(tn_str * v0);
static inline uint8_t f_asks_markup_report(tn_arr * v0, tn_str * v1);
static tn_str * f__six_markup_report(float v0);
static tn_str * f__yes_markup_report(uint8_t v0);
static tn_str * f__low_markup_report(uint64_t v0);
static tn_str * f__high_markup_report(uint64_t v0);
static tn_str * f_general(double v0);
static inline double f__six_digits(double v0, int32_t v1);
static tn_str * f__small_markup_report(double v0, int32_t v1);
static inline uint8_t f__finite_markup_report(float v0);
static inline uint8_t f_seen_good(S_markup_report_Seen * v0, tn_arr * v1);
static tn_str * f__three_markup_report(tn_arr * v0, int32_t v1);
static inline uint8_t f__commit_good(tn_str * v0);
static tn_str * f_brief(tn_arr * v0, S_markup_shapes_Marks * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_str * v5, tn_enum * v6);
static inline int32_t f__things_markup_report(tn_arr * v0, S_markup_report_Seen * v1, S_markup_shapes_MarkBox v2, int32_t v3);
static tn_str * f_owners_markup_report(tn_arr * v0, S_markup_shapes_Marks * v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static tn_str * f_interface_(tn_arr * v0, S_markup_shapes_Marks * v1, int64_t v2, uint8_t v3, tn_arr * v4, int32_t v5, tn_arr * v6);
static tn_str * f_reactive_markup_report(tn_arr * v0, S_markup_shapes_Marks * v1, tn_arr * v2, int32_t v3, tn_arr * v4);
static inline uint8_t f_effect_name(tn_str * v0);
static inline uint8_t f_effects_good(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3, float v4, int32_t v5);
static tn_str * f_effects_markup_report(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, tn_arr * v4, tn_arr * v5);
static tn_str * f_label(tn_str * v0);
static tn_arr * f_parts_markup_report(tn_arr * v0, tn_arr * v1);
static tn_str * f__ms_markup_report(double v0);
static tn_str * f_time_markup_report(uint64_t v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, double v5, tn_arr * v6, tn_arr * v7);
static inline uint8_t f_frame_good(tn_arr * v0, int32_t v1);
static inline uint8_t f_frames_same(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline uint8_t f__inside_markup_shapes(float v0);
static inline uint8_t f_point_good(float v0, float v1);
static inline uint8_t f__finite_markup_shapes(double v0);
static inline uint8_t f_on_picture(tn_arr * v0, double v1, double v2, tn_arr * v3);
static E_46efb9c3 f_bounds_markup_shapes(tn_arr * v0, int32_t v1, int32_t v2);
static inline uint8_t f_empty_markup_shapes(S_markup_shapes_MarkBox v0);
static inline uint8_t f__count_good(int32_t v0, int32_t v1);
static inline uint8_t f_mark_good(S_markup_shapes_Marks * v0, int32_t v1);
static E_46efb9c3 f_reach_markup_shapes(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4);
static inline uint8_t f_owned_good(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, int32_t v6, int32_t v7);
static inline uint8_t f__odd_even(tn_arr * v0, int32_t v1, int32_t v2, double v3, double v4);
static inline int32_t f__edge_markup_shapes(double v0, int32_t v1, uint8_t v2);
static tn_enum * f_region_markup_shapes(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8);
static S_markup_shapes_MarkRegion * f__region_markup_shapes(S_markup_shapes_MarkBox v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9);
static inline uint8_t f__round_markup_shapes(double v0, double v1);
static void f_owned_markup_shapes(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f_mask_size(int64_t v0, int64_t v1);
static void f_channel_markup_shapes(tn_arr * v0, int32_t v1, tn_arr * v2);
static inline uint8_t f_mask_region(int64_t v0, int64_t v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6, tn_arr * v7, tn_arr * v8);
static inline int64_t f__part_markup_shapes(float v0, double v1, uint8_t v2);
static inline uint8_t f_mask_mark(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7);
static inline int32_t f_drawn_markup_shapes(tn_arr * v0, double v1, double v2, double v3, double v4, uint8_t v5, uint8_t v6, tn_arr * v7);
static inline int32_t f_overlaps(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, uint8_t v5, tn_arr * v6);
static tn_str * f_thing(uint64_t v0);
static inline uint8_t f_thing_good(uint64_t v0);
static tn_str * f__exact_markup_story(int64_t v0);
static tn_str * f_value_markup_story(int32_t v0, tn_arr * v1, int32_t v2);
static tn_str * f_kind_name_markup_story(int32_t v0);
static tn_str * f_state_name_markup_story(int32_t v0);
static void f__put_markup_story(S_markup_story__Row * v0, tn_str * v1, S_game_data_Node * v2);
static void f__number_markup_story(S_markup_story__Row * v0, tn_str * v1, int64_t v2);
static void f__word_markup_story(S_markup_story__Row * v0, tn_str * v1, tn_str * v2);
static S_game_data_Node * f__done_markup_story(S_markup_story__Row * v0);
static S_markup_story__Row * f__new_markup_story(void);
static S_game_data_Node * f_causes(tn_arr * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static inline uint8_t f__there_markup_story(int64_t v0, int64_t v1, int32_t v2);
static S_game_data_Node * f__node_markup_story(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3, tn_arr * v4, int64_t v5, int32_t v6);
static inline uint8_t f_path_good(tn_str * v0);
static S_game_data_Node * f_trace_markup_story(uint64_t v0, uint8_t v1, tn_arr * v2, int64_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, int64_t v8, tn_arr * v9);
static tn_str * f__hex_markup_story(uint64_t v0);
static tn_str * f__quoted_markup_story(tn_str * v0);
static tn_str * f_manifest_markup_story(tn_arr * v0, tn_arr * v1, tn_str * v2, tn_str * v3);
static tn_arr * f_trail_markup_story(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline int32_t f__find_markup_story(tn_arr * v0, int64_t v1);
static void f__delivery(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline uint8_t f_near_markup_window(tn_arr * v0);
static void f_shown_markup_window(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f__good_markup_window(tn_arr * v0);
static void f_draw_near(tn_arr * v0, tn_arr * v1, float v2, double v3, double v4);
static void f_pull_markup_window(tn_arr * v0, tn_arr * v1, double v2, double v3);
static void f__keep_inside(tn_arr * v0);
static S_markup_window_MarkupLayout * f_layout_markup_window(S_markup_window_MarkupRoom * v0);
static void f_opener_markup_window(float v0, float v1, float v2, float v3, float v4, tn_arr * v5);
static tn_arr * f_evidence(tn_arr * v0);
static tn_enum * f_state_of_edit(tn_str * v0);
static void f__logic_markup_window(tn_enum * v0, tn_arr * v1);
static tn_str * f__whole_markup_window(tn_enum * v0);
static inline uint8_t f__is_no(tn_enum * v0);
static tn_str * f__one_of_markup_window(tn_str * v0, tn_arr * v1);
static inline uint8_t f__name_markup_window(tn_str * v0);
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
static inline double f_sin2(double v0);
static inline double f_cos2(double v0);
static inline double f_f32_from_core(uint64_t v0);
static inline S_places__Split f__split_places(double v0, int32_t v1);
static tn_str * f__tail_places(int32_t v0, int32_t v1);
static tn_str * f_text_places(double v0, int32_t v1);
static tn_str * f_fixed_places(double v0, int32_t v1);
static S_game_data_Node * f_list_answer(tn_arr * v0);
static tn_str * f_fixed_answer(double v0, int32_t v1);
static S_game_data_Node * f_object_answer(tn_arr * v0, tn_arr * v1);
static S_game_data_Node * f_flag_answer(uint8_t v0);
static inline uint8_t f_is_number_json_values(tn_enum * v0);
static inline uint8_t f_is_object_json_values(tn_enum * v0);
static inline uint8_t f_is_array(tn_enum * v0);
static inline double f_number_json_values(tn_enum * v0, double v1);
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
static void f_write_lambda_game_data(void * v0, S_game_data__Out * v1);
struct c_mesh_reduce_12 { S_markup_report_FramePart * * p_65; tn_str * *o_65; };
static void w_mesh_reduce_12(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_12 *c = c_;
S_markup_report_FramePart * * p_65 = c->p_65; tn_str * *o_65 = c->o_65;
S_markup_report_FramePart * v4;
for (int64_t i_65 = lo; i_65 < hi; i_65++) {
v4 = p_65[i_65];
tn_str * t_66 = v4->f0;
o_65[i_65] = t_66;
}
}
struct c_mesh_reduce_87 { tn_str * * p_97; tn_str * *o_97; };
static void w_mesh_reduce_86(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_87 *c = c_;
tn_str * * p_97 = c->p_97; tn_str * *o_97 = c->o_97;
tn_str * v2;
int64_t k_97 = base + *acc;
for (int64_t i_97 = lo; i_97 < hi; i_97++) {
v2 = p_97[i_97];
int32_t t_98 = v2->len;
o_97[k_97] = v2; k_97 += (t_98 > 0);
}
*acc = k_97 - base;
}
struct c_mesh_reduce_281 { double * p_359; tn_u8 *o_359; int32_t v0; };
static void w_mesh_reduce_265(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_281 *c = c_;
double * p_359 = c->p_359; tn_u8 *o_359 = c->o_359;
int32_t v0 = c->v0;
double v2;
for (int64_t i_359 = lo; i_359 < hi; i_359++) {
v2 = p_359[i_359];
uint8_t t_360 = f__number_good(v2, (v0 == 0));
if (!t_360) { *acc = 1; return; }
}
}
struct c_mesh_reduce_282 { int32_t * p_361; tn_u8 *o_361; };
static void w_mesh_reduce_266(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_282 *c = c_;
int32_t * p_361 = c->p_361; tn_u8 *o_361 = c->o_361;
int32_t v2;
for (int64_t i_361 = lo; i_361 < hi; i_361++) {
v2 = p_361[i_361];
if (!(v2 <= 512)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_283 { S_markup_report_FramePart * * p_362; tn_str * *o_362; };
static void w_mesh_reduce_267(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_283 *c = c_;
S_markup_report_FramePart * * p_362 = c->p_362; tn_str * *o_362 = c->o_362;
S_markup_report_FramePart * v8;
for (int64_t i_362 = lo; i_362 < hi; i_362++) {
v8 = p_362[i_362];
tn_str * t_363 = v8->f0;
o_362[i_362] = t_363;
}
}
struct c_mesh_reduce_284 { S_markup_report_FramePart * * p_364; double *o_364; };
static void w_mesh_reduce_268(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_284 *c = c_;
S_markup_report_FramePart * * p_364 = c->p_364; double *o_364 = c->o_364;
S_markup_report_FramePart * v9;
for (int64_t i_364 = lo; i_364 < hi; i_364++) {
v9 = p_364[i_364];
double t_365 = v9->f1;
o_364[i_364] = (- t_365);
}
}
struct c_mesh_reduce_285 { S_markup_shapes_MarkOwner * * p_366; uint64_t *o_366; };
static void w_mesh_reduce_269(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_285 *c = c_;
S_markup_shapes_MarkOwner * * p_366 = c->p_366; uint64_t *o_366 = c->o_366;
S_markup_shapes_MarkOwner * v53;
for (int64_t i_366 = lo; i_366 < hi; i_366++) {
v53 = p_366[i_366];
uint64_t t_367 = v53->f1;
o_366[i_366] = t_367;
}
}
struct c_mesh_reduce_286 { S_markup_shapes_MarkOwner * * p_368; uint64_t *o_368; };
static void w_mesh_reduce_270(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_286 *c = c_;
S_markup_shapes_MarkOwner * * p_368 = c->p_368; uint64_t *o_368 = c->o_368;
S_markup_shapes_MarkOwner * v54;
for (int64_t i_368 = lo; i_368 < hi; i_368++) {
v54 = p_368[i_368];
uint64_t t_369 = v54->f0;
o_368[i_368] = t_369;
}
}
struct c_mesh_reduce_287 { S_markup_shapes_MarkOwner * * p_370; int64_t *o_370; };
static void w_mesh_reduce_271(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_287 *c = c_;
S_markup_shapes_MarkOwner * * p_370 = c->p_370; int64_t *o_370 = c->o_370;
S_markup_shapes_MarkOwner * v58;
for (int64_t i_370 = lo; i_370 < hi; i_370++) {
v58 = p_370[i_370];
int64_t t_371 = v58->f2;
o_370[i_370] = (- t_371);
}
}
struct c_mesh_reduce_288 { tn_str * * p_372; tn_u8 *o_372; };
static void w_mesh_reduce_272(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_288 *c = c_;
tn_str * * p_372 = c->p_372; tn_u8 *o_372 = c->o_372;
tn_str * v3;
for (int64_t i_372 = lo; i_372 < hi; i_372++) {
v3 = p_372[i_372];
static const struct { int32_t len; char d[1]; } s_373 = { 0, { 0 } };
uint8_t t_374 = ((uint8_t)!tn_streq(v3, ((tn_str *)&s_373)));
if (t_374) {
static const struct { int32_t len; char d[2]; } s_375 = { 1, { 46,0 } };
t_374 = ((uint8_t)!tn_streq(v3, ((tn_str *)&s_375)));
}
uint8_t t_376 = t_374;
if (t_376) {
static const struct { int32_t len; char d[3]; } s_377 = { 2, { 46,46,0 } };
t_376 = ((uint8_t)!tn_streq(v3, ((tn_str *)&s_377)));
}
if (!t_376) { *acc = 1; return; }
}
}
static inline S_markup_shapes_Marks * f__marks_markup(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
S_markup_shapes_Marks * t_1 = tn_alloc(sizeof(S_markup_shapes_Marks));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
return t_1;
}
static inline uint8_t f_mark_point(tn_arr * v0, double v1, double v2, tn_arr * v3) {
uint8_t t_1 = f_on_picture(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f__box_markup(E_46efb9c3 v0, tn_arr * v1) {
S_markup_shapes_MarkBox v2;
E_46efb9c3 t_1 = v0;
switch (t_1.tag) {
case INT64_C(0):
{
v2 = t_1.v0_0;
int64_t t_2 = (int64_t)0;
float t_3 = v2.f0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 44912607251, t_2, v1->len);
((float *)v1->p)[t_2] = t_3;
int64_t t_4 = (int64_t)1;
float t_5 = v2.f1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 44912607252, t_4, v1->len);
((float *)v1->p)[t_4] = t_5;
int64_t t_6 = (int64_t)2;
float t_7 = v2.f2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 44912607253, t_6, v1->len);
((float *)v1->p)[t_6] = t_7;
int64_t t_8 = (int64_t)3;
float t_9 = v2.f3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 44912607254, t_8, v1->len);
((float *)v1->p)[t_8] = t_9;
return 1;
break;
}
case INT64_C(1):
{
return 0;
break;
}
default: __builtin_unreachable();
}
}
static inline uint8_t f_mark_bounds(tn_arr * v0, tn_arr * v1) {
int32_t t_1 = v0->len;
E_46efb9c3 t_2 = f_bounds_markup_shapes(v0, 0, (t_1 / 2));
uint8_t t_3 = f__box_markup(t_2, v1);
return t_3;
}
static inline uint8_t f_mark_reach(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3) {
int32_t t_1 = v2->len;
E_46efb9c3 t_2 = f_reach_markup_shapes(v0, v1, v2, 0, (t_1 / 2));
uint8_t t_3 = f__box_markup(t_2, v3);
return t_3;
}
static inline uint8_t f_mark_owned_good(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, int32_t v6, int32_t v7) {
uint8_t t_1 = f_owned_good(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static tn_arr * f_mark_region(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, void * v7) {
tn_arr * v8;
S_markup_shapes_MarkRegion * v9;
uint64_t v10;
int32_t v11;
S_markup_shapes_MarkOwner * v12;
uint64_t v13;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5181, 44912607271);
v8 = t_1;
int32_t t_2 = v2->len;
tn_enum * t_3 = f_region_markup_shapes(v0, v1, v2, 0, (t_2 / 2), v3, v4, v5, v6);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_5efa76b8 *)t_4)->f0;
#else
v9 = ((V_185f21d0 *)t_4)->f0;
#endif
int32_t t_5 = v9->f0;
int64_t t_6 = v9->f1;
int64_t t_7 = v9->f2;
int64_t t_8 = v9->f3;
int64_t t_9;
uint8_t t_10 = v9->f4;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = INT64_C(1);
break;
}
default: {
t_9 = INT64_C(0);
break;
}
}
int64_t t_12;
uint8_t t_13 = v9->f5;
uint8_t t_14 = t_13;
switch (t_14) {
case INT64_C(1):
{
t_12 = INT64_C(1);
break;
}
default: {
t_12 = INT64_C(0);
break;
}
}
tn_arr * t_15 = tn_del_arr_new(0, 6, 8, 5181, 44912607274);
((uint64_t *)t_15->p)[0] = ((uint64_t)((int64_t)t_5));
((uint64_t *)t_15->p)[1] = ((uint64_t)t_6);
((uint64_t *)t_15->p)[2] = ((uint64_t)t_7);
((uint64_t *)t_15->p)[3] = ((uint64_t)t_8);
((uint64_t *)t_15->p)[4] = ((uint64_t)t_9);
((uint64_t *)t_15->p)[5] = ((uint64_t)t_12);
tn_arr * t_16 = t_15;
for (int64_t it_16 = 0; it_16 < t_16->len; it_16++) {
v10 = ((uint64_t *)t_16->p)[it_16];
tn_del_alive(v8, 0, 44912607274);
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
((uint64_t *)v8->p)[v8->len++] = v10;
}


tn_arr * t_17 = v9->f6;
int32_t t_18 = t_17->len;
int32_t t_19 = t_18;
{
for (v11 = 0; v11 < t_19; v11++) {
tn_arr * t_20 = v9->f6;
int64_t t_21 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 44912607276, t_21, t_20->len);
S_markup_shapes_MarkOwner * t_22 = ((S_markup_shapes_MarkOwner * *)t_20->p)[t_21];
v12 = t_22;
uint64_t t_23 = v12->f0;
uint64_t t_24 = v12->f1;
int64_t t_25 = v12->f2;
int64_t t_26 = v12->f3;
tn_arr * t_27 = tn_del_arr_new(0, 4, 8, 5181, 44912607277);
((uint64_t *)t_27->p)[0] = t_23;
((uint64_t *)t_27->p)[1] = t_24;
((uint64_t *)t_27->p)[2] = ((uint64_t)t_25);
((uint64_t *)t_27->p)[3] = ((uint64_t)t_26);
tn_arr * t_28 = t_27;
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) {
v13 = ((uint64_t *)t_28->p)[it_28];
tn_del_alive(v8, 0, 44912607277);
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
((uint64_t *)v8->p)[v8->len++] = v13;
}


float t_29 = v12->f4;
float t_30 = v12->f5;
((void (*)(void *, int32_t, float, float))*(void **)v7)(v7, v11, t_29, t_30);
}

}

break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
return v8;
}
static void f_mark_owned(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
f_owned_markup_shapes(v0, v1, v2, v3, v4);
}
static inline uint8_t f_mark_mask_size(int64_t v0, int64_t v1) {
uint8_t t_1 = f_mask_size(v0, v1);
return t_1;
}
static void f_mark_channel(tn_arr * v0, int32_t v1, tn_arr * v2) {
f_channel_markup_shapes(v0, v1, v2);
}
static inline uint8_t f_mark_mask_region(int64_t v0, int64_t v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6, tn_arr * v7, tn_arr * v8) {
uint8_t t_1 = f_mask_region(v0, v1, v2, v3, v4, v5, v6, v7, v8);
return t_1;
}
static inline uint8_t f_mark_mask(tn_arr * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
int32_t t_1 = v2->len;
uint8_t t_2 = f_mask_mark(v0, v1, v2, 0, (t_1 / 2), v3, v4, v5);
return t_2;
}
static inline int32_t f_mark_drawn(tn_arr * v0, double v1, double v2, double v3, double v4, uint8_t v5, uint8_t v6, tn_arr * v7) {
int32_t t_1 = f_drawn_markup_shapes(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static inline int32_t f_mark_overlaps(tn_arr * v0, int32_t v1, tn_arr * v2, uint8_t v3, tn_arr * v4) {
int32_t t_1 = v2->len;
int32_t t_2 = f_overlaps(v0, v1, v2, 0, (t_1 / 2), v3, v4);
return t_2;
}
static inline uint8_t f_mark_note_good(tn_str * v0) {
uint8_t t_1 = f_note_good(v0);
return t_1;
}
static inline uint8_t f_mark_words_good(tn_str * v0) {
uint8_t t_1 = f_words_good(v0);
return t_1;
}
static inline uint8_t f_mark_says(tn_str * v0) {
uint8_t t_1 = f_says_markup_report(v0);
return t_1;
}
static inline S_markup_report_Seen * f__seen_markup(uint64_t v0, tn_arr * v1, uint8_t v2, uint8_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
S_markup_report_Seen * t_1 = tn_alloc(sizeof(S_markup_report_Seen));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
t_1->f4 = v4;
t_1->f5 = v5;
t_1->f6 = v6;
return t_1;
}
static inline uint8_t f_mark_seen_good(tn_arr * v0, uint64_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
S_markup_report_Seen * t_1 = f__seen_markup(v1, v2, 0, 0, v3, v4, v5);
uint8_t t_2 = f_seen_good(t_1, v0);
return t_2;
}
static tn_str * f_mark_brief(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_str * v5, tn_arr * v6, tn_arr * v7, tn_str * v8, uint64_t v9, tn_arr * v10, uint8_t v11, uint8_t v12, tn_arr * v13, tn_arr * v14, tn_arr * v15) {
tn_enum * v16;
v16 = ((tn_enum *)&tags[1]);
int32_t t_1 = v10->len;
if ((t_1 == 7)) {
S_markup_report_Seen * t_2 = f__seen_markup(v9, v10, v11, v12, v13, v14, v15);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_8606e4d2));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_867f73ed));
#endif
t_3->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_8606e4d2 *)t_3)->f0 = t_2;
#else
((V_867f73ed *)t_3)->f0 = t_2;
#endif
v16 = t_3;
}
S_markup_shapes_Marks * t_4 = f__marks_markup(v1, v2, v3, v4);
tn_str * t_5 = f_brief(v0, t_4, v5, v6, v7, v8, v16);
return t_5;
}
static tn_str * f_mark_owners(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 44912607320);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 44912607320);
#endif
S_markup_shapes_Marks * t_2 = f__marks_markup(v1, v2, v3, t_1);
tn_str * t_3 = f_owners_markup_report(v0, t_2, v4, v5, v6, v7, v8);
return t_3;
}
static tn_str * f_mark_interface(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int64_t v4, uint8_t v5, tn_arr * v6, int32_t v7, tn_arr * v8) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 44912607323);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 44912607323);
#endif
S_markup_shapes_Marks * t_2 = f__marks_markup(v1, v2, v3, t_1);
tn_str * t_3 = f_interface_(v0, t_2, v4, v5, v6, v7, v8);
return t_3;
}
static tn_str * f_mark_reactive(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 44912607326);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 44912607326);
#endif
S_markup_shapes_Marks * t_2 = f__marks_markup(v1, v2, v3, t_1);
tn_str * t_3 = f_reactive_markup_report(v0, t_2, v4, v5, v6);
return t_3;
}
static inline uint8_t f_mark_effect_name(tn_str * v0) {
uint8_t t_1 = f_effect_name(v0);
return t_1;
}
static inline uint8_t f_mark_effects_good(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3, float v4, int32_t v5) {
uint8_t t_1 = f_effects_good(v0, v1, v2, v3, v4, v5);
return t_1;
}
static tn_str * f_mark_effects(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, tn_arr * v4, tn_arr * v5) {
tn_str * t_1 = f_effects_markup_report(v0, v1, v2, v3, v4, v5);
return t_1;
}
static tn_str * f_mark_label(tn_str * v0) {
tn_str * t_1 = f_label(v0);
return t_1;
}
static tn_arr * f_mark_parts(tn_arr * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
S_markup_report_FramePart * v4;
tn_arr * t_1 = f_parts_markup_report(v0, v1);
v2 = t_1;
int32_t t_2 = v2->len;
int32_t t_3 = t_2;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
int64_t l_5 = v2->len; void *d_5 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_fits(INT64_C(0), 0, t_3, l_5), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_3; v3++) {
int64_t t_6 = (int64_t)v3;
S_markup_report_FramePart * t_7 = ((S_markup_report_FramePart * *)d_5)[(int64_t)v3];
double t_8 = t_7->f1;
((double *)d_4)[t_6] = t_8;
}
} else {
for (v3 = 0; v3 < t_3; v3++) {
int64_t t_9 = (int64_t)v3;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 44912607339, t_10, l_5);
S_markup_report_FramePart * t_11 = ((S_markup_report_FramePart * *)d_5)[t_10];
double t_12 = t_11->f1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_4, 0)) tn_panic(1, 44912607339, t_9, l_4);
((double *)d_4)[t_9] = t_12;
}

}

tn_arr *x_13 = v2;
int64_t n_13 = x_13->len;
S_markup_report_FramePart * *p_13 = x_13->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_13 = tn_arr_new(n_13, 8, 44912607340);
#else
tn_arr *t_13 = tn_arr_new(n_13, 4, 44912607340);
#endif
tn_str * *o_13 = t_13->p;
struct c_mesh_reduce_12 c_mesh_reduce_12 = { p_13, o_13 };
if (tn_par(w_mesh_reduce_12, &c_mesh_reduce_12, sizeof c_mesh_reduce_12, n_13, 6, 0)) {
} else {
for (int64_t i_13 = 0; i_13 < n_13; i_13++) {
v4 = p_13[i_13];
tn_str * t_14 = v4->f0;
o_13[i_13] = t_14;
}
}
return t_13;
}
static tn_str * f_mark_time(uint64_t v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, double v5, tn_arr * v6, tn_arr * v7) {
tn_str * t_1 = f_time_markup_report(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static inline uint8_t f_mark_sheet_size(tn_arr * v0, int64_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 44912607349);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 44912607349);
#endif
S_markup_shapes_Marks * t_2 = f__marks_markup(v2, v3, v4, t_1);
uint8_t t_3 = f_size_markup_picture(v0, v1, t_2, v5, v6);
return t_3;
}
static inline uint8_t f_mark_sheet(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 44912607352);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 44912607352);
#endif
S_markup_shapes_Marks * t_2 = f__marks_markup(v2, v3, v4, t_1);
uint8_t t_3 = f_draw_markup_picture(v0, v1, t_2, v5, v6, v7);
return t_3;
}
static inline int32_t f_mark_small(int32_t v0, int32_t v1, int64_t v2, int32_t v3, tn_arr * v4) {
int32_t t_1 = f_small_markup_picture(v0, v1, v2, v3, v4);
return t_1;
}
static void f_mark_shrink(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
f_shrink_markup_picture(v0, v1, v2, v3, v4);
}
static inline int32_t f_mark_room(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, uint64_t v5, uint64_t v6, double v7, double v8, uint64_t v9, uint64_t v10) {
int32_t t_1 = f_room_for_markup_picture(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10);
return t_1;
}
static inline uint8_t f_mark_name_good(tn_str * v0) {
uint8_t t_1 = f_name_good(v0);
return t_1;
}
static inline uint8_t f_mark_values_good(int32_t v0, tn_arr * v1) {
uint8_t t_1 = f_values_good(v0, v1);
return t_1;
}
static tn_str * f_mark_decimal(double v0, uint8_t v1) {
tn_str * t_1 = f_decimal_markup_changes(v0, v1);
return t_1;
}
static tn_str * f_mark_set(int32_t v0, tn_str * v1, tn_str * v2, int32_t v3, tn_arr * v4) {
tn_str * t_1 = f_set_markup_changes(v0, v1, v2, v3, v4);
return t_1;
}
static tn_str * f_mark_make(int32_t v0, tn_str * v1, int64_t v2, tn_arr * v3) {
tn_str * t_1 = f_make_markup_changes(v0, v1, v2, v3);
return t_1;
}
static tn_str * f_mark_payload(tn_arr * v0) {
tn_str * t_1 = f_payload(v0);
return t_1;
}
static inline uint8_t f_mark_may_keep(int32_t v0, tn_str * v1) {
uint8_t t_1 = f_may_keep_markup_changes(v0, v1);
return t_1;
}
static inline uint8_t f_mark_may_add(int32_t v0, tn_str * v1, tn_str * v2, tn_str * v3, uint8_t v4, S_markup_changes_MarkupChange v5) {
uint8_t t_1 = f_may_add(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline uint8_t f_mark_may(S_markup_changes_MarkupChange v0, int32_t v1, int32_t v2, int64_t v3) {
uint8_t t_1;
int32_t t_2 = v1;
switch (t_2) {
case INT64_C(0):
{
uint8_t t_3 = f_may_become(v0, v2);
t_1 = t_3;
break;
}
case INT64_C(1):
{
uint8_t t_4 = f_may_choose(v0, v2);
t_1 = t_4;
break;
}
case INT64_C(2):
{
uint8_t t_5 = f_may_apply(v0, v2, v3);
t_1 = t_5;
break;
}
default: {
int64_t t_6 = INT64_C(65);
int64_t t_7 = t_6 < v3 ? t_6 : v3;
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 44912607378, t_7, 4);
uint8_t t_8 = f_may_carry(v0, v2, ((int32_t)t_7));
t_1 = t_8;
break;
}
}
return t_1;
}
static inline uint8_t f_mark_may_compare(S_markup_changes_MarkupChange v0, tn_arr * v1) {
uint8_t t_1 = f_may_compare(v0, v1);
return t_1;
}
static tn_str * f_mark_state_name(int32_t v0, int32_t v1) {
tn_str * t_1;
uint8_t t_2 = (v0 == 0);
switch (t_2) {
case INT64_C(1):
{
tn_str * t_3 = f_outcome_name(v1);
t_1 = t_3;
break;
}
default: {
tn_str * t_4;
uint8_t t_5 = (v0 == 1);
switch (t_5) {
case INT64_C(1):
{
tn_str * t_6 = f_carry_name(v1);
t_4 = t_6;
break;
}
default: {
tn_str * t_7 = f_apply_name(v1);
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
static tn_str * f_mark_change_line(S_markup_changes_MarkupChange v0, tn_str * v1, tn_str * v2) {
tn_str * t_1 = f_line_markup_changes(v0, v1, v2);
return t_1;
}
static inline int32_t f_mark_pause(tn_arr * v0, int32_t v1, uint64_t v2, uint8_t v3, uint8_t v4, tn_arr * v5) {
uint8_t t_1 = f_frame_good(v5, 0);
int32_t t_2 = f_pause_markup_changes(v0, v1, v2, v3, v4, v5, t_1);
return t_2;
}
static tn_str * f_mark_value(int32_t v0, tn_arr * v1) {
tn_str * t_1 = f_value_markup_story(v0, v1, 0);
return t_1;
}
static tn_str * f_mark_cause_name(uint8_t v0, int32_t v1) {
tn_str * t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
tn_str * t_3 = f_state_name_markup_story(v1);
t_1 = t_3;
break;
}
default: {
tn_str * t_4 = f_kind_name_markup_story(v1);
t_1 = t_4;
break;
}
}
return t_1;
}
static tn_str * f_mark_causes(tn_arr * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
S_game_data_Node * t_1 = f_causes(v0, v1, v2, v3, v4, v5);
tn_str * t_2 = f_write_game_data(t_1);
return t_2;
}
static inline uint8_t f_mark_path_good(tn_str * v0) {
uint8_t t_1 = f_path_good(v0);
return t_1;
}
static tn_str * f_mark_trace(uint64_t v0, uint8_t v1, tn_arr * v2, int64_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, int64_t v8, tn_arr * v9) {
S_game_data_Node * t_1 = f_trace_markup_story(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9);
tn_str * t_2 = f_write_game_data(t_1);
return t_2;
}
static tn_str * f_mark_manifest(tn_arr * v0, tn_arr * v1, tn_str * v2, tn_str * v3) {
tn_str * t_1 = f_manifest_markup_story(v0, v1, v2, v3);
return t_1;
}
static tn_arr * f_mark_trail(tn_arr * v0, tn_arr * v1, int32_t v2) {
tn_arr * t_1 = f_trail_markup_story(v0, v1, v2);
return t_1;
}
static tn_arr * f_mark_paint(int32_t v0, tn_arr * v1, float v2, float v3, float v4, float v5, float v6, int32_t v7) {
tn_arr * t_1 = f_mark_markup_paint(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static tn_arr * f_mark_paint_opener(float v0, float v1, float v2, float v3) {
tn_arr * t_1 = f_opener_markup_paint(v0, v1, v2, v3);
return t_1;
}
static tn_arr * f_mark_paint_icon(int32_t v0, uint8_t v1, uint8_t v2, float v3, float v4, float v5, float v6, float v7) {
tn_arr * t_1 = f_icon(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static tn_arr * f_mark_paint_fold(float v0, float v1, float v2, uint8_t v3, int64_t v4) {
tn_arr * t_1 = f_fold_markup_paint(v0, v1, v2, v3, v4);
return t_1;
}
static void f_mark_shown(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
f_shown_markup_window(v0, v1, v2);
}
static void f_mark_nearer(tn_arr * v0, tn_arr * v1, float v2, double v3, double v4) {
f_draw_near(v0, v1, v2, v3, v4);
}
static void f_mark_pull(tn_arr * v0, tn_arr * v1, double v2, double v3) {
f_pull_markup_window(v0, v1, v2, v3);
}
static S_markup_window_MarkupLayout * f_mark_layout(S_markup_window_MarkupRoom * v0) {
S_markup_window_MarkupLayout * t_1 = f_layout_markup_window(v0);
return t_1;
}
static void f_mark_opener(float v0, float v1, float v2, float v3, float v4, tn_arr * v5) {
f_opener_markup_window(v0, v1, v2, v3, v4, v5);
}
static tn_arr * f_mark_evidence(tn_arr * v0) {
tn_arr * t_1 = f_evidence(v0);
return t_1;
}
static tn_arr * f_mark_bridge_edit(tn_str * v0) {
tn_arr * v1;
tn_enum * t_1 = f_state_of_edit(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_caa9cd69_14 *)t_2)->f0;
#else
v1 = ((V_9cbc26ad_14 *)t_2)->f0;
#endif
return v1;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_3 = tn_arr_new(0, 8, 44912607438);
#else
tn_arr * t_3 = tn_arr_new(0, 4, 44912607438);
#endif
return t_3;
break;
}
default: __builtin_unreachable();
}
}
static tn_str * f_mark_guide(uint8_t v0) {
tn_str * t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
tn_str * t_3 = f_things_markup_guide();
t_1 = t_3;
break;
}
default: {
tn_str * t_4 = f_looks_markup_guide();
t_1 = t_4;
break;
}
}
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
static S_game_data_Node * f_text_of_game_data(tn_str * v0) {
S_game_data_Node * t_1 = f__plain_game_data(3, v0);
return t_1;
}
static tn_arr * f_bytes_of_game_data(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_del_arr_fill(t_1, &(uint8_t){ 0 }, 1, 5175, 9395241279);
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
tn_arr * t_1 = tn_del_arr_fill(4096, &(uint8_t){ 0 }, 1, 5175, 9395241418);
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
tn_arr * t_8 = tn_arr_slice(t_6, 0, (int64_t)t_7, 1, 5175, 9395241420);
tn_str * t_9 = tn_str_bytes(t_8);
return t_9;
}
int32_t t_10 = v1->f1;
tn_arr * t_11 = tn_del_arr_fill(t_10, &(uint8_t){ 0 }, 1, 5175, 9395241421);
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
static inline uint8_t f__blank_redact(int32_t v0) {
uint8_t t_1 = (v0 == 32);
if (!t_1) {
uint8_t t_2 = (v0 >= 9);
if (t_2) {
t_2 = (v0 <= 13);
}
t_1 = t_2;
}
return t_1;
}
static inline int32_t f__low_redact(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 >= 65);
if (t_2) {
t_2 = (v0 <= 90);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v0, 32, &t_4), 0)) tn_panic(217, 13857980429, 0, 0);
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
static inline uint8_t f__letter_redact(int32_t v0) {
int32_t t_1 = f__low_redact(v0);
uint8_t t_2 = (t_1 >= 97);
if (t_2) {
int32_t t_3 = f__low_redact(v0);
t_2 = (t_3 <= 122);
}
return t_2;
}
static inline uint8_t f__ends_redact(int32_t v0) {
uint8_t t_1 = f__blank_redact(v0);
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 == 34);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v0 == 39);
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v0 == 96);
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v0 == 60);
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v0 == 62);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v0 == 124);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v0 == 44);
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = (v0 == 59);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = (v0 == 41);
}
uint8_t t_11 = t_10;
if (!t_11) {
t_11 = (v0 == 93);
}
return t_11;
}
static inline uint8_t f__starts_redact(tn_str * v0, int32_t v1) {
int32_t v2;
if ((v1 == 0)) {
return 1;
}
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_1), 0)) tn_panic(217, 13857980443, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980443, t_2, v0->len);
int32_t t_3 = (uint8_t)v0->d[t_2];
v2 = t_3;
uint8_t t_4 = f__ends_redact(v2);
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v2 == 61);
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v2 == 40);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v2 == 91);
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v2 == 58);
}
return t_8;
}
static inline uint8_t f__is_redact(tn_str * v0, int32_t v1, tn_str * v2) {
int32_t v3;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
int32_t t_2 = v2->len;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, t_2, &t_3), 0)) tn_panic(217, 13857980449, 0, 0);
int32_t t_4 = v0->len;
t_1 = (t_3 > t_4);
}
if (t_1) {
return 0;
}
int32_t t_5 = v2->len;
int32_t t_6 = t_5;
int64_t l_7 = v0->len; void *d_7 = (void *)v0->d;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->d;
{
for (v3 = 0; v3 < t_6; v3++) {
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_9), 0)) tn_panic(217, 13857980451, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 13857980451, t_10, l_7);
int32_t t_11 = (uint8_t)((char *)d_7)[t_10];
int32_t t_12 = f__low_redact(t_11);
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_8, 0)) tn_panic(1, 13857980451, t_13, l_8);
int32_t t_14 = (uint8_t)((char *)d_8)[t_13];
int32_t t_15 = f__low_redact(t_14);
if ((t_12 != t_15)) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__after_scheme(tn_str * v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v1, 7, &t_1), 0)) tn_panic(217, 13857980458, 0, 0);
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 102,105,108,101,58,47,47,0 } };
uint8_t t_3 = f__is_redact(v0, t_1, ((tn_str *)&s_2));
uint8_t t_4 = t_3;
if (t_4) {
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, 7, &t_5), 0)) tn_panic(217, 13857980458, 0, 0);
uint8_t t_6 = f__starts_redact(v0, t_5);
t_4 = t_6;
}
uint8_t t_7 = t_4;
if (!t_7) {
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v1, 8, &t_8), 0)) tn_panic(217, 13857980458, 0, 0);
static const struct { int32_t len; char d[9]; } s_9 = { 8, { 102,105,108,101,58,47,47,47,0 } };
uint8_t t_10 = f__is_redact(v0, t_8, ((tn_str *)&s_9));
uint8_t t_11 = t_10;
if (t_11) {
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(v1, 8, &t_12), 0)) tn_panic(217, 13857980458, 0, 0);
uint8_t t_13 = f__starts_redact(v0, t_12);
t_11 = t_13;
}
t_7 = t_11;
}
return t_7;
}
static inline uint8_t f__root_redact(tn_str * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980462, t_1, v0->len);
int32_t t_2 = (uint8_t)v0->d[t_1];
if ((t_2 == 47)) {
uint8_t t_3;
int32_t t_4;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 13857980463, 0, 0);
int32_t t_6 = v0->len;
uint8_t t_7 = (t_5 < t_6);
switch (t_7) {
case INT64_C(1):
{
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_8), 0)) tn_panic(217, 13857980463, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980463, t_9, v0->len);
int32_t t_10 = (uint8_t)v0->d[t_9];
t_4 = t_10;
break;
}
default: {
t_4 = 0;
break;
}
}
int32_t t_11 = f__low_redact(t_4);
int32_t t_12 = t_11;
switch (t_12) {
case INT64_C(117):
{
static const struct { int32_t len; char d[8]; } s_13 = { 7, { 47,117,115,101,114,115,47,0 } };
uint8_t t_14 = f__is_redact(v0, v1, ((tn_str *)&s_13));
t_3 = t_14;
break;
}
case INT64_C(104):
{
static const struct { int32_t len; char d[7]; } s_15 = { 6, { 47,104,111,109,101,47,0 } };
uint8_t t_16 = f__is_redact(v0, v1, ((tn_str *)&s_15));
t_3 = t_16;
break;
}
case INT64_C(118):
{
static const struct { int32_t len; char d[10]; } s_17 = { 9, { 47,118,111,108,117,109,101,115,47,0 } };
uint8_t t_18 = f__is_redact(v0, v1, ((tn_str *)&s_17));
uint8_t t_19 = t_18;
if (!t_19) {
static const struct { int32_t len; char d[6]; } s_20 = { 5, { 47,118,97,114,47,0 } };
uint8_t t_21 = f__is_redact(v0, v1, ((tn_str *)&s_20));
t_19 = t_21;
}
t_3 = t_19;
break;
}
case INT64_C(112):
{
static const struct { int32_t len; char d[10]; } s_22 = { 9, { 47,112,114,105,118,97,116,101,47,0 } };
uint8_t t_23 = f__is_redact(v0, v1, ((tn_str *)&s_22));
t_3 = t_23;
break;
}
case INT64_C(116):
{
static const struct { int32_t len; char d[6]; } s_24 = { 5, { 47,116,109,112,47,0 } };
uint8_t t_25 = f__is_redact(v0, v1, ((tn_str *)&s_24));
t_3 = t_25;
break;
}
case INT64_C(109):
{
static const struct { int32_t len; char d[6]; } s_26 = { 5, { 47,109,110,116,47,0 } };
uint8_t t_27 = f__is_redact(v0, v1, ((tn_str *)&s_26));
uint8_t t_28 = t_27;
if (!t_28) {
static const struct { int32_t len; char d[8]; } s_29 = { 7, { 47,109,101,100,105,97,47,0 } };
uint8_t t_30 = f__is_redact(v0, v1, ((tn_str *)&s_29));
t_28 = t_30;
}
t_3 = t_28;
break;
}
case INT64_C(115):
{
static const struct { int32_t len; char d[10]; } s_31 = { 9, { 47,115,116,111,114,97,103,101,47,0 } };
uint8_t t_32 = f__is_redact(v0, v1, ((tn_str *)&s_31));
uint8_t t_33 = t_32;
if (!t_33) {
static const struct { int32_t len; char d[9]; } s_34 = { 8, { 47,115,100,99,97,114,100,47,0 } };
uint8_t t_35 = f__is_redact(v0, v1, ((tn_str *)&s_34));
t_33 = t_35;
}
uint8_t t_36 = t_33;
if (!t_36) {
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 47,115,114,118,47,0 } };
uint8_t t_38 = f__is_redact(v0, v1, ((tn_str *)&s_37));
t_36 = t_38;
}
t_3 = t_36;
break;
}
case INT64_C(100):
{
static const struct { int32_t len; char d[7]; } s_39 = { 6, { 47,100,97,116,97,47,0 } };
uint8_t t_40 = f__is_redact(v0, v1, ((tn_str *)&s_39));
t_3 = t_40;
break;
}
case INT64_C(114):
{
static const struct { int32_t len; char d[7]; } s_41 = { 6, { 47,114,111,111,116,47,0 } };
uint8_t t_42 = f__is_redact(v0, v1, ((tn_str *)&s_41));
uint8_t t_43 = t_42;
if (!t_43) {
static const struct { int32_t len; char d[6]; } s_44 = { 5, { 47,114,117,110,47,0 } };
uint8_t t_45 = f__is_redact(v0, v1, ((tn_str *)&s_44));
t_43 = t_45;
}
t_3 = t_43;
break;
}
case INT64_C(111):
{
static const struct { int32_t len; char d[6]; } s_46 = { 5, { 47,111,112,116,47,0 } };
uint8_t t_47 = f__is_redact(v0, v1, ((tn_str *)&s_46));
t_3 = t_47;
break;
}
default: {
t_3 = 0;
break;
}
}
return t_3;
}
static const struct { int32_t len; char d[3]; } s_48 = { 2, { 126,47,0 } };
uint8_t t_49 = f__is_redact(v0, v1, ((tn_str *)&s_48));
uint8_t t_50 = t_49;
if (!t_50) {
static const struct { int32_t len; char d[3]; } s_51 = { 2, { 92,92,0 } };
uint8_t t_52 = f__is_redact(v0, v1, ((tn_str *)&s_51));
t_50 = t_52;
}
return t_50;
}
static inline uint8_t f__path_at(tn_str * v0, int32_t v1) {
uint8_t v2;
uint8_t t_1 = f__after_scheme(v0, v1);
v2 = t_1;
uint8_t t_2 = (!v2);
if (t_2) {
uint8_t t_3 = f__starts_redact(v0, v1);
t_2 = (!t_3);
}
if (t_2) {
return 0;
}
uint8_t t_4 = f__root_redact(v0, v1);
if (t_4) {
return 1;
}
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_5), 0)) tn_panic(217, 13857980486, 0, 0);
int32_t t_6 = v0->len;
uint8_t t_7 = (t_5 < t_6);
if (t_7) {
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980486, t_8, v0->len);
int32_t t_9 = (uint8_t)v0->d[t_8];
uint8_t t_10 = f__letter_redact(t_9);
t_7 = t_10;
}
uint8_t t_11 = t_7;
if (t_11) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_12), 0)) tn_panic(217, 13857980486, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980486, t_13, v0->len);
int32_t t_14 = (uint8_t)v0->d[t_13];
t_11 = (t_14 == 58);
}
uint8_t t_15 = t_11;
if (t_15) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_16), 0)) tn_panic(217, 13857980486, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980486, t_17, v0->len);
int32_t t_18 = (uint8_t)v0->d[t_17];
uint8_t t_19 = (t_18 == 92);
if (!t_19) {
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_20), 0)) tn_panic(217, 13857980486, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980486, t_21, v0->len);
int32_t t_22 = (uint8_t)v0->d[t_21];
t_19 = (t_22 == 47);
}
t_15 = t_19;
}
return t_15;
}
static inline int32_t f__word_end_redact(tn_str * v0, int32_t v1) {
int32_t v2;
v2 = v1;
for (;;) {
int32_t t_1 = v0->len;
uint8_t t_2 = (v2 < t_1);
if (t_2) {
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980491, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = f__ends_redact(t_4);
t_2 = (!t_5);
}
if (!t_2) break;
v2 = (v2 + 1);
}


return v2;
}
static inline uint8_t f__address_redact(tn_str * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
v3 = v1;
for (;;) {
uint8_t t_1 = (v3 < v2);
if (t_1) {
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980497, t_2, v0->len);
int32_t t_3 = (uint8_t)v0->d[t_2];
t_1 = (t_3 != 64);
}
if (!t_1) break;
v3 = (v3 + 1);
}


uint8_t t_4 = (v3 == v1);
if (!t_4) {
t_4 = (v3 == v2);
}
if (t_4) {
return 0;
}
v4 = v3;
for (;;) {
uint8_t t_5 = (v4 < v2);
if (t_5) {
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 13857980500, t_6, v0->len);
int32_t t_7 = (uint8_t)v0->d[t_6];
t_5 = (t_7 != 46);
}
if (!t_5) break;
v4 = (v4 + 1);
}


int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_8), 0)) tn_panic(217, 13857980501, 0, 0);
if ((t_8 >= v2)) {
return 0;
}
int32_t t_9 = (v2 - 2);
int64_t l_10 = v0->len; void *d_10 = (void *)v0->d;
{
for (v5 = v1; v5 < t_9; v5++) {
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_10, 0)) tn_panic(1, 13857980503, t_11, l_10);
int32_t t_12 = (uint8_t)((char *)d_10)[t_11];
uint8_t t_13 = (t_12 == 58);
if (t_13) {
int64_t t_14 = ((int64_t)v5 + (int64_t)1);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_10, 0)) tn_panic(1, 13857980503, t_14, l_10);
int32_t t_15 = (uint8_t)((char *)d_10)[t_14];
t_13 = (t_15 == 47);
}
uint8_t t_16 = t_13;
if (t_16) {
int64_t t_17 = ((int64_t)v5 + (int64_t)2);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_10, 0)) tn_panic(1, 13857980503, t_17, l_10);
int32_t t_18 = (uint8_t)((char *)d_10)[t_17];
t_16 = (t_18 == 47);
}
if (t_16) {
return 0;
}
}

}

return 1;
}
static tn_str * f_text_redact(tn_str * v0, tn_arr * v1) {
tn_str * v2;
tn_arr * v3;
tn_str * v4;
int32_t v5;
int32_t v6;
int32_t v7;
tn_str * v8;
int32_t v9;
tn_str * v10;
int own4 = 0;
tn_arr *x_1 = v1;
int64_t n_1 = x_1->len;
tn_str * *p_1 = x_1->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_1 = tn_arr_new(n_1, 8, 13857980509);
#else
tn_arr *t_1 = tn_arr_new(n_1, 4, 13857980509);
#endif
tn_str * *o_1 = t_1->p;
struct c_mesh_reduce_87 c_mesh_reduce_87 = { p_1, o_1 };
if (tn_par(w_mesh_reduce_86, &c_mesh_reduce_87, sizeof c_mesh_reduce_87, n_1, 6, 0)) {
#if __SIZEOF_POINTER__ == 8
t_1->len = tn_par_pack(o_1, 8);
#else
t_1->len = tn_par_pack(o_1, 4);
#endif
} else {
int64_t k_1 = 0;
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v2 = p_1[i_1];
int32_t t_2 = v2->len;
o_1[k_1] = v2; k_1 += (t_2 > 0);
}
t_1->len = k_1;
}
v3 = t_1;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
v4 = ((tn_str *)&s_3);
own4 = 0;
v5 = 0;
v6 = 0;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (;;) { tn_release(m_5); tn_del_round(dr_6);
int32_t t_7 = v0->len;
if (!(v6 < t_7)) break;
v7 = v6;
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
v8 = ((tn_str *)&s_8);
uint8_t t_9 = f__path_at(v0, v6);
if (t_9) {
int32_t t_10 = f__word_end_redact(v0, v6);
v7 = t_10;
static const struct { int32_t len; char d[7]; } s_11 = { 6, { 91,112,97,116,104,93,0 } };
v8 = ((tn_str *)&s_11);
} else {
uint8_t t_12 = f__starts_redact(v0, v6);
uint8_t t_13 = t_12;
if (t_13) {
uint8_t t_14 = (v6 > 0);
if (t_14) {
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(v6, 1, &t_15), 0)) tn_panic(217, 13857980519, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_4, 0)) tn_panic(1, 13857980519, t_16, l_4);
int32_t t_17 = (uint8_t)((char *)d_4)[t_16];
t_14 = (t_17 == 58);
}
uint8_t t_18 = t_14;
if (t_18) {
static const struct { int32_t len; char d[3]; } s_19 = { 2, { 47,47,0 } };
uint8_t t_20 = f__is_redact(v0, v6, ((tn_str *)&s_19));
t_18 = t_20;
}
t_13 = (!t_18);
}
if (t_13) {
int32_t t_21 = f__word_end_redact(v0, v6);
v9 = t_21;
uint8_t t_22 = f__address_redact(v0, v6, v9);
if (t_22) {
v7 = v9;
static const struct { int32_t len; char d[8]; } s_23 = { 7, { 91,101,109,97,105,108,93,0 } };
v8 = ((tn_str *)&s_23);
}
}
}
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
if (((uint8_t)tn_streq(v8, ((tn_str *)&s_24)))) {
tn_arr * t_25 = v3;
int32_t t_26 = t_25->len;
for (int64_t it_25 = 0; it_25 < t_26; it_25++) {
v10 = ((tn_str * *)t_25->p)[it_25];
uint8_t t_27 = f__is_redact(v0, v6, v10);
if (t_27) {
int32_t t_28 = v10->len;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v6, t_28, &t_29), 0)) tn_panic(217, 13857980530, 0, 0);
v7 = t_29;
static const struct { int32_t len; char d[11]; } s_30 = { 10, { 91,114,101,100,97,99,116,101,100,93,0 } };
v8 = ((tn_str *)&s_30);
break;
}
}


}
static const struct { int32_t len; char d[1]; } s_31 = { 0, { 0 } };
if (((uint8_t)tn_streq(v8, ((tn_str *)&s_31)))) {
v6 = (v6 + 1);
continue;
}
if (1) {
tn_str * t_32 = tn_slice(v0, v5, (int64_t)v6, 13857980540);
v4 = tn_append_in(v4, own4, t_32, &sv0); own4 = 1;
}
if (1) {
v4 = tn_append_in(v4, own4, v8, &sv0); own4 = 1;
}
v6 = v7;
v5 = v7;
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
if (1) {
int32_t t_33 = v0->len;
tn_str * t_34 = tn_slice(v0, v5, (int64_t)t_33, 13857980545);
v4 = tn_append(v4, own4, t_34); own4 = 1;
}
own4 = 0;
return v4;
}
static inline double f_pow(double v0, double v1) { return x_pow(v0, v1); }
static inline double f_ceil(double v0) { return x_ceil(v0); }
static inline double f_round_math(double v0) { return x_round(v0); }
static inline double f_hypot_math(double v0, double v1) { return x_hypot(v0, v1); }
static inline double f_f32_from_bits(uint64_t v0) {
double t_1 = f_f32_from_core(v0);
return t_1;
}
static inline uint8_t f_name_good(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t t_1 = v0->len;
uint8_t t_2 = (t_1 == 0);
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 > 64);
}
if (t_2) {
return 0;
}
int32_t t_4 = v0->len;
int32_t t_5 = t_4;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
{
for (v1 = 0; v1 < t_5; v1++) {
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_6, 0)) tn_panic(1, 97827946512, t_7, l_6);
int32_t t_8 = (uint8_t)((char *)d_6)[t_7];
v2 = t_8;
uint8_t t_9 = (v2 >= 97);
if (t_9) {
t_9 = (v2 <= 122);
}
uint8_t t_10 = t_9;
if (!t_10) {
uint8_t t_11 = (v2 >= 65);
if (t_11) {
t_11 = (v2 <= 90);
}
t_10 = t_11;
}
uint8_t t_12 = t_10;
if (!t_12) {
uint8_t t_13 = (v2 >= 48);
if (t_13) {
t_13 = (v2 <= 57);
}
t_12 = t_13;
}
uint8_t t_14 = t_12;
if (!t_14) {
t_14 = (v2 == 95);
}
uint8_t t_15 = t_14;
if (!t_15) {
t_15 = (v2 == 45);
}
uint8_t t_16 = t_15;
if (!t_16) {
t_16 = (v2 == 46);
}
uint8_t t_17 = t_16;
if (!t_17) {
t_17 = (v2 == 58);
}
if ((!t_17)) {
return 0;
}
}

}

return 1;
}
static inline int32_t f__size_markup_changes(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 == 2);
switch (t_2) {
case INT64_C(1):
{
t_1 = 3;
break;
}
default: {
t_1 = 1;
break;
}
}
return t_1;
}
static inline uint8_t f__number_good(double v0, uint8_t v1) {
double t_1 = fabs(v0);
uint8_t t_2 = (t_1 <= (1000000000.0));
if (t_2) {
uint8_t t_3 = (!v1);
if (!t_3) {
double t_4 = floor(v0);
t_3 = (v0 == t_4);
}
t_2 = t_3;
}
return t_2;
}
static inline uint8_t f_values_good(int32_t v0, tn_arr * v1) {
double v2;
int32_t t_1 = v1->len;
int32_t t_2 = f__size_markup_changes(v0);
uint8_t t_3 = (t_1 == t_2);
if (t_3) {
tn_arr *x_4 = v1;
int64_t n_4 = x_4->len;
double *p_4 = x_4->p;
uint8_t t_4 = 1;
struct c_mesh_reduce_281 c_mesh_reduce_281 = { p_4, 0, v0 };
if (tn_par(w_mesh_reduce_265, &c_mesh_reduce_281, sizeof c_mesh_reduce_281, n_4, 20, 1)) {
t_4 = !tn_par_any();
} else {
for (int64_t i_4 = 0; i_4 < n_4; i_4++) {
v2 = p_4[i_4];
uint8_t t_5 = f__number_good(v2, (v0 == 0));
if (!t_5) { t_4 = 0; break; }
}
}
t_3 = t_4;
}
return t_3;
}
static tn_str * f_decimal_markup_changes(double v0, uint8_t v1) {
tn_str * t_1;
uint8_t t_2 = f__number_good(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
tn_str * t_4;
uint8_t t_5 = v1;
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = tn_f2i(v0);
tn_str * t_7 = tn_str_int(t_6);
t_4 = t_7;
break;
}
default: {
tn_str * t_8 = f_text_places(v0, 4);
t_4 = t_8;
break;
}
}
t_1 = t_4;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
t_1 = ((tn_str *)&s_9);
break;
}
}
return t_1;
}
static tn_str * f__numbers_markup_changes(tn_arr * v0, uint8_t v1) {
tn_str * v2;
double v3;
tn_str * v4;
uint8_t v5;
int own2 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v2 = ((tn_str *)&s_1);
own2 = 0;
v5 = 0;
tn_arr * t_2 = v0;
int32_t t_3 = t_2->len;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4); tn_del_round(dr_5);
v3 = ((double *)t_2->p)[it_2];
tn_str * t_6 = f_decimal_markup_changes(v3, v1);
v4 = t_6;
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_7)))) {
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
tn_str * t_9 = tn_keep_str(((tn_str *)&s_8), &sv0);
tn_side_exit(&sv0);
tn_str * t_10 = t_9;
tn_del_out(dr_5);
return t_10;
}
if (1) {
if (v5) {
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 44,0 } };
v2 = tn_append_in(v2, own2, ((tn_str *)&s_11), &sv0); own2 = 1;
}
v2 = tn_append_in(v2, own2, v4, &sv0); own2 = 1;
v5 = 1;
}
}
tn_release(m_4); tn_del_round(dr_5);
tn_side_exit(&sv0); tn_del_out(dr_5);
own2 = 0;
return v2;
}
static tn_str * f_set_markup_changes(int32_t v0, tn_str * v1, tn_str * v2, int32_t v3, tn_arr * v4) {
tn_str * v5;
uint8_t t_1 = (v0 >= 16);
if (!t_1) {
uint8_t t_2 = f_name_good(v1);
t_1 = (!t_2);
}
uint8_t t_3 = t_1;
if (!t_3) {
uint8_t t_4 = f_name_good(v2);
t_3 = (!t_4);
}
uint8_t t_5 = t_3;
if (!t_5) {
int32_t t_6 = v4->len;
int32_t t_7 = f__size_markup_changes(v3);
t_5 = (t_6 != t_7);
}
if (t_5) {
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
return ((tn_str *)&s_8);
}
tn_str * t_9 = f__numbers_markup_changes(v4, (v3 == 0));
v5 = t_9;
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
if (((uint8_t)tn_streq(v5, ((tn_str *)&s_10)))) {
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
return ((tn_str *)&s_11);
}
static const struct { int32_t len; char d[26]; } s_12 = { 25, { 123,34,111,112,34,58,34,115,101,116,34,44,34,99,111,109,112,111,110,101,110,116,34,58,34,0 } };
static const struct { int32_t len; char d[12]; } s_13 = { 11, { 34,44,34,102,105,101,108,100,34,58,34,0 } };
static const struct { int32_t len; char d[11]; } s_14 = { 10, { 34,44,34,118,97,108,117,101,34,58,0 } };
tn_str * t_15;
int32_t t_16 = v4->len;
uint8_t t_17 = (t_16 == 1);
switch (t_17) {
case INT64_C(1):
{
t_15 = v5;
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_18 = { 1, { 91,0 } };
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 93,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_18), v5, ((tn_str *)&s_19) }, 3);
t_15 = t_20;
break;
}
}
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 125,0 } };
tn_str * t_22 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_12), v1, ((tn_str *)&s_13), v2, ((tn_str *)&s_14), t_15, ((tn_str *)&s_21) }, 7);
return t_22;
}
static tn_str * f_make_markup_changes(int32_t v0, tn_str * v1, int64_t v2, tn_arr * v3) {
tn_str * v4;
uint8_t t_1 = (v0 >= 16);
if (!t_1) {
uint8_t t_2 = f_name_good(v1);
t_1 = (!t_2);
}
uint8_t t_3 = t_1;
if (!t_3) {
t_3 = (v2 > INT64_C(255));
}
if (t_3) {
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
return ((tn_str *)&s_4);
}
tn_str * t_5 = f__numbers_markup_changes(v3, 0);
v4 = t_5;
tn_str * t_6;
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
uint8_t t_8 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_7)));
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
t_6 = ((tn_str *)&s_9);
break;
}
default: {
static const struct { int32_t len; char d[23]; } s_10 = { 22, { 123,34,111,112,34,58,34,115,112,97,119,110,34,44,34,116,121,112,101,34,58,34,0 } };
static const struct { int32_t len; char d[11]; } s_11 = { 10, { 34,44,34,111,119,110,101,114,34,58,0 } };
_Alignas(8) char b_12[72];
tn_str * t_13 = tn_str_int_at(b_12, v2);
static const struct { int32_t len; char d[11]; } s_14 = { 10, { 44,34,112,111,105,110,116,34,58,91,0 } };
static const struct { int32_t len; char d[3]; } s_15 = { 2, { 93,125,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11), t_13, ((tn_str *)&s_14), v4, ((tn_str *)&s_15) }, 7);
t_6 = t_16;
break;
}
}
return t_6;
}
static inline tn_str * f_payload(tn_arr * v0) {
tn_str * v1;
int32_t t_1 = v0->len;
if ((t_1 == 0)) {
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
return ((tn_str *)&s_2);
}
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 123,34,111,112,115,34,58,91,0 } };
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 44,0 } };
tn_str * t_5 = tn_join(v0, ((tn_str *)&s_4));
static const struct { int32_t len; char d[3]; } s_6 = { 2, { 93,125,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), t_5, ((tn_str *)&s_6) }, 3);
v1 = t_7;
tn_str * t_8;
int32_t t_9 = v1->len;
uint8_t t_10 = (t_9 > 16384);
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
t_8 = ((tn_str *)&s_11);
break;
}
default: {
t_8 = v1;
break;
}
}
return t_8;
}
static inline uint8_t f__logic_markup_changes(S_markup_changes_MarkupChange v0) {
int32_t t_1 = v0.f1;
return (t_1 == 3);
}
static inline uint8_t f_may_keep_markup_changes(int32_t v0, tn_str * v1) {
uint8_t t_1 = (v0 == 3);
if (t_1) {
static const struct { int32_t len; char d[4]; } s_2 = { 3, { 108,117,97,0 } };
t_1 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_2)));
}
return (!t_1);
}
static inline uint8_t f_may_add(int32_t v0, tn_str * v1, tn_str * v2, tn_str * v3, uint8_t v4, S_markup_changes_MarkupChange v5) {
uint8_t t_1 = (v0 < 256);
if (t_1) {
int32_t t_2 = v1->len;
t_1 = (t_2 > 0);
}
uint8_t t_3 = t_1;
if (t_3) {
int32_t t_4 = v1->len;
t_3 = (t_4 <= 64);
}
uint8_t t_5 = t_3;
if (t_5) {
t_5 = (!v4);
}
uint8_t t_6 = t_5;
if (t_6) {
int32_t t_7 = v2->len;
t_6 = (t_7 <= 512);
}
uint8_t t_8 = t_6;
if (t_8) {
int32_t t_9 = v3->len;
t_8 = (t_9 <= 512);
}
uint8_t t_10 = t_8;
if (t_10) {
int32_t t_11 = v5.f2;
t_10 = (t_11 == 0);
}
uint8_t t_12 = t_10;
if (t_12) {
int32_t t_13 = v5.f3;
t_12 = (t_13 == 0);
}
uint8_t t_14 = t_12;
if (t_14) {
int32_t t_15 = v5.f4;
t_14 = (t_15 == 0);
}
uint8_t t_16 = t_14;
if (t_16) {
int32_t t_17 = v5.f5;
t_16 = (t_17 == 0);
}
uint8_t t_18 = t_16;
if (t_18) {
int32_t t_19 = v5.f6;
t_18 = (t_19 == 0);
}
uint8_t t_20 = t_18;
if (t_20) {
int32_t t_21 = v5.f7;
t_20 = ((t_21 & (~3)) == 0);
}
uint8_t t_22 = t_20;
if (t_22) {
uint8_t t_23 = f__logic_markup_changes(v5);
uint8_t t_24 = t_23;
if (!t_24) {
int32_t t_25 = v5.f7;
t_24 = (t_25 == 0);
}
t_22 = t_24;
}
return t_22;
}
static inline uint8_t f_may_become(S_markup_changes_MarkupChange v0, int32_t v1) {
int32_t t_1 = v0.f2;
if ((t_1 == 0)) {
uint8_t t_2 = (v1 == 1);
if (!t_2) {
t_2 = (v1 == 3);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v1 == 5);
}
uint8_t t_4 = t_3;
if (!t_4) {
uint8_t t_5 = (v1 == 6);
if (t_5) {
uint8_t t_6 = f__logic_markup_changes(v0);
t_5 = t_6;
}
uint8_t t_7 = t_5;
if (t_7) {
int32_t t_8 = v0.f5;
t_7 = (t_8 == 2);
}
t_4 = t_7;
}
return t_4;
}
int32_t t_9 = v0.f2;
uint8_t t_10 = (t_9 == 1);
if (t_10) {
uint8_t t_11 = (v1 == 2);
if (!t_11) {
t_11 = (v1 == 4);
}
uint8_t t_12 = t_11;
if (!t_12) {
t_12 = (v1 == 5);
}
t_10 = t_12;
}
return t_10;
}
static inline uint8_t f_may_choose(S_markup_changes_MarkupChange v0, int32_t v1) {
uint8_t t_1 = f__logic_markup_changes(v0);
uint8_t t_2 = t_1;
if (t_2) {
int32_t t_3 = v0.f5;
t_2 = (t_3 == 0);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v0.f7;
t_4 = ((t_5 & v1) != 0);
}
uint8_t t_6 = t_4;
if (t_6) {
int32_t t_7 = v0.f2;
t_6 = (t_7 == 0);
}
return t_6;
}
static inline uint8_t f_may_apply(S_markup_changes_MarkupChange v0, int32_t v1, int64_t v2) {
uint8_t t_1 = f__logic_markup_changes(v0);
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v1 != 0);
}
uint8_t t_3 = t_2;
if (t_3) {
uint8_t t_4 = (v1 != 1);
if (!t_4) {
t_4 = (v2 > INT64_C(0));
}
t_3 = t_4;
}
return t_3;
}
static inline uint8_t f_may_compare(S_markup_changes_MarkupChange v0, tn_arr * v1) {
int32_t v2;
uint8_t t_1 = f__logic_markup_changes(v0);
uint8_t t_2 = t_1;
if (t_2) {
int32_t t_3 = v0.f5;
t_2 = (t_3 == 2);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v1->len;
t_4 = (t_5 <= 32);
}
uint8_t t_6 = t_4;
if (t_6) {
tn_arr *x_7 = v1;
int64_t n_7 = x_7->len;
int32_t *p_7 = x_7->p;
uint8_t t_7 = 1;
struct c_mesh_reduce_282 c_mesh_reduce_282 = { p_7, 0 };
if (tn_par(w_mesh_reduce_266, &c_mesh_reduce_282, sizeof c_mesh_reduce_282, n_7, 3, 1)) {
t_7 = !tn_par_any();
} else {
for (int64_t i_7 = 0; i_7 < n_7; i_7++) {
v2 = p_7[i_7];
if (!(v2 <= 512)) { t_7 = 0; break; }
}
}
t_6 = t_7;
}
return t_6;
}
static inline uint8_t f_may_carry(S_markup_changes_MarkupChange v0, int32_t v1, int32_t v2) {
int32_t t_1 = v0.f2;
uint8_t t_2 = (t_1 != 2);
if (!t_2) {
int32_t t_3 = v0.f10;
t_2 = (t_3 == 0);
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v0.f3;
t_4 = (v1 <= t_5);
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = (v1 == 2);
if (t_7) {
uint8_t t_8 = f__logic_markup_changes(v0);
t_7 = (!t_8);
}
t_6 = t_7;
}
if (t_6) {
return 0;
}
uint8_t t_9 = (v1 != 3);
if (!t_9) {
uint8_t t_10 = (v2 > 0);
if (t_10) {
t_10 = (v2 <= 64);
}
uint8_t t_11 = t_10;
if (t_11) {
uint8_t t_12 = f__logic_markup_changes(v0);
uint8_t t_13 = (!t_12);
if (!t_13) {
int32_t t_14 = v0.f3;
t_13 = (t_14 == 2);
}
t_11 = t_13;
}
t_9 = t_11;
}
return t_9;
}
static inline tn_str * f_outcome_name(int32_t v0) {
tn_str * t_1;
uint8_t t_2 = (v0 >= 0);
if (t_2) {
t_2 = (v0 < 7);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
S_0globals * t_4 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_5 = t_4->f27;
int64_t t_6 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 97827946609, t_6, t_5->len);
tn_str * t_7 = ((tn_str * *)t_5->p)[t_6];
t_1 = t_7;
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
}
return t_1;
}
static inline tn_str * f_carry_name(int32_t v0) {
tn_str * t_1;
uint8_t t_2 = (v0 >= 0);
if (t_2) {
t_2 = (v0 < 4);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
S_0globals * t_4 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_5 = t_4->f28;
int64_t t_6 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 97827946610, t_6, t_5->len);
tn_str * t_7 = ((tn_str * *)t_5->p)[t_6];
t_1 = t_7;
break;
}
default: {
S_0globals * t_8 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_9 = t_8->f28;
int64_t t_10 = (int64_t)3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 97827946610, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
t_1 = t_11;
break;
}
}
return t_1;
}
static inline tn_str * f_apply_name(int32_t v0) {
tn_str * t_1;
uint8_t t_2 = (v0 >= 0);
if (t_2) {
t_2 = (v0 < 5);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
S_0globals * t_4 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_5 = t_4->f29;
int64_t t_6 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 97827946611, t_6, t_5->len);
tn_str * t_7 = ((tn_str * *)t_5->p)[t_6];
t_1 = t_7;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
t_1 = ((tn_str *)&s_8);
break;
}
}
return t_1;
}
static tn_str * f_line_markup_changes(S_markup_changes_MarkupChange v0, tn_str * v1, tn_str * v2) {
tn_str * v3;
tn_str * t_1;
int32_t t_2 = v0.f0;
uint8_t t_3 = (t_2 == 0);
switch (t_3) {
case INT64_C(1):
{
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 100,101,118,101,108,111,112,101,114,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 97,103,101,110,116,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
}
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 32,0 } };
static const struct { int32_t len; char d[3]; } s_7 = { 2, { 58,32,0 } };
int32_t t_8 = v0.f2;
tn_str * t_9 = f_outcome_name(t_8);
tn_str * t_10 = tn_concat_n((tn_str *[]){ t_1, ((tn_str *)&s_6), v1, ((tn_str *)&s_7), t_9 }, 5);
v3 = t_10;
int32_t t_11 = v0.f2;
if ((t_11 == 2)) {
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 44,32,0 } };
int32_t t_13 = v0.f3;
tn_str * t_14 = f_carry_name(t_13);
tn_str * t_15 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_12), t_14 }, 3);
v3 = t_15;
int32_t t_16 = v0.f3;
uint8_t t_17 = (t_16 == 3);
if (t_17) {
int32_t t_18 = v2->len;
t_17 = (t_18 > 0);
}
if (t_17) {
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 32,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_19), v2 }, 3);
v3 = t_20;
}
int32_t t_21 = v0.f10;
if ((t_21 == 0)) {
static const struct { int32_t len; char d[31]; } s_22 = { 30, { 32,40,112,114,101,118,105,101,119,32,111,110,108,121,44,32,110,111,116,32,112,101,114,115,105,115,116,101,100,41,0 } };
tn_str * t_23 = tn_concat(v3, ((tn_str *)&s_22));
v3 = t_23;
}
}
uint8_t t_24 = f__logic_markup_changes(v0);
if ((!t_24)) {
return v3;
}
int32_t t_25 = v0.f4;
if ((t_25 != 0)) {
static const struct { int32_t len; char d[3]; } s_26 = { 2, { 59,32,0 } };
int32_t t_27 = v0.f4;
tn_str * t_28 = f_apply_name(t_27);
tn_str * t_29 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_26), t_28 }, 3);
v3 = t_29;
int32_t t_30 = v0.f4;
uint8_t t_31 = (t_30 == 1);
if (t_31) {
int64_t t_32 = v0.f8;
t_31 = (t_32 > INT64_C(0));
}
if (t_31) {
static const struct { int32_t len; char d[11]; } s_33 = { 10, { 32,40,109,111,100,117,108,101,32,118,0 } };
int64_t t_34 = v0.f8;
_Alignas(8) char b_35[72];
tn_str * t_36 = tn_str_int_at(b_35, t_34);
static const struct { int32_t len; char d[2]; } s_37 = { 1, { 41,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_33), t_36, ((tn_str *)&s_37) }, 4);
v3 = t_38;
}
}
int32_t t_39 = v0.f5;
if ((t_39 != 0)) {
tn_str * t_40;
int32_t t_41 = v0.f5;
uint8_t t_42 = (t_41 == 1);
switch (t_42) {
case INT64_C(1):
{
static const struct { int32_t len; char d[21]; } s_43 = { 20, { 59,32,115,101,108,101,99,116,101,100,32,99,104,101,99,107,32,110,111,119,0 } };
t_40 = ((tn_str *)&s_43);
break;
}
default: {
static const struct { int32_t len; char d[38]; } s_44 = { 37, { 59,32,115,101,108,101,99,116,101,100,32,114,101,98,117,105,108,100,32,102,114,111,109,32,116,104,101,32,115,97,109,101,32,116,105,99,107,0 } };
t_40 = ((tn_str *)&s_44);
break;
}
}
tn_str * t_45 = tn_concat(v3, t_40);
v3 = t_45;
}
int32_t t_46 = v0.f6;
if ((t_46 == 1)) {
static const struct { int32_t len; char d[24]; } s_47 = { 23, { 59,32,76,117,97,47,67,43,43,32,112,97,114,105,116,121,58,32,109,97,116,99,104,0 } };
tn_str * t_48 = tn_concat(v3, ((tn_str *)&s_47));
v3 = t_48;
} else {
int32_t t_49 = v0.f6;
if ((t_49 == 2)) {
static const struct { int32_t len; char d[19]; } s_50 = { 18, { 59,32,76,117,97,47,67,43,43,32,112,97,114,105,116,121,58,32,0 } };
int32_t t_51 = v0.f9;
_Alignas(8) char b_52[72];
tn_str * t_53 = tn_str_int_at(b_52, t_51);
static const struct { int32_t len; char d[15]; } s_54 = { 14, { 32,100,105,102,102,101,114,101,110,99,101,40,115,41,0 } };
tn_str * t_55 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_50), t_53, ((tn_str *)&s_54) }, 4);
v3 = t_55;
}
}
int32_t t_56 = v0.f5;
if ((t_56 != 0)) {
static const struct { int32_t len; char d[37]; } s_57 = { 36, { 46,32,67,43,43,32,116,97,107,101,115,32,101,102,102,101,99,116,32,105,110,32,116,104,101,32,110,101,120,116,32,98,117,105,108,100,0 } };
tn_str * t_58 = tn_concat(v3, ((tn_str *)&s_57));
v3 = t_58;
}
return v3;
}
static inline int32_t f_pause_markup_changes(tn_arr * v0, int32_t v1, uint64_t v2, uint8_t v3, uint8_t v4, tn_arr * v5, uint8_t v6) {
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946657, t_1, v0->len);
uint64_t t_2 = ((uint64_t *)v0->p)[t_1];
if (__builtin_expect(t_2 > INT32_MAX, 0)) tn_panic(117, 97827946657, t_2, 4);
v7 = ((int32_t)t_2);
uint8_t t_3 = (v1 != 2);
if (t_3) {
t_3 = (v1 != 3);
}
uint8_t t_4 = t_3;
if (t_4) {
t_4 = (v1 != 0);
}
uint8_t t_5 = t_4;
if (t_5) {
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946658, t_6, v0->len);
uint64_t t_7 = ((uint64_t *)v0->p)[t_6];
t_5 = (v2 != t_7);
}
if (t_5) {
return 0;
}
int32_t t_8 = v1;
switch (t_8) {
case INT64_C(0):
{
uint8_t t_9 = (v2 == UINT64_C(0));
if (!t_9) {
t_9 = (!v3);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = (v7 != 0);
}
if (t_10) {
return 0;
}
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946662, t_11, v0->len);
((uint64_t *)v0->p)[t_11] = v2;
int64_t t_12 = (int64_t)2;
uint64_t t_13;
uint8_t t_14 = v4;
switch (t_14) {
case INT64_C(1):
{
t_13 = UINT64_C(0);
break;
}
default: {
t_13 = UINT64_C(1);
break;
}
}
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946663, t_12, v0->len);
((uint64_t *)v0->p)[t_12] = t_13;
int64_t t_15 = (int64_t)0;
int64_t t_16;
uint8_t t_17 = v4;
switch (t_17) {
case INT64_C(1):
{
t_16 = INT64_C(2);
break;
}
default: {
t_16 = INT64_C(1);
break;
}
}
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946664, t_15, v0->len);
((uint64_t *)v0->p)[t_15] = ((uint64_t)t_16);
int32_t t_18;
uint8_t t_19 = v4;
switch (t_19) {
case INT64_C(1):
{
t_18 = 3;
break;
}
default: {
t_18 = 2;
break;
}
}
return t_18;
break;
}
case INT64_C(1):
{
uint8_t t_20 = (v7 != 1);
if (!t_20) {
t_20 = (!v3);
}
if (t_20) {
return 0;
}
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946669, t_21, v0->len);
((uint64_t *)v0->p)[t_21] = ((uint64_t)INT64_C(2));
return 3;
break;
}
case INT64_C(2):
{
uint8_t t_22 = (v7 != 2);
if (!t_22) {
t_22 = (!v3);
}
uint8_t t_23 = t_22;
if (!t_23) {
t_23 = (!v6);
}
uint8_t t_24 = t_23;
if (!t_24) {
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v5->len, 0)) tn_panic(1, 97827946673, t_25, v5->len);
uint64_t t_26 = ((uint64_t *)v5->p)[t_25];
int64_t t_27 = (int64_t)1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946673, t_27, v0->len);
uint64_t t_28 = ((uint64_t *)v0->p)[t_27];
t_24 = (t_26 != t_28);
}
uint8_t t_29 = t_24;
if (!t_29) {
int64_t t_30 = (int64_t)3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946673, t_30, v0->len);
uint64_t t_31 = ((uint64_t *)v0->p)[t_30];
uint8_t t_32 = (t_31 > UINT64_C(0));
if (t_32) {
int64_t t_33 = (int64_t)1;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v5->len, 0)) tn_panic(1, 97827946673, t_33, v5->len);
uint64_t t_34 = ((uint64_t *)v5->p)[t_33];
int64_t t_35 = (int64_t)4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946673, t_35, v0->len);
uint64_t t_36 = ((uint64_t *)v0->p)[t_35];
t_32 = (t_34 <= t_36);
}
t_29 = t_32;
}
if (t_29) {
return 0;
}
int64_t l_37 = v0->len; void *d_37 = (void *)v0->p;
int64_t l_38 = v5->len; void *d_38 = (void *)v5->p;
int64_t t_39 = 3;
int64_t t_40 = INT64_C(0) + t_39;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_40, 0, 4, l_37) && tn_fits(INT64_C(0), 0, 4, l_38), 1), 1, 1.0)) {
for (v8 = 0; v8 < 4; v8++) {
int64_t t_41 = ((int64_t)3 + (int64_t)v8);
uint64_t t_42 = ((uint64_t *)d_38)[(int64_t)v8];
((uint64_t *)d_37)[t_41] = t_42;
}
} else {
for (v8 = 0; v8 < 4; v8++) {
int64_t t_43 = ((int64_t)3 + (int64_t)v8);
int64_t t_44 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_38, 0)) tn_panic(1, 97827946674, t_44, l_38);
uint64_t t_45 = ((uint64_t *)d_38)[t_44];
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_37, 0)) tn_panic(1, 97827946674, t_43, l_37);
((uint64_t *)d_37)[t_43] = t_45;
}

}

int64_t t_46 = (int64_t)0;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946675, t_46, v0->len);
((uint64_t *)v0->p)[t_46] = ((uint64_t)INT64_C(3));
return 1;
break;
}
case INT64_C(3):
{
uint8_t t_47 = (v7 != 3);
if (!t_47) {
t_47 = (!v3);
}
uint8_t t_48 = t_47;
if (!t_48) {
t_48 = (!v6);
}
if (t_48) {
return 0;
}
int64_t l_49 = v5->len; void *d_49 = (void *)v5->p;
int64_t l_50 = v0->len; void *d_50 = (void *)v0->p;
int64_t t_51 = 3;
int64_t t_52 = INT64_C(0) + t_51;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_49) && tn_fits(t_52, 0, 4, l_50), 1), 1, 1.0)) {
for (v9 = 0; v9 < 4; v9++) {
uint64_t t_53 = ((uint64_t *)d_49)[(int64_t)v9];
uint64_t t_54 = ((uint64_t *)d_50)[((int64_t)3 + (int64_t)v9)];
if ((t_53 != t_54)) {
return 0;
}
}
} else {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_55 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_49, 0)) tn_panic(1, 97827946681, t_55, l_49);
uint64_t t_56 = ((uint64_t *)d_49)[t_55];
int64_t t_57 = ((int64_t)3 + (int64_t)v9);
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_50, 0)) tn_panic(1, 97827946681, t_57, l_50);
uint64_t t_58 = ((uint64_t *)d_50)[t_57];
if ((t_56 != t_58)) {
return 0;
}
}

}

int64_t t_59 = (int64_t)0;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946682, t_59, v0->len);
((uint64_t *)v0->p)[t_59] = ((uint64_t)INT64_C(2));
return 1;
break;
}
case INT64_C(4):
{
uint8_t t_60 = (v7 == 0);
if (!t_60) {
t_60 = (v7 == 4);
}
uint8_t t_61 = t_60;
if (!t_61) {
uint8_t t_62 = (v7 == 1);
if (t_62) {
t_62 = (!v3);
}
t_61 = t_62;
}
if (t_61) {
return 0;
}
int64_t t_63 = (int64_t)2;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946687, t_63, v0->len);
uint64_t t_64 = ((uint64_t *)v0->p)[t_63];
uint8_t t_65 = (t_64 > UINT64_C(0));
if (t_65) {
t_65 = v3;
}
if (t_65) {
int64_t t_66 = (int64_t)0;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v0->len, 0)) tn_panic(1, 97827946688, t_66, v0->len);
((uint64_t *)v0->p)[t_66] = ((uint64_t)INT64_C(4));
return 4;
}
break;
}
case INT64_C(5):
{
uint8_t t_67 = (v7 != 4);
if (!t_67) {
t_67 = v3;
}
if (t_67) {
return 0;
}
break;
}
default: {
if ((v7 != 1)) {
return 0;
}
break;
}
}
int64_t l_68 = v0->len; void *d_68 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 7, l_68), 1), 1, 1.0)) {
for (v10 = 0; v10 < 7; v10++) {
int64_t t_69 = (int64_t)v10;
((uint64_t *)d_68)[t_69] = UINT64_C(0);
}
} else {
for (v10 = 0; v10 < 7; v10++) {
int64_t t_70 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)l_68, 0)) tn_panic(1, 97827946695, t_70, l_68);
((uint64_t *)d_68)[t_70] = UINT64_C(0);
}

}

return 1;
}
static tn_arr * f__looks_markup_guide(void) {
static const struct { int32_t len; char d[232]; } s_1 = { 231, { 10,83,117,112,112,111,114,116,101,100,32,108,105,118,101,32,99,111,114,114,101,99,116,105,111,110,58,32,77,97,116,101,114,105,97,108,59,32,116,97,114,103,101,116,32,109,97,116,101,114,105,97,108,58,84,89,80,69,58,67,72,79,73,67,69,58,73,78,68,69,88,59,32,112,97,121,108,111,97,100,32,85,84,70,45,56,32,74,83,79,78,32,119,105,116,104,32,101,120,97,99,116,32,112,117,98,108,105,99,97,116,105,111,110,47,118,101,114,115,105,111,110,32,115,116,114,105,110,103,115,44,32,98,97,115,101,67,111,108,111,114,32,40,108,105,110,101,97,114,32,82,71,66,41,44,32,114,111,117,103,104,110,101,115,115,32,97,110,100,32,109,101,116,97,108,108,105,99,32,105,110,32,91,48,44,49,93,46,32,83,104,97,114,101,100,32,97,112,112,101,97,114,97,110,99,101,44,32,110,111,116,32,97,32,112,101,114,45,101,110,116,105,116,121,32,101,100,105,116,46,10,0 } };
static const struct { int32_t len; char d[352]; } s_2 = { 351, { 83,117,112,112,111,114,116,101,100,32,116,101,120,116,117,114,101,32,99,111,114,114,101,99,116,105,111,110,58,32,84,101,120,116,117,114,101,59,32,115,97,109,101,32,109,97,116,101,114,105,97,108,32,116,97,114,103,101,116,59,32,112,97,121,108,111,97,100,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,103,114,97,112,104,125,46,32,84,101,120,116,117,114,101,32,71,114,97,112,104,32,118,49,44,32,115,105,122,101,32,60,61,53,49,50,44,32,60,61,51,50,32,112,114,111,99,101,100,117,114,97,108,32,110,111,100,101,115,44,32,111,117,116,112,117,116,115,32,99,111,108,111,114,44,32,110,111,114,109,97,108,44,32,109,101,116,97,108,108,105,99,82,111,117,103,104,110,101,115,115,44,32,97,111,44,32,101,109,105,115,115,105,118,101,46,32,78,111,32,101,120,116,101,114,110,97,108,32,102,105,108,101,115,32,111,114,32,99,117,115,116,111,109,32,107,101,114,110,101,108,115,46,32,67,80,85,47,71,80,85,32,65,117,116,111,59,32,115,117,112,112,111,114,116,101,100,32,112,114,111,99,101,100,117,114,97,108,32,103,114,97,112,104,115,32,99,97,110,32,117,115,101,32,67,80,85,32,103,101,110,101,114,97,116,105,111,110,32,119,104,101,110,32,114,101,115,105,100,101,110,116,32,71,80,85,32,99,111,109,112,117,116,101,32,105,115,32,117,110,97,118,97,105,108,97,98,108,101,46,10,0 } };
static const struct { int32_t len; char d[296]; } s_3 = { 295, { 82,101,97,100,121,45,109,97,100,101,32,116,101,120,116,117,114,101,115,58,32,75,105,110,100,32,84,101,120,116,117,114,101,44,32,115,97,109,101,32,116,97,114,103,101,116,32,97,110,100,32,101,120,97,99,116,32,112,117,98,108,105,99,97,116,105,111,110,47,118,101,114,115,105,111,110,59,32,76,80,73,77,71,49,32,98,105,110,97,114,121,32,112,97,99,107,101,116,32,118,105,97,32,116,111,111,108,115,47,97,103,101,110,116,95,98,114,105,100,103,101,47,112,97,99,107,95,116,101,120,116,117,114,101,46,112,121,44,32,111,117,116,101,114,32,112,97,121,108,111,97,100,95,98,97,115,101,54,52,46,32,79,112,97,113,117,101,32,80,66,82,32,111,110,108,121,59,32,80,78,71,32,40,74,80,69,71,32,102,111,114,32,99,111,108,111,114,47,101,109,105,115,115,105,118,101,41,44,32,101,113,117,97,108,32,115,113,117,97,114,101,32,56,46,46,49,48,50,52,44,32,56,32,77,105,66,32,101,110,99,111,100,101,100,32,97,110,100,32,52,32,77,105,32,116,101,120,101,108,115,32,97,103,103,114,101,103,97,116,101,46,32,83,101,101,32,100,111,99,115,47,108,105,118,101,112,97,116,99,104,46,109,100,46,10,0 } };
static const struct { int32_t len; char d[721]; } s_4 = { 720, { 83,104,97,100,101,114,71,114,97,112,104,32,99,111,114,114,101,99,116,105,111,110,58,32,75,105,110,100,32,83,104,97,100,101,114,71,114,97,112,104,59,32,115,97,109,101,32,109,97,116,101,114,105,97,108,32,116,97,114,103,101,116,32,97,110,100,32,101,120,97,99,116,32,112,117,98,108,105,99,97,116,105,111,110,47,118,101,114,115,105,111,110,59,32,112,97,121,108,111,97,100,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,103,114,97,112,104,125,59,32,109,97,116,101,114,105,97,108,45,100,111,109,97,105,110,32,83,104,97,100,101,114,32,71,114,97,112,104,32,118,49,44,32,60,61,52,56,32,110,111,100,101,115,44,32,60,61,52,32,98,97,115,101,32,116,101,120,116,117,114,101,32,115,97,109,112,108,101,115,44,32,102,114,97,103,109,101,110,116,32,111,117,116,112,117,116,115,32,99,111,108,111,114,44,32,114,111,117,103,104,110,101,115,115,44,32,109,101,116,97,108,108,105,99,44,32,111,99,99,108,117,115,105,111,110,44,32,101,109,105,115,115,105,111,110,44,32,110,111,114,109,97,108,46,32,69,120,105,115,116,105,110,103,32,111,112,97,113,117,101,32,80,66,82,32,111,114,32,99,111,109,112,97,116,105,98,108,101,32,103,114,97,112,104,32,111,110,108,121,59,32,110,111,32,101,120,116,101,114,110,97,108,32,116,101,120,116,117,114,101,32,100,101,112,101,110,100,101,110,99,105,101,115,32,111,114,32,118,101,114,116,101,120,32,111,117,116,112,117,116,115,46,32,67,117,115,116,111,109,32,99,111,100,101,58,32,110,111,100,101,32,123,34,111,112,34,58,34,101,120,112,114,101,115,115,105,111,110,34,44,34,105,110,112,117,116,115,34,58,91,117,112,32,116,111,32,52,32,110,111,100,101,32,105,100,115,93,44,34,101,120,112,114,34,58,34,46,46,46,34,125,32,119,105,116,104,32,105,110,112,117,116,115,32,97,32,98,32,99,32,100,44,32,112,105,44,32,116,105,109,101,44,32,43,32,45,32,42,32,47,44,32,115,119,105,122,122,108,101,115,32,46,120,47,46,114,103,98,97,44,32,102,117,110,99,116,105,111,110,115,32,115,105,110,32,99,111,115,32,116,97,110,32,97,98,115,32,115,105,103,110,32,102,108,111,111,114,32,99,101,105,108,32,102,114,97,99,116,32,115,113,114,116,32,101,120,112,32,101,120,112,50,32,108,111,103,32,108,111,103,50,32,110,111,114,109,97,108,105,122,101,32,115,97,116,117,114,97,116,101,32,108,101,110,103,116,104,32,100,111,116,32,109,105,110,32,109,97,120,32,115,116,101,112,32,112,111,119,32,109,111,100,32,97,116,97,110,50,32,109,105,120,32,99,108,97,109,112,32,115,109,111,111,116,104,115,116,101,112,32,118,101,99,52,40,41,59,32,99,111,109,112,105,108,101,100,32,102,111,114,32,101,118,101,114,121,32,98,97,99,107,101,110,100,46,32,83,101,101,32,100,111,99,115,47,108,105,118,101,112,97,116,99,104,46,109,100,46,10,0 } };
static const struct { int32_t len; char d[548]; } s_5 = { 547, { 80,82,73,83,77,65,32,99,111,114,114,101,99,116,105,111,110,58,32,75,105,110,100,32,80,114,101,115,101,110,116,97,116,105,111,110,83,101,116,116,105,110,103,115,59,32,116,97,114,103,101,116,32,112,114,105,115,109,97,58,80,85,66,76,73,67,65,84,73,79,78,32,102,114,111,109,32,99,117,114,114,101,110,116,32,112,114,105,109,97,114,121,45,99,97,109,101,114,97,32,101,110,99,111,100,101,100,32,101,102,102,101,99,116,115,46,32,69,120,97,99,116,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,101,102,102,101,99,116,44,118,97,108,117,101,115,125,59,32,118,97,108,117,101,115,32,105,115,32,97,32,110,111,110,101,109,112,116,121,32,112,97,114,116,105,97,108,32,109,97,112,32,111,102,32,97,98,115,111,108,117,116,101,32,99,97,116,97,108,111,103,32,110,117,109,101,114,105,99,47,82,71,66,32,102,105,101,108,100,115,32,102,114,111,109,32,116,104,97,116,32,101,102,102,101,99,116,46,32,69,110,97,98,108,101,47,100,105,115,97,98,108,101,47,97,100,100,47,114,101,109,111,118,101,32,103,111,32,116,104,114,111,117,103,104,32,112,114,105,115,109,97,45,115,116,97,99,107,44,32,110,111,116,32,104,101,114,101,59,32,110,111,32,72,68,82,32,109,111,100,101,44,32,114,101,115,111,117,114,99,101,32,112,97,116,104,115,44,32,104,105,115,116,111,114,121,44,32,115,104,97,100,101,114,32,103,114,97,112,104,32,111,114,32,99,97,109,101,114,97,32,101,100,105,116,115,46,32,90,101,114,111,32,65,79,47,83,83,82,32,105,110,116,101,110,115,105,116,121,32,110,111,116,32,97,99,99,101,112,116,101,100,32,105,110,32,116,104,105,115,32,115,116,97,103,101,46,32,69,120,112,111,115,117,114,101,32,105,115,32,99,111,108,111,114,71,114,97,100,101,32,101,120,112,111,115,117,114,101,32,105,110,32,115,116,111,112,115,44,32,110,111,116,32,97,117,116,111,109,97,116,105,99,32,109,101,116,101,114,105,110,103,46,32,80,114,101,118,105,101,119,32,114,101,113,117,105,114,101,115,32,116,104,97,116,32,116,104,101,32,101,100,105,116,101,100,32,112,97,115,115,32,101,110,99,111,100,101,115,46,10,0 } };
static const struct { int32_t len; char d[698]; } s_6 = { 697, { 80,82,73,83,77,65,32,115,116,97,99,107,58,32,75,105,110,100,32,80,114,101,115,101,110,116,97,116,105,111,110,83,101,116,116,105,110,103,115,44,32,112,114,105,115,109,97,45,115,116,97,99,107,58,80,85,66,76,73,67,65,84,73,79,78,44,32,101,120,97,99,116,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,101,102,102,101,99,116,115,125,46,32,101,102,102,101,99,116,115,32,109,97,112,115,32,97,32,99,97,116,97,108,111,103,32,101,102,102,101,99,116,32,105,100,32,116,111,32,116,114,117,101,32,40,101,110,97,98,108,101,59,32,97,100,100,32,119,105,116,104,32,100,101,102,97,117,108,116,115,32,119,104,101,110,32,97,98,115,101,110,116,41,44,32,102,97,108,115,101,32,40,100,105,115,97,98,108,101,44,32,115,116,97,121,115,32,105,110,32,116,104,101,32,115,116,97,99,107,41,44,32,110,117,108,108,32,40,114,101,109,111,118,101,41,32,111,114,32,97,110,32,111,98,106,101,99,116,32,111,102,32,118,97,108,117,101,115,32,40,97,100,100,32,111,114,32,114,101,112,108,97,99,101,44,32,115,116,114,105,99,116,32,99,97,116,97,108,111,103,32,112,97,114,115,101,41,46,32,79,110,108,121,32,105,100,115,32,102,114,111,109,32,39,80,82,73,83,77,65,32,101,102,102,101,99,116,115,32,116,104,97,116,32,99,97,110,32,98,101,32,97,100,100,101,100,39,32,109,97,121,32,98,101,32,97,100,100,101,100,59,32,116,104,101,32,112,111,115,116,32,103,114,97,112,104,44,32,101,120,116,101,114,110,97,108,32,117,112,115,99,97,108,101,114,32,97,110,100,32,114,97,121,45,116,114,97,99,101,100,32,114,101,102,108,101,99,116,105,111,110,115,32,99,97,110,32,111,110,108,121,32,98,101,32,100,105,115,97,98,108,101,100,47,114,101,109,111,118,101,100,46,32,79,114,100,101,114,32,105,115,32,116,104,101,32,102,105,120,101,100,32,112,104,121,115,105,99,97,108,32,112,105,112,101,108,105,110,101,32,111,114,100,101,114,59,32,102,111,114,32,97,32,99,117,115,116,111,109,32,111,114,100,101,114,32,114,101,112,108,97,99,101,32,116,104,101,32,102,114,97,109,101,32,99,111,109,112,111,115,105,116,111,114,32,116,104,114,111,117,103,104,32,112,114,105,115,109,97,45,103,114,97,112,104,46,32,80,114,101,118,105,101,119,32,118,101,114,105,102,105,101,115,32,97,32,114,101,110,100,101,114,101,100,32,102,114,97,109,101,32,111,102,32,116,104,105,115,32,118,105,101,119,32,119,105,116,104,32,116,104,101,32,110,101,119,32,115,116,97,99,107,59,32,112,101,114,45,101,102,102,101,99,116,32,101,110,99,111,100,101,100,32,116,101,108,108,115,32,119,104,101,116,104,101,114,32,101,97,99,104,32,112,97,115,115,32,97,99,116,117,97,108,108,121,32,114,97,110,46,10,0 } };
static const struct { int32_t len; char d[366]; } s_7 = { 365, { 80,82,73,83,77,65,32,72,68,82,32,111,117,116,112,117,116,58,32,75,105,110,100,32,80,114,101,115,101,110,116,97,116,105,111,110,83,101,116,116,105,110,103,115,44,32,112,114,105,115,109,97,45,111,117,116,112,117,116,58,80,85,66,76,73,67,65,84,73,79,78,44,32,101,120,97,99,116,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,118,97,108,117,101,115,125,46,32,80,97,114,116,105,97,108,32,118,97,108,117,101,115,58,32,116,111,110,101,77,97,112,112,105,110,103,32,98,111,111,108,101,97,110,32,40,101,120,105,115,116,105,110,103,32,65,67,69,83,45,108,105,107,101,32,111,112,101,114,97,116,111,114,41,44,32,109,97,110,117,97,108,69,120,112,111,115,117,114,101,32,98,111,111,108,101,97,110,32,97,110,100,32,109,97,110,117,97,108,69,86,32,91,45,49,50,44,49,50,93,32,115,116,111,112,115,32,111,110,108,121,32,119,104,101,110,32,109,97,110,117,97,108,65,118,97,105,108,97,98,108,101,61,116,114,117,101,46,32,109,97,110,117,97,108,69,86,32,114,101,113,117,105,114,101,115,32,101,102,102,101,99,116,105,118,101,32,109,97,110,117,97,108,32,109,111,100,101,46,32,82,101,113,117,105,114,101,115,32,101,110,99,111,100,101,100,32,72,68,82,32,99,111,109,112,111,115,105,116,101,32,97,110,100,32,101,120,112,111,115,117,114,101,32,112,97,115,115,32,105,102,32,101,100,105,116,101,100,46,10,0 } };
static const struct { int32_t len; char d[674]; } s_8 = { 673, { 80,82,73,83,77,65,32,112,111,115,116,32,103,114,97,112,104,58,32,75,105,110,100,32,80,114,101,115,101,110,116,97,116,105,111,110,83,101,116,116,105,110,103,115,44,32,112,114,105,115,109,97,45,103,114,97,112,104,58,80,85,66,76,73,67,65,84,73,79,78,44,32,101,120,97,99,116,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,115,104,97,100,101,114,71,114,97,112,104,125,32,111,114,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,99,111,109,112,111,115,105,116,111,114,125,44,32,97,116,32,109,111,115,116,32,54,52,32,75,105,66,46,32,115,104,97,100,101,114,71,114,97,112,104,32,114,101,112,108,97,99,101,115,32,116,104,101,32,108,105,115,116,101,100,32,101,110,99,111,100,101,100,32,112,111,115,116,102,120,32,83,104,97,100,101,114,32,71,114,97,112,104,32,101,102,102,101,99,116,32,40,100,111,109,97,105,110,32,112,111,115,116,102,120,44,32,60,61,54,52,32,110,111,100,101,115,44,32,60,61,52,32,97,108,114,101,97,100,121,32,114,101,115,105,100,101,110,116,32,116,101,120,116,117,114,101,115,44,32,99,111,108,111,114,32,111,117,116,112,117,116,41,59,32,99,111,109,112,111,115,105,116,111,114,32,114,101,112,108,97,99,101,115,32,116,104,101,32,108,105,115,116,101,100,32,102,117,108,108,121,32,101,110,99,111,100,101,100,32,102,114,97,109,101,32,99,111,109,112,111,115,105,116,111,114,32,40,101,120,105,115,116,105,110,103,32,99,111,109,112,111,115,105,116,111,114,32,115,99,104,101,109,97,44,32,60,61,49,50,32,112,97,115,115,101,115,44,32,111,110,108,121,32,99,97,109,101,114,97,73,110,112,117,116,115,32,97,108,114,101,97,100,121,32,108,105,115,116,101,100,41,46,32,78,111,32,97,100,100,105,110,103,47,114,101,109,111,118,105,110,103,32,116,104,101,32,99,111,109,112,111,115,105,116,111,114,32,40,101,102,102,101,99,116,115,58,32,112,114,105,115,109,97,45,115,116,97,99,107,41,44,32,110,101,119,32,116,101,120,116,117,114,101,32,112,97,116,104,115,32,111,114,32,99,97,109,101,114,97,32,100,101,112,101,110,100,101,110,99,105,101,115,46,32,67,97,110,100,105,100,97,116,101,32,112,105,112,101,108,105,110,101,115,32,97,114,101,32,98,117,105,108,116,32,98,101,102,111,114,101,32,112,117,98,108,105,115,104,59,32,112,114,101,118,105,101,119,32,118,101,114,105,102,105,101,115,32,116,104,101,32,101,120,97,99,116,32,110,101,119,32,103,114,97,112,104,32,111,114,32,102,117,108,108,32,99,111,109,112,111,115,105,116,111,114,32,112,97,115,115,32,99,111,117,110,116,32,101,110,99,111,100,101,115,46,10,0 } };
static const struct { int32_t len; char d[432]; } s_9 = { 431, { 80,82,73,83,77,65,32,72,68,82,32,102,111,114,109,97,116,58,32,75,105,110,100,32,80,114,101,115,101,110,116,97,116,105,111,110,83,101,116,116,105,110,103,115,44,32,112,114,105,115,109,97,45,104,100,114,58,80,85,66,76,73,67,65,84,73,79,78,44,32,101,120,97,99,116,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,109,111,100,101,125,59,32,109,111,100,101,32,111,110,47,111,102,102,47,97,117,116,111,46,32,79,110,108,121,32,108,105,115,116,101,100,32,99,111,109,112,97,116,105,98,108,101,32,102,105,120,101,100,45,114,101,115,111,108,117,116,105,111,110,32,118,105,101,119,115,44,32,97,108,116,101,114,110,97,116,101,32,99,111,108,111,114,32,112,114,101,102,108,105,103,104,116,32,97,110,100,32,118,101,114,105,102,105,101,100,32,97,99,116,117,97,108,32,102,111,114,109,97,116,47,99,111,109,112,111,115,105,116,101,32,114,101,113,117,105,114,101,100,46,32,72,68,82,45,111,110,108,121,32,101,120,112,111,115,117,114,101,32,105,115,32,111,109,105,116,116,101,100,32,105,110,32,83,68,82,46,32,82,101,115,105,122,101,47,113,117,97,108,105,116,121,32,99,104,97,110,103,101,115,32,111,114,32,102,97,108,108,98,97,99,107,32,100,111,32,110,111,116,32,118,101,114,105,102,121,59,32,101,120,116,101,114,110,97,108,32,72,68,82,32,101,110,118,105,114,111,110,109,101,110,116,32,111,118,101,114,114,105,100,101,44,32,116,101,109,112,111,114,97,108,47,117,112,115,99,97,108,101,47,99,111,109,112,111,115,105,116,111,114,32,97,110,100,32,117,110,115,117,112,112,111,114,116,101,100,32,101,102,102,101,99,116,115,32,101,120,99,108,117,100,101,100,46,10,0 } };
static const struct { int32_t len; char d[990]; } s_10 = { 989, { 83,80,69,67,84,82,65,70,88,32,99,111,114,114,101,99,116,105,111,110,58,32,75,105,110,100,32,69,102,102,101,99,116,59,32,116,97,114,103,101,116,32,101,102,102,101,99,116,58,73,68,32,102,114,111,109,32,97,99,116,105,118,101,32,67,80,85,32,98,105,108,108,98,111,97,114,100,32,108,105,115,116,32,111,114,32,103,112,117,45,101,102,102,101,99,116,58,80,85,66,76,73,67,65,84,73,79,78,32,102,114,111,109,32,100,101,100,105,99,97,116,101,100,32,71,80,85,47,116,119,105,110,32,111,114,32,115,104,97,114,101,100,32,71,80,85,32,115,111,117,114,99,101,32,108,105,115,116,59,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,116,105,110,116,44,115,105,122,101,125,44,32,101,120,97,99,116,32,100,101,99,105,109,97,108,45,115,116,114,105,110,103,32,105,100,101,110,116,105,116,121,44,32,97,98,115,111,108,117,116,101,32,82,71,66,65,32,109,117,108,116,105,112,108,105,101,114,115,32,91,48,44,49,93,32,97,110,100,32,115,105,122,101,32,91,48,46,50,53,44,52,93,46,32,87,104,111,108,101,32,101,108,105,103,105,98,108,101,32,101,102,102,101,99,116,44,32,114,101,110,100,101,114,45,111,110,108,121,44,32,110,111,116,32,101,109,105,115,115,105,111,110,32,111,114,32,115,105,109,117,108,97,116,105,111,110,59,32,115,104,97,114,101,100,32,112,108,97,105,110,32,71,80,85,32,98,105,108,108,98,111,97,114,100,32,115,111,117,114,99,101,115,32,115,117,112,112,111,114,116,101,100,59,32,103,114,97,112,104,32,71,80,85,47,67,80,85,45,111,119,110,101,100,32,112,114,111,99,101,100,117,114,97,108,44,32,101,120,112,97,110,100,101,100,32,97,110,100,32,99,111,109,112,97,116,105,98,108,101,32,99,117,115,116,111,109,45,109,97,116,101,114,105,97,108,32,115,111,117,114,99,101,115,32,97,114,101,32,108,105,115,116,101,100,32,119,105,116,104,32,115,105,122,101,70,105,120,101,100,61,116,114,117,101,32,40,115,105,122,101,32,109,117,115,116,32,101,113,117,97,108,32,49,44,32,101,120,97,99,116,32,112,97,114,116,105,99,108,101,32,99,111,117,110,116,32,117,110,107,110,111,119,110,41,46,32,78,111,32,99,114,121,115,116,97,108,115,44,32,116,114,97,105,108,115,44,32,108,105,103,104,116,115,32,111,114,32,109,101,115,104,101,115,46,32,71,97,115,32,118,111,108,117,109,101,115,32,97,110,100,32,101,108,105,103,105,98,108,101,32,99,111,117,112,108,101,100,32,103,97,115,47,112,97,114,116,105,99,108,101,32,112,97,105,114,115,58,32,116,97,114,103,101,116,32,118,111,108,117,109,101,45,101,102,102,101,99,116,58,80,85,66,76,73,67,65,84,73,79,78,32,102,114,111,109,32,118,111,108,117,109,101,32,108,105,115,116,59,32,115,97,109,101,32,112,97,121,108,111,97,100,44,32,115,105,122,101,32,109,117,115,116,32,101,113,117,97,108,32,49,44,32,111,110,101,32,111,112,116,105,99,97,108,32,116,105,110,116,47,111,112,97,99,105,116,121,32,97,112,112,108,105,101,100,32,116,111,32,98,111,116,104,32,99,111,110,116,114,105,98,117,116,105,111,110,115,32,111,102,32,97,32,99,111,117,112,108,101,100,32,112,97,105,114,59,32,110,111,32,103,114,105,100,44,32,112,97,114,116,105,99,108,101,32,111,114,32,99,111,117,112,108,105,110,103,32,99,104,97,110,103,101,115,46,32,73,110,100,101,112,101,110,100,101,110,116,32,118,111,108,117,109,101,116,114,105,99,32,112,97,114,116,105,99,108,101,32,103,114,97,112,104,115,58,32,118,111,108,117,109,101,45,112,97,114,116,105,99,108,101,45,101,102,102,101,99,116,58,80,85,66,76,73,67,65,84,73,79,78,44,32,115,97,109,101,32,112,97,121,108,111,97,100,44,32,115,105,122,101,61,49,44,32,111,112,116,105,99,97,108,32,116,105,110,116,47,111,112,97,99,105,116,121,32,111,110,108,121,46,32,83,101,101,32,100,111,99,115,47,108,105,118,101,112,97,116,99,104,46,109,100,46,10,0 } };
static const struct { int32_t len; char d[296]; } s_11 = { 295, { 69,109,105,115,115,105,111,110,58,32,75,105,110,100,32,69,102,102,101,99,116,44,32,101,109,105,115,115,105,111,110,45,101,102,102,101,99,116,58,80,85,66,76,73,67,65,84,73,79,78,44,32,101,120,97,99,116,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,98,117,114,115,116,115,80,101,114,83,101,99,111,110,100,44,112,97,114,116,105,99,108,101,76,105,102,101,116,105,109,101,44,112,97,114,116,105,99,108,101,83,112,101,101,100,125,46,32,65,98,115,111,108,117,116,101,32,114,97,116,101,32,91,48,44,49,50,48,93,44,32,108,105,102,101,116,105,109,101,32,91,46,48,49,44,54,48,93,32,115,101,99,111,110,100,115,44,32,115,112,101,101,100,32,91,48,44,53,48,48,93,46,32,70,117,116,117,114,101,32,98,105,114,116,104,115,32,111,110,108,121,59,32,117,110,99,104,97,110,103,101,100,32,112,97,117,115,101,100,32,105,109,97,103,101,44,32,110,111,32,103,114,97,112,104,47,86,77,32,114,101,112,108,97,99,101,109,101,110,116,32,111,114,32,101,120,105,115,116,105,110,103,32,112,97,114,116,105,99,108,101,32,99,104,97,110,103,101,46,10,0 } };
static const struct { int32_t len; char d[368]; } s_12 = { 367, { 83,99,104,101,100,117,108,101,114,32,115,112,97,119,110,58,32,75,105,110,100,32,69,102,102,101,99,116,44,32,115,112,97,119,110,45,101,102,102,101,99,116,58,80,85,66,76,73,67,65,84,73,79,78,44,32,101,120,97,99,116,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,112,97,114,116,105,99,108,101,115,80,101,114,83,101,99,111,110,100,44,112,97,114,116,105,99,108,101,115,80,101,114,77,101,116,101,114,44,112,97,114,116,105,99,108,101,76,105,102,101,116,105,109,101,44,112,97,114,116,105,99,108,101,83,112,101,101,100,44,115,112,114,101,97,100,125,46,32,66,111,116,104,32,114,97,116,101,115,32,91,48,44,49,48,48,48,48,48,93,32,112,97,114,116,105,99,108,101,115,32,40,110,111,116,32,98,117,114,115,116,115,41,44,32,108,105,102,101,116,105,109,101,32,40,48,44,51,54,48,48,93,32,115,101,99,111,110,100,115,44,32,115,112,101,101,100,32,91,48,44,49,48,48,48,48,93,44,32,115,112,114,101,97,100,32,91,48,44,49,93,46,32,70,117,116,117,114,101,32,98,105,114,116,104,115,32,111,110,108,121,44,32,115,97,109,101,32,112,97,117,115,101,100,45,102,114,97,109,101,32,114,117,108,101,46,32,83,116,97,114,116,117,112,32,98,117,114,115,116,44,32,115,101,101,100,44,32,99,97,112,115,32,97,110,100,32,99,117,114,114,101,110,116,32,112,111,115,101,32,117,110,99,104,97,110,103,101,100,46,10,0 } };
static const struct { int32_t len; char d[818]; } s_13 = { 817, { 80,114,111,103,114,97,109,32,109,105,103,114,97,116,105,111,110,58,32,75,105,110,100,32,69,102,102,101,99,116,44,32,112,114,111,103,114,97,109,45,101,102,102,101,99,116,58,80,85,66,76,73,67,65,84,73,79,78,44,32,101,120,97,99,116,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,112,114,111,103,114,97,109,125,46,32,80,114,111,103,114,97,109,32,105,115,32,98,111,117,110,100,101,100,32,118,97,108,105,100,97,116,101,100,32,112,97,114,116,105,99,108,101,80,114,111,103,114,97,109,32,118,49,32,83,112,97,119,110,47,85,112,100,97,116,101,32,111,110,108,121,59,32,99,97,110,110,111,116,32,105,110,116,114,111,100,117,99,101,32,112,97,114,97,109,101,116,101,114,32,108,97,110,101,115,46,32,85,112,32,116,111,32,102,111,117,114,32,114,101,116,97,105,110,101,100,32,112,114,105,118,97,116,101,32,103,101,110,101,114,97,116,105,111,110,115,32,112,101,114,32,101,108,105,103,105,98,108,101,32,67,80,85,47,71,80,85,45,111,119,110,101,100,32,115,111,117,114,99,101,44,32,110,111,32,114,97,119,32,115,104,97,100,101,114,32,111,114,32,103,114,97,112,104,32,114,101,115,111,117,114,99,101,32,112,97,116,104,115,46,32,80,97,114,116,105,99,108,101,80,114,111,103,114,97,109,32,101,120,112,114,101,115,115,105,111,110,115,32,115,117,112,112,111,114,116,32,98,111,117,110,100,101,100,32,123,99,117,114,118,101,58,91,91,116,44,118,97,108,117,101,93,44,46,46,46,93,44,116,58,101,120,112,114,101,115,115,105,111,110,125,32,119,105,116,104,32,50,46,46,56,32,111,114,100,101,114,101,100,32,110,111,114,109,97,108,105,122,101,100,32,107,101,121,115,59,32,100,101,102,97,117,108,116,32,105,110,112,117,116,32,97,103,101,78,111,114,109,97,108,105,122,101,100,46,32,67,117,114,118,101,115,32,99,97,110,32,100,114,105,118,101,32,115,105,122,101,44,32,118,101,108,111,99,105,116,121,32,99,111,109,112,111,110,101,110,116,115,32,97,110,100,32,116,105,110,116,44,32,119,105,116,104,105,110,32,71,80,85,32,86,77,32,98,117,100,103,101,116,115,46,32,78,101,119,32,98,105,114,116,104,115,32,111,110,108,121,59,32,111,108,100,32,112,97,114,116,105,99,108,101,115,32,114,101,116,97,105,110,32,111,108,100,32,86,77,46,32,79,110,101,32,115,111,117,114,99,101,32,97,112,112,101,97,114,97,110,99,101,32,97,112,112,108,105,101,115,32,116,111,32,97,108,108,32,114,101,116,97,105,110,101,100,32,103,101,110,101,114,97,116,105,111,110,115,59,32,101,97,99,104,32,109,117,115,116,32,100,114,97,119,32,111,114,32,104,97,118,101,32,97,32,112,117,98,108,105,115,104,101,100,32,101,109,112,116,121,32,115,116,114,101,97,109,32,98,101,102,111,114,101,32,111,112,116,105,99,97,108,32,112,114,101,118,105,101,119,32,118,101,114,105,102,105,99,97,116,105,111,110,46,32,80,97,117,115,101,100,32,112,114,111,103,114,97,109,45,101,100,105,116,32,105,109,97,103,101,32,117,110,99,104,97,110,103,101,100,59,32,114,111,108,108,98,97,99,107,32,98,101,102,111,114,101,32,116,104,101,32,110,101,120,116,32,110,111,114,109,97,108,32,112,114,101,115,101,110,116,97,116,105,111,110,32,102,114,97,109,101,46,10,0 } };
static const struct { int32_t len; char d[611]; } s_14 = { 610, { 71,114,97,112,104,32,109,105,103,114,97,116,105,111,110,58,32,75,105,110,100,32,69,102,102,101,99,116,44,32,103,114,97,112,104,45,101,102,102,101,99,116,58,80,85,66,76,73,67,65,84,73,79,78,44,32,101,120,97,99,116,32,74,83,79,78,32,123,112,117,98,108,105,99,97,116,105,111,110,44,118,101,114,115,105,111,110,44,103,114,97,112,104,44,111,118,101,114,114,105,100,101,115,125,46,32,70,117,108,108,32,118,49,47,118,50,32,103,114,97,112,104,44,32,109,97,120,32,49,54,32,75,105,66,32,112,108,117,115,32,52,32,75,105,66,32,111,118,101,114,114,105,100,101,115,59,32,71,80,85,45,99,111,109,112,97,116,105,98,108,101,32,115,105,110,103,108,101,32,101,109,105,116,116,101,114,32,111,110,108,121,59,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,108,101,103,97,99,121,32,115,105,122,101,79,118,101,114,76,105,102,101,47,99,111,108,111,114,47,100,114,97,103,32,99,117,114,118,101,115,32,115,117,112,112,111,114,116,101,100,32,119,105,116,104,111,117,116,32,99,111,108,108,105,115,105,111,110,32,111,114,32,114,97,110,100,111,109,32,114,97,110,103,101,115,46,32,69,120,105,115,116,105,110,103,32,110,97,109,101,115,47,115,108,111,116,115,32,114,101,116,97,105,110,101,100,44,32,98,111,117,110,100,115,32,109,97,121,32,119,105,100,101,110,44,32,110,101,119,32,100,101,99,108,97,114,101,100,32,108,97,110,101,115,32,103,101,116,32,100,101,102,97,117,108,116,115,59,32,68,97,116,97,32,73,110,116,101,114,102,97,99,101,115,32,117,110,99,104,97,110,103,101,100,46,32,78,111,32,101,120,116,101,114,110,97,108,32,114,101,115,111,117,114,99,101,115,44,32,99,111,108,108,105,115,105,111,110,44,32,118,111,108,117,109,101,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,71,80,85,32,109,111,100,117,108,101,115,46,32,73,102,32,103,114,97,112,104,73,115,66,97,115,101,61,116,114,117,101,32,116,104,101,32,108,105,115,116,101,100,32,103,114,97,112,104,32,105,115,32,97,117,116,104,111,114,105,110,103,32,114,101,102,101,114,101,110,99,101,59,32,99,117,114,114,101,110,116,80,114,111,103,114,97,109,32,105,115,32,97,117,116,104,111,114,105,116,97,116,105,118,101,46,32,78,101,119,32,98,105,114,116,104,115,32,111,110,108,121,59,32,114,111,108,108,98,97,99,107,32,98,101,102,111,114,101,32,110,111,114,109,97,108,32,102,114,97,109,101,46,10,0 } };
static const struct { int32_t len; char d[636]; } s_15 = { 635, { 78,101,119,32,116,121,112,101,115,32,102,114,111,109,32,115,99,114,97,116,99,104,58,32,75,105,110,100,32,76,111,103,105,99,44,32,116,97,114,103,101,116,32,116,121,112,101,115,44,32,101,120,97,99,116,32,74,83,79,78,32,123,34,97,100,100,34,58,123,34,60,110,101,119,32,105,100,62,34,58,123,60,114,117,108,101,115,32,116,121,112,101,32,98,108,111,99,107,32,119,105,116,104,32,105,116,115,32,118,105,101,119,32,98,108,111,99,107,58,32,115,104,97,112,101,32,111,114,32,109,111,100,101,108,44,32,115,99,97,108,101,44,32,109,97,116,101,114,105,97,108,115,46,46,46,62,125,125,44,34,115,112,97,119,110,34,58,91,123,34,116,121,112,101,34,44,34,111,119,110,101,114,34,44,34,120,34,44,34,122,34,125,93,125,32,40,115,112,97,119,110,32,111,112,116,105,111,110,97,108,44,32,60,61,49,54,32,116,121,112,101,115,44,32,60,61,54,52,32,115,112,97,119,110,115,44,32,60,61,50,53,54,32,75,105,66,41,46,32,78,101,119,32,105,100,115,32,111,110,108,121,44,32,97,112,112,101,110,100,101,100,32,97,102,116,101,114,32,116,104,101,32,108,105,115,116,101,100,32,111,110,101,115,59,32,101,120,105,115,116,105,110,103,32,116,121,112,101,115,32,97,114,101,32,101,100,105,116,101,100,32,119,105,116,104,32,108,111,111,107,58,47,109,111,100,101,108,58,47,114,117,108,101,115,46,32,84,104,101,32,109,97,116,99,104,32,114,101,111,112,101,110,115,32,97,116,32,116,104,101,32,115,97,109,101,32,112,97,117,115,101,100,32,116,105,99,107,32,119,105,116,104,32,116,104,101,32,101,120,116,101,110,100,101,100,32,114,117,108,101,115,32,40,115,116,97,116,101,32,104,97,115,104,32,99,104,101,99,107,101,100,41,44,32,116,104,101,110,32,116,104,101,32,115,112,97,119,110,115,32,97,114,101,32,114,101,99,111,114,100,101,100,32,97,115,32,111,98,106,101,99,116,32,101,100,105,116,115,59,32,114,111,108,108,98,97,99,107,32,114,101,111,112,101,110,115,32,116,104,101,32,112,114,101,118,105,111,117,115,32,114,117,108,101,115,46,32,65,32,110,101,119,32,116,121,112,101,39,115,32,109,111,100,101,108,32,99,97,110,32,98,101,32,117,112,108,111,97,100,101,100,32,102,105,114,115,116,32,119,105,116,104,32,75,105,110,100,32,77,111,100,101,108,32,111,114,32,114,101,102,101,114,101,110,99,101,32,97,32,112,114,111,106,101,99,116,32,102,105,108,101,46,32,83,101,101,32,100,111,99,115,47,108,105,118,101,112,97,116,99,104,46,109,100,32,83,116,97,103,101,32,52,54,46,10,0 } };
static const struct { int32_t len; char d[690]; } s_16 = { 689, { 69,110,116,105,116,121,32,101,102,102,101,99,116,115,58,32,75,105,110,100,32,69,102,102,101,99,116,44,32,116,97,114,103,101,116,32,102,120,45,101,110,116,105,116,105,101,115,44,32,101,120,97,99,116,32,74,83,79,78,32,123,118,101,114,115,105,111,110,44,115,112,101,99,116,114,97,70,120,125,58,32,118,101,114,115,105,111,110,32,61,32,116,104,101,32,108,105,115,116,101,100,32,108,97,121,101,114,32,118,101,114,115,105,111,110,32,40,100,101,99,105,109,97,108,32,115,116,114,105,110,103,41,44,32,115,112,101,99,116,114,97,70,120,32,61,32,97,32,100,111,99,115,47,115,112,101,99,116,114,97,102,120,45,101,110,116,105,116,121,45,101,102,102,101,99,116,115,46,109,100,32,98,108,111,99,107,32,123,101,110,116,105,116,105,101,115,58,123,83,69,76,69,67,84,79,82,58,123,97,116,116,97,99,104,58,91,46,46,46,93,44,111,110,58,123,46,46,46,125,125,125,125,32,111,114,32,110,117,108,108,32,116,111,32,99,108,101,97,114,46,32,84,104,101,32,108,97,121,101,114,32,105,115,32,114,101,97,100,32,97,102,116,101,114,32,114,117,108,101,115,32,97,110,100,32,109,97,112,58,32,97,32,115,101,108,101,99,116,111,114,39,115,32,97,116,116,97,99,104,32,108,105,115,116,32,114,101,112,108,97,99,101,115,32,116,104,101,32,105,110,104,101,114,105,116,101,100,32,111,110,101,32,40,97,116,116,97,99,104,58,91,93,32,114,101,109,111,118,101,115,41,44,32,111,110,32,99,117,101,115,32,114,101,112,108,97,99,101,32,111,114,32,115,119,105,116,99,104,32,111,102,102,32,40,110,117,108,108,41,46,32,83,101,108,101,99,116,111,114,115,58,32,42,44,32,117,110,105,116,44,32,115,116,114,117,99,116,117,114,101,44,32,112,114,111,106,101,99,116,105,108,101,44,32,116,121,112,101,58,73,68,44,32,112,108,97,121,101,114,58,78,44,32,119,101,97,112,111,110,58,73,68,44,32,97,98,105,108,105,116,121,58,73,68,46,32,69,102,102,101,99,116,32,110,97,109,101,115,32,109,117,115,116,32,114,101,115,111,108,118,101,32,116,111,32,102,120,47,103,112,117,47,78,65,77,69,46,103,112,117,46,106,115,111,110,32,111,114,32,102,120,47,78,65,77,69,46,106,115,111,110,32,40,117,112,108,111,97,100,32,110,101,119,32,102,105,108,101,115,32,102,105,114,115,116,32,119,105,116,104,32,75,105,110,100,32,65,115,115,101,116,41,46,32,80,114,101,115,101,110,116,97,116,105,111,110,32,111,110,108,121,59,32,97,116,116,97,99,104,109,101,110,116,115,32,114,101,115,116,97,114,116,32,113,117,105,101,116,108,121,32,40,110,111,32,115,112,97,119,110,101,100,32,99,117,101,115,41,59,32,112,97,114,116,105,99,108,101,115,32,109,111,118,101,32,97,102,116,101,114,32,82,101,115,117,109,101,46,10,0 } };
static const struct { int32_t len; char d[790]; } s_17 = { 789, { 71,97,109,101,32,108,111,103,105,99,32,99,111,114,114,101,99,116,105,111,110,58,32,75,105,110,100,32,76,111,103,105,99,46,32,84,97,114,103,101,116,115,58,32,114,117,108,101,115,32,40,114,117,108,101,115,32,116,117,110,105,110,103,32,74,83,79,78,41,44,32,110,97,116,105,118,101,58,73,68,32,40,109,111,100,117,108,101,32,99,111,110,102,105,103,32,74,83,79,78,41,44,32,108,117,97,58,73,68,32,40,116,104,101,32,109,111,100,117,108,101,39,115,32,76,117,97,32,116,119,105,110,58,32,112,97,121,108,111,97,100,32,61,32,116,104,101,32,119,104,111,108,101,32,110,97,116,105,118,101,47,91,77,79,68,85,76,69,47,93,73,68,46,116,119,105,110,46,108,117,97,32,115,111,117,114,99,101,44,32,100,101,116,101,114,109,105,110,105,115,116,105,99,32,115,105,109,117,108,97,116,105,111,110,32,76,117,97,44,32,111,114,32,115,116,97,116,105,99,32,102,111,114,32,116,104,101,32,67,43,43,32,104,111,111,107,115,32,97,103,97,105,110,41,44,32,99,111,100,101,58,73,68,32,40,100,101,115,107,116,111,112,32,68,101,98,117,103,32,104,111,116,32,114,101,108,111,97,100,32,111,110,108,121,41,46,32,65,32,108,117,97,58,73,68,32,101,100,105,116,32,105,115,32,116,104,101,32,112,114,101,118,105,101,119,32,102,111,114,109,32,97,110,100,32,111,119,101,115,32,97,32,67,43,43,32,112,111,114,116,32,111,110,99,101,32,97,99,99,101,112,116,101,100,58,32,109,97,107,101,32,116,104,101,32,115,97,109,101,32,99,104,97,110,103,101,32,105,110,32,116,104,101,32,109,111,100,117,108,101,39,115,32,67,43,43,44,32,114,101,99,111,114,100,32,111,110,101,32,112,114,111,106,101,99,116,32,112,97,116,99,104,32,119,105,116,104,32,116,104,97,116,32,67,43,43,32,97,110,100,32,110,97,116,105,118,101,47,91,77,79,68,85,76,69,47,93,73,68,46,116,119,105,110,46,108,117,97,32,104,111,108,100,105,110,103,32,101,120,97,99,116,108,121,32,116,104,101,32,97,99,99,101,112,116,101,100,32,98,121,116,101,115,44,32,98,117,105,108,100,44,32,97,110,100,32,109,97,114,107,32,105,116,32,99,97,114,114,105,101,100,95,111,118,101,114,32,119,105,116,104,32,116,104,101,32,112,97,115,115,105,110,103,32,110,101,109,105,95,104,101,97,100,108,101,115,115,32,45,45,108,117,97,45,116,119,105,110,45,112,97,114,105,116,121,32,114,101,112,111,114,116,32,111,102,32,116,104,97,116,32,98,117,105,108,100,32,40,99,97,114,114,121,95,111,118,101,114,46,112,121,32,45,45,112,97,114,105,116,121,45,99,109,100,59,32,83,116,97,103,101,32,52,53,41,46,32,79,110,32,98,117,105,108,100,115,32,116,104,97,116,32,99,97,110,110,111,116,32,108,111,97,100,32,99,111,100,101,32,111,102,102,101,114,32,111,112,116,105,111,110,115,32,112,114,101,118,105,101,119,44,114,101,108,97,117,110,99,104,46,32,69,102,102,101,99,116,115,32,111,102,32,108,111,103,105,99,32,115,104,111,119,32,97,102,116,101,114,32,82,101,115,117,109,101,46,32,83,101,101,32,100,111,99,115,47,108,105,118,101,112,97,116,99,104,46,109,100,32,83,116,97,103,101,32,51,57,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_18 = tn_arr_new(17, 8, 54676946949);
#else
tn_arr * t_18 = tn_arr_new(17, 4, 54676946949);
#endif
((tn_str * *)t_18->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_18->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_18->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_18->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_18->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_18->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_18->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_18->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_18->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_18->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_18->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_18->p)[11] = ((tn_str *)&s_12);
((tn_str * *)t_18->p)[12] = ((tn_str *)&s_13);
((tn_str * *)t_18->p)[13] = ((tn_str *)&s_14);
((tn_str * *)t_18->p)[14] = ((tn_str *)&s_15);
((tn_str * *)t_18->p)[15] = ((tn_str *)&s_16);
((tn_str * *)t_18->p)[16] = ((tn_str *)&s_17);
return t_18;
}
static tn_arr * f__things_markup_guide(void) {
static const struct { int32_t len; char d[584]; } s_1 = { 583, { 76,111,111,107,32,99,111,114,114,101,99,116,105,111,110,58,32,75,105,110,100,32,77,97,116,101,114,105,97,108,44,32,116,97,114,103,101,116,32,108,111,111,107,58,84,89,80,69,95,73,68,59,32,112,97,121,108,111,97,100,32,123,34,115,101,116,34,58,123,75,69,89,58,86,65,76,85,69,125,44,34,114,101,109,111,118,101,34,58,91,75,69,89,93,125,32,111,118,101,114,32,116,104,101,32,116,121,112,101,32,118,105,101,119,32,97,117,116,104,111,114,105,110,103,32,107,101,121,115,32,115,104,97,112,101,32,40,98,117,105,108,116,45,105,110,32,112,114,111,99,101,100,117,114,97,108,32,115,104,97,112,101,41,44,32,115,99,97,108,101,44,32,99,111,108,111,114,44,32,109,97,116,101,114,105,97,108,115,32,40,123,34,42,34,58,78,65,77,69,125,32,111,114,32,123,83,76,79,84,58,78,65,77,69,124,123,46,46,46,125,125,32,119,105,116,104,32,78,65,77,69,32,102,114,111,109,32,109,97,116,101,114,105,97,108,115,46,106,115,111,110,41,44,32,97,115,115,105,103,110,32,40,110,111,100,101,32,103,108,111,98,32,45,62,32,109,97,116,101,114,105,97,108,41,44,32,118,97,114,105,97,110,116,44,32,116,101,97,109,44,32,111,102,102,115,101,116,44,32,121,97,119,44,32,104,101,105,103,104,116,44,32,102,111,114,119,97,114,100,44,32,102,105,116,44,32,99,101,110,116,101,114,46,32,87,104,111,108,101,32,116,121,112,101,44,32,114,101,108,111,97,100,101,100,32,116,104,114,111,117,103,104,32,116,104,101,32,97,112,112,101,97,114,97,110,99,101,32,104,111,116,45,114,101,108,111,97,100,59,32,97,32,102,97,105,108,101,100,32,115,116,97,103,101,32,107,101,101,112,115,32,116,104,101,32,111,108,100,32,108,111,111,107,46,32,79,110,101,32,111,98,106,101,99,116,32,111,110,108,121,58,32,116,97,114,103,101,116,32,101,110,116,105,116,121,45,108,111,111,107,58,73,78,68,69,88,58,71,69,78,44,32,112,97,121,108,111,97,100,32,123,116,121,112,101,44,118,97,114,105,97,110,116,44,115,99,97,108,101,44,109,97,116,101,114,105,97,108,115,58,123,83,76,79,84,124,34,42,34,58,78,65,77,69,124,110,117,108,108,125,125,32,40,78,65,77,69,32,102,114,111,109,32,109,97,116,101,114,105,97,108,115,46,106,115,111,110,59,32,110,117,108,108,32,99,108,101,97,114,115,41,46,10,0 } };
static const struct { int32_t len; char d[701]; } s_2 = { 700, { 79,98,106,101,99,116,32,99,111,114,114,101,99,116,105,111,110,58,32,75,105,110,100,32,79,98,106,101,99,116,44,32,116,97,114,103,101,116,32,101,110,116,105,116,121,58,73,78,68,69,88,58,71,69,78,32,40,111,114,32,119,111,114,108,100,32,102,111,114,32,115,112,97,119,110,41,59,32,112,97,121,108,111,97,100,32,123,34,111,112,115,34,58,91,46,46,46,93,125,44,32,97,116,32,109,111,115,116,32,49,54,32,111,112,115,44,32,97,108,108,32,111,114,32,110,111,116,104,105,110,103,58,32,115,101,116,32,123,99,111,109,112,111,110,101,110,116,44,102,105,101,108,100,44,118,97,108,117,101,125,32,102,111,114,32,108,105,115,116,101,100,32,102,105,101,108,100,115,32,40,85,110,105,116,46,116,121,112,101,44,32,79,119,110,101,114,46,112,108,97,121,101,114,44,32,84,114,97,110,115,102,111,114,109,46,112,111,115,44,32,85,110,105,116,46,104,112,44,32,46,46,46,41,44,32,114,101,109,111,118,101,32,40,101,110,116,105,116,121,41,44,32,115,112,97,119,110,32,123,116,121,112,101,44,111,119,110,101,114,44,112,111,105,110,116,125,32,111,110,32,119,111,114,108,100,59,32,97,110,121,32,114,101,103,105,115,116,101,114,101,100,32,112,101,114,115,105,115,116,101,110,116,32,69,67,83,32,99,111,109,112,111,110,101,110,116,58,32,97,100,100,45,99,111,109,112,111,110,101,110,116,32,123,99,111,109,112,111,110,101,110,116,91,44,118,97,108,117,101,124,104,101,120,93,125,44,32,115,101,116,45,99,111,109,112,111,110,101,110,116,32,123,99,111,109,112,111,110,101,110,116,44,32,115,108,111,116,115,32,123,73,78,68,69,88,58,73,78,84,125,32,124,32,118,97,108,117,101,32,91,73,78,84,46,46,46,93,32,124,32,104,101,120,125,44,32,114,101,109,111,118,101,45,99,111,109,112,111,110,101,110,116,32,123,99,111,109,112,111,110,101,110,116,125,46,32,83,108,111,116,115,32,97,114,101,32,116,104,101,32,99,111,109,112,111,110,101,110,116,39,115,32,105,111,40,65,114,99,104,105,118,101,41,32,112,114,105,109,105,116,105,118,101,115,32,105,110,32,111,114,100,101,114,32,40,70,105,120,101,100,32,61,32,114,97,119,32,105,110,116,101,103,101,114,44,32,56,45,98,121,116,101,32,115,108,111,116,115,32,115,105,103,110,101,100,41,59,32,107,101,101,112,32,116,104,101,32,115,108,111,116,32,115,104,97,112,101,44,32,117,115,101,32,104,101,120,32,116,111,32,99,104,97,110,103,101,32,99,111,110,116,97,105,110,101,114,32,108,101,110,103,116,104,115,46,32,86,97,108,117,101,115,32,109,117,115,116,32,114,101,45,101,110,99,111,100,101,32,105,100,101,110,116,105,99,97,108,108,121,32,97,110,100,32,112,97,115,115,32,116,104,101,32,112,101,114,115,105,115,116,101,110,116,32,69,67,83,32,118,97,108,105,100,97,116,111,114,115,46,10,0 } };
static const struct { int32_t len; char d[380]; } s_3 = { 379, { 85,73,32,99,111,114,114,101,99,116,105,111,110,58,32,75,105,110,100,32,85,105,44,32,116,97,114,103,101,116,32,117,105,58,78,65,77,69,32,40,39,58,39,32,115,101,112,97,114,97,116,101,115,32,102,111,108,100,101,114,115,58,32,117,105,58,104,117,100,46,114,109,108,44,32,117,105,58,115,99,114,101,101,110,115,58,115,104,111,112,46,114,109,108,44,32,117,105,58,104,117,100,58,115,99,111,114,101,46,114,109,108,41,59,32,112,97,121,108,111,97,100,32,61,32,116,104,101,32,119,104,111,108,101,32,110,101,119,32,85,84,70,45,56,32,116,101,120,116,32,111,102,32,116,104,97,116,32,82,77,76,44,32,82,67,83,83,32,111,114,32,100,111,99,117,109,101,110,116,45,108,111,97,100,101,100,32,76,117,97,32,102,105,108,101,44,32,97,116,32,109,111,115,116,32,50,53,54,32,75,105,66,32,40,110,111,116,32,117,105,47,109,97,105,110,46,108,117,97,41,46,32,68,111,99,117,109,101,110,116,115,32,114,101,108,111,97,100,32,105,110,32,112,108,97,99,101,59,32,114,111,108,108,98,97,99,107,32,114,101,115,116,111,114,101,115,32,116,104,101,32,112,114,101,118,105,111,117,115,32,116,101,120,116,46,32,82,117,110,110,105,110,103,32,105,110,115,116,97,110,99,101,32,111,110,108,121,58,32,114,101,99,111,114,100,32,116,104,101,32,102,105,108,101,32,99,104,97,110,103,101,32,119,105,116,104,32,108,105,118,101,112,97,116,99,104,95,114,101,99,111,114,100,95,112,114,111,106,101,99,116,95,112,97,116,99,104,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(3, 8, 54676946970);
#else
tn_arr * t_4 = tn_arr_new(3, 4, 54676946970);
#endif
((tn_str * *)t_4->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_4->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_4->p)[2] = ((tn_str *)&s_3);
return t_4;
}
static tn_str * f_looks_markup_guide(void) {
tn_arr * t_1 = f__looks_markup_guide();
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = tn_join(t_1, ((tn_str *)&s_2));
return t_3;
}
static tn_str * f_things_markup_guide(void) {
tn_arr * t_1 = f__things_markup_guide();
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = tn_join(t_1, ((tn_str *)&s_2));
return t_3;
}
static inline int64_t f_colour_markup_paint(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
int64_t t_1 = (((int64_t)((int64_t)v0)) | ((int64_t)((uint64_t)((int64_t)((int64_t)v1)) << (8 & 63)))) | ((int64_t)((uint64_t)((int64_t)((int64_t)v2)) << (16 & 63)));
return (t_1 | ((int64_t)((uint64_t)((int64_t)((int64_t)v3)) << (24 & 63))));
}
static inline void f__put_markup_paint(S_markup_paint_Pen * v0, int32_t v1, int64_t v2, float v3, float v4, float v5, float v6, float v7, float v8, float v9, float v10, float v11, float v12, int32_t v13) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
if (__builtin_expect((uint32_t)v2 != v2, 0)) tn_panic(17, 18824036383, v2, 5);
S_markup_paint_PaintPiece t_2 = (S_markup_paint_PaintPiece){ .f0 = v1, .f1 = v2, .f2 = v3, .f3 = v4, .f4 = v5, .f5 = v6, .f6 = v7, .f7 = v8, .f8 = v9, .f9 = v10, .f10 = v11, .f11 = v12, .f12 = v13 };
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, sizeof(S_markup_paint_PaintPiece), ks);
((S_markup_paint_PaintPiece *)t_1->p)[t_1->len++] = t_2;
}
static void f__line_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__put_markup_paint(v0, 0, v1, v2, v3, v4, v5, (0.0f), (0.0f), (0.0f), (0.0f), v6, (0.0f), 0);
}
static void f__box_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, float v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__put_markup_paint(v0, 1, v1, v2, v3, v4, v5, (0.0f), (0.0f), (0.0f), (0.0f), v6, v7, 0);
}
static void f__three_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, float v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__put_markup_paint(v0, 3, v1, v2, v3, v4, v5, v6, v7, (0.0f), (0.0f), (0.0f), (0.0f), 0);
}
static void f__round_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, int32_t v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__put_markup_paint(v0, 4, v1, v2, v3, v4, v5, (0.0f), (0.0f), (0.0f), (0.0f), v6, (0.0f), v7);
}
static tn_arr * f_mark_markup_paint(int32_t v0, tn_arr * v1, float v2, float v3, float v4, float v5, float v6, int32_t v7) {
S_markup_paint_Pen * v8;
int32_t v9;
float v10;
float v11;
float v12;
float v13;
float v14;
float v15;
float v16;
int64_t v17;
int32_t v18;
int64_t v19;
float v20;
int32_t v21;
float v22;
float v23;
float v24;
float v25;
uint8_t v26;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_markup_paint_PaintPiece), 18824036392);
S_markup_paint_Pen * t_2 = tn_alloc(sizeof(S_markup_paint_Pen));
t_2->f0 = t_1;
v8 = t_2;
int32_t t_3 = v1->len;
v9 = (t_3 / 2);
if ((v9 == 0)) {
tn_arr * t_4 = v8->f0;
return t_4;
}
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 18824036395, t_5, v1->len);
float t_6 = ((float *)v1->p)[t_5];
v10 = (v2 + (t_6 * v4));
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 18824036396, t_7, v1->len);
float t_8 = ((float *)v1->p)[t_7];
v11 = (v3 + (t_8 * v5));
int64_t t_9 = (((int64_t)v9 * (int64_t)2) - (int64_t)2);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 18824036397, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
v12 = (v2 + (t_10 * v4));
int64_t t_11 = (((int64_t)v9 * (int64_t)2) - (int64_t)1);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 18824036398, t_11, v1->len);
float t_12 = ((float *)v1->p)[t_11];
v13 = (v3 + (t_12 * v5));
v14 = (v6 * (0.17f));
float t_13 = tn_min_f32(v10, v12);
v15 = t_13;
float t_14 = tn_min_f32(v11, v13);
v16 = t_14;
int64_t t_15 = f_colour_markup_paint(254, 111, 3, 26);
v17 = t_15;
tn_side sv0; tn_side_enter(&sv0);
char *m_16 = tn_mark();
int64_t dr_17 = tn_del_in();
{
for (v18 = 0; v18 < 2; v18++) { tn_release(m_16); tn_del_round(dr_17);
int64_t t_18;
uint8_t t_19 = (v18 == 1);
switch (t_19) {
case INT64_C(1):
{
t_18 = INT64_C(4278415358);
break;
}
default: {
int64_t t_20 = f_colour_markup_paint(254, 111, 3, 70);
t_18 = t_20;
break;
}
}
v19 = t_18;
float t_21;
uint8_t t_22 = (v18 == 1);
switch (t_22) {
case INT64_C(1):
{
t_21 = v14;
break;
}
default: {
t_21 = (v14 * (3.2f));
break;
}
}
v20 = t_21;
if ((v0 == 0)) {
int32_t t_23 = v9;
tn_side sv1; tn_side_enter(&sv1);
char *m_24 = tn_mark();
int64_t dr_25 = tn_del_in();
{
for (v21 = 1; v21 < t_23; v21++) { tn_release(m_24); tn_del_round(dr_25);
int64_t t_26 = (((int64_t)v21 * (int64_t)2) - (int64_t)2);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 18824036407, t_26, v1->len);
float t_27 = ((float *)v1->p)[t_26];
int64_t t_28 = (((int64_t)v21 * (int64_t)2) - (int64_t)1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 18824036407, t_28, v1->len);
float t_29 = ((float *)v1->p)[t_28];
int64_t t_30 = ((int64_t)v21 * (int64_t)2);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 18824036407, t_30, v1->len);
float t_31 = ((float *)v1->p)[t_30];
int64_t t_32 = (((int64_t)v21 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v1->len, 0)) tn_panic(1, 18824036407, t_32, v1->len);
float t_33 = ((float *)v1->p)[t_32];
tn_ks = &sv0; tn_ksd = 0;
f__line_markup_paint(v8, v19, (v2 + (t_27 * v4)), (v3 + (t_29 * v5)), (v2 + (t_31 * v4)), (v3 + (t_33 * v5)), v20);
}
tn_release(m_24); tn_del_round(dr_25);
}
tn_side_exit(&sv1); tn_del_out(dr_25);
} else {
if ((v0 == 1)) {
if ((v18 == 0)) {
float t_34 = tn_max_f32(v10, v12);
float t_35 = tn_max_f32(v11, v13);
tn_ks = &sv0; tn_ksd = 0;
f__box_markup_paint(v8, v17, v15, v16, t_34, t_35, (0.0f), (v14 * (2.5f)));
}
float t_36 = tn_max_f32(v10, v12);
float t_37 = tn_max_f32(v11, v13);
tn_ks = &sv0; tn_ksd = 0;
f__box_markup_paint(v8, v19, v15, v16, t_36, t_37, v20, (v14 * (2.5f)));
} else {
if ((v0 == 2)) {
v22 = ((v10 + v12) * (0.5f));
v23 = ((v11 + v13) * (0.5f));
float t_38 = (v10 - v12);
float t_39 = fabsf(t_38);
v24 = (t_39 * (0.5f));
float t_40 = (v11 - v13);
float t_41 = fabsf(t_40);
v25 = (t_41 * (0.5f));
if ((v18 == 0)) {
tn_ks = &sv0; tn_ksd = 0;
f__round_markup_paint(v8, v17, v22, v23, v24, v25, (0.0f), 64);
}
tn_ks = &sv0; tn_ksd = 0;
f__round_markup_paint(v8, v19, v22, v23, v24, v25, v20, 64);
} else {
tn_ks = &sv0; tn_ksd = 0;
f__arrow_markup_paint(v8, v19, v10, v11, v12, v13, v14, v20);
}
}
}
}
tn_release(m_16); tn_del_round(dr_17);
}
tn_side_exit(&sv0); tn_del_out(dr_17);
if ((v7 > 0)) {
uint8_t t_42 = (v0 == 1);
if (!t_42) {
t_42 = (v0 == 2);
}
v26 = t_42;
float t_43;
uint8_t t_44 = v26;
switch (t_44) {
case INT64_C(1):
{
t_43 = v15;
break;
}
default: {
t_43 = v10;
break;
}
}
float t_45;
uint8_t t_46 = v26;
switch (t_46) {
case INT64_C(1):
{
t_45 = v16;
break;
}
default: {
t_45 = v11;
break;
}
}
f__badge(v8, t_43, t_45, (v6 * (0.62f)), v7);
}
tn_arr * t_47 = v8->f0;
return t_47;
}
static void f__arrow_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, float v7) {
float v8;
float v9;
float v10;
float v11;
float v12;
float v13;
float v14;
float v15;
float v16;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v8 = (v4 - v2);
v9 = (v5 - v3);
v10 = ((float)(f_hypot_math(((double)v8), ((double)v9))));
if ((v10 <= (1.0f))) {
return;
}
v11 = (v8 / v10);
v12 = (v9 / v10);
v13 = (v6 * (5.0f));
v14 = (v4 - (v13 * v11));
v15 = (v5 - (v13 * v12));
v16 = (v13 * (0.45f));
tn_ks = ks; tn_ksd = 0;
f__line_markup_paint(v0, v1, v2, v3, v14, v15, v7);
tn_ks = ks; tn_ksd = 0;
f__three_markup_paint(v0, v1, v4, v5, (v14 + (v16 * v12)), (v15 - (v16 * v11)), (v14 - (v16 * v12)), (v15 + (v16 * v11)));
}
static void f__badge(S_markup_paint_Pen * v0, float v1, float v2, float v3, int32_t v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = f_colour_markup_paint(0, 0, 0, 110);
tn_ks = ks; tn_ksd = 0;
f__round_markup_paint(v0, t_1, (v1 + (1.0f)), (v2 + (2.0f)), (v3 + (1.0f)), (v3 + (1.0f)), (0.0f), 0);
tn_ks = ks; tn_ksd = 0;
f__round_markup_paint(v0, INT64_C(4294967295), v1, v2, (v3 + (1.5f)), (v3 + (1.5f)), (0.0f), 0);
tn_ks = ks; tn_ksd = 0;
f__round_markup_paint(v0, INT64_C(4278415358), v1, v2, v3, v3, (0.0f), 0);
tn_ks = ks; tn_ksd = 0;
f__put_markup_paint(v0, 6, INT64_C(4294967295), v1, v2, (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), v4);
}
static tn_arr * f_opener_markup_paint(float v0, float v1, float v2, float v3) {
S_markup_paint_Pen * v4;
float v5;
float v6;
float v7;
float v8;
float v9;
int64_t v10;
float v11;
float v12;
float v13;
float v14;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_markup_paint_PaintPiece), 18824036453);
S_markup_paint_Pen * t_2 = tn_alloc(sizeof(S_markup_paint_Pen));
t_2->f0 = t_1;
v4 = t_2;
v5 = ((v0 + (v0 + v2)) * (0.5f));
v6 = ((v1 + (v1 + v3)) * (0.5f));
v7 = (v2 * (0.5f));
v8 = (v7 * (0.56f));
v9 = (v8 * (0.36f));
int64_t t_3 = f_colour_markup_paint(18, 20, 27, 92);
f__round_markup_paint(v4, t_3, v5, v6, v7, v7, (0.0f), 48);
int64_t t_4 = f_colour_markup_paint(255, 255, 255, 46);
f__round_markup_paint(v4, t_4, v5, v6, (v7 - (0.5f)), (v7 - (0.5f)), (1.0f), 48);
int64_t t_5 = f_colour_markup_paint(255, 255, 255, 200);
v10 = t_5;
v11 = ((- v8) * (0.45f));
v12 = (v8 * (0.85f));
v13 = (v8 * (1.15f));
f__slab_markup_paint(v4, v10, v5, v6, v11, v12, v9);
int64_t t_6 = f_colour_markup_paint(254, 111, 3, 215);
f__slab_markup_paint(v4, t_6, v5, v6, v12, v13, v9);
v14 = ((- v8) * (1.15f));
float t_7 = f__along_markup_paint(v5, v11, (- v9));
float t_8 = f__across_markup_paint(v6, v11, (- v9));
float t_9 = f__along_markup_paint(v5, v11, v9);
float t_10 = f__across_markup_paint(v6, v11, v9);
float t_11 = f__along_markup_paint(v5, v14, (0.0f));
float t_12 = f__across_markup_paint(v6, v14, (0.0f));
f__three_markup_paint(v4, v10, t_7, t_8, t_9, t_10, t_11, t_12);
tn_arr * t_13 = v4->f0;
return t_13;
}
static inline float f__along_markup_paint(float v0, float v1, float v2) {
return ((v0 + ((0.7071f) * v1)) + ((0.7071f) * v2));
}
static inline float f__across_markup_paint(float v0, float v1, float v2) {
return ((v0 - ((0.7071f) * v1)) + ((0.7071f) * v2));
}
static void f__slab_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4, float v5, float v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = f__along_markup_paint(v2, v4, (- v6));
float t_2 = f__across_markup_paint(v3, v4, (- v6));
float t_3 = f__along_markup_paint(v2, v5, (- v6));
float t_4 = f__across_markup_paint(v3, v5, (- v6));
float t_5 = f__along_markup_paint(v2, v5, v6);
float t_6 = f__across_markup_paint(v3, v5, v6);
float t_7 = f__along_markup_paint(v2, v4, v6);
float t_8 = f__across_markup_paint(v3, v4, v6);
tn_ks = ks; tn_ksd = 0;
f__put_markup_paint(v0, 2, v1, t_1, t_2, t_3, t_4, t_5, t_6, t_7, t_8, (0.0f), (0.0f), 0);
}
static tn_arr * f_icon(int32_t v0, uint8_t v1, uint8_t v2, float v3, float v4, float v5, float v6, float v7) {
S_markup_paint_Pen * v8;
int64_t v9;
float v10;
float v11;
float v12;
float v13;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_markup_paint_PaintPiece), 18824036496);
S_markup_paint_Pen * t_2 = tn_alloc(sizeof(S_markup_paint_Pen));
t_2->f0 = t_1;
v8 = t_2;
if (v1) {
f__box_markup_paint(v8, INT64_C(4278415358), v3, v4, v5, v6, (0.0f), (v7 * (0.26f)));
} else {
if (v2) {
int64_t t_3 = f_colour_markup_paint(255, 255, 255, 24);
f__box_markup_paint(v8, t_3, v3, v4, v5, v6, (0.0f), (v7 * (0.26f)));
}
}
int64_t t_4;
uint8_t t_5 = v1;
switch (t_5) {
case INT64_C(1):
{
t_4 = INT64_C(4294967295);
break;
}
default: {
int64_t t_6 = f_colour_markup_paint(214, 220, 230, 255);
t_4 = t_6;
break;
}
}
v9 = t_4;
float t_7 = tn_max_f32((1.5f), (v7 * (0.055f)));
v10 = t_7;
v11 = ((v3 + v5) * (0.5f));
v12 = ((v4 + v6) * (0.5f));
v13 = (v7 * (0.22f));
int32_t t_8 = v0;
switch (t_8) {
case INT64_C(0):
{
f__line_markup_paint(v8, v9, (v11 - v13), (v12 + v13), (v11 + (v13 * (0.75f))), (v12 - (v13 * (0.75f))), (v10 * (1.6f)));
f__three_markup_paint(v8, v9, (v11 - (v13 * (1.15f))), (v12 + (v13 * (1.15f))), (v11 - (v13 * (0.55f))), (v12 + (v13 * (0.95f))), (v11 - (v13 * (0.95f))), (v12 + (v13 * (0.55f))));
break;
}
case INT64_C(1):
{
f__box_markup_paint(v8, v9, (v11 - v13), (v12 - (v13 * (0.8f))), (v11 + v13), (v12 + (v13 * (0.8f))), v10, (v13 * (0.25f)));
break;
}
case INT64_C(2):
{
f__round_markup_paint(v8, v9, v11, v12, (v13 * (1.05f)), (v13 * (0.8f)), v10, 32);
break;
}
case INT64_C(3):
{
f__line_markup_paint(v8, v9, (v11 - v13), (v12 + v13), (v11 + (v13 * (0.55f))), (v12 - (v13 * (0.55f))), v10);
f__three_markup_paint(v8, v9, (v11 + v13), (v12 - v13), (v11 + (v13 * (0.15f))), (v12 - (v13 * (0.85f))), (v11 + (v13 * (0.85f))), (v12 - (v13 * (0.15f))));
break;
}
case INT64_C(4):
{
f__box_markup_paint(v8, v9, (v11 - v13), (v12 - (v13 * (0.55f))), (v11 + v13), (v12 + (v13 * (0.55f))), (0.0f), (v13 * (0.15f)));
int64_t t_9;
uint8_t t_10 = v1;
switch (t_10) {
case INT64_C(1):
{
t_9 = INT64_C(4278415358);
break;
}
default: {
int64_t t_11 = f_colour_markup_paint(18, 21, 27, 255);
t_9 = t_11;
break;
}
}
f__box_markup_paint(v8, t_9, (v11 - (v13 * (0.7f))), (v12 - (v13 * (0.2f))), (v11 + (v13 * (0.7f))), (v12 + (v13 * (0.2f))), (0.0f), (0.0f));
break;
}
case INT64_C(5):
{
f__put_markup_paint(v8, 5, v9, v11, v12, (v13 * (0.85f)), (0.0f), ((3.1416f) * (1.05f)), ((3.1416f) * (2.35f)), (0.0f), (0.0f), v10, (0.0f), 16);
f__three_markup_paint(v8, v9, (v11 - (v13 * (1.25f))), (v12 - (v13 * (0.05f))), (v11 - (v13 * (0.45f))), (v12 - (v13 * (0.05f))), (v11 - (v13 * (0.85f))), (v12 + (v13 * (0.55f))));
break;
}
case INT64_C(6):
{
f__box_markup_paint(v8, v9, (v11 - v13), (v12 - (v13 * (0.7f))), (v11 + v13), (v12 + (v13 * (0.7f))), v10, (v13 * (0.15f)));
int64_t t_12;
uint8_t t_13 = v1;
switch (t_13) {
case INT64_C(1):
{
t_12 = INT64_C(4294967295);
break;
}
default: {
int64_t t_14 = f_colour_markup_paint(255, 80, 80, 255);
t_12 = t_14;
break;
}
}
f__round_markup_paint(v8, t_12, v11, v12, (v13 * (0.32f)), (v13 * (0.32f)), (0.0f), 0);
break;
}
case INT64_C(7):
{
f__put_markup_paint(v8, 5, v9, v11, v12, (v13 * (0.85f)), (0.0f), (-0.4f), (4.6f), (0.0f), (0.0f), v10, (0.0f), 18);
f__three_markup_paint(v8, v9, (v11 + (v13 * (0.85f))), (v12 - (v13 * (0.05f))), (v11 + (v13 * (0.4f))), (v12 - (v13 * (0.55f))), (v11 + (v13 * (1.3f))), (v12 - (v13 * (0.55f))));
break;
}
case INT64_C(8):
{
f__line_markup_paint(v8, v9, (v11 - v13), v12, (v11 + v13), v12, v10);
f__line_markup_paint(v8, v9, v11, (v12 - v13), v11, (v12 + v13), v10);
f__ways_markup_paint(v8, v9, v11, v12, v13);
break;
}
default: {
break;
}
}
tn_arr * t_15 = v8->f0;
return t_15;
}
static void f__ways_markup_paint(S_markup_paint_Pen * v0, int64_t v1, float v2, float v3, float v4) {
int32_t v5;
float v6;
float v7;
float v8;
float v9;
float v10;
float v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_side sv0; tn_side_enter(&sv0);
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
{
for (v5 = 0; v5 < 4; v5++) { tn_release(m_1); tn_del_round(dr_2);
int32_t t_3;
uint8_t t_4 = (v5 == 0);
switch (t_4) {
case INT64_C(1):
{
t_3 = 1;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = (v5 == 1);
switch (t_6) {
case INT64_C(1):
{
t_5 = (-1);
break;
}
default: {
t_5 = 0;
break;
}
}
t_3 = t_5;
break;
}
}
v6 = ((float)t_3);
int32_t t_7;
uint8_t t_8 = (v5 == 2);
switch (t_8) {
case INT64_C(1):
{
t_7 = 1;
break;
}
default: {
int32_t t_9;
uint8_t t_10 = (v5 == 3);
switch (t_10) {
case INT64_C(1):
{
t_9 = (-1);
break;
}
default: {
t_9 = 0;
break;
}
}
t_7 = t_9;
break;
}
}
v7 = ((float)t_7);
v8 = (v2 + ((v6 * v4) * (1.1f)));
v9 = (v3 + ((v7 * v4) * (1.1f)));
v10 = (0.45f);
v11 = (0.35f);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__three_markup_paint(v0, v1, v8, v9, ((v8 - ((v6 * v4) * v10)) + ((v7 * v4) * v11)), ((v9 - ((v7 * v4) * v10)) + ((v6 * v4) * v11)), ((v8 - ((v6 * v4) * v10)) - ((v7 * v4) * v11)), ((v9 - ((v7 * v4) * v10)) - ((v6 * v4) * v11)));
}
tn_release(m_1); tn_del_round(dr_2);
}
tn_side_exit(&sv0); tn_del_out(dr_2);
}
static tn_arr * f_fold_markup_paint(float v0, float v1, float v2, uint8_t v3, int64_t v4) {
S_markup_paint_Pen * v5;
float v6;
float v7;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_markup_paint_PaintPiece), 18824036555);
S_markup_paint_Pen * t_2 = tn_alloc(sizeof(S_markup_paint_Pen));
t_2->f0 = t_1;
v5 = t_2;
v6 = (v2 * (0.5f));
v7 = (v2 * (0.6f));
if (v3) {
f__three_markup_paint(v5, v4, (v0 - v2), (v1 + v6), (v0 + v2), (v1 + v6), v0, (v1 - v7));
} else {
f__three_markup_paint(v5, v4, (v0 - v2), (v1 - v6), (v0 + v2), (v1 - v6), v0, (v1 + v7));
}
tn_arr * t_3 = v5->f0;
return t_3;
}
static inline uint8_t f_size_markup_picture(tn_arr * v0, int64_t v1, S_markup_shapes_Marks * v2, int32_t v3, tn_arr * v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
double v9;
uint8_t t_1 = f_frame_good(v0, 0);
uint8_t t_2 = (!t_1);
if (!t_2) {
int64_t t_3 = (int64_t)2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 11257511945, t_3, v0->len);
uint64_t t_4 = ((uint64_t *)v0->p)[t_3];
t_2 = (t_4 > ((uint64_t)INT64_C(4096)));
}
uint8_t t_5 = t_2;
if (!t_5) {
int64_t t_6 = (int64_t)3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 11257511945, t_6, v0->len);
uint64_t t_7 = ((uint64_t *)v0->p)[t_6];
t_5 = (t_7 > ((uint64_t)INT64_C(4096)));
}
uint8_t t_8 = t_5;
if (!t_8) {
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 11257511945, t_9, v0->len);
uint64_t t_10 = ((uint64_t *)v0->p)[t_9];
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 11257511945, t_11, v0->len);
uint64_t t_12 = ((uint64_t *)v0->p)[t_11];
t_8 = (v1 != ((((int64_t)t_10) * ((int64_t)t_12)) * INT64_C(4)));
}
uint8_t t_13 = t_8;
if (!t_13) {
t_13 = (v3 < 1);
}
uint8_t t_14 = t_13;
if (!t_14) {
t_14 = (v3 > 2048);
}
uint8_t t_15 = t_14;
if (!t_15) {
tn_arr * t_16 = v2->f0;
int32_t t_17 = t_16->len;
t_15 = (t_17 > 128);
}
if (t_15) {
return 0;
}
v5 = 0;
tn_arr * t_18 = v2->f0;
int32_t t_19 = t_18->len;
int32_t t_20 = t_19;
tn_arr *r_21 = v2->f1; int64_t l_21 = r_21 ? r_21->len : 0; void *d_21 = r_21 ? r_21->p : 0;
tn_arr *r_22 = v2->f1; int64_t l_22 = r_22 ? r_22->len : 0; void *d_22 = r_22 ? r_22->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_20, l_21) && tn_fits(INT64_C(0), 0, t_20, l_22), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_20; v6++) {
uint8_t t_23 = f_mark_good(v2, v6);
if ((!t_23)) {
return 0;
}
tn_arr * t_24 = v2->f2;
int32_t t_25 = ((int32_t *)d_21)[(int64_t)v6];
E_46efb9c3 t_26 = f_bounds_markup_shapes(t_24, v5, t_25);
E_46efb9c3 t_27 = t_26;
switch (t_27.tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
return 0;
break;
}
default: __builtin_unreachable();
}
int32_t t_28 = ((int32_t *)d_22)[(int64_t)v6];
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v5, t_28, &t_29), 0)) tn_panic(217, 11257511953, 0, 0);
v5 = t_29;
}
} else {
for (v6 = 0; v6 < t_20; v6++) {
uint8_t t_30 = f_mark_good(v2, v6);
if ((!t_30)) {
return 0;
}
tn_arr * t_31 = v2->f2;
tn_arr * t_32 = v2->f1;
int64_t t_33 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 11257511949, t_33, t_32->len);
int32_t t_34 = ((int32_t *)t_32->p)[t_33];
E_46efb9c3 t_35 = f_bounds_markup_shapes(t_31, v5, t_34);
E_46efb9c3 t_36 = t_35;
switch (t_36.tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
return 0;
break;
}
default: __builtin_unreachable();
}
tn_arr * t_37 = v2->f1;
int64_t t_38 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 11257511953, t_38, t_37->len);
int32_t t_39 = ((int32_t *)t_37->p)[t_38];
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v5, t_39, &t_40), 0)) tn_panic(217, 11257511953, 0, 0);
v5 = t_40;
}

}

int64_t t_41 = (int64_t)2;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v0->len, 0)) tn_panic(1, 11257511955, t_41, v0->len);
uint64_t t_42 = ((uint64_t *)v0->p)[t_41];
if (__builtin_expect(t_42 > INT32_MAX, 0)) tn_panic(117, 11257511955, t_42, 4);
v7 = ((int32_t)t_42);
int64_t t_43 = (int64_t)3;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v0->len, 0)) tn_panic(1, 11257511956, t_43, v0->len);
uint64_t t_44 = ((uint64_t *)v0->p)[t_43];
if (__builtin_expect(t_44 > INT32_MAX, 0)) tn_panic(117, 11257511956, t_44, 4);
v8 = ((int32_t)t_44);
int32_t t_45 = v8 > v7 ? v8 : v7;
double t_46 = tn_min_f64((1.0), (((double)v3) / ((double)t_45)));
v9 = t_46;
int64_t t_47 = (int64_t)0;
int32_t t_48 = tn_f2i32((((double)v7) * v9));
int32_t t_49 = t_48 > 1 ? t_48 : 1;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v4->len, 0)) tn_panic(1, 11257511958, t_47, v4->len);
((int32_t *)v4->p)[t_47] = t_49;
int64_t t_50 = (int64_t)1;
int32_t t_51 = tn_f2i32((((double)v8) * v9));
int32_t t_52 = t_51 > 1 ? t_51 : 1;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v4->len, 0)) tn_panic(1, 11257511959, t_50, v4->len);
((int32_t *)v4->p)[t_50] = t_52;
return 1;
}
static inline uint8_t f__dot_markup_picture(S_markup_picture_Sheet * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t t_1 = v0->f3;
v3 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(0, v3, &t_2), 0)) tn_panic(217, 11257511971, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_3), 0)) tn_panic(217, 11257511971, 0, 0);
int32_t t_4 = t_3;
{
for (v4 = t_2; v4 < t_4; v4++) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_5), 0)) tn_panic(217, 11257511972, 0, 0);
v5 = t_5;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(0, v3, &t_6), 0)) tn_panic(217, 11257511973, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_7), 0)) tn_panic(217, 11257511973, 0, 0);
int32_t t_8 = t_7;
{
for (v6 = t_6; v6 < t_8; v6++) {
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v6, v6, &t_9), 0)) tn_panic(217, 11257511974, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v4, v4, &t_10), 0)) tn_panic(217, 11257511974, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 11257511974, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v3, v3, &t_12), 0)) tn_panic(217, 11257511974, 0, 0);
if ((t_11 > t_12)) {
continue;
}
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v1, v6, &t_13), 0)) tn_panic(217, 11257511975, 0, 0);
v7 = t_13;
uint8_t t_14 = (v7 < 0);
if (!t_14) {
t_14 = (v5 < 0);
}
uint8_t t_15 = t_14;
if (!t_15) {
int32_t t_16 = v0->f1;
t_15 = (v7 >= t_16);
}
uint8_t t_17 = t_15;
if (!t_17) {
int32_t t_18 = v0->f2;
t_17 = (v5 >= t_18);
}
if (t_17) {
continue;
}
int64_t t_19 = v0->f4;
if ((t_19 == INT64_C(0))) {
return 0;
}
int64_t t_20 = v0->f4;
v0->f4 = (t_20 - INT64_C(1));
int32_t t_21 = v0->f1;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v5, t_21, &t_22), 0)) tn_panic(217, 11257511979, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v7, &t_23), 0)) tn_panic(217, 11257511979, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(t_23, 4, &t_24), 0)) tn_panic(217, 11257511979, 0, 0);
v8 = t_24;
tn_arr * t_25 = v0->f0;
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 11257511980, t_26, t_25->len);
((tn_u8 *)t_25->p)[t_26] = 255;
tn_arr * t_27 = v0->f0;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_28), 0)) tn_panic(217, 11257511981, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_27->len, 0)) tn_panic(1, 11257511981, t_29, t_27->len);
((tn_u8 *)t_27->p)[t_29] = 66;
tn_arr * t_30 = v0->f0;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t_31), 0)) tn_panic(217, 11257511982, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_30->len, 0)) tn_panic(1, 11257511982, t_32, t_30->len);
((tn_u8 *)t_30->p)[t_32] = 66;
tn_arr * t_33 = v0->f0;
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v8, 3, &t_34), 0)) tn_panic(217, 11257511983, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_33->len, 0)) tn_panic(1, 11257511983, t_35, t_33->len);
((tn_u8 *)t_33->p)[t_35] = 255;
}

}

}

}

return 1;
}
static inline uint8_t f__line_markup_picture(S_markup_picture_Sheet * v0, double v1, double v2, double v3, double v4) {
int32_t v5;
int32_t v6;
double v7;
double t_1 = (v3 - v1);
double t_2 = fabs(t_1);
double t_3 = (v4 - v2);
double t_4 = fabs(t_3);
double t_5 = tn_max_f64(t_2, t_4);
int32_t t_6 = tn_f2i32((f_ceil(t_5)));
int32_t t_7 = t_6 > 1 ? t_6 : 1;
v5 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_8), 0)) tn_panic(217, 11257511991, 0, 0);
int32_t t_9 = t_8;
{
for (v6 = 0; v6 < t_9; v6++) {
v7 = (((double)v6) / ((double)v5));
int32_t t_10 = tn_f2i32((f_round_math((v1 + ((v3 - v1) * v7)))));
int32_t t_11 = tn_f2i32((f_round_math((v2 + ((v4 - v2) * v7)))));
uint8_t t_12 = f__dot_markup_picture(v0, t_10, t_11);
if ((!t_12)) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f_draw_markup_picture(tn_arr * v0, tn_arr * v1, S_markup_shapes_Marks * v2, int32_t v3, int32_t v4, tn_arr * v5) {
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_markup_picture_Sheet * v14;
int32_t v15;
int32_t v16;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 11257512000, t_2, v0->len);
uint64_t t_3 = ((uint64_t *)v0->p)[t_2];
if (__builtin_expect(t_3 > INT32_MAX, 0)) tn_panic(117, 11257512000, t_3, 4);
v6 = ((int32_t)t_3);
int64_t t_4 = (int64_t)3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 11257512001, t_4, v0->len);
uint64_t t_5 = ((uint64_t *)v0->p)[t_4];
if (__builtin_expect(t_5 > INT32_MAX, 0)) tn_panic(117, 11257512001, t_5, 4);
v7 = ((int32_t)t_5);
int32_t t_6 = v4;
int64_t l_7 = v5->len; void *d_7 = (void *)v5->p;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
{
for (v8 = 0; v8 < t_6; v8++) {
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(v7, 1, &t_9), 0)) tn_panic(217, 11257512003, 0, 0);
int64_t t_10 = (((int64_t)((int64_t)v8)) * ((int64_t)((int64_t)v7)));
int64_t t_11 = ((int64_t)((int64_t)v4));
if (__builtin_expect(t_11 == 0, 0)) tn_panic(2, 11257512003, 0, 0);
int64_t t_12 = (t_10 / t_11);
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 11257512003, t_12, 4);
int32_t t_13 = ((int32_t)t_12);
int32_t t_14 = t_13 < t_9 ? t_13 : t_9;
v9 = t_14;
int32_t t_15 = v3;
{
for (v10 = 0; v10 < t_15; v10++) {
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(v6, 1, &t_16), 0)) tn_panic(217, 11257512005, 0, 0);
int64_t t_17 = (((int64_t)((int64_t)v10)) * ((int64_t)((int64_t)v6)));
int64_t t_18 = ((int64_t)((int64_t)v3));
if (__builtin_expect(t_18 == 0, 0)) tn_panic(2, 11257512005, 0, 0);
int64_t t_19 = (t_17 / t_18);
if (__builtin_expect((int32_t)t_19 != t_19, 0)) tn_panic(17, 11257512005, t_19, 4);
int32_t t_20 = ((int32_t)t_19);
int32_t t_21 = t_20 < t_16 ? t_20 : t_16;
v11 = t_21;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v9, v6, &t_22), 0)) tn_panic(217, 11257512006, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v11, &t_23), 0)) tn_panic(217, 11257512006, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(t_23, 4, &t_24), 0)) tn_panic(217, 11257512006, 0, 0);
v12 = t_24;
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v8, v3, &t_25), 0)) tn_panic(217, 11257512007, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v10, &t_26), 0)) tn_panic(217, 11257512007, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(t_26, 4, &t_27), 0)) tn_panic(217, 11257512007, 0, 0);
v13 = t_27;
int64_t t_28 = (int64_t)v13;
int64_t t_29 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_8, 0)) tn_panic(1, 11257512008, t_29, l_8);
int32_t t_30 = ((tn_u8 *)d_8)[t_29];
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_7, 0)) tn_panic(1, 11257512008, t_28, l_7);
((tn_u8 *)d_7)[t_28] = t_30;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v13, 1, &t_31), 0)) tn_panic(217, 11257512009, 0, 0);
int64_t t_32 = (int64_t)t_31;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v12, 1, &t_33), 0)) tn_panic(217, 11257512009, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_8, 0)) tn_panic(1, 11257512009, t_34, l_8);
int32_t t_35 = ((tn_u8 *)d_8)[t_34];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_7, 0)) tn_panic(1, 11257512009, t_32, l_7);
((tn_u8 *)d_7)[t_32] = t_35;
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v13, 2, &t_36), 0)) tn_panic(217, 11257512010, 0, 0);
int64_t t_37 = (int64_t)t_36;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v12, 2, &t_38), 0)) tn_panic(217, 11257512010, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_8, 0)) tn_panic(1, 11257512010, t_39, l_8);
int32_t t_40 = ((tn_u8 *)d_8)[t_39];
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_7, 0)) tn_panic(1, 11257512010, t_37, l_7);
((tn_u8 *)d_7)[t_37] = t_40;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v13, 3, &t_41), 0)) tn_panic(217, 11257512011, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_7, 0)) tn_panic(1, 11257512011, t_42, l_7);
((tn_u8 *)d_7)[t_42] = 255;
}

}

}

}

int32_t t_43 = v4 > v3 ? v4 : v3;
int32_t t_44 = (t_43 / 500);
int32_t t_45 = 1 > t_44 ? 1 : t_44;
int32_t t_46 = 4 < t_45 ? 4 : t_45;
S_markup_picture_Sheet * t_47 = tn_alloc(sizeof(S_markup_picture_Sheet));
t_47->f0 = v5;
t_47->f1 = v3;
t_47->f2 = v4;
t_47->f3 = t_46;
t_47->f4 = (((((int64_t)((int64_t)v3)) * ((int64_t)((int64_t)v4))) * INT64_C(8)) + INT64_C(65536));
v14 = t_47;
v15 = 0;
tn_arr * t_48 = v2->f0;
int32_t t_49 = t_48->len;
int32_t t_50 = t_49;
{
for (v16 = 0; v16 < t_50; v16++) {
uint8_t t_51 = f__mark_markup_picture(v14, v2, v16, v15);
if ((!t_51)) {
uint8_t t_52 = 0;
tn_release(mark); tn_del_out(dr_1); return t_52;
}
tn_arr * t_53 = v2->f1;
int64_t t_54 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 11257512018, t_54, t_53->len);
int32_t t_55 = ((int32_t *)t_53->p)[t_54];
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v15, t_55, &t_56), 0)) tn_panic(217, 11257512018, 0, 0);
v15 = t_56;
}

}

uint8_t t_57 = 1;
tn_release(mark); tn_del_out(dr_1); return t_57;
}
static inline uint8_t f__mark_markup_picture(S_markup_picture_Sheet * v0, S_markup_shapes_Marks * v1, int32_t v2, int32_t v3) {
tn_arr * v4;
int32_t v5;
float v6;
float v7;
int32_t v8;
int32_t v9;
double v10;
double v11;
double v12;
double v13;
double v14;
double v15;
double v16;
double v17;
double v18;
double v19;
int32_t v20;
double v21;
double v22;
double v23;
double v24;
double v25;
double v26;
double v27;
double v28;
double v29;
double v30;
double v31;
double v32;
double v33;
tn_arr * t_1 = v1->f2;
v4 = t_1;
tn_arr * t_2 = v1->f0;
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 11257512025, t_3, t_2->len);
int32_t t_4 = ((int32_t *)t_2->p)[t_3];
v5 = t_4;
int32_t t_5 = v0->f1;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 11257512026, 0, 0);
v6 = ((float)t_6);
int32_t t_7 = v0->f2;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 11257512027, 0, 0);
v7 = ((float)t_8);
tn_arr * t_9 = v1->f1;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 11257512028, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v3, t_11, &t_12), 0)) tn_panic(217, 11257512028, 0, 0);
v8 = t_12;
if ((v5 == 0)) {
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_13), 0)) tn_panic(217, 11257512030, 0, 0);
int32_t t_14 = v8;
int64_t l_15 = v4->len; void *d_15 = (void *)v4->p;
int64_t t_16 = INT64_C(0) * 2;
int64_t t_17 = 2;
int64_t t_18 = t_16 - t_17;
int64_t t_19 = INT64_C(0) * 2;
int64_t t_20 = 1;
int64_t t_21 = t_19 - t_20;
int64_t t_22 = INT64_C(0) * 2;
int64_t t_23 = INT64_C(0) * 2;
int64_t t_24 = 1;
int64_t t_25 = t_23 + t_24;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_16, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1) && tn_fits_int(t_18, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1) && tn_fits(t_18, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1, l_15) && tn_fits_int(t_19, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1) && tn_fits_int(t_21, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1) && tn_fits(t_21, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1, l_15) && tn_fits_int(t_22, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1) && tn_fits(t_22, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1, l_15) && tn_fits_int(t_23, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1) && tn_fits_int(t_25, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1) && tn_fits(t_25, (int64_t)(t_13) * 2, ((int64_t)(t_14) - 1) * 2 + 1, l_15), 1), 1, 1.0)) {
for (v9 = t_13; v9 < t_14; v9++) {
float t_26 = ((float *)d_15)[(((int64_t)v9 * (int64_t)2) - (int64_t)2)];
float t_27 = ((float *)d_15)[(((int64_t)v9 * (int64_t)2) - (int64_t)1)];
float t_28 = ((float *)d_15)[((int64_t)v9 * (int64_t)2)];
float t_29 = ((float *)d_15)[(((int64_t)v9 * (int64_t)2) + (int64_t)1)];
uint8_t t_30 = f__line_markup_picture(v0, ((double)(t_26 * v6)), ((double)(t_27 * v7)), ((double)(t_28 * v6)), ((double)(t_29 * v7)));
if ((!t_30)) {
return 0;
}
}
} else {
for (v9 = t_13; v9 < t_14; v9++) {
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(v9, 2, &t_31), 0)) tn_panic(217, 11257512031, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_sub_overflow(t_31, 2, &t_32), 0)) tn_panic(217, 11257512031, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_15, 0)) tn_panic(1, 11257512031, t_33, l_15);
float t_34 = ((float *)d_15)[t_33];
int32_t t_35; if (__builtin_expect(__builtin_mul_overflow(v9, 2, &t_35), 0)) tn_panic(217, 11257512031, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_sub_overflow(t_35, 1, &t_36), 0)) tn_panic(217, 11257512031, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_15, 0)) tn_panic(1, 11257512031, t_37, l_15);
float t_38 = ((float *)d_15)[t_37];
int32_t t_39; if (__builtin_expect(__builtin_mul_overflow(v9, 2, &t_39), 0)) tn_panic(217, 11257512031, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_15, 0)) tn_panic(1, 11257512031, t_40, l_15);
float t_41 = ((float *)d_15)[t_40];
int32_t t_42; if (__builtin_expect(__builtin_mul_overflow(v9, 2, &t_42), 0)) tn_panic(217, 11257512031, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, 1, &t_43), 0)) tn_panic(217, 11257512031, 0, 0);
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_15, 0)) tn_panic(1, 11257512031, t_44, l_15);
float t_45 = ((float *)d_15)[t_44];
uint8_t t_46 = f__line_markup_picture(v0, ((double)(t_34 * v6)), ((double)(t_38 * v7)), ((double)(t_41 * v6)), ((double)(t_45 * v7)));
if ((!t_46)) {
return 0;
}
}

}

return 1;
}
int32_t t_47; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_47), 0)) tn_panic(217, 11257512035, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v4->len, 0)) tn_panic(1, 11257512035, t_48, v4->len);
float t_49 = ((float *)v4->p)[t_48];
v10 = ((double)(t_49 * v6));
int32_t t_50; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_50), 0)) tn_panic(217, 11257512036, 0, 0);
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(t_50, 1, &t_51), 0)) tn_panic(217, 11257512036, 0, 0);
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v4->len, 0)) tn_panic(1, 11257512036, t_52, v4->len);
float t_53 = ((float *)v4->p)[t_52];
v11 = ((double)(t_53 * v7));
int32_t t_54; if (__builtin_expect(__builtin_mul_overflow(v8, 2, &t_54), 0)) tn_panic(217, 11257512037, 0, 0);
int32_t t_55; if (__builtin_expect(__builtin_sub_overflow(t_54, 2, &t_55), 0)) tn_panic(217, 11257512037, 0, 0);
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v4->len, 0)) tn_panic(1, 11257512037, t_56, v4->len);
float t_57 = ((float *)v4->p)[t_56];
v12 = ((double)(t_57 * v6));
int32_t t_58; if (__builtin_expect(__builtin_mul_overflow(v8, 2, &t_58), 0)) tn_panic(217, 11257512038, 0, 0);
int32_t t_59; if (__builtin_expect(__builtin_sub_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 11257512038, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v4->len, 0)) tn_panic(1, 11257512038, t_60, v4->len);
float t_61 = ((float *)v4->p)[t_60];
v13 = ((double)(t_61 * v7));
if ((v5 == 1)) {
uint8_t t_62 = f__line_markup_picture(v0, v10, v11, v10, v13);
uint8_t t_63 = t_62;
if (t_63) {
uint8_t t_64 = f__line_markup_picture(v0, v10, v13, v12, v13);
t_63 = t_64;
}
uint8_t t_65 = t_63;
if (t_65) {
uint8_t t_66 = f__line_markup_picture(v0, v12, v13, v12, v11);
t_65 = t_66;
}
uint8_t t_67 = t_65;
if (t_67) {
uint8_t t_68 = f__line_markup_picture(v0, v12, v11, v10, v11);
t_67 = t_68;
}
return t_67;
}
if ((v5 == 2)) {
v14 = ((v10 + v12) * (0.5));
v15 = ((v11 + v13) * (0.5));
double t_69 = (v10 - v12);
double t_70 = fabs(t_69);
v16 = (t_70 * (0.5));
double t_71 = (v11 - v13);
double t_72 = fabs(t_71);
v17 = (t_72 * (0.5));
v18 = (v14 + v16);
v19 = v15;
{
for (v20 = 1; v20 < 97; v20++) {
v21 = (((6.283185307179586) * ((double)v20)) / (96.0));
v22 = (v14 + (v16 * (f_cos2(v21))));
v23 = (v15 + (v17 * (f_sin2(v21))));
uint8_t t_73 = f__line_markup_picture(v0, v18, v19, v22, v23);
if ((!t_73)) {
return 0;
}
v18 = v22;
v19 = v23;
}

}

return 1;
}
uint8_t t_74 = f__line_markup_picture(v0, v10, v11, v12, v13);
if ((!t_74)) {
return 0;
}
v24 = (v12 - v10);
v25 = (v13 - v11);
v26 = (f_hypot_math(v24, v25));
if ((v26 <= (1.0))) {
return 1;
}
v27 = (v24 / v26);
v28 = (v25 / v26);
int32_t t_75 = v0->f3;
double t_76 = tn_min_f64((v26 * (0.5)), (((double)t_75) * (7.0)));
v29 = t_76;
v30 = ((v12 - (v29 * v27)) + ((v29 * (0.45)) * v28));
v31 = ((v13 - (v29 * v28)) - ((v29 * (0.45)) * v27));
v32 = ((v12 - (v29 * v27)) - ((v29 * (0.45)) * v28));
v33 = ((v13 - (v29 * v28)) + ((v29 * (0.45)) * v27));
uint8_t t_77 = f__line_markup_picture(v0, v12, v13, v30, v31);
uint8_t t_78 = t_77;
if (t_78) {
uint8_t t_79 = f__line_markup_picture(v0, v12, v13, v32, v33);
t_78 = t_79;
}
uint8_t t_80 = t_78;
if (t_80) {
uint8_t t_81 = f__line_markup_picture(v0, v30, v31, v32, v33);
t_80 = t_81;
}
return t_80;
}
static inline int32_t f_small_markup_picture(int32_t v0, int32_t v1, int64_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
uint8_t t_1 = (v0 <= 0);
if (!t_1) {
t_1 = (v1 <= 0);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 > 4096);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v1 > 4096);
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v3 < 16);
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v3 > 1024);
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v2 != ((((int64_t)((int64_t)v0)) * ((int64_t)((int64_t)v1))) * INT64_C(4)));
}
if (t_6) {
return 0;
}
int32_t t_7 = v1 > v0 ? v1 : v0;
int32_t t_8 = ((t_7 + v3) - 1);
int32_t t_9 = (t_8 / v3);
int32_t t_10 = t_9 > 1 ? t_9 : 1;
v5 = t_10;
int64_t t_11 = (int64_t)0;
int32_t t_12 = ((v0 + v5) - 1);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 11257512078, t_11, v4->len);
((int32_t *)v4->p)[t_11] = (t_12 / v5);
int64_t t_13 = (int64_t)1;
int32_t t_14 = ((v1 + v5) - 1);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v4->len, 0)) tn_panic(1, 11257512079, t_13, v4->len);
((int32_t *)v4->p)[t_13] = (t_14 / v5);
return v5;
}
static void f_shrink_markup_picture(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_1), 0)) tn_panic(217, 11257512085, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 11257512085, 0, 0);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 11257512085, 0, 0);
if (__builtin_expect(v3 == -1 && t_2 == INT32_MIN, 0)) tn_panic(3, 11257512085, 0, 0);
v5 = (t_2 / v3);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_3), 0)) tn_panic(217, 11257512086, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 11257512086, 0, 0);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 11257512086, 0, 0);
if (__builtin_expect(v3 == -1 && t_4 == INT32_MIN, 0)) tn_panic(3, 11257512086, 0, 0);
int32_t t_5 = (t_4 / v3);
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
{
for (v6 = 0; v6 < t_5; v6++) {
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v6, v3, &t_8), 0)) tn_panic(217, 11257512087, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, v3, &t_9), 0)) tn_panic(217, 11257512087, 0, 0);
int32_t t_10 = v2 < t_9 ? v2 : t_9;
v7 = t_10;
int32_t t_11 = v5;
{
for (v8 = 0; v8 < t_11; v8++) {
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v8, v3, &t_12), 0)) tn_panic(217, 11257512089, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v3, &t_13), 0)) tn_panic(217, 11257512089, 0, 0);
int32_t t_14 = v1 < t_13 ? v1 : t_13;
v9 = t_14;
v10 = 0;
v11 = 0;
v12 = 0;
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(v6, v3, &t_15), 0)) tn_panic(217, 11257512093, 0, 0);
int32_t t_16 = v7;
{
for (v13 = t_15; v13 < t_16; v13++) {
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(v8, v3, &t_17), 0)) tn_panic(217, 11257512094, 0, 0);
int32_t t_18 = v9;
{
for (v14 = t_17; v14 < t_18; v14++) {
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v13, v1, &t_19), 0)) tn_panic(217, 11257512095, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, v14, &t_20), 0)) tn_panic(217, 11257512095, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(t_20, 4, &t_21), 0)) tn_panic(217, 11257512095, 0, 0);
v15 = t_21;
int64_t t_22 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_6, 0)) tn_panic(1, 11257512096, t_22, l_6);
int32_t t_23 = ((tn_u8 *)d_6)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v10, t_23, &t_24), 0)) tn_panic(217, 11257512096, 0, 0);
v10 = t_24;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_25), 0)) tn_panic(217, 11257512097, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_6, 0)) tn_panic(1, 11257512097, t_26, l_6);
int32_t t_27 = ((tn_u8 *)d_6)[t_26];
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v11, t_27, &t_28), 0)) tn_panic(217, 11257512097, 0, 0);
v11 = t_28;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v15, 2, &t_29), 0)) tn_panic(217, 11257512098, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_6, 0)) tn_panic(1, 11257512098, t_30, l_6);
int32_t t_31 = ((tn_u8 *)d_6)[t_30];
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v12, t_31, &t_32), 0)) tn_panic(217, 11257512098, 0, 0);
v12 = t_32;
}

}

}

}

int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(v6, v3, &t_33), 0)) tn_panic(217, 11257512101, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_sub_overflow(v7, t_33, &t_34), 0)) tn_panic(217, 11257512101, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_mul_overflow(v8, v3, &t_35), 0)) tn_panic(217, 11257512101, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_sub_overflow(v9, t_35, &t_36), 0)) tn_panic(217, 11257512101, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_mul_overflow(t_34, t_36, &t_37), 0)) tn_panic(217, 11257512101, 0, 0);
v16 = t_37;
int32_t t_38; if (__builtin_expect(__builtin_mul_overflow(v6, v5, &t_38), 0)) tn_panic(217, 11257512102, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, v8, &t_39), 0)) tn_panic(217, 11257512102, 0, 0);
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(t_39, 4, &t_40), 0)) tn_panic(217, 11257512102, 0, 0);
v17 = t_40;
int64_t t_41 = (int64_t)v17;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v10, (v16 / 2), &t_42), 0)) tn_panic(217, 11257512103, 0, 0);
if (__builtin_expect(v16 == 0, 0)) tn_panic(2, 11257512103, 0, 0);
if (__builtin_expect(v16 == -1 && t_42 == INT32_MIN, 0)) tn_panic(3, 11257512103, 0, 0);
int32_t t_43 = (t_42 / v16);
if (__builtin_expect((uint8_t)t_43 != t_43, 0)) tn_panic(17, 11257512103, t_43, 1);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_7, 0)) tn_panic(1, 11257512103, t_41, l_7);
((tn_u8 *)d_7)[t_41] = t_43;
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v17, 1, &t_44), 0)) tn_panic(217, 11257512104, 0, 0);
int64_t t_45 = (int64_t)t_44;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v11, (v16 / 2), &t_46), 0)) tn_panic(217, 11257512104, 0, 0);
if (__builtin_expect(v16 == 0, 0)) tn_panic(2, 11257512104, 0, 0);
if (__builtin_expect(v16 == -1 && t_46 == INT32_MIN, 0)) tn_panic(3, 11257512104, 0, 0);
int32_t t_47 = (t_46 / v16);
if (__builtin_expect((uint8_t)t_47 != t_47, 0)) tn_panic(17, 11257512104, t_47, 1);
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_7, 0)) tn_panic(1, 11257512104, t_45, l_7);
((tn_u8 *)d_7)[t_45] = t_47;
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(v17, 2, &t_48), 0)) tn_panic(217, 11257512105, 0, 0);
int64_t t_49 = (int64_t)t_48;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v12, (v16 / 2), &t_50), 0)) tn_panic(217, 11257512105, 0, 0);
if (__builtin_expect(v16 == 0, 0)) tn_panic(2, 11257512105, 0, 0);
if (__builtin_expect(v16 == -1 && t_50 == INT32_MIN, 0)) tn_panic(3, 11257512105, 0, 0);
int32_t t_51 = (t_50 / v16);
if (__builtin_expect((uint8_t)t_51 != t_51, 0)) tn_panic(17, 11257512105, t_51, 1);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_7, 0)) tn_panic(1, 11257512105, t_49, l_7);
((tn_u8 *)d_7)[t_49] = t_51;
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v17, 3, &t_52), 0)) tn_panic(217, 11257512106, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_7, 0)) tn_panic(1, 11257512106, t_53, l_7);
((tn_u8 *)d_7)[t_53] = 255;
}

}

}

}

}
static inline int32_t f_room_for_markup_picture(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, uint64_t v5, uint64_t v6, double v7, double v8, uint64_t v9, uint64_t v10) {
int32_t v11;
uint64_t v12;
uint64_t v13;
int32_t v14;
uint8_t t_1 = (v3 <= 0);
if (!t_1) {
t_1 = (v4 <= 0);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v3 > 1024);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v4 > 1024);
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v5 != ((((uint64_t)((int64_t)v3)) * ((uint64_t)((int64_t)v4))) * UINT64_C(4)));
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v6 == UINT64_C(0));
}
uint8_t t_6 = t_5;
if (!t_6) {
uint8_t t_7 = (v7 >= (0.0));
if (t_7) {
t_7 = ((v7 - v7) == (0.0));
}
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
t_8 = (v9 == UINT64_C(0));
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = (v5 > v10);
}
if (t_9) {
return (-1);
}
int32_t t_10 = v0->len;
v11 = t_10;
uint8_t t_11 = (v11 > 0);
if (t_11) {
int64_t t_12 = ((int64_t)v11 - (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 11257512116, t_12, v0->len);
uint64_t t_13 = ((uint64_t *)v0->p)[t_12];
uint8_t t_14 = (v6 <= t_13);
if (!t_14) {
int64_t t_15 = ((int64_t)v11 - (int64_t)1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 11257512116, t_15, v2->len);
double t_16 = ((double *)v2->p)[t_15];
t_14 = ((uint8_t)tn_lt_f64(v7, t_16));
}
t_11 = t_14;
}
if (t_11) {
return (-1);
}
v12 = ((uint64_t)UINT64_C(0));
tn_arr * t_17 = v1;
int32_t t_18 = t_17->len;
for (int64_t it_17 = 0; it_17 < t_18; it_17++) {
v13 = ((uint64_t *)t_17->p)[it_17];
v12 = (v12 + v13);
}


v14 = 0;
int64_t l_19 = v1->len; void *d_19 = (void *)v1->p;
for (;;) {
uint8_t t_20 = (v14 < v11);
if (t_20) {
uint8_t t_21 = (((uint64_t)(((int64_t)v11) - ((int64_t)v14))) >= v9);
if (!t_21) {
t_21 = (v12 > (v10 - v5));
}
uint8_t t_22 = t_21;
if (!t_22) {
int64_t t_23 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 11257512120, t_23, v2->len);
double t_24 = ((double *)v2->p)[t_23];
t_22 = ((uint8_t)tn_lt_f64(v8, (v7 - t_24)));
}
t_20 = t_22;
}
if (!t_20) break;
int64_t t_25 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_19, 0)) tn_panic(1, 11257512121, t_25, l_19);
uint64_t t_26 = ((uint64_t *)d_19)[t_25];
v12 = (v12 - t_26);
v14 = (v14 + 1);
}


return v14;
}
static inline uint8_t f__blank_markup_report(int32_t v0) {
uint8_t t_1 = (v0 == 32);
if (!t_1) {
t_1 = (v0 == 9);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 == 10);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v0 == 13);
}
return t_3;
}
static inline uint8_t f_says_markup_report(tn_str * v0) {
int32_t v1;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->d;
{
for (v1 = 0; v1 < t_2; v1++) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 117121744917, t_4, l_3);
int32_t t_5 = (uint8_t)((char *)d_3)[t_4];
uint8_t t_6 = f__blank_markup_report(t_5);
if ((!t_6)) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f__has_zero(tn_str * v0) {
int32_t v1;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->d;
{
for (v1 = 0; v1 < t_2; v1++) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 117121744922, t_4, l_3);
int32_t t_5 = (uint8_t)((char *)d_3)[t_4];
if ((t_5 == 0)) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f_words_good(tn_str * v0) {
int32_t t_1 = v0->len;
uint8_t t_2 = (t_1 <= 8192);
if (t_2) {
uint8_t t_3 = f__has_zero(v0);
t_2 = (!t_3);
}
return t_2;
}
static inline uint8_t f_note_good(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t t_1 = v0->len;
if ((t_1 > 512)) {
return 0;
}
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
{
for (v1 = 0; v1 < t_3; v1++) {
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 117121744932, t_5, l_4);
int32_t t_6 = (uint8_t)((char *)d_4)[t_5];
v2 = t_6;
uint8_t t_7 = (v2 < 32);
if (!t_7) {
t_7 = (v2 == 127);
}
if (t_7) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f_asks_markup_report(tn_arr * v0, tn_str * v1) {
tn_str * v2;
uint8_t t_1 = f_says_markup_report(v1);
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr *x_3 = v0;
int64_t n_3 = x_3->len;
tn_str * *p_3 = x_3->p;
uint8_t t_3 = 0;
for (int64_t i_3 = 0; i_3 < n_3; i_3++) {
v2 = p_3[i_3];
uint8_t t_4 = f_says_markup_report(v2);
if (t_4) { t_3 = 1; break; }
}
t_2 = t_3;
}
return t_2;
}
static tn_str * f__six_markup_report(float v0) {
tn_str * t_1 = f_fixed_answer(((double)v0), 6);
return t_1;
}
static inline tn_str * f__yes_markup_report(uint8_t v0) {
tn_str * t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 49,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 48,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
return t_1;
}
static inline tn_str * f__low_markup_report(uint64_t v0) {
tn_str * t_1 = tn_str_u64((v0 & UINT64_C(4294967295)));
return t_1;
}
static inline tn_str * f__high_markup_report(uint64_t v0) {
tn_str * t_1 = tn_str_u64((v0 >> (32 & 63)));
return t_1;
}
static tn_str * f_general(double v0) {
double v1;
int32_t v2;
double v3;
int32_t v4;
if ((v0 == (0.0))) {
tn_str * t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f64(((1.0) / v0), (0.0)));
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[3]; } s_3 = { 2, { 45,48,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 48,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
return t_1;
}
double t_5 = fabs(v0);
v1 = t_5;
v2 = 0;
v3 = v1;
for (;;) {
if (!(v3 >= (10.0))) break;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_6), 0)) tn_panic(217, 117121744958, 0, 0);
v2 = t_6;
v3 = (v1 / (f_pow((10.0), ((double)v2))));
}


for (;;) {
if (!(v3 < (1.0))) break;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_7), 0)) tn_panic(217, 117121744962, 0, 0);
v2 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(0, v2, &t_8), 0)) tn_panic(217, 117121744963, 0, 0);
v3 = (v1 * (f_pow((10.0), ((double)t_8))));
}


tn_str * t_9 = f_fixed_places(v3, 5);
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 49,48,46,48,48,48,48,48,0 } };
if (((uint8_t)tn_streq(t_9, ((tn_str *)&s_10)))) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_11), 0)) tn_panic(217, 117121744967, 0, 0);
v2 = t_11;
v3 = (1.0);
}
uint8_t t_12 = (v2 >= (-4));
if (t_12) {
t_12 = (v2 < 6);
}
if (t_12) {
tn_str * t_13;
uint8_t t_14 = (v2 >= 0);
switch (t_14) {
case INT64_C(1):
{
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(5, v2, &t_15), 0)) tn_panic(217, 117121744970, 0, 0);
tn_str * t_16 = f_text_places(v0, t_15);
t_13 = t_16;
break;
}
default: {
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(5, v2, &t_17), 0)) tn_panic(217, 117121744970, 0, 0);
tn_str * t_18 = f__small_markup_report(v0, t_17);
t_13 = t_18;
break;
}
}
return t_13;
}
if (__builtin_expect(v2 == INT32_MIN, 0)) tn_panic(217, 117121744971, 0, 0);
int32_t t_19 = v2 < 0 ? -v2 : v2;
v4 = t_19;
tn_str * t_20;
uint8_t t_21 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_21) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 45,0 } };
t_20 = ((tn_str *)&s_22);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
t_20 = ((tn_str *)&s_23);
break;
}
}
double t_24;
uint8_t t_25 = (v2 >= 6);
switch (t_25) {
case INT64_C(1):
{
double t_26 = f__six_digits(v1, v2);
t_24 = t_26;
break;
}
default: {
t_24 = v3;
break;
}
}
tn_str * t_27 = f_text_places(t_24, 5);
tn_str * t_28;
uint8_t t_29 = (v2 < 0);
switch (t_29) {
case INT64_C(1):
{
static const struct { int32_t len; char d[3]; } s_30 = { 2, { 101,45,0 } };
t_28 = ((tn_str *)&s_30);
break;
}
default: {
static const struct { int32_t len; char d[3]; } s_31 = { 2, { 101,43,0 } };
t_28 = ((tn_str *)&s_31);
break;
}
}
tn_str * t_32;
uint8_t t_33 = (v4 < 10);
switch (t_33) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 48,0 } };
t_32 = ((tn_str *)&s_34);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_35 = { 0, { 0 } };
t_32 = ((tn_str *)&s_35);
break;
}
}
_Alignas(8) char b_36[72];
tn_str * t_37 = tn_str_int_at(b_36, v4);
tn_str * t_38 = tn_concat_n((tn_str *[]){ t_20, t_27, t_28, t_32, t_37 }, 5);
return t_38;
}
static inline double f__six_digits(double v0, int32_t v1) {
double v2;
double v3;
double v4;
uint8_t v5;
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v1, 5, &t_1), 0)) tn_panic(217, 117121744977, 0, 0);
v2 = (f_pow((10.0), ((double)t_1)));
double t_2 = floor((v0 / v2));
v3 = t_2;
v4 = (v0 - (v3 * v2));
uint8_t t_3 = ((uint8_t)tn_lt_f64(v2, (v4 * (2.0))));
if (!t_3) {
uint8_t t_4 = ((v4 * (2.0)) == v2);
if (t_4) {
double t_5 = floor((v3 / (2.0)));
t_4 = ((v3 - ((2.0) * t_5)) == (1.0));
}
t_3 = t_4;
}
v5 = t_3;
double t_6;
uint8_t t_7 = v5;
switch (t_7) {
case INT64_C(1):
{
t_6 = (v3 + (1.0));
break;
}
default: {
t_6 = v3;
break;
}
}
return (t_6 / (100000.0));
}
static tn_str * f__small_markup_report(double v0, int32_t v1) {
int32_t t_1 = 9 < v1 ? 9 : v1;
tn_str * t_2 = f_text_places(v0, t_1);
return t_2;
}
static inline uint8_t f__finite_markup_report(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f_seen_good(S_markup_report_Seen * v0, tn_arr * v1) {
float v2;
int32_t v3;
int32_t v4;
uint8_t t_1 = f_frame_good(v1, 0);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint64_t t_3 = v0->f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 117121745001, t_4, v1->len);
uint64_t t_5 = ((uint64_t *)v1->p)[t_4];
t_2 = (t_3 != t_5);
}
uint8_t t_6 = t_2;
if (!t_6) {
tn_arr * t_7 = v0->f4;
int32_t t_8 = t_7->len;
t_6 = (t_8 > 8192);
}
if (t_6) {
return 0;
}
tn_arr * t_9 = v0->f1;
tn_arr * t_10 = t_9;
int32_t t_11 = t_10->len;
for (int64_t it_10 = 0; it_10 < t_11; it_10++) {
v2 = ((float *)t_10->p)[it_10];
uint8_t t_12 = f__finite_markup_report(v2);
if ((!t_12)) {
return 0;
}
}


tn_arr * t_13 = v0->f1;
int64_t t_14 = (int64_t)6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 117121745003, t_14, t_13->len);
float t_15 = ((float *)t_13->p)[t_14];
uint8_t t_16 = (t_15 <= (0.0f));
if (!t_16) {
tn_arr * t_17 = v0->f1;
int64_t t_18 = (int64_t)6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 117121745003, t_18, t_17->len);
float t_19 = ((float *)t_17->p)[t_18];
t_16 = (t_19 >= (3.141593f));
}
if (t_16) {
return 0;
}
tn_arr * t_20 = v0->f4;
int32_t t_21 = t_20->len;
int32_t t_22 = t_21;
{
for (v3 = 0; v3 < t_22; v3++) {
tn_arr * t_23 = v0->f4;
int64_t t_24 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 117121745005, t_24, t_23->len);
uint64_t t_25 = ((uint64_t *)t_23->p)[t_24];
uint8_t t_26 = ((t_25 & UINT64_C(4294967295)) == UINT64_C(4294967295));
if (!t_26) {
tn_arr * t_27 = v0->f5;
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(v3, 5, &t_28), 0)) tn_panic(217, 117121745005, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_27->len, 0)) tn_panic(1, 117121745005, t_29, t_27->len);
float t_30 = ((float *)t_27->p)[t_29];
tn_arr * t_31 = v0->f5;
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(v3, 5, &t_32), 0)) tn_panic(217, 117121745005, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 117121745005, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_31->len, 0)) tn_panic(1, 117121745005, t_34, t_31->len);
float t_35 = ((float *)t_31->p)[t_34];
uint8_t t_36 = f_point_good(t_30, t_35);
t_26 = (!t_36);
}
if (t_26) {
return 0;
}
int64_t t_37 = v3;
int64_t t_38 = 5;
int64_t t_39 = t_37 * t_38;
int64_t t_40 = INT64_C(0) + t_39;
tn_arr *r_41 = v0->f5; int64_t l_41 = r_41 ? r_41->len : 0; void *d_41 = r_41 ? r_41->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_39 == (int32_t)t_39 && tn_fits_int(t_40, 2, 5) && tn_fits(t_40, 2, 5, l_41), 1), 1, 1.0)) {
for (v4 = 2; v4 < 5; v4++) {
float t_42 = ((float *)d_41)[(((int64_t)v3 * (int64_t)5) + (int64_t)v4)];
uint8_t t_43 = f__finite_markup_report(t_42);
if ((!t_43)) {
return 0;
}
}
} else {
for (v4 = 2; v4 < 5; v4++) {
tn_arr * t_44 = v0->f5;
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(v3, 5, &t_45), 0)) tn_panic(217, 117121745006, 0, 0);
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(t_45, v4, &t_46), 0)) tn_panic(217, 117121745006, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_44->len, 0)) tn_panic(1, 117121745006, t_47, t_44->len);
float t_48 = ((float *)t_44->p)[t_47];
uint8_t t_49 = f__finite_markup_report(t_48);
if ((!t_49)) {
return 0;
}
}

}

}

}

return 1;
}
static tn_str * f__three_markup_report(tn_arr * v0, int32_t v1) {
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 40,0 } };
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745011, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
tn_str * t_4 = f__six_markup_report(t_3);
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 44,0 } };
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_6), 0)) tn_panic(217, 117121745011, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745011, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
tn_str * t_9 = f__six_markup_report(t_8);
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 44,0 } };
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_11), 0)) tn_panic(217, 117121745011, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745011, t_12, v0->len);
float t_13 = ((float *)v0->p)[t_12];
tn_str * t_14 = f__six_markup_report(t_13);
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 41,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_4, ((tn_str *)&s_5), t_9, ((tn_str *)&s_10), t_14, ((tn_str *)&s_15) }, 7);
return t_16;
}
static inline uint8_t f__commit_good(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t t_1 = v0->len;
if ((t_1 == 0)) {
return 1;
}
int32_t t_2 = v0->len;
if ((t_2 != 40)) {
return 0;
}
int64_t l_3 = v0->len; void *d_3 = (void *)v0->d;
{
for (v1 = 0; v1 < 40; v1++) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 117121745017, t_4, l_3);
int32_t t_5 = (uint8_t)((char *)d_3)[t_4];
v2 = t_5;
uint8_t t_6 = (v2 >= 48);
if (t_6) {
t_6 = (v2 <= 57);
}
uint8_t t_7 = t_6;
if (!t_7) {
uint8_t t_8 = (v2 >= 97);
if (t_8) {
t_8 = (v2 <= 102);
}
t_7 = t_8;
}
uint8_t t_9 = t_7;
if (!t_9) {
uint8_t t_10 = (v2 >= 65);
if (t_10) {
t_10 = (v2 <= 70);
}
t_9 = t_10;
}
if ((!t_9)) {
return 0;
}
}

}

return 1;
}
static tn_str * f_brief(tn_arr * v0, S_markup_shapes_Marks * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_str * v5, tn_enum * v6) {
int32_t v7;
tn_arr * v8;
tn_enum * v9;
S_markup_report_Seen * v10;
S_markup_report_Seen * v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
S_markup_shapes_MarkBox v16;
S_markup_report_Seen * v17;
tn_arr * t_1 = v1->f0;
int32_t t_2 = t_1->len;
v7 = t_2;
uint8_t t_3 = f_frame_good(v0, 0);
uint8_t t_4 = (!t_3);
if (!t_4) {
uint8_t t_5 = f_frames_same(v0, v0, 4);
t_4 = (!t_5);
}
uint8_t t_6 = t_4;
if (!t_6) {
t_6 = (v7 == 0);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v7 > 128);
}
uint8_t t_8 = t_7;
if (!t_8) {
uint8_t t_9 = f_words_good(v2);
t_8 = (!t_9);
}
uint8_t t_10 = t_8;
if (!t_10) {
tn_arr * t_11 = v1->f3;
uint8_t t_12 = f_asks_markup_report(t_11, v2);
t_10 = (!t_12);
}
uint8_t t_13 = t_10;
if (!t_13) {
uint8_t t_14 = f__commit_good(v5);
t_13 = (!t_14);
}
if (t_13) {
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
return ((tn_str *)&s_15);
}
static const struct { int32_t len; char d[194]; } s_16 = { 193, { 78,101,109,105,32,77,65,82,75,85,80,32,47,32,49,10,73,110,118,101,115,116,105,103,97,116,101,32,116,104,101,32,97,110,110,111,116,97,116,101,100,32,103,97,109,101,112,108,97,121,32,114,101,103,105,111,110,32,97,110,100,32,105,109,112,108,101,109,101,110,116,32,116,104,101,32,114,101,113,117,101,115,116,101,100,32,99,111,114,114,101,99,116,105,111,110,46,32,86,101,114,105,102,121,32,97,103,97,105,110,115,116,32,116,104,101,32,111,114,105,103,105,110,97,108,32,102,114,97,109,101,32,97,110,100,32,112,114,111,118,105,100,101,32,97,32,114,101,103,114,101,115,115,105,111,110,32,116,101,115,116,32,119,104,101,114,101,32,97,112,112,108,105,99,97,98,108,101,46,10,70,114,97,109,101,58,32,101,112,111,99,104,61,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_17 = tn_arr_new(1, 8, 117121745028);
#else
tn_arr * t_17 = tn_arr_new(1, 4, 117121745028);
#endif
((tn_str * *)t_17->p)[0] = ((tn_str *)&s_16);
v8 = t_17;
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745029, t_18, v0->len);
uint64_t t_19 = ((uint64_t *)v0->p)[t_18];
tn_str * t_20 = tn_str_u64(t_19);
static const struct { int32_t len; char d[9]; } s_21 = { 8, { 32,115,101,114,105,97,108,61,0 } };
int64_t t_22 = (int64_t)1;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745029, t_22, v0->len);
uint64_t t_23 = ((uint64_t *)v0->p)[t_22];
tn_str * t_24 = tn_str_u64(t_23);
static const struct { int32_t len; char d[13]; } s_25 = { 12, { 32,114,101,115,111,108,117,116,105,111,110,61,0 } };
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745029, t_26, v0->len);
uint64_t t_27 = ((uint64_t *)v0->p)[t_26];
tn_str * t_28 = tn_str_u64(t_27);
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 120,0 } };
int64_t t_30 = (int64_t)3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745029, t_30, v0->len);
uint64_t t_31 = ((uint64_t *)v0->p)[t_30];
tn_str * t_32 = tn_str_u64(t_31);
static const struct { int32_t len; char d[8]; } s_33 = { 7, { 10,84,105,99,107,58,32,0 } };
tn_str * t_34;
int32_t t_35 = v3->len;
uint8_t t_36 = (t_35 > 0);
switch (t_36) {
case INT64_C(1):
{
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v3->len, 0)) tn_panic(1, 117121745029, t_37, v3->len);
uint64_t t_38 = ((uint64_t *)v3->p)[t_37];
tn_str * t_39 = tn_str_u64(t_38);
t_34 = t_39;
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_40 = { 7, { 117,110,107,110,111,119,110,0 } };
t_34 = ((tn_str *)&s_40);
break;
}
}
tn_str * t_41 = tn_concat_n((tn_str *[]){ t_20, ((tn_str *)&s_21), t_24, ((tn_str *)&s_25), t_28, ((tn_str *)&s_29), t_32, ((tn_str *)&s_33), t_34 }, 9);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_41;
static const struct { int32_t len; char d[13]; } s_42 = { 12, { 10,77,97,112,32,105,110,100,101,120,58,32,0 } };
tn_str * t_43;
int32_t t_44 = v4->len;
uint8_t t_45 = (t_44 > 0);
switch (t_45) {
case INT64_C(1):
{
int64_t t_46 = (int64_t)0;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v4->len, 0)) tn_panic(1, 117121745030, t_46, v4->len);
uint64_t t_47 = ((uint64_t *)v4->p)[t_46];
tn_str * t_48 = tn_str_u64(t_47);
t_43 = t_48;
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_49 = { 7, { 117,110,107,110,111,119,110,0 } };
t_43 = ((tn_str *)&s_49);
break;
}
}
static const struct { int32_t len; char d[10]; } s_50 = { 9, { 10,67,111,109,109,105,116,58,32,0 } };
tn_str * t_51;
int32_t t_52 = v5->len;
uint8_t t_53 = (t_52 > 0);
switch (t_53) {
case INT64_C(1):
{
t_51 = v5;
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_54 = { 7, { 117,110,107,110,111,119,110,0 } };
t_51 = ((tn_str *)&s_54);
break;
}
}
tn_str * t_55 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_42), t_43, ((tn_str *)&s_50), t_51 }, 4);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_55;
static const struct { int32_t len; char d[248]; } s_56 = { 247, { 10,67,111,111,114,100,105,110,97,116,101,115,58,32,110,111,114,109,97,108,105,122,101,100,32,105,109,97,103,101,32,115,112,97,99,101,44,32,116,111,112,45,108,101,102,116,32,111,114,105,103,105,110,46,32,65,110,110,111,116,97,116,101,100,32,115,99,114,101,101,110,115,104,111,116,32,105,115,32,97,32,115,101,112,97,114,97,116,101,32,97,116,116,97,99,104,109,101,110,116,59,32,105,102,32,97,98,115,101,110,116,44,32,114,101,113,117,101,115,116,32,105,116,32,105,102,32,110,101,101,100,101,100,46,10,67,111,109,112,111,110,101,110,116,32,100,105,97,103,110,111,115,116,105,99,115,58,32,117,110,97,118,97,105,108,97,98,108,101,46,32,71,80,85,32,112,105,120,101,108,32,111,119,110,101,114,115,104,105,112,58,32,115,101,101,32,97,112,112,101,110,100,101,100,32,114,101,112,111,114,116,32,105,102,32,112,114,101,115,101,110,116,59,32,111,116,104,101,114,119,105,115,101,32,117,110,97,118,97,105,108,97,98,108,101,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_56);
v9 = ((tn_enum *)&tags[1]);
tn_enum * t_57 = v6;
switch (t_57->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_8606e4d2 *)t_57)->f0;
#else
v10 = ((V_867f73ed *)t_57)->f0;
#endif
uint8_t t_58 = f_seen_good(v10, v0);
if (t_58) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc(sizeof(V_8606e4d2));
#else
tn_enum * t_59 = tn_alloc(sizeof(V_867f73ed));
#endif
t_59->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_8606e4d2 *)t_59)->f0 = v10;
#else
((V_867f73ed *)t_59)->f0 = v10;
#endif
v9 = t_59;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
tn_enum * t_60 = v9;
switch (t_60->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_8606e4d2 *)t_60)->f0;
#else
v11 = ((V_867f73ed *)t_60)->f0;
#endif
static const struct { int32_t len; char d[24]; } s_61 = { 23, { 67,97,109,101,114,97,32,114,101,110,100,101,114,45,118,105,101,119,32,101,121,101,61,0 } };
tn_arr * t_62 = v11->f1;
tn_str * t_63 = f__three_markup_report(t_62, 0);
static const struct { int32_t len; char d[9]; } s_64 = { 8, { 32,116,97,114,103,101,116,61,0 } };
tn_arr * t_65 = v11->f1;
tn_str * t_66 = f__three_markup_report(t_65, 3);
static const struct { int32_t len; char d[12]; } s_67 = { 11, { 32,102,111,118,89,40,114,97,100,41,61,0 } };
tn_arr * t_68 = v11->f1;
int64_t t_69 = (int64_t)6;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_68->len, 0)) tn_panic(1, 117121745039, t_69, t_68->len);
float t_70 = ((float *)t_68->p)[t_69];
tn_str * t_71 = f__six_markup_report(t_70);
static const struct { int32_t len; char d[15]; } s_72 = { 14, { 32,111,114,116,104,111,103,114,97,112,104,105,99,61,0 } };
uint8_t t_73 = v11->f2;
tn_str * t_74 = f__yes_markup_report(t_73);
static const struct { int32_t len; char d[2]; } s_75 = { 1, { 10,0 } };
tn_str * t_76 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_61), t_63, ((tn_str *)&s_64), t_66, ((tn_str *)&s_67), t_71, ((tn_str *)&s_72), t_74, ((tn_str *)&s_75) }, 9);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_76;
static const struct { int32_t len; char d[198]; } s_77 = { 197, { 69,67,83,32,99,97,110,100,105,100,97,116,101,115,58,32,112,114,111,106,101,99,116,101,100,32,111,98,106,101,99,116,32,111,114,105,103,105,110,115,32,105,110,32,114,101,103,105,111,110,32,98,111,117,110,100,105,110,103,32,98,111,120,101,115,59,32,109,97,121,32,105,110,99,108,117,100,101,32,111,99,99,108,117,100,101,100,32,111,98,106,101,99,116,115,32,97,110,100,32,111,109,105,116,32,103,101,111,109,101,116,114,121,32,119,105,116,104,32,111,114,105,103,105,110,115,32,111,117,116,115,105,100,101,32,116,104,101,32,109,97,114,107,46,32,73,68,115,32,97,114,101,32,114,117,110,116,105,109,101,45,108,111,99,97,108,44,32,110,111,116,32,112,101,114,115,105,115,116,101,110,116,32,100,111,99,117,109,101,110,116,32,73,68,115,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_77);
uint8_t t_78 = v11->f3;
if (t_78) {
static const struct { int32_t len; char d[31]; } s_79 = { 30, { 67,97,110,100,105,100,97,116,101,32,115,110,97,112,115,104,111,116,32,116,114,117,110,99,97,116,101,100,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_79);
}
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[62]; } s_80 = { 61, { 67,97,109,101,114,97,47,69,67,83,32,99,97,110,100,105,100,97,116,101,115,58,32,117,110,97,118,97,105,108,97,98,108,101,32,111,114,32,102,114,97,109,101,32,115,101,114,105,97,108,32,109,105,115,109,97,116,99,104,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_80);
break;
}
default: __builtin_unreachable();
}
v12 = 0;
v13 = 0;
int32_t t_81 = v7;
tn_side sv0; tn_side_enter(&sv0);
char *m_82 = tn_mark();
int64_t dr_83 = tn_del_in();
{
for (v14 = 0; v14 < t_81; v14++) { tn_release(m_82); tn_del_round(dr_83);
uint8_t t_84 = f_mark_good(v1, v14);
if ((!t_84)) {
static const struct { int32_t len; char d[1]; } s_85 = { 0, { 0 } };
tn_str * t_86 = tn_keep_str(((tn_str *)&s_85), &sv0);
tn_side_exit(&sv0);
tn_str * t_87 = t_86;
tn_del_out(dr_83);
return t_87;
}
tn_arr * t_88 = v1->f1;
int64_t t_89 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)t_88->len, 0)) tn_panic(1, 117121745049, t_89, t_88->len);
int32_t t_90 = ((int32_t *)t_88->p)[t_89];
v15 = t_90;
tn_arr * t_91 = v1->f2;
E_46efb9c3 t_92 = f_bounds_markup_shapes(t_91, v12, v15);
E_46efb9c3 t_93 = t_92;
switch (t_93.tag) {
case INT64_C(0):
{
v16 = t_93.v0_0;
uint8_t t_94 = f_empty_markup_shapes(v16);
uint8_t t_95 = t_94;
if (!t_95) {
tn_arr * t_96 = v1->f3;
int64_t t_97 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)t_96->len, 0)) tn_panic(1, 117121745052, t_97, t_96->len);
tn_str * t_98 = ((tn_str * *)t_96->p)[t_97];
uint8_t t_99 = f_note_good(t_98);
t_95 = (!t_99);
}
if (t_95) {
static const struct { int32_t len; char d[1]; } s_100 = { 0, { 0 } };
tn_str * t_101 = tn_keep_str(((tn_str *)&s_100), &sv0);
tn_side_exit(&sv0);
tn_str * t_102 = t_101;
tn_del_out(dr_83);
return t_102;
}
static const struct { int32_t len; char d[8]; } s_103 = { 7, { 82,101,103,105,111,110,32,0 } };
_Alignas(8) char b_104[72];
tn_str * t_105 = tn_str_int_at(b_104, (v14 + 1));
static const struct { int32_t len; char d[3]; } s_106 = { 2, { 32,40,0 } };
S_0globals * t_107 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_108 = t_107->f30;
tn_arr * t_109 = v1->f0;
int64_t t_110 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)t_109->len, 0)) tn_panic(1, 117121745053, t_110, t_109->len);
int32_t t_111 = ((int32_t *)t_109->p)[t_110];
int64_t t_112 = (int64_t)t_111;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)t_108->len, 0)) tn_panic(1, 117121745053, t_112, t_108->len);
tn_str * t_113 = ((tn_str * *)t_108->p)[t_112];
static const struct { int32_t len; char d[12]; } s_114 = { 11, { 41,58,32,98,111,117,110,100,115,61,91,0 } };
float t_115 = v16.f0;
tn_str * t_116 = f__six_markup_report(t_115);
static const struct { int32_t len; char d[2]; } s_117 = { 1, { 44,0 } };
float t_118 = v16.f1;
tn_str * t_119 = f__six_markup_report(t_118);
static const struct { int32_t len; char d[2]; } s_120 = { 1, { 44,0 } };
float t_121 = v16.f2;
tn_str * t_122 = f__six_markup_report(t_121);
static const struct { int32_t len; char d[2]; } s_123 = { 1, { 44,0 } };
float t_124 = v16.f3;
tn_str * t_125 = f__six_markup_report(t_124);
static const struct { int32_t len; char d[2]; } s_126 = { 1, { 93,0 } };
tn_str * t_127 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_103), t_105, ((tn_str *)&s_106), t_113, ((tn_str *)&s_114), t_116, ((tn_str *)&s_117), t_119, ((tn_str *)&s_120), t_122, ((tn_str *)&s_123), t_125, ((tn_str *)&s_126) }, 13);
tn_str * t_128 = tn_keep_str(t_127, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_128;
tn_arr * t_129 = v1->f0;
int64_t t_130 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)t_129->len, 0)) tn_panic(1, 117121745054, t_130, t_129->len);
int32_t t_131 = ((int32_t *)t_129->p)[t_130];
if ((t_131 == 3)) {
static const struct { int32_t len; char d[8]; } s_132 = { 7, { 32,102,114,111,109,61,40,0 } };
tn_arr * t_133 = v1->f2;
int32_t t_134; if (__builtin_expect(__builtin_mul_overflow(v12, 2, &t_134), 0)) tn_panic(217, 117121745055, 0, 0);
int64_t t_135 = (int64_t)t_134;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)t_133->len, 0)) tn_panic(1, 117121745055, t_135, t_133->len);
float t_136 = ((float *)t_133->p)[t_135];
tn_str * t_137 = f__six_markup_report(t_136);
static const struct { int32_t len; char d[2]; } s_138 = { 1, { 44,0 } };
tn_arr * t_139 = v1->f2;
int32_t t_140; if (__builtin_expect(__builtin_mul_overflow(v12, 2, &t_140), 0)) tn_panic(217, 117121745055, 0, 0);
int32_t t_141; if (__builtin_expect(__builtin_add_overflow(t_140, 1, &t_141), 0)) tn_panic(217, 117121745055, 0, 0);
int64_t t_142 = (int64_t)t_141;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)t_139->len, 0)) tn_panic(1, 117121745055, t_142, t_139->len);
float t_143 = ((float *)t_139->p)[t_142];
tn_str * t_144 = f__six_markup_report(t_143);
static const struct { int32_t len; char d[7]; } s_145 = { 6, { 41,32,116,111,61,40,0 } };
tn_arr * t_146 = v1->f2;
int32_t t_147; if (__builtin_expect(__builtin_mul_overflow(v12, 2, &t_147), 0)) tn_panic(217, 117121745055, 0, 0);
int32_t t_148; if (__builtin_expect(__builtin_add_overflow(t_147, 2, &t_148), 0)) tn_panic(217, 117121745055, 0, 0);
int64_t t_149 = (int64_t)t_148;
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)t_146->len, 0)) tn_panic(1, 117121745055, t_149, t_146->len);
float t_150 = ((float *)t_146->p)[t_149];
tn_str * t_151 = f__six_markup_report(t_150);
static const struct { int32_t len; char d[2]; } s_152 = { 1, { 44,0 } };
tn_arr * t_153 = v1->f2;
int32_t t_154; if (__builtin_expect(__builtin_mul_overflow(v12, 2, &t_154), 0)) tn_panic(217, 117121745055, 0, 0);
int32_t t_155; if (__builtin_expect(__builtin_add_overflow(t_154, 3, &t_155), 0)) tn_panic(217, 117121745055, 0, 0);
int64_t t_156 = (int64_t)t_155;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)t_153->len, 0)) tn_panic(1, 117121745055, t_156, t_153->len);
float t_157 = ((float *)t_153->p)[t_156];
tn_str * t_158 = f__six_markup_report(t_157);
static const struct { int32_t len; char d[2]; } s_159 = { 1, { 41,0 } };
tn_str * t_160 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_132), t_137, ((tn_str *)&s_138), t_144, ((tn_str *)&s_145), t_151, ((tn_str *)&s_152), t_158, ((tn_str *)&s_159) }, 9);
tn_str * t_161 = tn_keep_str(t_160, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_161;
}
static const struct { int32_t len; char d[2]; } s_162 = { 1, { 10,0 } };
tn_str * t_163 = tn_keep_str(((tn_str *)&s_162), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_163;
tn_arr * t_164 = v1->f3;
int64_t t_165 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)t_164->len, 0)) tn_panic(1, 117121745058, t_165, t_164->len);
tn_str * t_166 = ((tn_str * *)t_164->p)[t_165];
uint8_t t_167 = f_says_markup_report(t_166);
if (t_167) {
static const struct { int32_t len; char d[9]; } s_168 = { 8, { 32,32,110,111,116,101,58,32,0 } };
tn_arr * t_169 = v1->f3;
int64_t t_170 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_170 >= (uint64_t)t_169->len, 0)) tn_panic(1, 117121745058, t_170, t_169->len);
tn_str * t_171 = ((tn_str * *)t_169->p)[t_170];
static const struct { int32_t len; char d[2]; } s_172 = { 1, { 10,0 } };
tn_str * t_173 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_168), t_171, ((tn_str *)&s_172) }, 3);
tn_str * t_174 = tn_keep_str(t_173, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_174;
}
tn_enum * t_175 = v9;
switch (t_175->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v17 = ((V_8606e4d2 *)t_175)->f0;
#else
v17 = ((V_867f73ed *)t_175)->f0;
#endif
tn_ks = &sv0; tn_ksd = 0;
int32_t t_176 = f__things_markup_report(v8, v17, v16, v13);
int32_t t_177; if (__builtin_expect(__builtin_add_overflow(v13, t_176, &t_177), 0)) tn_panic(217, 117121745060, 0, 0);
v13 = t_177;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_178 = { 0, { 0 } };
tn_str * t_179 = tn_keep_str(((tn_str *)&s_178), &sv0);
tn_side_exit(&sv0);
tn_str * t_180 = t_179;
tn_del_out(dr_83);
return t_180;
break;
}
default: __builtin_unreachable();
}
int32_t t_181; if (__builtin_expect(__builtin_add_overflow(v12, v15, &t_181), 0)) tn_panic(217, 117121745066, 0, 0);
v12 = t_181;
}
tn_release(m_82); tn_del_round(dr_83);
}
tn_side_exit(&sv0); tn_del_out(dr_83);
static const struct { int32_t len; char d[21]; } s_182 = { 20, { 10,68,101,118,101,108,111,112,101,114,32,99,111,109,109,101,110,116,58,10,0 } };
tn_str * t_183;
uint8_t t_184 = f_says_markup_report(v2);
uint8_t t_185 = t_184;
switch (t_185) {
case INT64_C(1):
{
t_183 = v2;
break;
}
default: {
static const struct { int32_t len; char d[25]; } s_186 = { 24, { 40,110,111,110,101,59,32,115,101,101,32,114,101,103,105,111,110,32,110,111,116,101,115,41,0 } };
t_183 = ((tn_str *)&s_186);
break;
}
}
static const struct { int32_t len; char d[2]; } s_187 = { 1, { 10,0 } };
tn_str * t_188 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_182), t_183, ((tn_str *)&s_187) }, 3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_188;
static const struct { int32_t len; char d[1]; } s_189 = { 0, { 0 } };
tn_str * t_190 = tn_join(v8, ((tn_str *)&s_189));
return t_190;
}
static inline int32_t f__things_markup_report(tn_arr * v0, S_markup_report_Seen * v1, S_markup_shapes_MarkBox v2, int32_t v3) {
int32_t v4;
int32_t v5;
float v6;
float v7;
uint64_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v4 = 0;
tn_arr * t_1 = v1->f4;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v5 = 0; v5 < t_3; v5++) { tn_release(m_4); tn_del_round(dr_5);
tn_arr * t_6 = v1->f5;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v5, 5, &t_7), 0)) tn_panic(217, 117121745075, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 117121745075, t_8, t_6->len);
float t_9 = ((float *)t_6->p)[t_8];
v6 = t_9;
tn_arr * t_10 = v1->f5;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v5, 5, &t_11), 0)) tn_panic(217, 117121745076, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 117121745076, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_10->len, 0)) tn_panic(1, 117121745076, t_13, t_10->len);
float t_14 = ((float *)t_10->p)[t_13];
v7 = t_14;
float t_15 = v2.f0;
uint8_t t_16 = ((uint8_t)tn_lt_f32(v6, t_15));
if (!t_16) {
float t_17 = v2.f2;
t_16 = ((uint8_t)tn_lt_f32(t_17, v6));
}
uint8_t t_18 = t_16;
if (!t_18) {
float t_19 = v2.f1;
t_18 = ((uint8_t)tn_lt_f32(v7, t_19));
}
uint8_t t_20 = t_18;
if (!t_20) {
float t_21 = v2.f3;
t_20 = ((uint8_t)tn_lt_f32(t_21, v7));
}
if (t_20) {
continue;
}
uint8_t t_22 = (v4 >= 32);
if (!t_22) {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t_23), 0)) tn_panic(217, 117121745078, 0, 0);
t_22 = (t_23 >= 128);
}
if (t_22) {
static const struct { int32_t len; char d[28]; } s_24 = { 27, { 32,32,99,97,110,100,105,100,97,116,101,32,108,105,115,116,32,116,114,117,110,99,97,116,101,100,10,0 } };
tn_str * t_25 = tn_keep_str(((tn_str *)&s_24), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_25;
break;
}
v4 = (v4 + 1);
tn_arr * t_26 = v1->f4;
int64_t t_27 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 117121745083, t_27, t_26->len);
uint64_t t_28 = ((uint64_t *)t_26->p)[t_27];
v8 = t_28;
static const struct { int32_t len; char d[10]; } s_29 = { 9, { 32,32,101,110,116,105,116,121,61,0 } };
tn_str * t_30 = tn_str_u64(v8);
static const struct { int32_t len; char d[8]; } s_31 = { 7, { 32,105,110,100,101,120,61,0 } };
tn_str * t_32 = f__low_markup_report(v8);
static const struct { int32_t len; char d[13]; } s_33 = { 12, { 32,103,101,110,101,114,97,116,105,111,110,61,0 } };
tn_str * t_34 = f__high_markup_report(v8);
static const struct { int32_t len; char d[12]; } s_35 = { 11, { 32,116,121,112,101,73,110,100,101,120,61,0 } };
tn_arr * t_36 = v1->f6;
int64_t t_37 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 117121745084, t_37, t_36->len);
int64_t t_38 = ((uint32_t *)t_36->p)[t_37];
_Alignas(8) char b_39[72];
tn_str * t_40 = tn_str_int_at(b_39, t_38);
static const struct { int32_t len; char d[10]; } s_41 = { 9, { 32,115,99,114,101,101,110,61,40,0 } };
tn_str * t_42 = f__six_markup_report(v6);
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 44,0 } };
tn_str * t_44 = f__six_markup_report(v7);
static const struct { int32_t len; char d[16]; } s_45 = { 15, { 41,32,118,105,101,119,80,111,115,105,116,105,111,110,61,0 } };
tn_arr * t_46 = v1->f5;
int32_t t_47; if (__builtin_expect(__builtin_mul_overflow(v5, 5, &t_47), 0)) tn_panic(217, 117121745084, 0, 0);
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(t_47, 2, &t_48), 0)) tn_panic(217, 117121745084, 0, 0);
tn_str * t_49 = f__three_markup_report(t_46, t_48);
static const struct { int32_t len; char d[2]; } s_50 = { 1, { 10,0 } };
tn_str * t_51 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_29), t_30, ((tn_str *)&s_31), t_32, ((tn_str *)&s_33), t_34, ((tn_str *)&s_35), t_40, ((tn_str *)&s_41), t_42, ((tn_str *)&s_43), t_44, ((tn_str *)&s_45), t_49, ((tn_str *)&s_50) }, 15);
tn_str * t_52 = tn_keep_ks(t_51, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_52;
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
if ((v4 == 0)) {
static const struct { int32_t len; char d[61]; } s_53 = { 60, { 32,32,110,111,32,112,114,111,106,101,99,116,101,100,32,111,114,105,103,105,110,115,32,108,105,115,116,101,100,32,40,110,111,116,32,112,114,111,111,102,32,111,102,32,101,109,112,116,121,32,103,101,111,109,101,116,114,121,41,10,0 } };
tn_str * t_54 = tn_keep_str(((tn_str *)&s_53), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_54;
}
return v4;
}
static tn_str * f_owners_markup_report(tn_arr * v0, S_markup_shapes_Marks * v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
int32_t v7;
tn_arr * v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_markup_shapes_MarkRegion * v14;
int32_t v15;
S_markup_shapes_MarkOwner * v16;
int64_t v17;
int32_t v18;
tn_arr * t_1 = v1->f0;
int32_t t_2 = t_1->len;
v7 = t_2;
uint8_t t_3 = (v7 == 0);
if (!t_3) {
t_3 = (v7 > 128);
}
if (t_3) {
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
return ((tn_str *)&s_4);
}
static const struct { int32_t len; char d[51]; } s_5 = { 50, { 10,71,80,85,32,112,105,120,101,108,32,111,119,110,101,114,115,104,105,112,32,40,114,101,110,100,101,114,101,114,45,100,101,99,108,97,114,101,100,32,99,111,118,101,114,97,103,101,58,32,0 } };
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 112,97,114,116,105,97,108,0 } };
static const struct { int32_t len; char d[12]; } s_7 = { 11, { 111,112,97,113,117,101,32,111,110,108,121,0 } };
static const struct { int32_t len; char d[9]; } s_8 = { 8, { 99,111,109,112,108,101,116,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(3, 8, 117121745096);
#else
tn_arr * t_9 = tn_arr_new(3, 4, 117121745096);
#endif
((tn_str * *)t_9->p)[0] = ((tn_str *)&s_6);
((tn_str * *)t_9->p)[1] = ((tn_str *)&s_7);
((tn_str * *)t_9->p)[2] = ((tn_str *)&s_8);
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 117121745096, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
static const struct { int32_t len; char d[54]; } s_12 = { 53, { 41,46,32,78,97,116,105,118,101,32,100,101,112,116,104,32,118,97,108,117,101,115,32,97,114,101,32,100,101,118,105,99,101,32,91,48,44,49,93,44,32,110,111,116,32,109,101,116,114,101,115,46,10,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), t_11, ((tn_str *)&s_12) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_14 = tn_arr_new(1, 8, 117121745096);
#else
tn_arr * t_14 = tn_arr_new(1, 4, 117121745096);
#endif
((tn_str * *)t_14->p)[0] = t_13;
v8 = t_14;
static const struct { int32_t len; char d[10]; } s_15 = { 9, { 114,101,99,116,97,110,103,108,101,0 } };
static const struct { int32_t len; char d[8]; } s_16 = { 7, { 101,108,108,105,112,115,101,0 } };
static const struct { int32_t len; char d[16]; } s_17 = { 15, { 99,108,111,115,101,100,32,102,114,101,101,104,97,110,100,0 } };
static const struct { int32_t len; char d[10]; } s_18 = { 9, { 97,114,114,111,119,32,116,105,112,0 } };
static const struct { int32_t len; char d[16]; } s_19 = { 15, { 111,112,101,110,32,112,101,110,32,98,111,117,110,100,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(5, 8, 117121745097);
#else
tn_arr * t_20 = tn_arr_new(5, 4, 117121745097);
#endif
((tn_str * *)t_20->p)[0] = ((tn_str *)&s_15);
((tn_str * *)t_20->p)[1] = ((tn_str *)&s_16);
((tn_str * *)t_20->p)[2] = ((tn_str *)&s_17);
((tn_str * *)t_20->p)[3] = ((tn_str *)&s_18);
((tn_str * *)t_20->p)[4] = ((tn_str *)&s_19);
v9 = t_20;
tn_arr * t_21 = tn_del_arr_new(0, 1, 8, 5181, 117121745098);
((uint64_t *)t_21->p)[0] = ((uint64_t)UINT64_C(64000000));
v10 = t_21;
v11 = 0;
v12 = 0;
int32_t t_22 = v7;
tn_side sv0; tn_side_enter(&sv0);
char *m_23 = tn_mark();
int64_t dr_24 = tn_del_in();
{
for (v13 = 0; v13 < t_22; v13++) { tn_release(m_23); tn_del_round(dr_24);
tn_arr * t_25 = v1->f0;
int64_t t_26 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 117121745102, t_26, t_25->len);
int32_t t_27 = ((int32_t *)t_25->p)[t_26];
tn_arr * t_28 = v1->f2;
tn_arr * t_29 = v1->f1;
int64_t t_30 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 117121745102, t_30, t_29->len);
int32_t t_31 = ((int32_t *)t_29->p)[t_30];
tn_enum * t_32 = f_region_markup_shapes(v0, t_27, t_28, v11, t_31, v3, v4, v5, v10);
tn_enum * t_33 = t_32;
switch (t_33->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_5efa76b8 *)t_33)->f0;
#else
v14 = ((V_185f21d0 *)t_33)->f0;
#endif
static const struct { int32_t len; char d[8]; } s_34 = { 7, { 82,101,103,105,111,110,32,0 } };
_Alignas(8) char b_35[72];
tn_str * t_36 = tn_str_int_at(b_35, (v13 + 1));
static const struct { int32_t len; char d[7]; } s_37 = { 6, { 32,71,80,85,58,32,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), t_36, ((tn_str *)&s_37) }, 3);
tn_str * t_39 = tn_keep_str(t_38, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_39;
uint8_t t_40 = v14->f4;
if (t_40) {
static const struct { int32_t len; char d[26]; } s_41 = { 25, { 117,110,97,118,97,105,108,97,98,108,101,32,40,119,111,114,107,32,108,105,109,105,116,41,10,0 } };
tn_str * t_42 = tn_keep_str(((tn_str *)&s_41), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_42;
} else {
uint8_t t_43 = v14->f5;
if (t_43) {
static const struct { int32_t len; char d[35]; } s_44 = { 34, { 117,110,97,118,97,105,108,97,98,108,101,32,40,105,110,118,97,108,105,100,32,111,119,110,101,114,32,116,111,107,101,110,41,10,0 } };
tn_str * t_45 = tn_keep_str(((tn_str *)&s_44), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_45;
} else {
int32_t t_46 = v14->f0;
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v9->len, 0)) tn_panic(1, 117121745108, t_47, v9->len);
tn_str * t_48 = ((tn_str * *)v9->p)[t_47];
static const struct { int32_t len; char d[10]; } s_49 = { 9, { 44,32,112,105,120,101,108,115,61,0 } };
int64_t t_50 = v14->f1;
_Alignas(8) char b_51[72];
tn_str * t_52 = tn_str_int_at(b_51, t_50);
static const struct { int32_t len; char d[10]; } s_53 = { 9, { 44,32,110,111,110,69,67,83,61,0 } };
int64_t t_54 = v14->f2;
_Alignas(8) char b_55[72];
tn_str * t_56 = tn_str_int_at(b_55, t_54);
static const struct { int32_t len; char d[14]; } s_57 = { 13, { 44,32,117,110,114,101,115,111,108,118,101,100,61,0 } };
int64_t t_58 = v14->f3;
_Alignas(8) char b_59[72];
tn_str * t_60 = tn_str_int_at(b_59, t_58);
static const struct { int32_t len; char d[2]; } s_61 = { 1, { 10,0 } };
tn_str * t_62 = tn_concat_n((tn_str *[]){ t_48, ((tn_str *)&s_49), t_52, ((tn_str *)&s_53), t_56, ((tn_str *)&s_57), t_60, ((tn_str *)&s_61) }, 8);
tn_str * t_63 = tn_keep_str(t_62, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_63;
tn_arr * t_64 = v14->f6;
int32_t t_65 = t_64->len;
if ((t_65 == 0)) {
static const struct { int32_t len; char d[32]; } s_66 = { 31, { 32,32,110,111,32,114,101,115,111,108,118,101,100,32,69,67,83,32,112,105,120,101,108,32,111,119,110,101,114,115,10,0 } };
tn_str * t_67 = tn_keep_str(((tn_str *)&s_66), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_67;
}
v15 = 0;
tn_arr * t_68 = v14->f6;
tn_arr * t_69 = t_68;
tn_side sv1; tn_side_enter(&sv1);
char *m_70 = tn_mark();
int64_t dr_71 = tn_del_in();
for (int64_t it_69 = 0; it_69 < t_69->len; it_69++) { tn_release(m_70); tn_del_round(dr_71);
v16 = ((S_markup_shapes_MarkOwner * *)t_69->p)[it_69];
uint8_t t_72 = (v15 >= 32);
if (!t_72) {
t_72 = (v12 >= 128);
}
if (t_72) {
static const struct { int32_t len; char d[24]; } s_73 = { 23, { 32,32,111,119,110,101,114,32,108,105,115,116,32,116,114,117,110,99,97,116,101,100,10,0 } };
tn_str * t_74 = tn_keep_str(((tn_str *)&s_73), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_74;
break;
}
v15 = (v15 + 1);
v12 = (v12 + 1);
static const struct { int32_t len; char d[9]; } s_75 = { 8, { 32,32,119,111,114,108,100,61,0 } };
uint64_t t_76 = v16->f0;
tn_str * t_77 = tn_str_u64(t_76);
static const struct { int32_t len; char d[9]; } s_78 = { 8, { 32,101,110,116,105,116,121,61,0 } };
uint64_t t_79 = v16->f1;
tn_str * t_80 = tn_str_u64(t_79);
static const struct { int32_t len; char d[8]; } s_81 = { 7, { 32,105,110,100,101,120,61,0 } };
uint64_t t_82 = v16->f1;
tn_str * t_83 = f__low_markup_report(t_82);
static const struct { int32_t len; char d[13]; } s_84 = { 12, { 32,103,101,110,101,114,97,116,105,111,110,61,0 } };
uint64_t t_85 = v16->f1;
tn_str * t_86 = f__high_markup_report(t_85);
static const struct { int32_t len; char d[9]; } s_87 = { 8, { 32,112,105,120,101,108,115,61,0 } };
int64_t t_88 = v16->f2;
_Alignas(8) char b_89[72];
tn_str * t_90 = tn_str_int_at(b_89, t_88);
tn_str * t_91 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_75), t_77, ((tn_str *)&s_78), t_80, ((tn_str *)&s_81), t_83, ((tn_str *)&s_84), t_86, ((tn_str *)&s_87), t_90 }, 10);
tn_str * t_92 = tn_keep_str(t_91, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_92;
int64_t t_93 = v16->f3;
if ((t_93 > INT64_C(0))) {
static const struct { int32_t len; char d[11]; } s_94 = { 10, { 32,100,101,112,116,104,48,49,61,91,0 } };
float t_95 = v16->f4;
tn_str * t_96 = f__six_markup_report(t_95);
static const struct { int32_t len; char d[2]; } s_97 = { 1, { 44,0 } };
float t_98 = v16->f5;
tn_str * t_99 = f__six_markup_report(t_98);
static const struct { int32_t len; char d[16]; } s_100 = { 15, { 93,32,100,101,112,116,104,83,97,109,112,108,101,115,61,0 } };
int64_t t_101 = v16->f3;
_Alignas(8) char b_102[72];
tn_str * t_103 = tn_str_int_at(b_102, t_101);
tn_str * t_104 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_94), t_96, ((tn_str *)&s_97), t_99, ((tn_str *)&s_100), t_103 }, 6);
tn_str * t_105 = tn_keep_str(t_104, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_105;
}
int32_t t_106 = v6->len;
int32_t t_107; if (__builtin_expect(__builtin_mul_overflow(t_106, 2, &t_107), 0)) tn_panic(217, 117121745120, 0, 0);
int32_t t_108 = v5->len;
if ((t_107 == t_108)) {
v17 = INT64_C(0);
int32_t t_109 = v6->len;
int32_t t_110 = t_109;
int64_t l_111 = v5->len; void *d_111 = (void *)v5->p;
int64_t l_112 = v6->len; void *d_112 = (void *)v6->p;
int64_t t_113 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_113, (int64_t)(0) * 2, ((int64_t)(t_110) - 1) * 2 + 1) && tn_fits(t_113, (int64_t)(0) * 2, ((int64_t)(t_110) - 1) * 2 + 1, l_111) && tn_fits(INT64_C(0), 0, t_110, l_112), 1), 1, 1.0)) {
for (v18 = 0; v18 < t_110; v18++) {
uint64_t t_114 = ((uint64_t *)d_111)[((int64_t)v18 * (int64_t)2)];
uint64_t t_115 = v16->f0;
uint8_t t_116 = (t_114 == t_115);
if (t_116) {
int32_t t_117; if (__builtin_expect(__builtin_mul_overflow(v18, 2, &t_117), 0)) tn_panic(217, 117121745122, 0, 0);
int32_t t_118; if (__builtin_expect(__builtin_add_overflow(t_117, 1, &t_118), 0)) tn_panic(217, 117121745122, 0, 0);
int64_t t_119 = (int64_t)t_118;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)l_111, 0)) tn_panic(1, 117121745122, t_119, l_111);
uint64_t t_120 = ((uint64_t *)d_111)[t_119];
uint64_t t_121 = v16->f1;
t_116 = (t_120 == t_121);
}
if (t_116) {
int64_t t_122 = ((uint32_t *)d_112)[(int64_t)v18];
v17 = (v17 + ((int64_t)t_122));
}
}
} else {
for (v18 = 0; v18 < t_110; v18++) {
int32_t t_123; if (__builtin_expect(__builtin_mul_overflow(v18, 2, &t_123), 0)) tn_panic(217, 117121745122, 0, 0);
int64_t t_124 = (int64_t)t_123;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)l_111, 0)) tn_panic(1, 117121745122, t_124, l_111);
uint64_t t_125 = ((uint64_t *)d_111)[t_124];
uint64_t t_126 = v16->f0;
uint8_t t_127 = (t_125 == t_126);
if (t_127) {
int32_t t_128; if (__builtin_expect(__builtin_mul_overflow(v18, 2, &t_128), 0)) tn_panic(217, 117121745122, 0, 0);
int32_t t_129; if (__builtin_expect(__builtin_add_overflow(t_128, 1, &t_129), 0)) tn_panic(217, 117121745122, 0, 0);
int64_t t_130 = (int64_t)t_129;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_111, 0)) tn_panic(1, 117121745122, t_130, l_111);
uint64_t t_131 = ((uint64_t *)d_111)[t_130];
uint64_t t_132 = v16->f1;
t_127 = (t_131 == t_132);
}
if (t_127) {
int64_t t_133 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)l_112, 0)) tn_panic(1, 117121745122, t_133, l_112);
int64_t t_134 = ((uint32_t *)d_112)[t_133];
v17 = (v17 + ((int64_t)t_134));
}
}

}

static const struct { int32_t len; char d[14]; } s_135 = { 13, { 32,111,112,97,113,117,101,68,114,97,119,115,61,0 } };
_Alignas(8) char b_136[72];
tn_str * t_137 = tn_str_int_at(b_136, v17);
tn_str * t_138 = tn_concat(((tn_str *)&s_135), t_137);
tn_str * t_139 = tn_keep_str(t_138, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_139;
}
static const struct { int32_t len; char d[2]; } s_140 = { 1, { 10,0 } };
tn_str * t_141 = tn_keep_str(((tn_str *)&s_140), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_141;
}
tn_release(m_70); tn_del_round(dr_71);
tn_side_exit(&sv1); tn_del_out(dr_71);
}
}
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_142 = { 0, { 0 } };
tn_str * t_143 = tn_keep_str(((tn_str *)&s_142), &sv0);
tn_side_exit(&sv0);
tn_str * t_144 = t_143;
tn_del_out(dr_24);
return t_144;
break;
}
default: __builtin_unreachable();
}
tn_arr * t_145 = v1->f1;
int64_t t_146 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_146 >= (uint64_t)t_145->len, 0)) tn_panic(1, 117121745131, t_146, t_145->len);
int32_t t_147 = ((int32_t *)t_145->p)[t_146];
int32_t t_148; if (__builtin_expect(__builtin_add_overflow(v11, t_147, &t_148), 0)) tn_panic(217, 117121745131, 0, 0);
v11 = t_148;
}
tn_release(m_23); tn_del_round(dr_24);
}
tn_side_exit(&sv0); tn_del_out(dr_24);
static const struct { int32_t len; char d[1]; } s_149 = { 0, { 0 } };
tn_str * t_150 = tn_join(v8, ((tn_str *)&s_149));
return t_150;
}
static tn_str * f_interface_(tn_arr * v0, S_markup_shapes_Marks * v1, int64_t v2, uint8_t v3, tn_arr * v4, int32_t v5, tn_arr * v6) {
int32_t v7;
tn_arr * v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
tn_arr * t_1 = v1->f0;
int32_t t_2 = t_1->len;
v7 = t_2;
uint8_t t_3 = (v7 == 0);
if (!t_3) {
t_3 = (v7 > 128);
}
if (t_3) {
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
return ((tn_str *)&s_4);
}
static const struct { int32_t len; char d[28]; } s_5 = { 27, { 10,82,109,108,85,105,32,115,117,98,109,105,116,116,101,100,32,103,101,111,109,101,116,114,121,58,32,0 } };
_Alignas(8) char b_6[72];
tn_str * t_7 = tn_str_int_at(b_6, v2);
static const struct { int32_t len; char d[53]; } s_8 = { 52, { 32,100,114,97,119,115,59,32,99,111,110,115,101,114,118,97,116,105,118,101,32,100,114,97,119,32,98,111,117,110,100,115,32,40,110,111,116,32,101,108,101,109,101,110,116,32,73,68,115,41,46,10,0 } };
tn_str * t_9 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), t_7, ((tn_str *)&s_8) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_10 = tn_arr_new(1, 8, 117121745142);
#else
tn_arr * t_10 = tn_arr_new(1, 4, 117121745142);
#endif
((tn_str * *)t_10->p)[0] = t_9;
v8 = t_10;
if (v3) {
static const struct { int32_t len; char d[58]; } s_11 = { 57, { 32,32,66,111,117,110,100,115,32,117,110,99,101,114,116,97,105,110,58,32,99,111,110,115,101,114,118,97,116,105,118,101,108,121,32,99,111,118,101,114,32,116,104,101,32,102,117,108,108,32,102,114,97,109,101,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_11);
}
if ((v5 == 2)) {
static const struct { int32_t len; char d[91]; } s_12 = { 90, { 32,32,76,105,110,101,97,114,32,108,97,121,101,114,32,97,108,112,104,97,58,32,110,97,116,105,118,101,32,85,78,79,82,77,56,32,116,101,120,101,108,115,44,32,114,101,103,105,111,110,32,98,111,117,110,100,105,110,103,32,114,101,99,116,97,110,103,108,101,115,32,40,110,111,116,32,101,108,101,109,101,110,116,32,73,68,115,41,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_12);
} else {
static const struct { int32_t len; char d[23]; } s_13 = { 22, { 32,32,76,105,110,101,97,114,32,108,97,121,101,114,32,97,108,112,104,97,58,32,0 } };
tn_str * t_14;
uint8_t t_15 = (v5 == 1);
switch (t_15) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_16 = { 7, { 112,101,110,100,105,110,103,0 } };
t_14 = ((tn_str *)&s_16);
break;
}
default: {
static const struct { int32_t len; char d[12]; } s_17 = { 11, { 117,110,97,118,97,105,108,97,98,108,101,0 } };
t_14 = ((tn_str *)&s_17);
break;
}
}
static const struct { int32_t len; char d[3]; } s_18 = { 2, { 46,10,0 } };
tn_str * t_19 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_13), t_14, ((tn_str *)&s_18) }, 3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_19;
}
tn_arr * t_20 = tn_del_arr_new(0, 1, 8, 5181, 117121745146);
((uint64_t *)t_20->p)[0] = ((uint64_t)UINT64_C(16000000));
v9 = t_20;
tn_arr * t_21 = tn_del_arr_fill(5, &(uint64_t){ ((uint64_t)UINT64_C(0)) }, 8, 5181, 117121745147);
v10 = t_21;
v11 = 0;
int32_t t_22 = v7;
{
for (v12 = 0; v12 < t_22; v12++) {
tn_arr * t_23 = v1->f0;
int64_t t_24 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 117121745150, t_24, t_23->len);
int32_t t_25 = ((int32_t *)t_23->p)[t_24];
v13 = t_25;
tn_arr * t_26 = v1->f1;
int64_t t_27 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 117121745151, t_27, t_26->len);
int32_t t_28 = ((int32_t *)t_26->p)[t_27];
v14 = t_28;
tn_arr * t_29 = v1->f2;
int32_t t_30 = f_overlaps(v0, v13, t_29, v11, v14, v3, v4);
v15 = t_30;
static const struct { int32_t len; char d[10]; } s_31 = { 9, { 32,32,82,101,103,105,111,110,32,0 } };
_Alignas(8) char b_32[72];
tn_str * t_33 = tn_str_int_at(b_32, (v12 + 1));
static const struct { int32_t len; char d[3]; } s_34 = { 2, { 58,32,0 } };
tn_str * t_35;
uint8_t t_36 = (v15 < 0);
switch (t_36) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_37 = { 7, { 117,110,107,110,111,119,110,0 } };
t_35 = ((tn_str *)&s_37);
break;
}
default: {
tn_str * t_38;
uint8_t t_39 = (v15 > 0);
switch (t_39) {
case INT64_C(1):
{
static const struct { int32_t len; char d[54]; } s_40 = { 53, { 112,111,115,115,105,98,108,101,32,82,109,108,85,105,32,111,118,101,114,108,97,112,59,32,111,112,97,113,117,101,32,111,119,110,101,114,32,109,97,121,32,98,101,32,98,101,104,105,110,100,32,85,73,0 } };
t_38 = ((tn_str *)&s_40);
break;
}
default: {
static const struct { int32_t len; char d[29]; } s_41 = { 28, { 110,111,32,82,109,108,85,105,32,100,114,97,119,32,98,111,117,110,100,115,32,111,118,101,114,108,97,112,0 } };
t_38 = ((tn_str *)&s_41);
break;
}
}
t_35 = t_38;
break;
}
}
static const struct { int32_t len; char d[2]; } s_42 = { 1, { 10,0 } };
tn_str * t_43 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_31), t_33, ((tn_str *)&s_34), t_35, ((tn_str *)&s_42) }, 5);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_43;
if ((v5 == 2)) {
tn_arr * t_44 = v1->f2;
uint8_t t_45 = f_mask_mark(v0, v13, t_44, v11, v14, v6, v9, v10);
if (t_45) {
static const struct { int32_t len; char d[25]; } s_46 = { 24, { 32,32,32,32,65,108,112,104,97,32,98,111,117,110,100,115,32,112,105,120,101,108,115,61,0 } };
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v10->len, 0)) tn_panic(1, 117121745156, t_47, v10->len);
uint64_t t_48 = ((uint64_t *)v10->p)[t_47];
tn_str * t_49 = tn_str_u64(t_48);
static const struct { int32_t len; char d[7]; } s_50 = { 6, { 32,122,101,114,111,61,0 } };
int64_t t_51 = (int64_t)0;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v10->len, 0)) tn_panic(1, 117121745156, t_51, v10->len);
uint64_t t_52 = ((uint64_t *)v10->p)[t_51];
int64_t t_53 = (int64_t)1;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v10->len, 0)) tn_panic(1, 117121745156, t_53, v10->len);
uint64_t t_54 = ((uint64_t *)v10->p)[t_53];
int64_t t_55 = (int64_t)2;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v10->len, 0)) tn_panic(1, 117121745156, t_55, v10->len);
uint64_t t_56 = ((uint64_t *)v10->p)[t_55];
tn_str * t_57 = tn_str_u64(((t_52 - t_54) - t_56));
static const struct { int32_t len; char d[10]; } s_58 = { 9, { 32,112,97,114,116,105,97,108,61,0 } };
int64_t t_59 = (int64_t)1;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v10->len, 0)) tn_panic(1, 117121745156, t_59, v10->len);
uint64_t t_60 = ((uint64_t *)v10->p)[t_59];
tn_str * t_61 = tn_str_u64(t_60);
static const struct { int32_t len; char d[9]; } s_62 = { 8, { 32,111,112,97,113,117,101,61,0 } };
int64_t t_63 = (int64_t)2;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v10->len, 0)) tn_panic(1, 117121745156, t_63, v10->len);
uint64_t t_64 = ((uint64_t *)v10->p)[t_63];
tn_str * t_65 = tn_str_u64(t_64);
static const struct { int32_t len; char d[12]; } s_66 = { 11, { 32,109,97,120,65,108,112,104,97,56,61,0 } };
int64_t t_67 = (int64_t)4;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v10->len, 0)) tn_panic(1, 117121745156, t_67, v10->len);
uint64_t t_68 = ((uint64_t *)v10->p)[t_67];
tn_str * t_69 = tn_str_u64(t_68);
static const struct { int32_t len; char d[12]; } s_70 = { 11, { 32,97,108,112,104,97,83,117,109,56,61,0 } };
int64_t t_71 = (int64_t)3;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v10->len, 0)) tn_panic(1, 117121745156, t_71, v10->len);
uint64_t t_72 = ((uint64_t *)v10->p)[t_71];
tn_str * t_73 = tn_str_u64(t_72);
static const struct { int32_t len; char d[2]; } s_74 = { 1, { 10,0 } };
tn_str * t_75 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_46), t_49, ((tn_str *)&s_50), t_57, ((tn_str *)&s_58), t_61, ((tn_str *)&s_62), t_65, ((tn_str *)&s_66), t_69, ((tn_str *)&s_70), t_73, ((tn_str *)&s_74) }, 13);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_75;
} else {
static const struct { int32_t len; char d[68]; } s_76 = { 67, { 32,32,32,32,65,108,112,104,97,32,98,111,117,110,100,115,32,117,110,97,118,97,105,108,97,98,108,101,32,40,101,109,112,116,121,47,105,110,118,97,108,105,100,32,114,101,103,105,111,110,32,111,114,32,119,111,114,107,32,108,105,109,105,116,41,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_76);
}
}
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(v11, v14, &t_77), 0)) tn_panic(217, 117121745159, 0, 0);
v11 = t_77;
}

}

static const struct { int32_t len; char d[80]; } s_78 = { 79, { 32,32,79,116,104,101,114,32,72,85,68,47,111,118,101,114,108,97,121,115,44,32,116,114,97,110,115,112,97,114,101,110,116,32,115,99,101,110,101,32,97,110,100,32,112,111,115,116,45,112,114,111,99,101,115,115,105,110,103,32,97,114,101,32,110,111,116,32,99,101,114,116,105,102,105,101,100,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_78);
static const struct { int32_t len; char d[1]; } s_79 = { 0, { 0 } };
tn_str * t_80 = tn_join(v8, ((tn_str *)&s_79));
return t_80;
}
static tn_str * f_reactive_markup_report(tn_arr * v0, S_markup_shapes_Marks * v1, tn_arr * v2, int32_t v3, tn_arr * v4) {
int32_t v5;
tn_arr * v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
tn_arr * t_1 = v1->f0;
int32_t t_2 = t_1->len;
v5 = t_2;
uint8_t t_3 = (v5 == 0);
if (!t_3) {
t_3 = (v5 > 128);
}
uint8_t t_4 = t_3;
if (!t_4) {
uint8_t t_5 = f_frame_good(v0, 0);
t_4 = (!t_5);
}
if (t_4) {
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
return ((tn_str *)&s_6);
}
static const struct { int32_t len; char d[107]; } s_7 = { 106, { 10,80,82,73,83,77,65,32,109,111,116,105,111,110,45,114,101,97,99,116,105,118,101,32,109,97,115,107,32,40,99,111,110,115,101,114,118,97,116,105,118,101,32,115,117,112,112,114,101,115,115,105,111,110,32,119,101,105,103,104,116,115,59,32,78,79,84,32,111,112,97,99,105,116,121,44,32,99,111,108,111,117,114,32,99,111,110,116,114,105,98,117,116,105,111,110,32,111,114,32,73,68,115,41,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(1, 8, 117121745170);
#else
tn_arr * t_8 = tn_arr_new(1, 4, 117121745170);
#endif
((tn_str * *)t_8->p)[0] = ((tn_str *)&s_7);
v6 = t_8;
static const struct { int32_t len; char d[45]; } s_9 = { 44, { 32,32,69,110,99,111,100,101,100,32,102,114,97,109,101,45,119,105,100,101,32,112,114,111,118,105,100,101,114,115,58,32,114,105,103,105,100,32,100,114,97,119,115,61,0 } };
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745171, t_10, v2->len);
int64_t t_11 = ((uint32_t *)v2->p)[t_10];
_Alignas(8) char b_12[72];
tn_str * t_13 = tn_str_int_at(b_12, t_11);
static const struct { int32_t len; char d[17]; } s_14 = { 16, { 32,97,110,105,109,97,116,101,100,32,100,114,97,119,115,61,0 } };
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745171, t_15, v2->len);
int64_t t_16 = ((uint32_t *)v2->p)[t_15];
_Alignas(8) char b_17[72];
tn_str * t_18 = tn_str_int_at(b_17, t_16);
static const struct { int32_t len; char d[23]; } s_19 = { 22, { 32,105,109,109,101,100,105,97,116,101,32,109,101,115,104,32,100,114,97,119,115,61,0 } };
int64_t t_20 = (int64_t)2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745171, t_20, v2->len);
int64_t t_21 = ((uint32_t *)v2->p)[t_20];
_Alignas(8) char b_22[72];
tn_str * t_23 = tn_str_int_at(b_22, t_21);
static const struct { int32_t len; char d[16]; } s_24 = { 15, { 32,40,119,97,116,101,114,32,115,117,98,115,101,116,61,0 } };
int64_t t_25 = (int64_t)3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745171, t_25, v2->len);
int64_t t_26 = ((uint32_t *)v2->p)[t_25];
_Alignas(8) char b_27[72];
tn_str * t_28 = tn_str_int_at(b_27, t_26);
static const struct { int32_t len; char d[31]; } s_29 = { 30, { 41,32,101,120,116,101,110,115,105,111,110,32,99,97,108,108,98,97,99,107,115,32,105,110,118,111,107,101,100,61,0 } };
int64_t t_30 = (int64_t)4;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745171, t_30, v2->len);
int64_t t_31 = ((uint32_t *)v2->p)[t_30];
_Alignas(8) char b_32[72];
tn_str * t_33 = tn_str_int_at(b_32, t_31);
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 10,0 } };
tn_str * t_35 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_9), t_13, ((tn_str *)&s_14), t_18, ((tn_str *)&s_19), t_23, ((tn_str *)&s_24), t_28, ((tn_str *)&s_29), t_33, ((tn_str *)&s_34) }, 11);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_35;
if ((v3 != 2)) {
static const struct { int32_t len; char d[18]; } s_36 = { 17, { 32,32,77,97,115,107,32,114,101,97,100,98,97,99,107,58,32,0 } };
tn_str * t_37;
uint8_t t_38 = (v3 == 0);
switch (t_38) {
case INT64_C(1):
{
static const struct { int32_t len; char d[12]; } s_39 = { 11, { 117,110,97,118,97,105,108,97,98,108,101,0 } };
t_37 = ((tn_str *)&s_39);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_40 = { 7, { 112,101,110,100,105,110,103,0 } };
t_37 = ((tn_str *)&s_40);
break;
}
}
static const struct { int32_t len; char d[3]; } s_41 = { 2, { 46,10,0 } };
tn_str * t_42 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_36), t_37, ((tn_str *)&s_41) }, 3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_42;
static const struct { int32_t len; char d[1]; } s_43 = { 0, { 0 } };
tn_str * t_44 = tn_join(v6, ((tn_str *)&s_43));
return t_44;
}
static const struct { int32_t len; char d[117]; } s_45 = { 116, { 32,32,78,97,116,105,118,101,32,114,101,100,45,99,104,97,110,110,101,108,32,85,78,79,82,77,56,59,32,98,111,117,110,100,105,110,103,32,114,101,99,116,97,110,103,108,101,115,44,32,97,114,114,111,119,45,116,105,112,32,53,45,112,105,120,101,108,32,114,97,100,105,117,115,32,98,111,117,110,100,115,44,32,112,101,110,32,98,111,117,110,100,115,32,101,120,112,97,110,100,101,100,32,98,121,32,50,32,112,105,120,101,108,115,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = ((tn_str *)&s_45);
tn_arr * t_46 = tn_del_arr_new(0, 1, 8, 5181, 117121745177);
((uint64_t *)t_46->p)[0] = ((uint64_t)UINT64_C(16000000));
v7 = t_46;
tn_arr * t_47 = tn_del_arr_fill(5, &(uint64_t){ ((uint64_t)UINT64_C(0)) }, 8, 5181, 117121745178);
v8 = t_47;
v9 = 0;
int32_t t_48 = v5;
{
for (v10 = 0; v10 < t_48; v10++) {
static const struct { int32_t len; char d[10]; } s_49 = { 9, { 32,32,82,101,103,105,111,110,32,0 } };
_Alignas(8) char b_50[72];
tn_str * t_51 = tn_str_int_at(b_50, (v10 + 1));
static const struct { int32_t len; char d[3]; } s_52 = { 2, { 58,32,0 } };
tn_str * t_53 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_49), t_51, ((tn_str *)&s_52) }, 3);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_53;
tn_arr * t_54 = v1->f0;
int64_t t_55 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 117121745182, t_55, t_54->len);
int32_t t_56 = ((int32_t *)t_54->p)[t_55];
tn_arr * t_57 = v1->f2;
tn_arr * t_58 = v1->f1;
int64_t t_59 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 117121745182, t_59, t_58->len);
int32_t t_60 = ((int32_t *)t_58->p)[t_59];
uint8_t t_61 = f_mask_mark(v0, t_56, t_57, v9, t_60, v4, v7, v8);
if (t_61) {
static const struct { int32_t len; char d[8]; } s_62 = { 7, { 112,105,120,101,108,115,61,0 } };
int64_t t_63 = (int64_t)0;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v8->len, 0)) tn_panic(1, 117121745183, t_63, v8->len);
uint64_t t_64 = ((uint64_t *)v8->p)[t_63];
tn_str * t_65 = tn_str_u64(t_64);
static const struct { int32_t len; char d[7]; } s_66 = { 6, { 32,122,101,114,111,61,0 } };
int64_t t_67 = (int64_t)0;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v8->len, 0)) tn_panic(1, 117121745183, t_67, v8->len);
uint64_t t_68 = ((uint64_t *)v8->p)[t_67];
int64_t t_69 = (int64_t)1;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v8->len, 0)) tn_panic(1, 117121745183, t_69, v8->len);
uint64_t t_70 = ((uint64_t *)v8->p)[t_69];
int64_t t_71 = (int64_t)2;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v8->len, 0)) tn_panic(1, 117121745183, t_71, v8->len);
uint64_t t_72 = ((uint64_t *)v8->p)[t_71];
tn_str * t_73 = tn_str_u64(((t_68 - t_70) - t_72));
static const struct { int32_t len; char d[15]; } s_74 = { 14, { 32,105,110,116,101,114,109,101,100,105,97,116,101,61,0 } };
int64_t t_75 = (int64_t)1;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v8->len, 0)) tn_panic(1, 117121745183, t_75, v8->len);
uint64_t t_76 = ((uint64_t *)v8->p)[t_75];
tn_str * t_77 = tn_str_u64(t_76);
static const struct { int32_t len; char d[12]; } s_78 = { 11, { 32,115,97,116,117,114,97,116,101,100,61,0 } };
int64_t t_79 = (int64_t)2;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v8->len, 0)) tn_panic(1, 117121745183, t_79, v8->len);
uint64_t t_80 = ((uint64_t *)v8->p)[t_79];
tn_str * t_81 = tn_str_u64(t_80);
static const struct { int32_t len; char d[13]; } s_82 = { 12, { 32,109,97,120,87,101,105,103,104,116,56,61,0 } };
int64_t t_83 = (int64_t)4;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v8->len, 0)) tn_panic(1, 117121745183, t_83, v8->len);
uint64_t t_84 = ((uint64_t *)v8->p)[t_83];
tn_str * t_85 = tn_str_u64(t_84);
static const struct { int32_t len; char d[13]; } s_86 = { 12, { 32,119,101,105,103,104,116,83,117,109,56,61,0 } };
int64_t t_87 = (int64_t)3;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v8->len, 0)) tn_panic(1, 117121745183, t_87, v8->len);
uint64_t t_88 = ((uint64_t *)v8->p)[t_87];
tn_str * t_89 = tn_str_u64(t_88);
static const struct { int32_t len; char d[2]; } s_90 = { 1, { 10,0 } };
tn_str * t_91 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_62), t_65, ((tn_str *)&s_66), t_73, ((tn_str *)&s_74), t_77, ((tn_str *)&s_78), t_81, ((tn_str *)&s_82), t_85, ((tn_str *)&s_86), t_89, ((tn_str *)&s_90) }, 13);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_91;
} else {
static const struct { int32_t len; char d[50]; } s_92 = { 49, { 117,110,97,118,97,105,108,97,98,108,101,32,40,105,110,118,97,108,105,100,47,101,109,112,116,121,32,114,101,103,105,111,110,32,111,114,32,119,111,114,107,32,108,105,109,105,116,41,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = ((tn_str *)&s_92);
}
tn_arr * t_93 = v1->f1;
int64_t t_94 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)t_93->len, 0)) tn_panic(1, 117121745185, t_94, t_93->len);
int32_t t_95 = ((int32_t *)t_93->p)[t_94];
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(v9, t_95, &t_96), 0)) tn_panic(217, 117121745185, 0, 0);
v9 = t_96;
}

}

static const struct { int32_t len; char d[140]; } s_97 = { 139, { 32,32,90,101,114,111,32,119,101,105,103,104,116,32,100,111,101,115,32,110,111,116,32,112,114,111,118,101,32,97,98,115,101,110,99,101,32,111,102,32,116,114,97,110,115,108,117,99,101,110,99,121,46,32,87,97,116,101,114,47,112,97,114,116,105,99,108,101,47,109,97,116,101,114,105,97,108,32,115,111,117,114,99,101,32,73,68,115,32,97,110,100,32,101,120,97,99,116,32,102,105,110,97,108,32,112,105,120,101,108,32,99,111,118,101,114,97,103,101,32,97,114,101,32,110,111,116,32,99,101,114,116,105,102,105,101,100,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = ((tn_str *)&s_97);
static const struct { int32_t len; char d[1]; } s_98 = { 0, { 0 } };
tn_str * t_99 = tn_join(v6, ((tn_str *)&s_98));
return t_99;
}
static inline uint8_t f_effect_name(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t t_1 = v0->len;
uint8_t t_2 = (t_1 == 0);
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 > 64);
}
if (t_2) {
return 0;
}
int32_t t_4 = v0->len;
int32_t t_5 = t_4;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
{
for (v1 = 0; v1 < t_5; v1++) {
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_6, 0)) tn_panic(1, 117121745196, t_7, l_6);
int32_t t_8 = (uint8_t)((char *)d_6)[t_7];
v2 = t_8;
uint8_t t_9 = (v2 >= 97);
if (t_9) {
t_9 = (v2 <= 122);
}
uint8_t t_10 = t_9;
if (!t_10) {
uint8_t t_11 = (v2 >= 65);
if (t_11) {
t_11 = (v2 <= 90);
}
t_10 = t_11;
}
uint8_t t_12 = t_10;
if (!t_12) {
uint8_t t_13 = (v2 >= 48);
if (t_13) {
t_13 = (v2 <= 57);
}
t_12 = t_13;
}
uint8_t t_14 = t_12;
if (!t_14) {
t_14 = (v2 == 95);
}
uint8_t t_15 = t_14;
if (!t_15) {
t_15 = (v2 == 45);
}
if ((!t_15)) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f_effects_good(tn_arr * v0, tn_arr * v1, tn_arr * v2, uint8_t v3, float v4, int32_t v5) {
uint64_t v6;
v6 = ((uint64_t)UINT64_C(16384));
uint8_t t_1 = f_frame_good(v1, 0);
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = f_frames_same(v1, v0, 0);
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (t_4) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745206, t_5, v2->len);
uint64_t t_6 = ((uint64_t *)v2->p)[t_5];
t_4 = (t_6 > UINT64_C(0));
}
uint8_t t_7 = t_4;
if (t_7) {
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745206, t_8, v2->len);
uint64_t t_9 = ((uint64_t *)v2->p)[t_8];
t_7 = (t_9 > UINT64_C(0));
}
uint8_t t_10 = t_7;
if (t_10) {
int64_t t_11 = (int64_t)2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745206, t_11, v2->len);
uint64_t t_12 = ((uint64_t *)v2->p)[t_11];
t_10 = (t_12 > UINT64_C(0));
}
uint8_t t_13 = t_10;
if (t_13) {
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745206, t_14, v2->len);
uint64_t t_15 = ((uint64_t *)v2->p)[t_14];
t_13 = (t_15 > UINT64_C(0));
}
uint8_t t_16 = t_13;
if (t_16) {
int64_t t_17 = (int64_t)2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745206, t_17, v2->len);
uint64_t t_18 = ((uint64_t *)v2->p)[t_17];
t_16 = (t_18 <= v6);
}
uint8_t t_19 = t_16;
if (t_19) {
int64_t t_20 = (int64_t)3;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745206, t_20, v2->len);
uint64_t t_21 = ((uint64_t *)v2->p)[t_20];
t_19 = (t_21 <= v6);
}
uint8_t t_22 = t_19;
if (t_22) {
int64_t t_23 = (int64_t)4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745206, t_23, v2->len);
uint64_t t_24 = ((uint64_t *)v2->p)[t_23];
t_22 = (t_24 <= ((uint64_t)UINT64_C(3)));
}
uint8_t t_25 = t_22;
if (t_25) {
t_25 = (v5 <= 64);
}
uint8_t t_26 = t_25;
if (t_26) {
uint8_t t_27 = (!v3);
if (!t_27) {
uint8_t t_28 = f__finite_markup_report(v4);
t_27 = t_28;
}
t_26 = t_27;
}
return t_26;
}
static tn_str * f_effects_markup_report(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, tn_arr * v4, tn_arr * v5) {
tn_arr * v6;
int32_t v7;
int32_t v8;
static const struct { int32_t len; char d[121]; } s_1 = { 120, { 10,80,82,73,83,77,65,32,112,114,105,109,97,114,121,45,99,97,109,101,114,97,32,101,120,101,99,117,116,105,111,110,32,40,102,114,97,109,101,45,119,105,100,101,32,67,80,85,32,101,110,99,111,100,105,110,103,32,101,118,105,100,101,110,99,101,59,32,78,79,84,32,109,101,97,115,117,114,101,100,32,112,105,120,101,108,32,99,111,110,116,114,105,98,117,116,105,111,110,32,111,114,32,71,80,85,32,99,111,109,112,108,101,116,105,111,110,41,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(1, 8, 117121745210);
#else
tn_arr * t_2 = tn_arr_new(1, 4, 117121745210);
#endif
((tn_str * *)t_2->p)[0] = ((tn_str *)&s_1);
v6 = t_2;
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 32,32,118,105,101,119,61,0 } };
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 117121745211, t_4, v1->len);
uint64_t t_5 = ((uint64_t *)v1->p)[t_4];
tn_str * t_6 = tn_str_u64(t_5);
static const struct { int32_t len; char d[11]; } s_7 = { 10, { 32,115,101,113,117,101,110,99,101,61,0 } };
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 117121745211, t_8, v1->len);
uint64_t t_9 = ((uint64_t *)v1->p)[t_8];
tn_str * t_10 = tn_str_u64(t_9);
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 32,115,99,101,110,101,61,0 } };
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 117121745211, t_12, v1->len);
uint64_t t_13 = ((uint64_t *)v1->p)[t_12];
tn_str * t_14 = tn_str_u64(t_13);
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 120,0 } };
int64_t t_16 = (int64_t)3;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 117121745211, t_16, v1->len);
uint64_t t_17 = ((uint64_t *)v1->p)[t_16];
tn_str * t_18 = tn_str_u64(t_17);
static const struct { int32_t len; char d[9]; } s_19 = { 8, { 32,111,117,116,112,117,116,61,0 } };
int64_t t_20 = (int64_t)2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745211, t_20, v0->len);
uint64_t t_21 = ((uint64_t *)v0->p)[t_20];
tn_str * t_22 = tn_str_u64(t_21);
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 120,0 } };
int64_t t_24 = (int64_t)3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745211, t_24, v0->len);
uint64_t t_25 = ((uint64_t *)v0->p)[t_24];
tn_str * t_26 = tn_str_u64(t_25);
static const struct { int32_t len; char d[10]; } s_27 = { 9, { 32,113,117,97,108,105,116,121,61,0 } };
int64_t t_28 = (int64_t)4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 117121745211, t_28, v1->len);
uint64_t t_29 = ((uint64_t *)v1->p)[t_28];
tn_str * t_30 = tn_str_u64(t_29);
tn_str * t_31 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), t_6, ((tn_str *)&s_7), t_10, ((tn_str *)&s_11), t_14, ((tn_str *)&s_15), t_18, ((tn_str *)&s_19), t_22, ((tn_str *)&s_23), t_26, ((tn_str *)&s_27), t_30 }, 14);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_31;
static const struct { int32_t len; char d[13]; } s_32 = { 12, { 32,115,99,101,110,101,82,101,97,100,121,61,0 } };
int64_t t_33 = (int64_t)0;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745212, t_33, v2->len);
uint8_t t_34 = ((tn_u8 *)v2->p)[t_33];
tn_str * t_35 = f__yes_markup_report(t_34);
static const struct { int32_t len; char d[6]; } s_36 = { 5, { 32,72,68,82,61,0 } };
int64_t t_37 = (int64_t)1;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745212, t_37, v2->len);
uint8_t t_38 = ((tn_u8 *)v2->p)[t_37];
tn_str * t_39 = f__yes_markup_report(t_38);
static const struct { int32_t len; char d[19]; } s_40 = { 18, { 32,99,111,109,112,111,115,105,116,101,69,110,99,111,100,101,100,61,0 } };
int64_t t_41 = (int64_t)2;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745212, t_41, v2->len);
uint8_t t_42 = ((tn_u8 *)v2->p)[t_41];
tn_str * t_43 = f__yes_markup_report(t_42);
static const struct { int32_t len; char d[23]; } s_44 = { 22, { 10,32,32,116,111,110,101,77,97,112,112,105,110,103,69,110,99,111,100,101,100,61,0 } };
int64_t t_45 = (int64_t)3;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745212, t_45, v2->len);
uint8_t t_46 = ((tn_u8 *)v2->p)[t_45];
tn_str * t_47 = f__yes_markup_report(t_46);
static const struct { int32_t len; char d[24]; } s_48 = { 23, { 32,109,97,110,117,97,108,69,120,112,111,115,117,114,101,69,110,99,111,100,101,100,61,0 } };
int64_t t_49 = (int64_t)4;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745212, t_49, v2->len);
uint8_t t_50 = ((tn_u8 *)v2->p)[t_49];
tn_str * t_51 = f__yes_markup_report(t_50);
tn_str * t_52 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_32), t_35, ((tn_str *)&s_36), t_39, ((tn_str *)&s_40), t_43, ((tn_str *)&s_44), t_47, ((tn_str *)&s_48), t_51 }, 10);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_52;
int64_t t_53 = (int64_t)4;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745213, t_53, v2->len);
uint8_t t_54 = ((tn_u8 *)v2->p)[t_53];
if (t_54) {
static const struct { int32_t len; char d[5]; } s_55 = { 4, { 32,69,86,61,0 } };
tn_str * t_56 = f_general(((double)v3));
tn_str * t_57 = tn_concat(((tn_str *)&s_55), t_56);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_57;
}
static const struct { int32_t len; char d[19]; } s_58 = { 18, { 32,99,111,109,112,111,115,105,116,111,114,80,97,115,115,101,115,61,0 } };
int64_t t_59 = (int64_t)5;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v1->len, 0)) tn_panic(1, 117121745214, t_59, v1->len);
uint64_t t_60 = ((uint64_t *)v1->p)[t_59];
tn_str * t_61 = tn_str_u64(t_60);
static const struct { int32_t len; char d[16]; } s_62 = { 15, { 32,103,114,97,112,104,70,97,108,108,98,97,99,107,61,0 } };
int64_t t_63 = (int64_t)5;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745214, t_63, v2->len);
uint8_t t_64 = ((tn_u8 *)v2->p)[t_63];
tn_str * t_65 = f__yes_markup_report(t_64);
static const struct { int32_t len; char d[19]; } s_66 = { 18, { 32,114,101,97,99,116,105,118,101,65,99,99,101,112,116,101,100,61,0 } };
int64_t t_67 = (int64_t)6;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745214, t_67, v2->len);
uint8_t t_68 = ((tn_u8 *)v2->p)[t_67];
tn_str * t_69 = f__yes_markup_report(t_68);
static const struct { int32_t len; char d[19]; } s_70 = { 18, { 32,118,101,108,111,99,105,116,121,65,99,99,101,112,116,101,100,61,0 } };
int64_t t_71 = (int64_t)7;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745214, t_71, v2->len);
uint8_t t_72 = ((tn_u8 *)v2->p)[t_71];
tn_str * t_73 = f__yes_markup_report(t_72);
static const struct { int32_t len; char d[2]; } s_74 = { 1, { 10,0 } };
tn_str * t_75 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_58), t_61, ((tn_str *)&s_62), t_65, ((tn_str *)&s_66), t_69, ((tn_str *)&s_70), t_73, ((tn_str *)&s_74) }, 9);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_75;
int32_t t_76 = v4->len;
int32_t t_77 = t_76;
{
for (v7 = 0; v7 < t_77; v7++) {
int64_t t_78 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v4->len, 0)) tn_panic(1, 117121745216, t_78, v4->len);
tn_str * t_79 = ((tn_str * *)v4->p)[t_78];
uint8_t t_80 = f_effect_name(t_79);
if ((!t_80)) {
static const struct { int32_t len; char d[1]; } s_81 = { 0, { 0 } };
return ((tn_str *)&s_81);
}
int64_t t_82 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v5->len, 0)) tn_panic(1, 117121745217, t_82, v5->len);
int32_t t_83 = ((tn_u8 *)v5->p)[t_82];
v8 = t_83;
static const struct { int32_t len; char d[3]; } s_84 = { 2, { 32,32,0 } };
int64_t t_85 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v4->len, 0)) tn_panic(1, 117121745218, t_85, v4->len);
tn_str * t_86 = ((tn_str * *)v4->p)[t_85];
static const struct { int32_t len; char d[12]; } s_87 = { 11, { 58,32,97,117,116,104,111,114,101,100,61,0 } };
tn_str * t_88 = f__yes_markup_report(((v8 & 1) != 0));
static const struct { int32_t len; char d[12]; } s_89 = { 11, { 32,114,101,113,117,101,115,116,101,100,61,0 } };
tn_str * t_90 = f__yes_markup_report(((v8 & 2) != 0));
static const struct { int32_t len; char d[11]; } s_91 = { 10, { 32,112,114,101,112,97,114,101,100,61,0 } };
tn_str * t_92 = f__yes_markup_report(((v8 & 4) != 0));
static const struct { int32_t len; char d[10]; } s_93 = { 9, { 32,101,110,99,111,100,101,100,61,0 } };
tn_str * t_94 = f__yes_markup_report(((v8 & 8) != 0));
static const struct { int32_t len; char d[11]; } s_95 = { 10, { 32,100,101,103,114,97,100,101,100,61,0 } };
tn_str * t_96 = f__yes_markup_report(((v8 & 16) != 0));
static const struct { int32_t len; char d[2]; } s_97 = { 1, { 10,0 } };
tn_str * t_98 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_84), t_86, ((tn_str *)&s_87), t_88, ((tn_str *)&s_89), t_90, ((tn_str *)&s_91), t_92, ((tn_str *)&s_93), t_94, ((tn_str *)&s_95), t_96, ((tn_str *)&s_97) }, 13);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = t_98;
}

}

int64_t t_99 = (int64_t)8;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745220, t_99, v2->len);
uint8_t t_100 = ((tn_u8 *)v2->p)[t_99];
if (t_100) {
static const struct { int32_t len; char d[48]; } s_101 = { 47, { 32,32,69,102,102,101,99,116,32,108,105,115,116,32,116,114,117,110,99,97,116,101,100,32,111,114,32,105,110,118,97,108,105,100,32,73,68,32,111,109,105,116,116,101,100,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = ((tn_str *)&s_101);
}
static const struct { int32_t len; char d[86]; } s_102 = { 85, { 32,32,69,102,102,101,99,116,115,32,99,97,110,32,115,104,97,114,101,32,97,32,99,111,109,112,111,115,105,116,101,32,112,97,115,115,59,32,110,111,32,112,101,114,45,114,101,103,105,111,110,32,101,102,102,101,99,116,32,97,116,116,114,105,98,117,116,105,111,110,32,105,115,32,99,101,114,116,105,102,105,101,100,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((tn_str * *)v6->p)[v6->len++] = ((tn_str *)&s_102);
static const struct { int32_t len; char d[1]; } s_103 = { 0, { 0 } };
tn_str * t_104 = tn_join(v6, ((tn_str *)&s_103));
return t_104;
}
static tn_str * f_label(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 5175, 117121745231);
v1 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = 64 < t_2 ? 64 : t_2;
int32_t t_4 = t_3;
{
for (v2 = 0; v2 < t_4; v2++) {
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745233, t_5, v0->len);
int32_t t_6 = (uint8_t)v0->d[t_5];
v3 = t_6;
int32_t t_7;
uint8_t t_8 = (v3 < 32);
if (!t_8) {
t_8 = (v3 == 34);
}
uint8_t t_9 = t_8;
switch (t_9) {
case INT64_C(1):
{
t_7 = 63;
break;
}
default: {
t_7 = v3;
break;
}
}
if (__builtin_expect((uint8_t)t_7 != t_7, 0)) tn_panic(17, 117121745234, t_7, 1);
tn_del_alive(v1, 0, 117121745234);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 1);
((tn_u8 *)v1->p)[v1->len++] = t_7;
}

}

tn_str * t_10;
int32_t t_11 = v1->len;
uint8_t t_12 = (t_11 == 0);
switch (t_12) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_13 = { 7, { 117,110,110,97,109,101,100,0 } };
t_10 = ((tn_str *)&s_13);
break;
}
default: {
tn_str * t_14 = tn_str_bytes(v1);
t_10 = t_14;
break;
}
}
return t_10;
}
static tn_arr * f_parts_markup_report(tn_arr * v0, tn_arr * v1) {
tn_map * v2;
tn_arr * v3;
int32_t v4;
double v5;
tn_str * v6;
int32_t v7;
S_markup_report_FramePart * v8;
S_markup_report_FramePart * v9;
tn_map * t_1 = tn_map_new(0);
v2 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 117121745247);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 117121745247);
#endif
v3 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
{
for (v4 = 0; v4 < t_4; v4++) { tn_release(m_5); tn_del_round(dr_6);
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 117121745249, t_7, v1->len);
double t_8 = ((double *)v1->p)[t_7];
v5 = t_8;
uint8_t t_9 = (v5 >= (0.0));
if (t_9) {
t_9 = (v5 < (10000000.0));
}
if ((!t_9)) {
continue;
}
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 117121745251, t_10, v0->len);
tn_str * t_11 = ((tn_str * *)v0->p)[t_10];
tn_str * t_12 = f_label(t_11);
v6 = t_12;
int32_t *p_13 = tn_map_find(v2, (int64_t)v6, 1);
int32_t t_14 = p_13 ? *p_13 : (-1);
v7 = t_14;
if ((v7 >= 0)) {
int64_t t_15 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 117121745253, t_15, v3->len);
S_markup_report_FramePart * t_16 = ((S_markup_report_FramePart * *)v3->p)[t_15];
double t_17 = t_16->f1;
t_16->f1 = (t_17 + v5);
} else {
int32_t t_18 = v3->len;
*(int32_t *)tn_map_put_in(v2, (int64_t)v6, 1, &sv0) = t_18;
tn_str * t_19 = tn_keep_str(v6, &sv0);
S_markup_report_FramePart * t_20 = tn_alloc_in(&sv0, sizeof(S_markup_report_FramePart));
t_20->f0 = t_19;
t_20->f1 = v5;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((S_markup_report_FramePart * *)v3->p)[v3->len++] = t_20;
}
}
tn_release(m_5); tn_del_round(dr_6);
}
tn_side_exit(&sv0); tn_del_out(dr_6);
tn_arr *x_21 = v3;
int64_t n_21 = x_21->len;
S_markup_report_FramePart * *p_21 = x_21->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_21 = tn_arr_new(n_21, 8, 117121745259);
#else
tn_arr *t_21 = tn_arr_new(n_21, 4, 117121745259);
#endif
tn_str * *o_21 = t_21->p;
struct c_mesh_reduce_283 c_mesh_reduce_283 = { p_21, o_21 };
if (tn_par(w_mesh_reduce_267, &c_mesh_reduce_283, sizeof c_mesh_reduce_283, n_21, 6, 0)) {
} else {
for (int64_t i_21 = 0; i_21 < n_21; i_21++) {
v8 = p_21[i_21];
tn_str * t_22 = v8->f0;
o_21[i_21] = t_22;
}
}
#if __SIZEOF_POINTER__ == 8
tn_sort_keys(x_21, 8, t_21, 10);
#else
tn_sort_keys(x_21, 4, t_21, 10);
#endif
tn_arr *x_23 = v3;
int64_t n_23 = x_23->len;
S_markup_report_FramePart * *p_23 = x_23->p;
tn_arr *t_23 = tn_arr_new(n_23, 8, 117121745260);
double *o_23 = t_23->p;
struct c_mesh_reduce_284 c_mesh_reduce_284 = { p_23, o_23 };
if (tn_par(w_mesh_reduce_268, &c_mesh_reduce_284, sizeof c_mesh_reduce_284, n_23, 7, 0)) {
} else {
for (int64_t i_23 = 0; i_23 < n_23; i_23++) {
v9 = p_23[i_23];
double t_24 = v9->f1;
o_23[i_23] = (- t_24);
}
}
#if __SIZEOF_POINTER__ == 8
tn_sort_keys(x_23, 8, t_23, 9);
#else
tn_sort_keys(x_23, 4, t_23, 9);
#endif
tn_arr * t_25;
int32_t t_26 = v3->len;
uint8_t t_27 = (t_26 > 64);
switch (t_27) {
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_28 = tn_arr_slice(v3, 0, (int64_t)64, 8, -1, 117121745261);
#else
tn_arr * t_28 = tn_arr_slice(v3, 0, (int64_t)64, 4, -1, 117121745261);
#endif
t_25 = t_28;
break;
}
default: {
t_25 = v3;
break;
}
}
return t_25;
}
static tn_str * f__ms_markup_report(double v0) {
tn_str * t_1 = f_fixed_answer(v0, 3);
return t_1;
}
static tn_str * f_time_markup_report(uint64_t v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, double v5, tn_arr * v6, tn_arr * v7) {
tn_arr * v8;
double v9;
double v10;
int32_t v11;
int32_t v12;
static const struct { int32_t len; char d[42]; } s_1 = { 41, { 10,80,101,114,102,111,114,109,97,110,99,101,32,111,102,32,116,104,101,32,109,97,114,107,101,100,32,102,114,97,109,101,32,40,115,101,114,105,97,108,32,0 } };
tn_str * t_2 = tn_str_u64(v0);
tn_str * t_3;
int32_t t_4 = v1->len;
uint8_t t_5 = (t_4 > 0);
switch (t_5) {
case INT64_C(1):
{
static const struct { int32_t len; char d[3]; } s_6 = { 2, { 44,32,0 } };
tn_str * t_7 = tn_concat(((tn_str *)&s_6), v1);
t_3 = t_7;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
t_3 = ((tn_str *)&s_8);
break;
}
}
static const struct { int32_t len; char d[39]; } s_9 = { 38, { 59,32,112,97,117,115,101,100,32,102,114,97,109,101,44,32,115,97,109,101,32,115,99,101,110,101,32,97,110,100,32,118,105,101,119,41,58,10,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_2, t_3, ((tn_str *)&s_9) }, 4);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(1, 8, 117121745268);
#else
tn_arr * t_11 = tn_arr_new(1, 4, 117121745268);
#endif
((tn_str * *)t_11->p)[0] = t_10;
v8 = t_11;
v9 = (0.0);
tn_arr * t_12 = v3;
int32_t t_13 = t_12->len;
for (int64_t it_12 = 0; it_12 < t_13; it_12++) {
v10 = ((double *)t_12->p)[it_12];
v9 = (v9 + v10);
}


static const struct { int32_t len; char d[22]; } s_14 = { 21, { 67,80,85,32,114,101,110,100,101,114,32,115,101,99,116,105,111,110,115,58,32,0 } };
tn_str * t_15 = f__ms_markup_report(v9);
static const struct { int32_t len; char d[23]; } s_16 = { 22, { 32,109,115,32,116,111,116,97,108,44,32,100,114,97,119,32,99,97,108,108,115,32,0 } };
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v4->len, 0)) tn_panic(1, 117121745271, t_17, v4->len);
int64_t t_18 = ((uint32_t *)v4->p)[t_17];
_Alignas(8) char b_19[72];
tn_str * t_20 = tn_str_int_at(b_19, t_18);
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 10,0 } };
tn_str * t_22 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_14), t_15, ((tn_str *)&s_16), t_20, ((tn_str *)&s_21) }, 5);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_22;
int32_t t_23 = v2->len;
int32_t t_24 = t_23;
tn_side sv0; tn_side_enter(&sv0);
char *m_25 = tn_mark();
int64_t dr_26 = tn_del_in();
{
for (v11 = 0; v11 < t_24; v11++) { tn_release(m_25); tn_del_round(dr_26);
static const struct { int32_t len; char d[7]; } s_27 = { 6, { 32,32,99,112,117,32,0 } };
int64_t t_28 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 117121745272, t_28, v2->len);
tn_str * t_29 = ((tn_str * *)v2->p)[t_28];
static const struct { int32_t len; char d[2]; } s_30 = { 1, { 32,0 } };
int64_t t_31 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v3->len, 0)) tn_panic(1, 117121745272, t_31, v3->len);
double t_32 = ((double *)v3->p)[t_31];
tn_str * t_33 = f__ms_markup_report(t_32);
static const struct { int32_t len; char d[5]; } s_34 = { 4, { 32,109,115,10,0 } };
tn_str * t_35 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_27), t_29, ((tn_str *)&s_30), t_33, ((tn_str *)&s_34) }, 5);
tn_str * t_36 = tn_keep_str(t_35, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv0);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv0);
#endif
((tn_str * *)v8->p)[v8->len++] = t_36;
}
tn_release(m_25); tn_del_round(dr_26);
}
tn_side_exit(&sv0); tn_del_out(dr_26);
if (((uint8_t)tn_lt_f64(v5, (0.0)))) {
static const struct { int32_t len; char d[55]; } s_37 = { 54, { 71,80,85,32,112,97,115,115,32,116,105,109,101,108,105,110,101,58,32,117,110,97,118,97,105,108,97,98,108,101,32,102,111,114,32,116,104,105,115,32,102,114,97,109,101,47,98,97,99,107,101,110,100,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_37);
} else {
static const struct { int32_t len; char d[16]; } s_38 = { 15, { 71,80,85,32,102,114,97,109,101,32,115,112,97,110,32,0 } };
tn_str * t_39 = f__ms_markup_report(v5);
static const struct { int32_t len; char d[6]; } s_40 = { 5, { 32,109,115,44,32,0 } };
int64_t t_41 = (int64_t)1;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v4->len, 0)) tn_panic(1, 117121745275, t_41, v4->len);
int64_t t_42 = ((uint32_t *)v4->p)[t_41];
_Alignas(8) char b_43[72];
tn_str * t_44 = tn_str_int_at(b_43, t_42);
static const struct { int32_t len; char d[10]; } s_45 = { 9, { 32,101,110,99,111,100,101,114,115,0 } };
tn_str * t_46;
int64_t t_47 = (int64_t)2;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v4->len, 0)) tn_panic(1, 117121745275, t_47, v4->len);
int64_t t_48 = ((uint32_t *)v4->p)[t_47];
uint8_t t_49 = (t_48 > INT64_C(0));
switch (t_49) {
case INT64_C(1):
{
static const struct { int32_t len; char d[24]; } s_50 = { 23, { 44,32,115,111,109,101,32,101,110,99,111,100,101,114,115,32,100,114,111,112,112,101,100,0 } };
t_46 = ((tn_str *)&s_50);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_51 = { 0, { 0 } };
t_46 = ((tn_str *)&s_51);
break;
}
}
static const struct { int32_t len; char d[27]; } s_52 = { 26, { 32,40,112,97,115,115,32,116,105,109,101,115,32,99,97,110,32,111,118,101,114,108,97,112,41,10,0 } };
tn_str * t_53 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_38), t_39, ((tn_str *)&s_40), t_44, ((tn_str *)&s_45), t_46, ((tn_str *)&s_52) }, 7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = t_53;
int32_t t_54 = v6->len;
int32_t t_55 = t_54;
tn_side sv1; tn_side_enter(&sv1);
char *m_56 = tn_mark();
int64_t dr_57 = tn_del_in();
{
for (v12 = 0; v12 < t_55; v12++) { tn_release(m_56); tn_del_round(dr_57);
static const struct { int32_t len; char d[7]; } s_58 = { 6, { 32,32,103,112,117,32,0 } };
int64_t t_59 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v6->len, 0)) tn_panic(1, 117121745276, t_59, v6->len);
tn_str * t_60 = ((tn_str * *)v6->p)[t_59];
static const struct { int32_t len; char d[2]; } s_61 = { 1, { 32,0 } };
int64_t t_62 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v7->len, 0)) tn_panic(1, 117121745276, t_62, v7->len);
double t_63 = ((double *)v7->p)[t_62];
tn_str * t_64 = f__ms_markup_report(t_63);
static const struct { int32_t len; char d[5]; } s_65 = { 4, { 32,109,115,10,0 } };
tn_str * t_66 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_58), t_60, ((tn_str *)&s_61), t_64, ((tn_str *)&s_65) }, 5);
tn_str * t_67 = tn_keep_str(t_66, &sv1);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 8, &sv1);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, 4, &sv1);
#endif
((tn_str * *)v8->p)[v8->len++] = t_67;
}
tn_release(m_56); tn_del_round(dr_57);
}
tn_side_exit(&sv1); tn_del_out(dr_57);
}
static const struct { int32_t len; char d[97]; } s_68 = { 96, { 79,118,101,114,100,114,97,119,58,32,110,111,116,32,109,101,97,115,117,114,101,100,46,32,80,101,114,45,101,110,116,105,116,121,32,99,111,110,116,114,105,98,117,116,111,114,115,58,32,115,101,101,32,71,80,85,32,112,105,120,101,108,32,111,119,110,101,114,115,104,105,112,32,40,112,105,120,101,108,115,44,32,111,112,97,113,117,101,68,114,97,119,115,41,46,10,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 8);
#else
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
#endif
((tn_str * *)v8->p)[v8->len++] = ((tn_str *)&s_68);
static const struct { int32_t len; char d[1]; } s_69 = { 0, { 0 } };
tn_str * t_70 = tn_join(v8, ((tn_str *)&s_69));
return t_70;
}
static inline uint8_t f_frame_good(tn_arr * v0, int32_t v1) {
uint64_t v2;
v2 = ((uint64_t)INT64_C(16384));
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783138, t_1, v0->len);
uint64_t t_2 = ((uint64_t *)v0->p)[t_1];
uint8_t t_3 = (t_2 > UINT64_C(0));
if (t_3) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 69524783138, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783138, t_5, v0->len);
uint64_t t_6 = ((uint64_t *)v0->p)[t_5];
t_3 = (t_6 > UINT64_C(0));
}
uint8_t t_7 = t_3;
if (t_7) {
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_8), 0)) tn_panic(217, 69524783138, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783138, t_9, v0->len);
uint64_t t_10 = ((uint64_t *)v0->p)[t_9];
t_7 = (t_10 > UINT64_C(0));
}
uint8_t t_11 = t_7;
if (t_11) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_12), 0)) tn_panic(217, 69524783138, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783138, t_13, v0->len);
uint64_t t_14 = ((uint64_t *)v0->p)[t_13];
t_11 = (t_14 > UINT64_C(0));
}
uint8_t t_15 = t_11;
if (t_15) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_16), 0)) tn_panic(217, 69524783138, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783138, t_17, v0->len);
uint64_t t_18 = ((uint64_t *)v0->p)[t_17];
t_15 = (t_18 <= v2);
}
uint8_t t_19 = t_15;
if (t_19) {
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_20), 0)) tn_panic(217, 69524783138, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783138, t_21, v0->len);
uint64_t t_22 = ((uint64_t *)v0->p)[t_21];
t_19 = (t_22 <= v2);
}
return t_19;
}
static inline uint8_t f_frames_same(tn_arr * v0, tn_arr * v1, int32_t v2) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783141, t_1, v0->len);
uint64_t t_2 = ((uint64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 69524783141, t_3, v1->len);
uint64_t t_4 = ((uint64_t *)v1->p)[t_3];
uint8_t t_5 = (t_2 == t_4);
if (t_5) {
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783141, t_6, v0->len);
uint64_t t_7 = ((uint64_t *)v0->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_8), 0)) tn_panic(217, 69524783141, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 69524783141, t_9, v1->len);
uint64_t t_10 = ((uint64_t *)v1->p)[t_9];
t_5 = (t_7 == t_10);
}
uint8_t t_11 = t_5;
if (t_11) {
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783141, t_12, v0->len);
uint64_t t_13 = ((uint64_t *)v0->p)[t_12];
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_14), 0)) tn_panic(217, 69524783141, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 69524783141, t_15, v1->len);
uint64_t t_16 = ((uint64_t *)v1->p)[t_15];
t_11 = (t_13 == t_16);
}
uint8_t t_17 = t_11;
if (t_17) {
int64_t t_18 = (int64_t)3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783141, t_18, v0->len);
uint64_t t_19 = ((uint64_t *)v0->p)[t_18];
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v2, 3, &t_20), 0)) tn_panic(217, 69524783141, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 69524783141, t_21, v1->len);
uint64_t t_22 = ((uint64_t *)v1->p)[t_21];
t_17 = (t_19 == t_22);
}
return t_17;
}
static inline uint8_t f__inside_markup_shapes(float v0) {
uint8_t t_1 = (v0 >= (0.0f));
if (t_1) {
t_1 = (v0 <= (1.0f));
}
return t_1;
}
static inline uint8_t f_point_good(float v0, float v1) {
uint8_t t_1 = f__inside_markup_shapes(v0);
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = f__inside_markup_shapes(v1);
t_2 = t_3;
}
return t_2;
}
static inline uint8_t f__finite_markup_shapes(double v0) {
return ((v0 - v0) == (0.0));
}
static inline uint8_t f_on_picture(tn_arr * v0, double v1, double v2, tn_arr * v3) {
double v4;
double v5;
double v6;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v4 = ((double *)t_1->p)[it_1];
uint8_t t_3 = f__finite_markup_shapes(v4);
if ((!t_3)) {
return 0;
}
}


uint8_t t_4 = f__finite_markup_shapes(v1);
uint8_t t_5 = (!t_4);
if (!t_5) {
uint8_t t_6 = f__finite_markup_shapes(v2);
t_5 = (!t_6);
}
uint8_t t_7 = t_5;
if (!t_7) {
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783152, t_8, v0->len);
double t_9 = ((double *)v0->p)[t_8];
t_7 = (t_9 <= (0.0));
}
uint8_t t_10 = t_7;
if (!t_10) {
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783152, t_11, v0->len);
double t_12 = ((double *)v0->p)[t_11];
t_10 = (t_12 <= (0.0));
}
if (t_10) {
return 0;
}
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783153, t_13, v0->len);
double t_14 = ((double *)v0->p)[t_13];
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783153, t_15, v0->len);
double t_16 = ((double *)v0->p)[t_15];
v5 = ((v1 - t_14) / t_16);
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783154, t_17, v0->len);
double t_18 = ((double *)v0->p)[t_17];
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783154, t_19, v0->len);
double t_20 = ((double *)v0->p)[t_19];
v6 = ((v2 - t_18) / t_20);
uint8_t t_21 = (v5 >= (0.0));
if (t_21) {
t_21 = (v5 <= (1.0));
}
uint8_t t_22 = t_21;
if (t_22) {
t_22 = (v6 >= (0.0));
}
uint8_t t_23 = t_22;
if (t_23) {
t_23 = (v6 <= (1.0));
}
if ((!t_23)) {
return 0;
}
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v3->len, 0)) tn_panic(1, 69524783156, t_24, v3->len);
((float *)v3->p)[t_24] = ((float)v5);
int64_t t_25 = (int64_t)1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 69524783157, t_25, v3->len);
((float *)v3->p)[t_25] = ((float)v6);
return 1;
}
static E_46efb9c3 f_bounds_markup_shapes(tn_arr * v0, int32_t v1, int32_t v2) {
S_markup_shapes_MarkBox v3;
int32_t v4;
float v5;
float v6;
if ((v2 < 1)) {
return ((E_46efb9c3){ .tag = 1 });
}
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_1), 0)) tn_panic(217, 69524783163, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783163, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_4), 0)) tn_panic(217, 69524783163, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 69524783163, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783163, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_8), 0)) tn_panic(217, 69524783163, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783163, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_11), 0)) tn_panic(217, 69524783163, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 69524783163, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783163, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
v3 = ((S_markup_shapes_MarkBox){ .f0 = t_3, .f1 = t_7, .f2 = t_10, .f3 = t_14 });
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_15), 0)) tn_panic(217, 69524783164, 0, 0);
int32_t t_16 = t_15;
int64_t l_17 = v0->len; void *d_17 = (void *)v0->p;
int64_t t_18 = INT64_C(0) * 2;
int64_t t_19 = INT64_C(0) * 2;
int64_t t_20 = 1;
int64_t t_21 = t_19 + t_20;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_18, (int64_t)(v1) * 2, ((int64_t)(t_16) - 1) * 2 + 1) && tn_fits(t_18, (int64_t)(v1) * 2, ((int64_t)(t_16) - 1) * 2 + 1, l_17) && tn_fits_int(t_19, (int64_t)(v1) * 2, ((int64_t)(t_16) - 1) * 2 + 1) && tn_fits_int(t_21, (int64_t)(v1) * 2, ((int64_t)(t_16) - 1) * 2 + 1) && tn_fits(t_21, (int64_t)(v1) * 2, ((int64_t)(t_16) - 1) * 2 + 1, l_17), 1), 1, 1.0)) {
for (v4 = v1; v4 < t_16; v4++) {
float t_22 = ((float *)d_17)[((int64_t)v4 * (int64_t)2)];
v5 = t_22;
float t_23 = ((float *)d_17)[(((int64_t)v4 * (int64_t)2) + (int64_t)1)];
v6 = t_23;
uint8_t t_24 = f_point_good(v5, v6);
if ((!t_24)) {
return ((E_46efb9c3){ .tag = 1 });
}
float t_25 = v3.f0;
float t_26 = tn_min_f32(t_25, v5);
v3.f0 = t_26;
float t_27 = v3.f2;
float t_28 = tn_max_f32(t_27, v5);
v3.f2 = t_28;
float t_29 = v3.f1;
float t_30 = tn_min_f32(t_29, v6);
v3.f1 = t_30;
float t_31 = v3.f3;
float t_32 = tn_max_f32(t_31, v6);
v3.f3 = t_32;
}
} else {
for (v4 = v1; v4 < t_16; v4++) {
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_33), 0)) tn_panic(217, 69524783165, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_17, 0)) tn_panic(1, 69524783165, t_34, l_17);
float t_35 = ((float *)d_17)[t_34];
v5 = t_35;
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_36), 0)) tn_panic(217, 69524783166, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(t_36, 1, &t_37), 0)) tn_panic(217, 69524783166, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_17, 0)) tn_panic(1, 69524783166, t_38, l_17);
float t_39 = ((float *)d_17)[t_38];
v6 = t_39;
uint8_t t_40 = f_point_good(v5, v6);
if ((!t_40)) {
return ((E_46efb9c3){ .tag = 1 });
}
float t_41 = v3.f0;
float t_42 = tn_min_f32(t_41, v5);
v3.f0 = t_42;
float t_43 = v3.f2;
float t_44 = tn_max_f32(t_43, v5);
v3.f2 = t_44;
float t_45 = v3.f1;
float t_46 = tn_min_f32(t_45, v6);
v3.f1 = t_46;
float t_47 = v3.f3;
float t_48 = tn_max_f32(t_47, v6);
v3.f3 = t_48;
}

}

return ((E_46efb9c3){ .tag = 0, .v0_0 = v3 });
}
static inline uint8_t f_empty_markup_shapes(S_markup_shapes_MarkBox v0) {
float t_1 = v0.f0;
float t_2 = v0.f2;
uint8_t t_3 = (t_1 == t_2);
if (t_3) {
float t_4 = v0.f1;
float t_5 = v0.f3;
t_3 = (t_4 == t_5);
}
return t_3;
}
static inline uint8_t f__count_good(int32_t v0, int32_t v1) {
uint8_t t_1 = (v0 >= 0);
if (t_1) {
t_1 = (v0 <= 3);
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v1 >= 2);
}
uint8_t t_3 = t_2;
if (t_3) {
t_3 = (v1 <= 1024);
}
uint8_t t_4 = t_3;
if (t_4) {
uint8_t t_5 = (v0 == 0);
if (!t_5) {
t_5 = (v1 == 2);
}
t_4 = t_5;
}
return t_4;
}
static inline uint8_t f_mark_good(S_markup_shapes_Marks * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 69524783180, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 69524783180, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
uint8_t t_7 = f__count_good(t_3, t_6);
return t_7;
}
static E_46efb9c3 f_reach_markup_shapes(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4) {
S_markup_shapes_MarkBox v5;
S_markup_shapes_MarkBox v6;
double v7;
double v8;
double v9;
double v10;
float v11;
float v12;
uint8_t t_1 = f_frame_good(v0, 0);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__count_good(v1, v4);
t_2 = (!t_3);
}
if (t_2) {
return ((E_46efb9c3){ .tag = 1 });
}
E_46efb9c3 t_4 = f_bounds_markup_shapes(v2, v3, v4);
E_46efb9c3 t_5 = t_4;
switch (t_5.tag) {
case INT64_C(0):
{
v5 = t_5.v0_0;
v6 = v5;
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783188, t_6, v0->len);
uint64_t t_7 = ((uint64_t *)v0->p)[t_6];
v7 = ((double)t_7);
int64_t t_8 = (int64_t)3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783189, t_8, v0->len);
uint64_t t_9 = ((uint64_t *)v0->p)[t_8];
v8 = ((double)t_9);
if ((v1 == 3)) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t_10), 0)) tn_panic(217, 69524783191, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_10, 2, &t_11), 0)) tn_panic(217, 69524783191, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(t_11, 2, &t_12), 0)) tn_panic(217, 69524783191, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 69524783191, t_13, v2->len);
float t_14 = ((float *)v2->p)[t_13];
v9 = ((double)t_14);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t_15), 0)) tn_panic(217, 69524783192, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(t_15, 2, &t_16), 0)) tn_panic(217, 69524783192, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 69524783192, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 69524783192, t_18, v2->len);
float t_19 = ((float *)v2->p)[t_18];
v10 = ((double)t_19);
v6.f0 = ((float)(v9 - ((5.0) / v7)));
v6.f1 = ((float)(v10 - ((5.0) / v8)));
v6.f2 = ((float)(v9 + ((5.0) / v7)));
v6.f3 = ((float)(v10 + ((5.0) / v8)));
} else {
if ((v1 == 0)) {
int64_t t_20 = (int64_t)2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783198, t_20, v0->len);
uint64_t t_21 = ((uint64_t *)v0->p)[t_20];
v11 = ((2.0f) / ((float)t_21));
int64_t t_22 = (int64_t)3;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783199, t_22, v0->len);
uint64_t t_23 = ((uint64_t *)v0->p)[t_22];
v12 = ((2.0f) / ((float)t_23));
float t_24 = v6.f0;
v6.f0 = (t_24 - v11);
float t_25 = v6.f2;
v6.f2 = (t_25 + v11);
float t_26 = v6.f1;
v6.f1 = (t_26 - v12);
float t_27 = v6.f3;
v6.f3 = (t_27 + v12);
}
}
return ((E_46efb9c3){ .tag = 0, .v0_0 = v6 });
break;
}
case INT64_C(1):
{
return ((E_46efb9c3){ .tag = 1 });
break;
}
default: __builtin_unreachable();
}
}
static inline uint8_t f_owned_good(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, int32_t v6, int32_t v7) {
int32_t v8;
int32_t v9;
uint64_t v10;
uint64_t v11;
uint8_t t_1 = (v3 < 0);
if (!t_1) {
t_1 = (v3 > 1);
}
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = f_frame_good(v1, 0);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f_frames_same(v1, v0, 0);
t_4 = (!t_5);
}
uint8_t t_6 = t_4;
if (!t_6) {
t_6 = (v2 != v3);
}
if (t_6) {
return 0;
}
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 69524783217, t_7, v1->len);
uint64_t t_8 = ((uint64_t *)v1->p)[t_7];
if (__builtin_expect(t_8 > INT32_MAX, 0)) tn_panic(117, 69524783217, t_8, 4);
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 69524783217, t_9, v1->len);
uint64_t t_10 = ((uint64_t *)v1->p)[t_9];
if (__builtin_expect(t_10 > INT32_MAX, 0)) tn_panic(117, 69524783217, t_10, 4);
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_8), ((int32_t)t_10), &t_11), 0)) tn_panic(217, 69524783217, 0, 0);
v8 = t_11;
uint8_t t_12 = (v8 > 8388608);
if (!t_12) {
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v8, 4, &t_13), 0)) tn_panic(217, 69524783218, 0, 0);
t_12 = (v6 != t_13);
}
uint8_t t_14 = t_12;
if (!t_14) {
uint8_t t_15 = (v7 != 0);
if (t_15) {
t_15 = (v7 != v8);
}
t_14 = t_15;
}
uint8_t t_16 = t_14;
if (!t_16) {
int32_t t_17 = v5->len;
t_16 = ((t_17 / 2) > 65535);
}
uint8_t t_18 = t_16;
if (!t_18) {
t_18 = (v4 < 0);
}
uint8_t t_19 = t_18;
if (!t_19) {
t_19 = (v4 > 2);
}
if (t_19) {
return 0;
}
int32_t t_20 = v5->len;
int32_t t_21 = (t_20 / 2);
int64_t l_22 = v5->len; void *d_22 = (void *)v5->p;
int64_t l_23 = v1->len; void *d_23 = (void *)v1->p;
int64_t t_24 = INT64_C(0) * 2;
int64_t t_25 = INT64_C(0) * 2;
int64_t t_26 = 1;
int64_t t_27 = t_25 + t_26;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_24, (int64_t)(0) * 2, ((int64_t)(t_21) - 1) * 2 + 1, l_22) && tn_fits(t_27, (int64_t)(0) * 2, ((int64_t)(t_21) - 1) * 2 + 1, l_22), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_21; v9++) {
uint64_t t_28 = ((uint64_t *)d_22)[((int64_t)v9 * (int64_t)2)];
v10 = t_28;
uint64_t t_29 = ((uint64_t *)d_22)[(((int64_t)v9 * (int64_t)2) + (int64_t)1)];
v11 = t_29;
uint8_t t_30 = (v10 == UINT64_C(0));
if (!t_30) {
t_30 = ((v11 & UINT64_C(4294967295)) == UINT64_C(4294967295));
}
if (t_30) {
return 0;
}
uint8_t t_31 = (v3 == 1);
if (t_31) {
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_23, 0)) tn_panic(1, 69524783223, t_32, l_23);
uint64_t t_33 = ((uint64_t *)d_23)[t_32];
uint8_t t_34 = (v10 != t_33);
if (!t_34) {
t_34 = (v11 == UINT64_C(0));
}
uint8_t t_35 = t_34;
if (!t_35) {
t_35 = (v11 >= UINT64_C(4294967295));
}
t_31 = t_35;
}
if (t_31) {
return 0;
}
}
} else {
for (v9 = 0; v9 < t_21; v9++) {
int64_t t_36 = ((int64_t)v9 * (int64_t)2);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_22, 0)) tn_panic(1, 69524783220, t_36, l_22);
uint64_t t_37 = ((uint64_t *)d_22)[t_36];
v10 = t_37;
int64_t t_38 = (((int64_t)v9 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_22, 0)) tn_panic(1, 69524783221, t_38, l_22);
uint64_t t_39 = ((uint64_t *)d_22)[t_38];
v11 = t_39;
uint8_t t_40 = (v10 == UINT64_C(0));
if (!t_40) {
t_40 = ((v11 & UINT64_C(4294967295)) == UINT64_C(4294967295));
}
if (t_40) {
return 0;
}
uint8_t t_41 = (v3 == 1);
if (t_41) {
int64_t t_42 = (int64_t)0;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_23, 0)) tn_panic(1, 69524783223, t_42, l_23);
uint64_t t_43 = ((uint64_t *)d_23)[t_42];
uint8_t t_44 = (v10 != t_43);
if (!t_44) {
t_44 = (v11 == UINT64_C(0));
}
uint8_t t_45 = t_44;
if (!t_45) {
t_45 = (v11 >= UINT64_C(4294967295));
}
t_41 = t_45;
}
if (t_41) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__odd_even(tn_arr * v0, int32_t v1, int32_t v2, double v3, double v4) {
uint8_t v5;
int32_t v6;
int32_t v7;
float v8;
float v9;
float v10;
float v11;
if ((v2 < 3)) {
return 0;
}
v5 = 0;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_1), 0)) tn_panic(217, 69524783250, 0, 0);
v6 = (t_1 - 1);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_2), 0)) tn_panic(217, 69524783251, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t t_5 = INT64_C(0) * 2;
int64_t t_6 = INT64_C(0) * 2;
int64_t t_7 = 1;
int64_t t_8 = t_6 + t_7;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_5, (int64_t)(v1) * 2, ((int64_t)(t_3) - 1) * 2 + 1) && tn_fits(t_5, (int64_t)(v1) * 2, ((int64_t)(t_3) - 1) * 2 + 1, l_4) && tn_fits_int(t_6, (int64_t)(v1) * 2, ((int64_t)(t_3) - 1) * 2 + 1) && tn_fits_int(t_8, (int64_t)(v1) * 2, ((int64_t)(t_3) - 1) * 2 + 1) && tn_fits(t_8, (int64_t)(v1) * 2, ((int64_t)(t_3) - 1) * 2 + 1, l_4), 1), 1, 1.0)) {
for (v7 = v1; v7 < t_3; v7++) {
float t_9 = ((float *)d_4)[((int64_t)v7 * (int64_t)2)];
v8 = t_9;
float t_10 = ((float *)d_4)[(((int64_t)v7 * (int64_t)2) + (int64_t)1)];
v9 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v6, 2, &t_11), 0)) tn_panic(217, 69524783254, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_4, 0)) tn_panic(1, 69524783254, t_12, l_4);
float t_13 = ((float *)d_4)[t_12];
v10 = t_13;
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v6, 2, &t_14), 0)) tn_panic(217, 69524783255, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 69524783255, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_4, 0)) tn_panic(1, 69524783255, t_16, l_4);
float t_17 = ((float *)d_4)[t_16];
v11 = t_17;
uint8_t t_18 = (((uint8_t)tn_lt_f64(v4, ((double)v9))) != ((uint8_t)tn_lt_f64(v4, ((double)v11))));
if (t_18) {
t_18 = ((uint8_t)tn_lt_f64(v3, (((((double)(v10 - v8)) * (v4 - ((double)v9))) / ((double)(v11 - v9))) + ((double)v8))));
}
if (t_18) {
v5 = (!v5);
}
v6 = v7;
}
} else {
for (v7 = v1; v7 < t_3; v7++) {
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v7, 2, &t_19), 0)) tn_panic(217, 69524783252, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_4, 0)) tn_panic(1, 69524783252, t_20, l_4);
float t_21 = ((float *)d_4)[t_20];
v8 = t_21;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v7, 2, &t_22), 0)) tn_panic(217, 69524783253, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, 1, &t_23), 0)) tn_panic(217, 69524783253, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_4, 0)) tn_panic(1, 69524783253, t_24, l_4);
float t_25 = ((float *)d_4)[t_24];
v9 = t_25;
int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(v6, 2, &t_26), 0)) tn_panic(217, 69524783254, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_4, 0)) tn_panic(1, 69524783254, t_27, l_4);
float t_28 = ((float *)d_4)[t_27];
v10 = t_28;
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(v6, 2, &t_29), 0)) tn_panic(217, 69524783255, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, 1, &t_30), 0)) tn_panic(217, 69524783255, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_4, 0)) tn_panic(1, 69524783255, t_31, l_4);
float t_32 = ((float *)d_4)[t_31];
v11 = t_32;
uint8_t t_33 = (((uint8_t)tn_lt_f64(v4, ((double)v9))) != ((uint8_t)tn_lt_f64(v4, ((double)v11))));
if (t_33) {
t_33 = ((uint8_t)tn_lt_f64(v3, (((((double)(v10 - v8)) * (v4 - ((double)v9))) / ((double)(v11 - v9))) + ((double)v8))));
}
if (t_33) {
v5 = (!v5);
}
v6 = v7;
}

}

return v5;
}
static inline int32_t f__edge_markup_shapes(double v0, int32_t v1, uint8_t v2) {
double t_1;
uint8_t t_2 = v2;
switch (t_2) {
case INT64_C(1):
{
t_1 = (f_ceil(v0));
break;
}
default: {
double t_3 = floor(v0);
t_1 = t_3;
break;
}
}
int32_t t_4 = tn_f2i32(t_1);
int32_t t_5 = 0 > t_4 ? 0 : t_4;
int32_t t_6 = v1 < t_5 ? v1 : t_5;
return t_6;
}
static tn_enum * f_region_markup_shapes(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8) {
S_markup_shapes_MarkBox v9;
uint8_t t_1 = f__count_good(v1, v4);
if ((!t_1)) {
return ((tn_enum *)&tags[1]);
}
E_46efb9c3 t_2 = f_bounds_markup_shapes(v2, v3, v4);
E_46efb9c3 t_3 = t_2;
switch (t_3.tag) {
case INT64_C(0):
{
v9 = t_3.v0_0;
tn_enum * t_4;
uint8_t t_5 = f_empty_markup_shapes(v9);
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = ((tn_enum *)&tags[1]);
break;
}
default: {
S_markup_shapes_MarkRegion * t_7 = f__region_markup_shapes(v9, v0, v1, v2, v3, v4, v5, v6, v7, v8);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_5efa76b8));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_185f21d0));
#endif
t_8->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_5efa76b8 *)t_8)->f0 = t_7;
#else
((V_185f21d0 *)t_8)->f0 = t_7;
#endif
t_4 = t_8;
break;
}
}
return t_4;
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
static S_markup_shapes_MarkRegion * f__region_markup_shapes(S_markup_shapes_MarkBox v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9) {
int32_t v10;
int32_t v11;
double v12;
double v13;
int32_t v14;
double v15;
double v16;
S_markup_shapes_MarkBox v17;
S_markup_shapes_MarkRegion * v18;
float v19;
float v20;
int32_t v21;
int32_t v22;
int32_t v23;
int32_t v24;
uint64_t v25;
double v26;
double v27;
double v28;
double v29;
float v30;
float v31;
float v32;
float v33;
double v34;
double v35;
int32_t v36;
tn_arr * v37;
tn_arr * v38;
tn_arr * v39;
tn_arr * v40;
tn_arr * v41;
int32_t v42;
double v43;
int32_t v44;
double v45;
uint8_t v46;
int32_t v47;
int64_t v48;
int32_t v49;
float v50;
tn_arr * v51;
int32_t v52;
S_markup_shapes_MarkOwner * v53;
S_markup_shapes_MarkOwner * v54;
S_markup_shapes_MarkOwner * v55;
int32_t v56;
S_markup_shapes_MarkOwner * v57;
S_markup_shapes_MarkOwner * v58;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 69524783275, t_1, v1->len);
uint64_t t_2 = ((uint64_t *)v1->p)[t_1];
if (__builtin_expect(t_2 > INT32_MAX, 0)) tn_panic(117, 69524783275, t_2, 4);
v10 = ((int32_t)t_2);
int64_t t_3 = (int64_t)3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 69524783276, t_3, v1->len);
uint64_t t_4 = ((uint64_t *)v1->p)[t_3];
if (__builtin_expect(t_4 > INT32_MAX, 0)) tn_panic(117, 69524783276, t_4, 4);
v11 = ((int32_t)t_4);
v12 = ((double)v10);
v13 = ((double)v11);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v4, v5, &t_5), 0)) tn_panic(217, 69524783279, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(t_5, 2, &t_6), 0)) tn_panic(217, 69524783279, 0, 0);
v14 = t_6;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v14, 2, &t_7), 0)) tn_panic(217, 69524783280, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 69524783280, t_8, v3->len);
float t_9 = ((float *)v3->p)[t_8];
v15 = ((double)t_9);
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(v14, 1, &t_10), 0)) tn_panic(217, 69524783281, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 69524783281, t_11, v3->len);
float t_12 = ((float *)v3->p)[t_11];
v16 = ((double)t_12);
v17 = v0;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(0, 8, 69524783283);
#else
tn_arr * t_13 = tn_arr_new(0, 4, 69524783283);
#endif
S_markup_shapes_MarkRegion * t_14 = tn_alloc(sizeof(S_markup_shapes_MarkRegion));
t_14->f0 = 0;
t_14->f1 = INT64_C(0);
t_14->f2 = INT64_C(0);
t_14->f3 = INT64_C(0);
t_14->f4 = 0;
t_14->f5 = 0;
t_14->f6 = t_13;
v18 = t_14;
if ((v2 == 2)) {
v18->f0 = 1;
} else {
if ((v2 == 3)) {
v18->f0 = 3;
double t_15 = tn_max_f64((0.0), (v15 - ((5.0) / v12)));
v17.f0 = ((float)t_15);
double t_16 = tn_max_f64((0.0), (v16 - ((5.0) / v13)));
v17.f1 = ((float)t_16);
double t_17 = tn_min_f64((1.0), (v15 + ((5.0) / v12)));
v17.f2 = ((float)t_17);
double t_18 = tn_min_f64((1.0), (v16 + ((5.0) / v13)));
v17.f3 = ((float)t_18);
} else {
if ((v2 == 0)) {
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_19), 0)) tn_panic(217, 69524783292, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v3->len, 0)) tn_panic(1, 69524783292, t_20, v3->len);
float t_21 = ((float *)v3->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_sub_overflow(v14, 2, &t_22), 0)) tn_panic(217, 69524783292, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v3->len, 0)) tn_panic(1, 69524783292, t_23, v3->len);
float t_24 = ((float *)v3->p)[t_23];
v19 = (t_21 - t_24);
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_25), 0)) tn_panic(217, 69524783293, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, 1, &t_26), 0)) tn_panic(217, 69524783293, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 69524783293, t_27, v3->len);
float t_28 = ((float *)v3->p)[t_27];
int32_t t_29; if (__builtin_expect(__builtin_sub_overflow(v14, 1, &t_29), 0)) tn_panic(217, 69524783293, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v3->len, 0)) tn_panic(1, 69524783293, t_30, v3->len);
float t_31 = ((float *)v3->p)[t_30];
v20 = (t_28 - t_31);
int32_t t_32;
uint8_t t_33 = (v5 >= 3);
if (t_33) {
t_33 = ((f_hypot_math((((double)v19) * v12), (((double)v20) * v13))) <= (8.0));
}
uint8_t t_34 = t_33;
switch (t_34) {
case INT64_C(1):
{
t_32 = 2;
break;
}
default: {
t_32 = 4;
break;
}
}
v18->f0 = t_32;
int32_t t_35 = v18->f0;
if ((t_35 == 4)) {
float t_36 = v0.f0;
double t_37 = tn_max_f64((0.0), (((double)t_36) - ((2.0) / v12)));
v17.f0 = ((float)t_37);
float t_38 = v0.f2;
double t_39 = tn_min_f64((1.0), (((double)t_38) + ((2.0) / v12)));
v17.f2 = ((float)t_39);
float t_40 = v0.f1;
double t_41 = tn_max_f64((0.0), (((double)t_40) - ((2.0) / v13)));
v17.f1 = ((float)t_41);
float t_42 = v0.f3;
double t_43 = tn_min_f64((1.0), (((double)t_42) + ((2.0) / v13)));
v17.f3 = ((float)t_43);
}
}
}
}
float t_44 = v17.f0;
int32_t t_45 = f__edge_markup_shapes((((double)t_44) * v12), v10, 0);
v21 = t_45;
float t_46 = v17.f1;
int32_t t_47 = f__edge_markup_shapes((((double)t_46) * v13), v11, 0);
v22 = t_47;
float t_48 = v17.f2;
int32_t t_49 = f__edge_markup_shapes((((double)t_48) * v12), v10, 1);
v23 = t_49;
float t_50 = v17.f3;
int32_t t_51 = f__edge_markup_shapes((((double)t_50) * v13), v11, 1);
v24 = t_51;
int64_t t_52;
int32_t t_53 = v18->f0;
uint8_t t_54 = (t_53 == 2);
switch (t_54) {
case INT64_C(1):
{
t_52 = ((int64_t)v5);
break;
}
default: {
t_52 = INT64_C(1);
break;
}
}
v25 = ((((uint64_t)(((int64_t)v23) - ((int64_t)v21))) * ((uint64_t)(((int64_t)v24) - ((int64_t)v22)))) * ((uint64_t)t_52));
int64_t t_55 = (int64_t)0;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v9->len, 0)) tn_panic(1, 69524783307, t_55, v9->len);
uint64_t t_56 = ((uint64_t *)v9->p)[t_55];
if ((v25 > t_56)) {
v18->f4 = 1;
return v18;
}
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v9->len, 0)) tn_panic(1, 69524783311, t_57, v9->len);
uint64_t t_58 = ((uint64_t *)v9->p)[t_57];
((uint64_t *)v9->p)[t_57] = (t_58 - v25);
float t_59 = v17.f0;
v26 = ((double)t_59);
float t_60 = v17.f1;
v27 = ((double)t_60);
float t_61 = v17.f2;
v28 = ((double)t_61);
float t_62 = v17.f3;
v29 = ((double)t_62);
float t_63 = v17.f2;
float t_64 = v17.f0;
v30 = (t_63 - t_64);
float t_65 = v17.f3;
float t_66 = v17.f1;
v31 = (t_65 - t_66);
float t_67 = v17.f0;
float t_68 = v17.f2;
v32 = (t_67 + t_68);
float t_69 = v17.f1;
float t_70 = v17.f3;
v33 = (t_69 + t_70);
v34 = (((double)v30) * (0.5));
v35 = (((double)v31) * (0.5));
int32_t t_71 = v8->len;
v36 = (t_71 / 2);
tn_arr * t_72 = tn_del_arr_fill(v36, &(int64_t){ ((int64_t)INT64_C(0)) }, 8, 5184, 69524783323);
v37 = t_72;
tn_arr * t_73 = tn_del_arr_fill(v36, &(int64_t){ ((int64_t)INT64_C(0)) }, 8, 5184, 69524783324);
v38 = t_73;
tn_arr * t_74 = tn_del_arr_fill(v36, &(float){ (1.0f) }, 4, 5183, 69524783325);
v39 = t_74;
tn_arr * t_75 = tn_del_arr_fill(v36, &(float){ (0.0f) }, 4, 5183, 69524783326);
v40 = t_75;
tn_arr * t_76 = tn_del_arr_new(0, 0, 4, 5180, 69524783327);
v41 = t_76;
int32_t t_77 = v24;
{
for (v42 = v22; v42 < t_77; v42++) {
v43 = ((((double)v42) + (0.5)) / v13);
int32_t t_78 = v23;
{
for (v44 = v21; v44 < t_78; v44++) {
v45 = ((((double)v44) + (0.5)) / v12);
uint8_t t_79;
int32_t t_80 = v18->f0;
int32_t t_81 = t_80;
switch (t_81) {
case INT64_C(3):
{
t_79 = ((f_hypot_math(((v45 - v15) * v12), ((v43 - v16) * v13))) <= (5.0));
break;
}
case INT64_C(1):
{
uint8_t t_82 = ((uint8_t)tn_lt_f64((0.0), v34));
if (t_82) {
t_82 = ((uint8_t)tn_lt_f64((0.0), v35));
}
uint8_t t_83 = t_82;
if (t_83) {
uint8_t t_84 = f__round_markup_shapes(((v45 - (((double)v32) * (0.5))) / v34), ((v43 - (((double)v33) * (0.5))) / v35));
t_83 = t_84;
}
t_79 = t_83;
break;
}
case INT64_C(2):
{
uint8_t t_85 = f__odd_even(v3, v4, v5, v45, v43);
t_79 = t_85;
break;
}
default: {
uint8_t t_86 = (v45 >= v26);
if (t_86) {
t_86 = (v45 <= v28);
}
uint8_t t_87 = t_86;
if (t_87) {
t_87 = (v43 >= v27);
}
uint8_t t_88 = t_87;
if (t_88) {
t_88 = (v43 <= v29);
}
t_79 = t_88;
break;
}
}
v46 = t_79;
if ((!v46)) {
continue;
}
int64_t t_89 = v18->f1;
v18->f1 = (t_89 + INT64_C(1));
int32_t t_90; if (__builtin_expect(__builtin_mul_overflow(v42, v10, &t_90), 0)) tn_panic(217, 69524783340, 0, 0);
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(t_90, v44, &t_91), 0)) tn_panic(217, 69524783340, 0, 0);
v47 = t_91;
int32_t t_92; if (__builtin_expect(__builtin_mul_overflow(v47, 4, &t_92), 0)) tn_panic(217, 69524783341, 0, 0);
int64_t t_93 = (int64_t)t_92;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v6->len, 0)) tn_panic(1, 69524783341, t_93, v6->len);
int32_t t_94 = ((tn_u8 *)v6->p)[t_93];
int32_t t_95; if (__builtin_expect(__builtin_mul_overflow(v47, 4, &t_95), 0)) tn_panic(217, 69524783341, 0, 0);
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(t_95, 1, &t_96), 0)) tn_panic(217, 69524783341, 0, 0);
int64_t t_97 = (int64_t)t_96;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v6->len, 0)) tn_panic(1, 69524783341, t_97, v6->len);
int32_t t_98 = ((tn_u8 *)v6->p)[t_97];
int32_t t_99; if (__builtin_expect(__builtin_mul_overflow(v47, 4, &t_99), 0)) tn_panic(217, 69524783341, 0, 0);
int32_t t_100; if (__builtin_expect(__builtin_add_overflow(t_99, 2, &t_100), 0)) tn_panic(217, 69524783341, 0, 0);
int64_t t_101 = (int64_t)t_100;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v6->len, 0)) tn_panic(1, 69524783341, t_101, v6->len);
int32_t t_102 = ((tn_u8 *)v6->p)[t_101];
int64_t t_103 = (((int64_t)((int64_t)t_94)) | ((int64_t)((uint64_t)((int64_t)((int64_t)t_98)) << (8 & 63)))) | ((int64_t)((uint64_t)((int64_t)((int64_t)t_102)) << (16 & 63)));
int32_t t_104; if (__builtin_expect(__builtin_mul_overflow(v47, 4, &t_104), 0)) tn_panic(217, 69524783341, 0, 0);
int32_t t_105; if (__builtin_expect(__builtin_add_overflow(t_104, 3, &t_105), 0)) tn_panic(217, 69524783341, 0, 0);
int64_t t_106 = (int64_t)t_105;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v6->len, 0)) tn_panic(1, 69524783341, t_106, v6->len);
int32_t t_107 = ((tn_u8 *)v6->p)[t_106];
v48 = (t_103 | ((int64_t)((uint64_t)((int64_t)((int64_t)t_107)) << (24 & 63))));
if ((v48 == INT64_C(0))) {
int64_t t_108 = v18->f2;
v18->f2 = (t_108 + INT64_C(1));
} else {
if ((v48 > ((int64_t)((int64_t)v36)))) {
int64_t t_109 = v18->f3;
v18->f3 = (t_109 + INT64_C(1));
if ((v48 != INT64_C(4294967295))) {
v18->f5 = 1;
}
} else {
v49 = (((int32_t)v48) - 1);
int64_t t_110 = (int64_t)v49;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v37->len, 0)) tn_panic(1, 69524783348, t_110, v37->len);
int64_t t_111 = ((int64_t *)v37->p)[t_110];
if ((t_111 == INT64_C(0))) {
tn_del_alive(v41, 0, 69524783348);
if (__builtin_expect(v41->len == v41->cap, 0)) tn_grow(v41, 4);
((int32_t *)v41->p)[v41->len++] = v49;
}
int64_t t_112 = (int64_t)v49;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v37->len, 0)) tn_panic(1, 69524783349, t_112, v37->len);
int64_t t_113 = ((int64_t *)v37->p)[t_112];
((int64_t *)v37->p)[t_112] = (t_113 + INT64_C(1));
int32_t t_114 = v7->len;
if ((t_114 > 0)) {
int64_t t_115 = (int64_t)v47;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)v7->len, 0)) tn_panic(1, 69524783351, t_115, v7->len);
float t_116 = ((float *)v7->p)[t_115];
v50 = t_116;
uint8_t t_117 = (v50 >= (0.0f));
if (t_117) {
t_117 = (v50 <= (1.0f));
}
if (t_117) {
int64_t t_118 = (int64_t)v49;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)v38->len, 0)) tn_panic(1, 69524783353, t_118, v38->len);
int64_t t_119 = ((int64_t *)v38->p)[t_118];
((int64_t *)v38->p)[t_118] = (t_119 + INT64_C(1));
int64_t t_120 = (int64_t)v49;
int64_t t_121 = (int64_t)v49;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v39->len, 0)) tn_panic(1, 69524783354, t_121, v39->len);
float t_122 = ((float *)v39->p)[t_121];
float t_123 = tn_min_f32(t_122, v50);
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)v39->len, 0)) tn_panic(1, 69524783354, t_120, v39->len);
((float *)v39->p)[t_120] = t_123;
int64_t t_124 = (int64_t)v49;
int64_t t_125 = (int64_t)v49;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v40->len, 0)) tn_panic(1, 69524783355, t_125, v40->len);
float t_126 = ((float *)v40->p)[t_125];
float t_127 = tn_max_f32(t_126, v50);
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)v40->len, 0)) tn_panic(1, 69524783355, t_124, v40->len);
((float *)v40->p)[t_124] = t_127;
}
}
}
}
}

}

}

}

uint8_t t_128 = v18->f5;
if (t_128) {
return v18;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_129 = tn_arr_new(0, 8, 69524783362);
#else
tn_arr * t_129 = tn_arr_new(0, 4, 69524783362);
#endif
v51 = t_129;
tn_arr * t_130 = v41;
for (int64_t it_130 = 0; it_130 < t_130->len; it_130++) {
v52 = ((int32_t *)t_130->p)[it_130];
int32_t t_131; if (__builtin_expect(__builtin_mul_overflow(v52, 2, &t_131), 0)) tn_panic(217, 69524783363, 0, 0);
int64_t t_132 = (int64_t)t_131;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)v8->len, 0)) tn_panic(1, 69524783363, t_132, v8->len);
uint64_t t_133 = ((uint64_t *)v8->p)[t_132];
int32_t t_134; if (__builtin_expect(__builtin_mul_overflow(v52, 2, &t_134), 0)) tn_panic(217, 69524783363, 0, 0);
int32_t t_135; if (__builtin_expect(__builtin_add_overflow(t_134, 1, &t_135), 0)) tn_panic(217, 69524783363, 0, 0);
int64_t t_136 = (int64_t)t_135;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)v8->len, 0)) tn_panic(1, 69524783363, t_136, v8->len);
uint64_t t_137 = ((uint64_t *)v8->p)[t_136];
int64_t t_138 = (int64_t)v52;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)v37->len, 0)) tn_panic(1, 69524783363, t_138, v37->len);
int64_t t_139 = ((int64_t *)v37->p)[t_138];
int64_t t_140 = (int64_t)v52;
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)v38->len, 0)) tn_panic(1, 69524783363, t_140, v38->len);
int64_t t_141 = ((int64_t *)v38->p)[t_140];
int64_t t_142 = (int64_t)v52;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)v39->len, 0)) tn_panic(1, 69524783363, t_142, v39->len);
float t_143 = ((float *)v39->p)[t_142];
int64_t t_144 = (int64_t)v52;
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)v40->len, 0)) tn_panic(1, 69524783363, t_144, v40->len);
float t_145 = ((float *)v40->p)[t_144];
S_markup_shapes_MarkOwner * t_146 = tn_alloc(sizeof(S_markup_shapes_MarkOwner));
t_146->f0 = t_133;
t_146->f1 = t_137;
t_146->f2 = t_139;
t_146->f3 = t_141;
t_146->f4 = t_143;
t_146->f5 = t_145;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v51->len == v51->cap, 0)) tn_grow(v51, 8);
#else
if (__builtin_expect(v51->len == v51->cap, 0)) tn_grow(v51, 4);
#endif
((S_markup_shapes_MarkOwner * *)v51->p)[v51->len++] = t_146;
}


tn_arr *x_147 = v51;
int64_t n_147 = x_147->len;
S_markup_shapes_MarkOwner * *p_147 = x_147->p;
tn_arr *t_147 = tn_arr_new(n_147, 8, 69524783364);
uint64_t *o_147 = t_147->p;
struct c_mesh_reduce_285 c_mesh_reduce_285 = { p_147, o_147 };
if (tn_par(w_mesh_reduce_269, &c_mesh_reduce_285, sizeof c_mesh_reduce_285, n_147, 6, 0)) {
} else {
for (int64_t i_147 = 0; i_147 < n_147; i_147++) {
v53 = p_147[i_147];
uint64_t t_148 = v53->f1;
o_147[i_147] = t_148;
}
}
#if __SIZEOF_POINTER__ == 8
tn_sort_keys(x_147, 8, t_147, 7);
#else
tn_sort_keys(x_147, 4, t_147, 7);
#endif
tn_arr *x_149 = v51;
int64_t n_149 = x_149->len;
S_markup_shapes_MarkOwner * *p_149 = x_149->p;
tn_arr *t_149 = tn_arr_new(n_149, 8, 69524783365);
uint64_t *o_149 = t_149->p;
struct c_mesh_reduce_286 c_mesh_reduce_286 = { p_149, o_149 };
if (tn_par(w_mesh_reduce_270, &c_mesh_reduce_286, sizeof c_mesh_reduce_286, n_149, 6, 0)) {
} else {
for (int64_t i_149 = 0; i_149 < n_149; i_149++) {
v54 = p_149[i_149];
uint64_t t_150 = v54->f0;
o_149[i_149] = t_150;
}
}
#if __SIZEOF_POINTER__ == 8
tn_sort_keys(x_149, 8, t_149, 7);
#else
tn_sort_keys(x_149, 4, t_149, 7);
#endif
tn_arr * t_151 = v51;
for (int64_t it_151 = 0; it_151 < t_151->len; it_151++) {
v55 = ((S_markup_shapes_MarkOwner * *)t_151->p)[it_151];
tn_arr * t_152 = v18->f6;
int32_t t_153 = t_152->len;
v56 = (t_153 - 1);
uint8_t t_154 = (v56 >= 0);
if (t_154) {
tn_arr * t_155 = v18->f6;
int64_t t_156 = (int64_t)v56;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)t_155->len, 0)) tn_panic(1, 69524783368, t_156, t_155->len);
S_markup_shapes_MarkOwner * t_157 = ((S_markup_shapes_MarkOwner * *)t_155->p)[t_156];
uint64_t t_158 = t_157->f0;
uint64_t t_159 = v55->f0;
t_154 = (t_158 == t_159);
}
uint8_t t_160 = t_154;
if (t_160) {
tn_arr * t_161 = v18->f6;
int64_t t_162 = (int64_t)v56;
if (__builtin_expect((uint64_t)t_162 >= (uint64_t)t_161->len, 0)) tn_panic(1, 69524783368, t_162, t_161->len);
S_markup_shapes_MarkOwner * t_163 = ((S_markup_shapes_MarkOwner * *)t_161->p)[t_162];
uint64_t t_164 = t_163->f1;
uint64_t t_165 = v55->f1;
t_160 = (t_164 == t_165);
}
if (t_160) {
tn_arr * t_166 = v18->f6;
int64_t t_167 = (int64_t)v56;
if (__builtin_expect((uint64_t)t_167 >= (uint64_t)t_166->len, 0)) tn_panic(1, 69524783369, t_167, t_166->len);
S_markup_shapes_MarkOwner * t_168 = ((S_markup_shapes_MarkOwner * *)t_166->p)[t_167];
v57 = t_168;
int64_t t_169 = v57->f2;
int64_t t_170 = v55->f2;
v57->f2 = (t_169 + t_170);
int64_t t_171 = v57->f3;
int64_t t_172 = v55->f3;
v57->f3 = (t_171 + t_172);
float t_173 = v57->f4;
float t_174 = v55->f4;
float t_175 = tn_min_f32(t_173, t_174);
v57->f4 = t_175;
float t_176 = v57->f5;
float t_177 = v55->f5;
float t_178 = tn_max_f32(t_176, t_177);
v57->f5 = t_178;
} else {
tn_arr * t_179 = v18->f6;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_179->len == t_179->cap, 0)) tn_grow(t_179, 8);
#else
if (__builtin_expect(t_179->len == t_179->cap, 0)) tn_grow(t_179, 4);
#endif
((S_markup_shapes_MarkOwner * *)t_179->p)[t_179->len++] = v55;
}
}


tn_arr * t_180 = v18->f6;
tn_arr *x_181 = t_180;
int64_t n_181 = x_181->len;
S_markup_shapes_MarkOwner * *p_181 = x_181->p;
tn_arr *t_181 = tn_arr_new(n_181, 8, 69524783376);
int64_t *o_181 = t_181->p;
struct c_mesh_reduce_287 c_mesh_reduce_287 = { p_181, o_181 };
if (tn_par(w_mesh_reduce_271, &c_mesh_reduce_287, sizeof c_mesh_reduce_287, n_181, 7, 0)) {
} else {
for (int64_t i_181 = 0; i_181 < n_181; i_181++) {
v58 = p_181[i_181];
int64_t t_182 = v58->f2;
o_181[i_181] = (- t_182);
}
}
#if __SIZEOF_POINTER__ == 8
tn_sort_keys(x_181, 8, t_181, 6);
#else
tn_sort_keys(x_181, 4, t_181, 6);
#endif
return v18;
}
static inline uint8_t f__round_markup_shapes(double v0, double v1) {
return (((v0 * v0) + (v1 * v1)) <= (1.0));
}
static void f_owned_markup_shapes(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
float v5;
int32_t v6;
float v7;
float v8;
float v9;
float v10;
int64_t v11;
int64_t v12;
double t_1 = f_f32_from_bits(((uint64_t)UINT64_C(2143289344)));
v5 = ((float)t_1);
int32_t t_2 = v1->len;
int32_t t_3 = t_2;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
int64_t t_8 = INT64_C(0) * 4;
int64_t t_9 = INT64_C(0) * 4;
int64_t t_10 = 1;
int64_t t_11 = t_9 + t_10;
int64_t t_12 = INT64_C(0) * 4;
int64_t t_13 = 2;
int64_t t_14 = t_12 + t_13;
int64_t t_15 = INT64_C(0) * 4;
int64_t t_16 = INT64_C(0) * 4;
int64_t t_17 = 1;
int64_t t_18 = t_16 + t_17;
int64_t t_19 = INT64_C(0) * 4;
int64_t t_20 = 2;
int64_t t_21 = t_19 + t_20;
int64_t t_22 = INT64_C(0) * 4;
int64_t t_23 = 3;
int64_t t_24 = t_22 + t_23;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_fits_int(t_8, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits(t_8, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1, l_5) && tn_fits_int(t_9, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits_int(t_11, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits(t_11, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1, l_5) && tn_fits_int(t_12, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits_int(t_14, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits(t_14, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1, l_5) && tn_fits_int(t_15, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits(t_15, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1, l_6) && tn_fits_int(t_16, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits_int(t_18, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits(t_18, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1, l_6) && tn_fits_int(t_19, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits_int(t_21, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits(t_21, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1, l_6) && tn_fits_int(t_22, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits_int(t_24, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1) && tn_fits(t_24, (int64_t)(0) * 4, ((int64_t)(t_3) - 1) * 4 + 1, l_6) && tn_fits(INT64_C(0), 0, t_3, l_7), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_3; v6++) {
float t_25 = ((float *)d_4)[(int64_t)v6];
v7 = t_25;
float t_26 = ((float *)d_5)[((int64_t)v6 * (int64_t)4)];
v8 = t_26;
float t_27 = ((float *)d_5)[(((int64_t)v6 * (int64_t)4) + (int64_t)1)];
v9 = t_27;
float t_28 = ((float *)d_5)[(((int64_t)v6 * (int64_t)4) + (int64_t)2)];
v10 = t_28;
v11 = INT64_C(4294967295);
uint8_t t_29 = (v7 >= (0.0f));
if (t_29) {
t_29 = (v7 < (1.0f));
}
uint8_t t_30 = t_29;
if (t_30) {
t_30 = (v7 == v8);
}
uint8_t t_31 = t_30;
if (t_31) {
t_31 = (v9 >= (0.0f));
}
uint8_t t_32 = t_31;
if (t_32) {
t_32 = (v9 <= (65535.0f));
}
uint8_t t_33 = t_32;
if (t_33) {
t_33 = (v10 >= (0.0f));
}
uint8_t t_34 = t_33;
if (t_34) {
t_34 = (v10 <= (65535.0f));
}
uint8_t t_35 = t_34;
if (t_35) {
float t_36 = floorf(v9);
t_35 = (t_36 == v9);
}
uint8_t t_37 = t_35;
if (t_37) {
float t_38 = floorf(v10);
t_37 = (t_38 == v10);
}
uint8_t t_39 = t_37;
if (t_39) {
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_40), 0)) tn_panic(217, 69524783392, 0, 0);
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(t_40, 3, &t_41), 0)) tn_panic(217, 69524783392, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783392, t_42, l_5);
float t_43 = ((float *)d_5)[t_42];
t_39 = (t_43 == (1.0f));
}
if (t_39) {
int64_t t_44 = tn_f2i(v9);
int64_t t_45 = tn_f2i(v10);
v12 = (t_44 | ((int64_t)((uint64_t)t_45 << (16 & 63))));
uint8_t t_46 = (v12 > INT64_C(0));
if (t_46) {
t_46 = (v12 <= ((int64_t)((int64_t)v2)));
}
if (t_46) {
v11 = v12;
}
}
int64_t t_47 = ((int64_t)v6 * (int64_t)4);
((tn_u8 *)d_6)[t_47] = ((int32_t)(v11 & INT64_C(255)));
int64_t t_48 = (((int64_t)v6 * (int64_t)4) + (int64_t)1);
((tn_u8 *)d_6)[t_48] = ((int32_t)((v11 >> (8 & 63)) & INT64_C(255)));
int64_t t_49 = (((int64_t)v6 * (int64_t)4) + (int64_t)2);
((tn_u8 *)d_6)[t_49] = ((int32_t)((v11 >> (16 & 63)) & INT64_C(255)));
int64_t t_50 = (((int64_t)v6 * (int64_t)4) + (int64_t)3);
((tn_u8 *)d_6)[t_50] = ((int32_t)((v11 >> (24 & 63)) & INT64_C(255)));
int64_t t_51 = (int64_t)v6;
float t_52;
uint8_t t_53 = (v11 == INT64_C(4294967295));
switch (t_53) {
case INT64_C(1):
{
t_52 = v5;
break;
}
default: {
t_52 = v7;
break;
}
}
((float *)d_7)[t_51] = t_52;
}
} else {
for (v6 = 0; v6 < t_3; v6++) {
int64_t t_54 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_4, 0)) tn_panic(1, 69524783387, t_54, l_4);
float t_55 = ((float *)d_4)[t_54];
v7 = t_55;
int32_t t_56; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_56), 0)) tn_panic(217, 69524783388, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783388, t_57, l_5);
float t_58 = ((float *)d_5)[t_57];
v8 = t_58;
int32_t t_59; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_59), 0)) tn_panic(217, 69524783389, 0, 0);
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(t_59, 1, &t_60), 0)) tn_panic(217, 69524783389, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783389, t_61, l_5);
float t_62 = ((float *)d_5)[t_61];
v9 = t_62;
int32_t t_63; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_63), 0)) tn_panic(217, 69524783390, 0, 0);
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(t_63, 2, &t_64), 0)) tn_panic(217, 69524783390, 0, 0);
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783390, t_65, l_5);
float t_66 = ((float *)d_5)[t_65];
v10 = t_66;
v11 = INT64_C(4294967295);
uint8_t t_67 = (v7 >= (0.0f));
if (t_67) {
t_67 = (v7 < (1.0f));
}
uint8_t t_68 = t_67;
if (t_68) {
t_68 = (v7 == v8);
}
uint8_t t_69 = t_68;
if (t_69) {
t_69 = (v9 >= (0.0f));
}
uint8_t t_70 = t_69;
if (t_70) {
t_70 = (v9 <= (65535.0f));
}
uint8_t t_71 = t_70;
if (t_71) {
t_71 = (v10 >= (0.0f));
}
uint8_t t_72 = t_71;
if (t_72) {
t_72 = (v10 <= (65535.0f));
}
uint8_t t_73 = t_72;
if (t_73) {
float t_74 = floorf(v9);
t_73 = (t_74 == v9);
}
uint8_t t_75 = t_73;
if (t_75) {
float t_76 = floorf(v10);
t_75 = (t_76 == v10);
}
uint8_t t_77 = t_75;
if (t_77) {
int32_t t_78; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_78), 0)) tn_panic(217, 69524783392, 0, 0);
int32_t t_79; if (__builtin_expect(__builtin_add_overflow(t_78, 3, &t_79), 0)) tn_panic(217, 69524783392, 0, 0);
int64_t t_80 = (int64_t)t_79;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783392, t_80, l_5);
float t_81 = ((float *)d_5)[t_80];
t_77 = (t_81 == (1.0f));
}
if (t_77) {
int64_t t_82 = tn_f2i(v9);
int64_t t_83 = tn_f2i(v10);
v12 = (t_82 | ((int64_t)((uint64_t)t_83 << (16 & 63))));
uint8_t t_84 = (v12 > INT64_C(0));
if (t_84) {
t_84 = (v12 <= ((int64_t)((int64_t)v2)));
}
if (t_84) {
v11 = v12;
}
}
int32_t t_85; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_85), 0)) tn_panic(217, 69524783396, 0, 0);
int64_t t_86 = (int64_t)t_85;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_6, 0)) tn_panic(1, 69524783396, t_86, l_6);
((tn_u8 *)d_6)[t_86] = ((int32_t)(v11 & INT64_C(255)));
int32_t t_87; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_87), 0)) tn_panic(217, 69524783397, 0, 0);
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(t_87, 1, &t_88), 0)) tn_panic(217, 69524783397, 0, 0);
int64_t t_89 = (int64_t)t_88;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_6, 0)) tn_panic(1, 69524783397, t_89, l_6);
((tn_u8 *)d_6)[t_89] = ((int32_t)((v11 >> (8 & 63)) & INT64_C(255)));
int32_t t_90; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_90), 0)) tn_panic(217, 69524783398, 0, 0);
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(t_90, 2, &t_91), 0)) tn_panic(217, 69524783398, 0, 0);
int64_t t_92 = (int64_t)t_91;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_6, 0)) tn_panic(1, 69524783398, t_92, l_6);
((tn_u8 *)d_6)[t_92] = ((int32_t)((v11 >> (16 & 63)) & INT64_C(255)));
int32_t t_93; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_93), 0)) tn_panic(217, 69524783399, 0, 0);
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(t_93, 3, &t_94), 0)) tn_panic(217, 69524783399, 0, 0);
int64_t t_95 = (int64_t)t_94;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)l_6, 0)) tn_panic(1, 69524783399, t_95, l_6);
((tn_u8 *)d_6)[t_95] = ((int32_t)((v11 >> (24 & 63)) & INT64_C(255)));
int64_t t_96 = (int64_t)v6;
float t_97;
uint8_t t_98 = (v11 == INT64_C(4294967295));
switch (t_98) {
case INT64_C(1):
{
t_97 = v5;
break;
}
default: {
t_97 = v7;
break;
}
}
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_7, 0)) tn_panic(1, 69524783400, t_96, l_7);
((float *)d_7)[t_96] = t_97;
}

}

}
static inline uint8_t f_mask_size(int64_t v0, int64_t v1) {
uint8_t t_1 = (v0 > INT64_C(0));
if (t_1) {
t_1 = (v1 > INT64_C(0));
}
uint8_t t_2 = t_1;
if (t_2) {
int64_t t_3 = INT64_C(2304000);
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 69524783406, 0, 0);
t_2 = (v0 <= (t_3 / v1));
}
return t_2;
}
static void f_channel_markup_shapes(tn_arr * v0, int32_t v1, tn_arr * v2) {
int32_t v3;
int32_t t_1 = v2->len;
int32_t t_2 = t_1;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t t_5 = INT64_C(0) * 4;
int64_t t_6 = v1;
int64_t t_7 = t_5 + t_6;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits_int(t_5, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1) && tn_fits_int(t_7, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1) && tn_fits(t_7, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_8 = (int64_t)v3;
int32_t t_9 = ((tn_u8 *)d_4)[(((int64_t)v3 * (int64_t)4) + (int64_t)v1)];
((tn_u8 *)d_3)[t_8] = t_9;
}
} else {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_10 = (int64_t)v3;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v3, 4, &t_11), 0)) tn_panic(217, 69524783409, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, v1, &t_12), 0)) tn_panic(217, 69524783409, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 69524783409, t_13, l_4);
int32_t t_14 = ((tn_u8 *)d_4)[t_13];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 69524783409, t_10, l_3);
((tn_u8 *)d_3)[t_10] = t_14;
}

}

}
static inline uint8_t f_mask_region(int64_t v0, int64_t v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5, int64_t v6, tn_arr * v7, tn_arr * v8) {
uint64_t v9;
int32_t v10;
int32_t v11;
int64_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
uint8_t t_1 = f_mask_size(v0, v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
int32_t t_3 = v2->len;
t_2 = (((int64_t)((int64_t)t_3)) != (v0 * v1));
}
uint8_t t_4 = t_2;
if (!t_4) {
t_4 = (v3 >= v5);
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v4 >= v6);
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v5 > v0);
}
uint8_t t_7 = t_6;
if (!t_7) {
t_7 = (v6 > v1);
}
if (t_7) {
return 0;
}
v9 = ((uint64_t)((v5 - v3) * (v6 - v4)));
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v7->len, 0)) tn_panic(1, 69524783417, t_8, v7->len);
uint64_t t_9 = ((uint64_t *)v7->p)[t_8];
if ((v9 > t_9)) {
return 0;
}
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v7->len, 0)) tn_panic(1, 69524783418, t_10, v7->len);
uint64_t t_11 = ((uint64_t *)v7->p)[t_10];
((uint64_t *)v7->p)[t_10] = (t_11 - v9);
v10 = 0;
v11 = 0;
v12 = INT64_C(0);
v13 = 0;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 69524783423, v4, 4);
if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 69524783423, v6, 4);
int32_t t_12 = ((int32_t)v6);
int64_t l_13 = v2->len; void *d_13 = (void *)v2->p;
int32_t t_14 = ((int32_t)v4);
{
for (v14 = t_14; v14 < t_12; v14++) {
if (__builtin_expect((int32_t)v0 != v0, 0)) tn_panic(17, 69524783424, v0, 4);
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(v14, ((int32_t)v0), &t_15), 0)) tn_panic(217, 69524783424, 0, 0);
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 69524783424, v3, 4);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, ((int32_t)v3), &t_16), 0)) tn_panic(217, 69524783424, 0, 0);
if (__builtin_expect((int32_t)v0 != v0, 0)) tn_panic(17, 69524783424, v0, 4);
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(v14, ((int32_t)v0), &t_17), 0)) tn_panic(217, 69524783424, 0, 0);
if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 69524783424, v5, 4);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, ((int32_t)v5), &t_18), 0)) tn_panic(217, 69524783424, 0, 0);
int32_t t_19 = t_18;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_16, t_19, l_13) && tn_counts_in(v10, INT64_C(1), t_16, t_19) && tn_counts_in(v11, INT64_C(1), t_16, t_19), 1), 1, 1.0)) {
for (v15 = t_16; v15 < t_19; v15++) {
int32_t t_20 = ((tn_u8 *)d_13)[(int64_t)v15];
v16 = t_20;
if ((v16 == 255)) {
v11 = (v11 + 1);
} else {
if ((v16 > 0)) {
v10 = (v10 + 1);
}
}
v12 = (v12 + ((int64_t)((int64_t)v16)));
int32_t t_21 = v16 > v13 ? v16 : v13;
v13 = t_21;
}
} else {
for (v15 = t_16; v15 < t_19; v15++) {
int64_t t_22 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_13, 0)) tn_panic(1, 69524783425, t_22, l_13);
int32_t t_23 = ((tn_u8 *)d_13)[t_22];
v16 = t_23;
if ((v16 == 255)) {
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_24), 0)) tn_panic(217, 69524783426, 0, 0);
v11 = t_24;
} else {
if ((v16 > 0)) {
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_25), 0)) tn_panic(217, 69524783426, 0, 0);
v10 = t_25;
}
}
v12 = (v12 + ((int64_t)((int64_t)v16)));
int32_t t_26 = v16 > v13 ? v16 : v13;
v13 = t_26;
}

}

}

}

int64_t t_27 = (int64_t)0;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v8->len, 0)) tn_panic(1, 69524783431, t_27, v8->len);
((uint64_t *)v8->p)[t_27] = v9;
int64_t t_28 = (int64_t)1;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v8->len, 0)) tn_panic(1, 69524783432, t_28, v8->len);
((uint64_t *)v8->p)[t_28] = ((uint64_t)((int64_t)v10));
int64_t t_29 = (int64_t)2;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v8->len, 0)) tn_panic(1, 69524783433, t_29, v8->len);
((uint64_t *)v8->p)[t_29] = ((uint64_t)((int64_t)v11));
int64_t t_30 = (int64_t)3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v8->len, 0)) tn_panic(1, 69524783434, t_30, v8->len);
((uint64_t *)v8->p)[t_30] = ((uint64_t)v12);
int64_t t_31 = (int64_t)4;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v8->len, 0)) tn_panic(1, 69524783435, t_31, v8->len);
((uint64_t *)v8->p)[t_31] = ((uint64_t)((int64_t)v13));
return 1;
}
static inline int64_t f__part_markup_shapes(float v0, double v1, uint8_t v2) {
double v3;
double v4;
float t_1 = tn_max_f32(v0, (0.0f));
float t_2 = tn_min_f32(t_1, (1.0f));
v3 = (((double)t_2) * v1);
double t_3;
uint8_t t_4 = v2;
switch (t_4) {
case INT64_C(1):
{
t_3 = (f_ceil(v3));
break;
}
default: {
double t_5 = floor(v3);
t_3 = t_5;
break;
}
}
v4 = t_3;
int64_t t_6 = tn_f2i(v4);
return t_6;
}
static inline uint8_t f_mask_mark(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7) {
S_markup_shapes_MarkBox v8;
double v9;
double v10;
E_46efb9c3 t_1 = f_reach_markup_shapes(v0, v1, v2, v3, v4);
E_46efb9c3 t_2 = t_1;
switch (t_2.tag) {
case INT64_C(0):
{
v8 = t_2.v0_0;
int64_t t_3 = (int64_t)2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783448, t_3, v0->len);
uint64_t t_4 = ((uint64_t *)v0->p)[t_3];
v9 = ((double)t_4);
int64_t t_5 = (int64_t)3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783449, t_5, v0->len);
uint64_t t_6 = ((uint64_t *)v0->p)[t_5];
v10 = ((double)t_6);
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783450, t_7, v0->len);
uint64_t t_8 = ((uint64_t *)v0->p)[t_7];
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783450, t_9, v0->len);
uint64_t t_10 = ((uint64_t *)v0->p)[t_9];
float t_11 = v8.f0;
int64_t t_12 = f__part_markup_shapes(t_11, v9, 0);
float t_13 = v8.f1;
int64_t t_14 = f__part_markup_shapes(t_13, v10, 0);
float t_15 = v8.f2;
int64_t t_16 = f__part_markup_shapes(t_15, v9, 1);
float t_17 = v8.f3;
int64_t t_18 = f__part_markup_shapes(t_17, v10, 1);
uint8_t t_19 = f_mask_region(((int64_t)t_8), ((int64_t)t_10), v5, t_12, t_14, t_16, t_18, v6, v7);
return t_19;
break;
}
case INT64_C(1):
{
return 0;
break;
}
default: __builtin_unreachable();
}
}
static inline int32_t f_drawn_markup_shapes(tn_arr * v0, double v1, double v2, double v3, double v4, uint8_t v5, uint8_t v6, tn_arr * v7) {
double v8;
double v9;
uint8_t t_1 = f_frame_good(v0, 0);
uint8_t t_2 = (!t_1);
if (!t_2) {
t_2 = v5;
}
uint8_t t_3 = t_2;
if (!t_3) {
uint8_t t_4 = f__finite_markup_shapes(v1);
t_3 = (!t_4);
}
uint8_t t_5 = t_3;
if (!t_5) {
uint8_t t_6 = f__finite_markup_shapes(v2);
t_5 = (!t_6);
}
uint8_t t_7 = t_5;
if (!t_7) {
uint8_t t_8 = f__finite_markup_shapes(v3);
t_7 = (!t_8);
}
uint8_t t_9 = t_7;
if (!t_9) {
uint8_t t_10 = f__finite_markup_shapes(v4);
t_9 = (!t_10);
}
uint8_t t_11 = t_9;
if (!t_11) {
t_11 = ((uint8_t)tn_lt_f64(v3, v1));
}
uint8_t t_12 = t_11;
if (!t_12) {
t_12 = ((uint8_t)tn_lt_f64(v4, v2));
}
if (t_12) {
return 2;
}
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783465, t_13, v0->len);
uint64_t t_14 = ((uint64_t *)v0->p)[t_13];
v8 = ((double)t_14);
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 69524783466, t_15, v0->len);
uint64_t t_16 = ((uint64_t *)v0->p)[t_15];
v9 = ((double)t_16);
uint8_t t_17 = ((uint8_t)tn_lt_f64((v3 + (1.0)), (0.0)));
if (!t_17) {
t_17 = ((uint8_t)tn_lt_f64((v4 + (1.0)), (0.0)));
}
uint8_t t_18 = t_17;
if (!t_18) {
t_18 = ((uint8_t)tn_lt_f64(v8, (v1 - (1.0))));
}
uint8_t t_19 = t_18;
if (!t_19) {
t_19 = ((uint8_t)tn_lt_f64(v9, (v2 - (1.0))));
}
if (t_19) {
return 0;
}
if ((!v6)) {
return 2;
}
int64_t t_20 = (int64_t)0;
double t_21 = tn_max_f64(((v1 - (1.0)) / v8), (0.0));
double t_22 = tn_min_f64(t_21, (1.0));
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v7->len, 0)) tn_panic(1, 69524783469, t_20, v7->len);
((float *)v7->p)[t_20] = ((float)t_22);
int64_t t_23 = (int64_t)1;
double t_24 = tn_max_f64(((v2 - (1.0)) / v9), (0.0));
double t_25 = tn_min_f64(t_24, (1.0));
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v7->len, 0)) tn_panic(1, 69524783470, t_23, v7->len);
((float *)v7->p)[t_23] = ((float)t_25);
int64_t t_26 = (int64_t)2;
double t_27 = tn_max_f64(((v3 + (1.0)) / v8), (0.0));
double t_28 = tn_min_f64(t_27, (1.0));
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v7->len, 0)) tn_panic(1, 69524783471, t_26, v7->len);
((float *)v7->p)[t_26] = ((float)t_28);
int64_t t_29 = (int64_t)3;
double t_30 = tn_max_f64(((v4 + (1.0)) / v9), (0.0));
double t_31 = tn_min_f64(t_30, (1.0));
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v7->len, 0)) tn_panic(1, 69524783472, t_29, v7->len);
((float *)v7->p)[t_29] = ((float)t_31);
return 1;
}
static inline int32_t f_overlaps(tn_arr * v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, uint8_t v5, tn_arr * v6) {
S_markup_shapes_MarkBox v7;
int32_t v8;
E_46efb9c3 t_1 = f_reach_markup_shapes(v0, v1, v2, v3, v4);
E_46efb9c3 t_2 = t_1;
switch (t_2.tag) {
case INT64_C(0):
{
v7 = t_2.v0_0;
if (v5) {
return 1;
}
int32_t t_3 = v6->len;
int32_t t_4 = (t_3 / 4);
int64_t l_5 = v6->len; void *d_5 = (void *)v6->p;
int64_t t_6 = INT64_C(0) * 4;
int64_t t_7 = 2;
int64_t t_8 = t_6 + t_7;
int64_t t_9 = INT64_C(0) * 4;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_8, (int64_t)(0) * 4, ((int64_t)(t_4) - 1) * 4 + 1, l_5) && tn_fits(t_9, (int64_t)(0) * 4, ((int64_t)(t_4) - 1) * 4 + 1, l_5), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_4; v8++) {
float t_10 = v7.f0;
float t_11 = ((float *)d_5)[(((int64_t)v8 * (int64_t)4) + (int64_t)2)];
uint8_t t_12 = (t_10 <= t_11);
if (t_12) {
float t_13 = v7.f2;
float t_14 = ((float *)d_5)[((int64_t)v8 * (int64_t)4)];
t_12 = (t_13 >= t_14);
}
uint8_t t_15 = t_12;
if (t_15) {
float t_16 = v7.f1;
int64_t t_17 = (((int64_t)v8 * (int64_t)4) + (int64_t)3);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783482, t_17, l_5);
float t_18 = ((float *)d_5)[t_17];
t_15 = (t_16 <= t_18);
}
uint8_t t_19 = t_15;
if (t_19) {
float t_20 = v7.f3;
int64_t t_21 = (((int64_t)v8 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783482, t_21, l_5);
float t_22 = ((float *)d_5)[t_21];
t_19 = (t_20 >= t_22);
}
if (t_19) {
return 1;
}
}
} else {
for (v8 = 0; v8 < t_4; v8++) {
float t_23 = v7.f0;
int64_t t_24 = (((int64_t)v8 * (int64_t)4) + (int64_t)2);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783482, t_24, l_5);
float t_25 = ((float *)d_5)[t_24];
uint8_t t_26 = (t_23 <= t_25);
if (t_26) {
float t_27 = v7.f2;
int64_t t_28 = ((int64_t)v8 * (int64_t)4);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783482, t_28, l_5);
float t_29 = ((float *)d_5)[t_28];
t_26 = (t_27 >= t_29);
}
uint8_t t_30 = t_26;
if (t_30) {
float t_31 = v7.f1;
int64_t t_32 = (((int64_t)v8 * (int64_t)4) + (int64_t)3);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783482, t_32, l_5);
float t_33 = ((float *)d_5)[t_32];
t_30 = (t_31 <= t_33);
}
uint8_t t_34 = t_30;
if (t_34) {
float t_35 = v7.f3;
int64_t t_36 = (((int64_t)v8 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_5, 0)) tn_panic(1, 69524783482, t_36, l_5);
float t_37 = ((float *)d_5)[t_36];
t_34 = (t_35 >= t_37);
}
if (t_34) {
return 1;
}
}

}

return 0;
break;
}
case INT64_C(1):
{
return (-1);
break;
}
default: __builtin_unreachable();
}
}
static inline tn_str * f_thing(uint64_t v0) {
static const struct { int32_t len; char d[8]; } s_1 = { 7, { 101,110,116,105,116,121,58,0 } };
tn_str * t_2 = tn_str_u64((v0 & UINT64_C(4294967295)));
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 58,0 } };
tn_str * t_4 = tn_str_u64((v0 >> (32 & 63)));
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_2, ((tn_str *)&s_3), t_4 }, 4);
return t_5;
}
static inline uint8_t f_thing_good(uint64_t v0) {
return ((v0 & UINT64_C(4294967295)) != UINT64_C(4294967295));
}
static tn_str * f__exact_markup_story(int64_t v0) {
uint64_t v1;
tn_str * v2;
int64_t v3;
int own2 = 0;
uint64_t t_1;
uint8_t t_2 = (v0 < INT64_C(0));
switch (t_2) {
case INT64_C(1):
{
t_1 = (((uint64_t)(- (v0 + INT64_C(1)))) + ((uint64_t)UINT64_C(1)));
break;
}
default: {
t_1 = ((uint64_t)v0);
break;
}
}
v1 = t_1;
tn_str * t_3;
uint8_t t_4 = (v0 < INT64_C(0));
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 45,0 } };
t_3 = ((tn_str *)&s_5);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
t_3 = ((tn_str *)&s_6);
break;
}
}
uint64_t t_7 = ((uint64_t)UINT64_C(65536));
if (__builtin_expect(t_7 == 0, 0)) tn_panic(2, 92241133589, 0, 0);
tn_str * t_8 = tn_str_u64((v1 / t_7));
tn_str * t_9 = tn_concat(t_3, t_8);
v2 = t_9;
own2 = 0;
uint64_t t_10 = ((uint64_t)UINT64_C(65536));
if (__builtin_expect(t_10 == 0, 0)) tn_panic(2, 92241133590, 0, 0);
v3 = ((int64_t)(v1 % t_10));
if ((v3 == INT64_C(0))) {
own2 = 0;
return v2;
}
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 46,0 } };
v2 = tn_append(v2, own2, ((tn_str *)&s_11)); own2 = 1;
for (;;) {
if (!(v3 != INT64_C(0))) break;
v3 = (v3 * INT64_C(10));
int64_t t_12 = INT64_C(65536);
_Alignas(8) char b_13[72];
tn_str * t_14 = tn_str_int_at(b_13, (v3 / t_12));
v2 = tn_append(v2, own2, t_14); own2 = 1;
int64_t t_15 = INT64_C(65536);
v3 = (v3 % t_15);
}


own2 = 0;
return v2;
}
static tn_str * f_value_markup_story(int32_t v0, tn_arr * v1, int32_t v2) {
if ((v0 == 0)) {
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133602, t_1, v1->len);
int64_t t_2 = ((int64_t *)v1->p)[t_1];
tn_str * t_3 = tn_str_int(t_2);
return t_3;
}
tn_str * t_4;
uint8_t t_5 = (v0 == 2);
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133603, t_6, v1->len);
int64_t t_7 = ((int64_t *)v1->p)[t_6];
tn_str * t_8 = f__exact_markup_story(t_7);
static const struct { int32_t len; char d[3]; } s_9 = { 2, { 44,32,0 } };
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_10), 0)) tn_panic(217, 92241133603, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133603, t_11, v1->len);
int64_t t_12 = ((int64_t *)v1->p)[t_11];
tn_str * t_13 = f__exact_markup_story(t_12);
static const struct { int32_t len; char d[3]; } s_14 = { 2, { 44,32,0 } };
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_15), 0)) tn_panic(217, 92241133603, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133603, t_16, v1->len);
int64_t t_17 = ((int64_t *)v1->p)[t_16];
tn_str * t_18 = f__exact_markup_story(t_17);
tn_str * t_19 = tn_concat_n((tn_str *[]){ t_8, ((tn_str *)&s_9), t_13, ((tn_str *)&s_14), t_18 }, 5);
t_4 = t_19;
break;
}
default: {
int64_t t_20 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133603, t_20, v1->len);
int64_t t_21 = ((int64_t *)v1->p)[t_20];
tn_str * t_22 = f__exact_markup_story(t_21);
t_4 = t_22;
break;
}
}
return t_4;
}
static inline tn_str * f_kind_name_markup_story(int32_t v0) {
tn_str * t_1;
uint8_t t_2 = (v0 >= 0);
if (t_2) {
S_0globals * t_3 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_4 = t_3->f31;
int32_t t_5 = t_4->len;
t_2 = (v0 < t_5);
}
uint8_t t_6 = t_2;
switch (t_6) {
case INT64_C(1):
{
S_0globals * t_7 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_8 = t_7->f31;
int64_t t_9 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 92241133618, t_9, t_8->len);
tn_str * t_10 = ((tn_str * *)t_8->p)[t_9];
t_1 = t_10;
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 117,110,107,110,111,119,110,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
}
return t_1;
}
static inline tn_str * f_state_name_markup_story(int32_t v0) {
tn_str * t_1;
uint8_t t_2 = (v0 >= 0);
if (t_2) {
S_0globals * t_3 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_4 = t_3->f32;
int32_t t_5 = t_4->len;
t_2 = (v0 < t_5);
}
uint8_t t_6 = t_2;
switch (t_6) {
case INT64_C(1):
{
S_0globals * t_7 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_8 = t_7->f32;
int64_t t_9 = (int64_t)v0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 92241133619, t_9, t_8->len);
tn_str * t_10 = ((tn_str * *)t_8->p)[t_9];
t_1 = t_10;
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 117,110,107,110,111,119,110,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
}
return t_1;
}
static inline void f__put_markup_story(S_markup_story__Row * v0, tn_str * v1, S_game_data_Node * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
tn_str * t_2 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_2;
tn_arr * t_3 = v0->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, 8, ks);
#else
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, 4, ks);
#endif
((S_game_data_Node * *)t_3->p)[t_3->len++] = v2;
}
static void f__number_markup_story(S_markup_story__Row * v0, tn_str * v1, int64_t v2) {
tn_str * t_1 = tn_str_int(v2);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 92241133631);
tn_arr * t_3 = tn_arr_new(0, 8, 92241133631);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 92241133631);
tn_arr * t_3 = tn_arr_new(0, 4, 92241133631);
#endif
S_game_data_Node * t_4 = tn_alloc(sizeof(S_game_data_Node));
t_4->f0 = 2;
t_4->f1 = t_1;
t_4->f2 = t_2;
t_4->f3 = t_3;
f__put_markup_story(v0, v1, t_4);
}
static void f__word_markup_story(S_markup_story__Row * v0, tn_str * v1, tn_str * v2) {
S_game_data_Node * t_1 = f_text_of_game_data(v2);
f__put_markup_story(v0, v1, t_1);
}
static S_game_data_Node * f__done_markup_story(S_markup_story__Row * v0) {
tn_arr * t_1 = v0->f0;
tn_arr * t_2 = v0->f1;
S_game_data_Node * t_3 = f_object_answer(t_1, t_2);
return t_3;
}
static inline S_markup_story__Row * f__new_markup_story(void) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 92241133637);
tn_arr * t_2 = tn_arr_new(0, 8, 92241133637);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 92241133637);
tn_arr * t_2 = tn_arr_new(0, 4, 92241133637);
#endif
S_markup_story__Row * t_3 = tn_alloc(sizeof(S_markup_story__Row));
t_3->f0 = t_1;
t_3->f1 = t_2;
return t_3;
}
static S_game_data_Node * f_causes(tn_arr * v0, tn_str * v1, tn_str * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
S_markup_story__Row * v6;
int32_t v7;
int32_t v8;
int64_t v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int64_t v13;
tn_arr * v14;
int32_t v15;
S_markup_story__Row * t_1 = f__new_markup_story();
v6 = t_1;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133644, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 92241133644, t_3, 4);
v7 = ((int32_t)t_3);
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 115,99,104,101,109,97,0 } };
f__number_markup_story(v6, ((tn_str *)&s_4), INT64_C(1));
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 101,110,116,105,116,121,0 } };
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133646, t_6, v0->len);
int64_t t_7 = ((int64_t *)v0->p)[t_6];
tn_str * t_8 = f_thing(((uint64_t)t_7));
f__word_markup_story(v6, ((tn_str *)&s_5), t_8);
static const struct { int32_t len; char d[10]; } s_9 = { 9, { 99,111,109,112,111,110,101,110,116,0 } };
tn_str * t_10 = f_text_redact(v1, v5);
f__word_markup_story(v6, ((tn_str *)&s_9), t_10);
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 102,105,101,108,100,0 } };
tn_str * t_12 = f_text_redact(v2, v5);
f__word_markup_story(v6, ((tn_str *)&s_11), t_12);
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 102,111,114,109,97,116,0 } };
tn_str * t_14;
uint8_t t_15 = (v7 == 0);
switch (t_15) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 105,110,116,54,52,0 } };
t_14 = ((tn_str *)&s_16);
break;
}
default: {
tn_str * t_17;
uint8_t t_18 = (v7 == 2);
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s_19 = { 8, { 118,101,99,51,45,113,49,54,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[4]; } s_20 = { 3, { 113,49,54,0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
t_14 = t_17;
break;
}
}
f__word_markup_story(v6, ((tn_str *)&s_13), t_14);
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 115,116,97,116,101,0 } };
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133650, t_22, v0->len);
int64_t t_23 = ((int64_t *)v0->p)[t_22];
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 92241133650, t_23, 4);
tn_str * t_24 = f_state_name_markup_story(((int32_t)t_23));
f__word_markup_story(v6, ((tn_str *)&s_21), t_24);
static const struct { int32_t len; char d[10]; } s_25 = { 9, { 115,116,97,114,116,84,105,99,107,0 } };
int64_t t_26 = (int64_t)3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133651, t_26, v0->len);
int64_t t_27 = ((int64_t *)v0->p)[t_26];
f__number_markup_story(v6, ((tn_str *)&s_25), t_27);
static const struct { int32_t len; char d[9]; } s_28 = { 8, { 108,97,115,116,84,105,99,107,0 } };
int64_t t_29 = (int64_t)4;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133652, t_29, v0->len);
int64_t t_30 = ((int64_t *)v0->p)[t_29];
f__number_markup_story(v6, ((tn_str *)&s_28), t_30);
static const struct { int32_t len; char d[15]; } s_31 = { 14, { 109,105,115,115,105,110,103,79,114,105,103,105,110,115,0 } };
int64_t t_32 = (int64_t)5;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133653, t_32, v0->len);
int64_t t_33 = ((int64_t *)v0->p)[t_32];
f__number_markup_story(v6, ((tn_str *)&s_31), t_33);
static const struct { int32_t len; char d[8]; } s_34 = { 7, { 101,118,105,99,116,101,100,0 } };
int64_t t_35 = (int64_t)6;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133654, t_35, v0->len);
int64_t t_36 = ((int64_t *)v0->p)[t_35];
f__number_markup_story(v6, ((tn_str *)&s_34), t_36);
int32_t t_37 = v3->len;
v8 = (t_37 / 20);
int64_t t_38;
uint8_t t_39 = (v8 > 0);
switch (t_39) {
case INT64_C(1):
{
int64_t t_40 = (int64_t)0;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v3->len, 0)) tn_panic(1, 92241133656, t_40, v3->len);
int64_t t_41 = ((int64_t *)v3->p)[t_40];
t_38 = t_41;
break;
}
default: {
t_38 = ((int64_t)INT64_C(0));
break;
}
}
v9 = t_38;
tn_arr * t_42 = tn_del_arr_fill(v8, &(uint8_t){ 0 }, 1, 5187, 92241133658);
v10 = t_42;
int32_t t_43 = v8;
int64_t l_44 = v3->len; void *d_44 = (void *)v3->p;
int64_t l_45 = v10->len; void *d_45 = (void *)v10->p;
char *m_46 = tn_mark();
int64_t dr_47 = tn_del_in();
{
for (v11 = 0; v11 < t_43; v11++) { tn_release(m_46); tn_del_round(dr_47);
v12 = ((v8 - 1) - v11);
int64_t t_48 = (((int64_t)v12 * (int64_t)20) + (int64_t)2);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_44, 0)) tn_panic(1, 92241133661, t_48, l_44);
int64_t t_49 = ((int64_t *)d_44)[t_48];
if ((t_49 == INT64_C(4))) {
int64_t t_50 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_45, 0)) tn_panic(1, 92241133661, t_50, l_45);
((tn_u8 *)d_45)[t_50] = 1;
}
int64_t t_51 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_45, 0)) tn_panic(1, 92241133662, t_51, l_45);
uint8_t t_52 = ((tn_u8 *)d_45)[t_51];
if ((!t_52)) {
continue;
}
int64_t t_53 = (((int64_t)v12 * (int64_t)20) + (int64_t)3);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_44, 0)) tn_panic(1, 92241133663, t_53, l_44);
int64_t t_54 = ((int64_t *)d_44)[t_53];
int64_t t_55 = (((int64_t)v12 * (int64_t)20) + (int64_t)4);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_44, 0)) tn_panic(1, 92241133663, t_55, l_44);
int64_t t_56 = ((int64_t *)d_44)[t_55];
tn_arr * t_57 = tn_del_arr_new(0, 2, 8, 5184, 92241133663);
((int64_t *)t_57->p)[0] = t_54;
((int64_t *)t_57->p)[1] = t_56;
tn_arr * t_58 = t_57;
int32_t t_59 = t_58->len;
for (int64_t it_58 = 0; it_58 < t_59; it_58++) {
v13 = ((int64_t *)t_58->p)[it_58];
uint8_t t_60 = f__there_markup_story(v13, v9, v8);
if (t_60) {
int64_t t_61 = (v13 - v9);
if (__builtin_expect((int32_t)t_61 != t_61, 0)) tn_panic(17, 92241133663, t_61, 4);
int64_t t_62 = (int64_t)((int32_t)t_61);
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_45, 0)) tn_panic(1, 92241133663, t_62, l_45);
((tn_u8 *)d_45)[t_62] = 1;
}
}


}
tn_release(m_46); tn_del_round(dr_47);
}
 tn_del_out(dr_47);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_63 = tn_arr_new(0, 8, 92241133665);
#else
tn_arr * t_63 = tn_arr_new(0, 4, 92241133665);
#endif
v14 = t_63;
int32_t t_64 = v8;
{
for (v15 = 0; v15 < t_64; v15++) {
int64_t t_65 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v10->len, 0)) tn_panic(1, 92241133666, t_65, v10->len);
uint8_t t_66 = ((tn_u8 *)v10->p)[t_65];
if (t_66) {
int64_t t_67 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v4->len, 0)) tn_panic(1, 92241133666, t_67, v4->len);
tn_str * t_68 = ((tn_str * *)v4->p)[t_67];
S_game_data_Node * t_69 = f__node_markup_story(v7, v3, (v15 * 20), t_68, v5, v9, v8);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v14->len == v14->cap, 0)) tn_grow(v14, 8);
#else
if (__builtin_expect(v14->len == v14->cap, 0)) tn_grow(v14, 4);
#endif
((S_game_data_Node * *)v14->p)[v14->len++] = t_69;
}
}

}

static const struct { int32_t len; char d[6]; } s_70 = { 5, { 110,111,100,101,115,0 } };
S_game_data_Node * t_71 = f_list_answer(v14);
f__put_markup_story(v6, ((tn_str *)&s_70), t_71);
S_game_data_Node * t_72 = f__done_markup_story(v6);
return t_72;
}
static inline uint8_t f__there_markup_story(int64_t v0, int64_t v1, int32_t v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 < (v1 + ((int64_t)((int64_t)v2))));
}
return t_1;
}
static S_game_data_Node * f__node_markup_story(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3, tn_arr * v4, int64_t v5, int32_t v6) {
S_markup_story__Row * v7;
int32_t v8;
int64_t v9;
int64_t v10;
S_markup_story__Row * t_1 = f__new_markup_story();
v7 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_2), 0)) tn_panic(217, 92241133675, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133675, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 92241133675, t_4, 4);
v8 = ((int32_t)t_4);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v2, 3, &t_5), 0)) tn_panic(217, 92241133676, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133676, t_6, v1->len);
int64_t t_7 = ((int64_t *)v1->p)[t_6];
v9 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v2, 4, &t_8), 0)) tn_panic(217, 92241133677, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133677, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
v10 = t_10;
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 105,100,0 } };
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133678, t_12, v1->len);
int64_t t_13 = ((int64_t *)v1->p)[t_12];
f__number_markup_story(v7, ((tn_str *)&s_11), t_13);
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 116,105,99,107,0 } };
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_15), 0)) tn_panic(217, 92241133679, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133679, t_16, v1->len);
int64_t t_17 = ((int64_t *)v1->p)[t_16];
f__number_markup_story(v7, ((tn_str *)&s_14), t_17);
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 107,105,110,100,0 } };
tn_str * t_19 = f_kind_name_markup_story(v8);
f__word_markup_story(v7, ((tn_str *)&s_18), t_19);
if ((v9 != INT64_C(0))) {
static const struct { int32_t len; char d[7]; } s_20 = { 6, { 112,97,114,101,110,116,0 } };
f__number_markup_story(v7, ((tn_str *)&s_20), v9);
}
if ((v10 != INT64_C(0))) {
static const struct { int32_t len; char d[8]; } s_21 = { 7, { 99,111,110,116,101,120,116,0 } };
f__number_markup_story(v7, ((tn_str *)&s_21), v10);
}
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v2, 5, &t_22), 0)) tn_panic(217, 92241133683, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133683, t_23, v1->len);
int64_t t_24 = ((int64_t *)v1->p)[t_23];
if ((t_24 != INT64_C(0))) {
static const struct { int32_t len; char d[14]; } s_25 = { 13, { 112,114,101,118,105,111,117,115,86,97,108,117,101,0 } };
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v2, 5, &t_26), 0)) tn_panic(217, 92241133683, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133683, t_27, v1->len);
int64_t t_28 = ((int64_t *)v1->p)[t_27];
f__number_markup_story(v7, ((tn_str *)&s_25), t_28);
}
if ((v8 == 0)) {
static const struct { int32_t len; char d[7]; } s_29 = { 6, { 115,121,115,116,101,109,0 } };
tn_str * t_30 = f_text_redact(v3, v4);
f__word_markup_story(v7, ((tn_str *)&s_29), t_30);
}
if ((v8 == 1)) {
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 116,121,112,101,0 } };
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v2, 6, &t_32), 0)) tn_panic(217, 92241133686, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133686, t_33, v1->len);
int64_t t_34 = ((int64_t *)v1->p)[t_33];
f__number_markup_story(v7, ((tn_str *)&s_31), t_34);
static const struct { int32_t len; char d[7]; } s_35 = { 6, { 112,108,97,121,101,114,0 } };
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v2, 7, &t_36), 0)) tn_panic(217, 92241133687, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133687, t_37, v1->len);
int64_t t_38 = ((int64_t *)v1->p)[t_37];
f__number_markup_story(v7, ((tn_str *)&s_35), t_38);
static const struct { int32_t len; char d[9]; } s_39 = { 8, { 115,101,113,117,101,110,99,101,0 } };
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v2, 8, &t_40), 0)) tn_panic(217, 92241133688, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133688, t_41, v1->len);
int64_t t_42 = ((int64_t *)v1->p)[t_41];
f__number_markup_story(v7, ((tn_str *)&s_39), t_42);
}
uint8_t t_43 = (v8 == 3);
if (!t_43) {
t_43 = (v8 == 2);
}
if (t_43) {
static const struct { int32_t len; char d[11]; } s_44 = { 10, { 101,118,101,110,116,73,110,100,101,120,0 } };
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v2, 9, &t_45), 0)) tn_panic(217, 92241133690, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133690, t_46, v1->len);
int64_t t_47 = ((int64_t *)v1->p)[t_46];
f__number_markup_story(v7, ((tn_str *)&s_44), t_47);
}
if ((v8 == 2)) {
static const struct { int32_t len; char d[5]; } s_48 = { 4, { 116,121,112,101,0 } };
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v2, 6, &t_49), 0)) tn_panic(217, 92241133692, 0, 0);
int64_t t_50 = (int64_t)t_49;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133692, t_50, v1->len);
int64_t t_51 = ((int64_t *)v1->p)[t_50];
f__number_markup_story(v7, ((tn_str *)&s_48), t_51);
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v2, 10, &t_52), 0)) tn_panic(217, 92241133693, 0, 0);
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133693, t_53, v1->len);
int64_t t_54 = ((int64_t *)v1->p)[t_53];
if ((t_54 != INT64_C(0))) {
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 97,0 } };
int64_t t_56 = (int64_t)((int32_t)((((int64_t)v2) + INT64_C(11))));
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133693, t_56, v1->len);
int64_t t_57 = ((int64_t *)v1->p)[t_56];
tn_str * t_58 = f_thing(((uint64_t)t_57));
f__word_markup_story(v7, ((tn_str *)&s_55), t_58);
}
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(v2, 12, &t_59), 0)) tn_panic(217, 92241133694, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133694, t_60, v1->len);
int64_t t_61 = ((int64_t *)v1->p)[t_60];
if ((t_61 != INT64_C(0))) {
static const struct { int32_t len; char d[2]; } s_62 = { 1, { 98,0 } };
int64_t t_63 = (int64_t)((int32_t)((((int64_t)v2) + INT64_C(13))));
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133694, t_63, v1->len);
int64_t t_64 = ((int64_t *)v1->p)[t_63];
tn_str * t_65 = f_thing(((uint64_t)t_64));
f__word_markup_story(v7, ((tn_str *)&s_62), t_65);
}
}
if ((v8 == 4)) {
static const struct { int32_t len; char d[7]; } s_66 = { 6, { 98,101,102,111,114,101,0 } };
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(v2, 14, &t_67), 0)) tn_panic(217, 92241133697, 0, 0);
tn_str * t_68 = f_value_markup_story(v0, v1, t_67);
tn_str * t_69 = f_text_redact(t_68, v4);
f__word_markup_story(v7, ((tn_str *)&s_66), t_69);
static const struct { int32_t len; char d[6]; } s_70 = { 5, { 97,102,116,101,114,0 } };
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v2, 17, &t_71), 0)) tn_panic(217, 92241133698, 0, 0);
tn_str * t_72 = f_value_markup_story(v0, v1, t_71);
tn_str * t_73 = f_text_redact(t_72, v4);
f__word_markup_story(v7, ((tn_str *)&s_70), t_73);
}
uint8_t t_74 = (v9 == INT64_C(0));
if (!t_74) {
uint8_t t_75 = f__there_markup_story(v9, v5, v6);
t_74 = (!t_75);
}
if (t_74) {
static const struct { int32_t len; char d[7]; } s_76 = { 6, { 111,114,105,103,105,110,0 } };
tn_str * t_77;
uint8_t t_78 = (v9 != INT64_C(0));
switch (t_78) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_79 = { 7, { 101,118,105,99,116,101,100,0 } };
t_77 = ((tn_str *)&s_79);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_80 = { 7, { 117,110,107,110,111,119,110,0 } };
t_77 = ((tn_str *)&s_80);
break;
}
}
f__word_markup_story(v7, ((tn_str *)&s_76), t_77);
}
uint8_t t_81 = (v10 != INT64_C(0));
if (t_81) {
uint8_t t_82 = f__there_markup_story(v10, v5, v6);
t_81 = (!t_82);
}
if (t_81) {
static const struct { int32_t len; char d[11]; } s_83 = { 10, { 99,111,110,116,101,120,116,71,97,112,0 } };
S_game_data_Node * t_84 = f_flag_answer(1);
f__put_markup_story(v7, ((tn_str *)&s_83), t_84);
}
S_game_data_Node * t_85 = f__done_markup_story(v7);
return t_85;
}
static inline uint8_t f_path_good(tn_str * v0) {
int32_t v1;
int32_t v2;
tn_str * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
uint8_t t_3 = (t_2 == 0);
if (!t_3) {
int32_t t_4 = v0->len;
t_3 = (t_4 > 256);
}
uint8_t t_5 = t_3;
if (!t_5) {
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133709, t_6, v0->len);
int32_t t_7 = (uint8_t)v0->d[t_6];
t_5 = (t_7 == 47);
}
if (t_5) {
uint8_t t_8 = 0;
tn_release(mark); tn_del_out(dr_1); return t_8;
}
int32_t t_9 = v0->len;
int32_t t_10 = t_9;
int64_t l_11 = v0->len; void *d_11 = (void *)v0->d;
{
for (v1 = 0; v1 < t_10; v1++) {
int64_t t_12 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_11, 0)) tn_panic(1, 92241133711, t_12, l_11);
int32_t t_13 = (uint8_t)((char *)d_11)[t_12];
v2 = t_13;
uint8_t t_14 = (v2 == 58);
if (!t_14) {
t_14 = (v2 == 92);
}
uint8_t t_15 = t_14;
if (!t_15) {
t_15 = (v2 < 32);
}
if (t_15) {
uint8_t t_16 = 0;
tn_release(mark); tn_del_out(dr_1); return t_16;
}
}

}

static const struct { int32_t len; char d[2]; } s_17 = { 1, { 47,0 } };
tn_arr * t_18 = tn_split(v0, ((tn_str *)&s_17), 92241133714);
tn_arr *x_19 = t_18;
int64_t n_19 = x_19->len;
tn_str * *p_19 = x_19->p;
uint8_t t_19 = 1;
struct c_mesh_reduce_288 c_mesh_reduce_288 = { p_19, 0 };
if (tn_par(w_mesh_reduce_272, &c_mesh_reduce_288, sizeof c_mesh_reduce_288, n_19, 64, 1)) {
t_19 = !tn_par_any();
} else {
for (int64_t i_19 = 0; i_19 < n_19; i_19++) {
v3 = p_19[i_19];
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
uint8_t t_21 = ((uint8_t)!tn_streq(v3, ((tn_str *)&s_20)));
if (t_21) {
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 46,0 } };
t_21 = ((uint8_t)!tn_streq(v3, ((tn_str *)&s_22)));
}
uint8_t t_23 = t_21;
if (t_23) {
static const struct { int32_t len; char d[3]; } s_24 = { 2, { 46,46,0 } };
t_23 = ((uint8_t)!tn_streq(v3, ((tn_str *)&s_24)));
}
if (!t_23) { t_19 = 0; break; }
}
}
uint8_t t_25 = t_19;
tn_release(mark); tn_del_out(dr_1); return t_25;
}
static S_game_data_Node * f_trace_markup_story(uint64_t v0, uint8_t v1, tn_arr * v2, int64_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, int64_t v8, tn_arr * v9) {
S_markup_story__Row * v10;
tn_arr * v11;
int32_t v12;
uint64_t v13;
uint64_t v14;
S_markup_story__Row * v15;
uint64_t v16;
tn_arr * v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
int32_t v22;
uint8_t v23;
int32_t v24;
uint8_t v25;
S_markup_story__Row * v26;
int32_t v27;
int32_t v28;
tn_arr * v29;
int32_t v30;
S_markup_story__Row * v31;
tn_str * v32;
int64_t v33;
S_markup_story__Row * v34;
tn_str * v35;
S_game_data_Node * v36;
S_markup_story__Row * v37;
tn_str * v38;
tn_str * v39;
S_markup_story__Row * v40;
tn_str * v41;
S_game_data_Node * v42;
S_markup_story__Row * v43;
tn_str * v44;
tn_str * v45;
S_markup_story__Row * v46;
tn_str * v47;
S_game_data_Node * v48;
S_markup_story__Row * v49;
tn_str * v50;
tn_str * v51;
S_markup_story__Row * v52;
tn_str * v53;
S_game_data_Node * v54;
S_markup_story__Row * v55;
tn_str * v56;
int64_t v57;
S_markup_story__Row * v58;
tn_str * v59;
S_game_data_Node * v60;
S_markup_story__Row * v61;
tn_str * v62;
int64_t v63;
S_markup_story__Row * v64;
tn_str * v65;
S_game_data_Node * v66;
S_markup_story__Row * v67;
tn_str * v68;
int64_t v69;
S_markup_story__Row * v70;
tn_str * v71;
S_game_data_Node * v72;
S_markup_story__Row * v73;
tn_str * v74;
int64_t v75;
S_markup_story__Row * v76;
tn_str * v77;
S_game_data_Node * v78;
S_markup_story__Row * v79;
tn_str * v80;
tn_str * v81;
S_markup_story__Row * v82;
tn_str * v83;
S_game_data_Node * v84;
S_markup_story__Row * v85;
tn_str * v86;
tn_str * v87;
S_markup_story__Row * v88;
tn_str * v89;
S_game_data_Node * v90;
S_markup_story__Row * v91;
tn_str * v92;
tn_str * v93;
S_markup_story__Row * v94;
tn_str * v95;
S_game_data_Node * v96;
S_markup_story__Row * v97;
tn_str * v98;
tn_str * v99;
S_markup_story__Row * v100;
tn_str * v101;
S_game_data_Node * v102;
S_markup_story__Row * t_1 = f__new_markup_story();
v10 = t_1;
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 101,110,116,105,116,121,0 } };
tn_str * t_3 = f_thing(v0);
f__word_markup_story(v10, ((tn_str *)&s_2), t_3);
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 115,101,108,101,99,116,105,111,110,0 } };
tn_str * t_5;
uint8_t t_6 = v1;
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[19]; } s_7 = { 18, { 112,114,111,106,101,99,116,101,100,67,97,110,100,105,100,97,116,101,0 } };
t_5 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[12]; } s_8 = { 11, { 111,112,97,113,117,101,80,105,120,101,108,0 } };
t_5 = ((tn_str *)&s_8);
break;
}
}
f__word_markup_story(v10, ((tn_str *)&s_4), t_5);
static const struct { int32_t len; char d[9]; } s_9 = { 8, { 101,118,105,100,101,110,99,101,0 } };
static const struct { int32_t len; char d[15]; } s_10 = { 14, { 114,101,102,101,114,101,110,99,101,115,79,110,108,121,0 } };
f__word_markup_story(v10, ((tn_str *)&s_9), ((tn_str *)&s_10));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 92241133728);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 92241133728);
#endif
v11 = t_11;
int32_t t_12 = v2->len;
int32_t t_13 = (t_12 / 4);
{
for (v12 = 0; v12 < t_13; v12++) {
int64_t t_14 = ((int64_t)v12 * (int64_t)4);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 92241133730, t_14, v2->len);
uint64_t t_15 = ((uint64_t *)v2->p)[t_14];
v13 = t_15;
int64_t t_16 = (((int64_t)v12 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 92241133731, t_16, v2->len);
uint64_t t_17 = ((uint64_t *)v2->p)[t_16];
v14 = t_17;
uint8_t t_18 = (v13 != v0);
if (t_18) {
t_18 = (v14 != v0);
}
if (t_18) {
continue;
}
S_markup_story__Row * t_19 = f__new_markup_story();
v15 = t_19;
int64_t t_20 = (((int64_t)v12 * (int64_t)4) + (int64_t)2);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 92241133734, t_20, v2->len);
uint64_t t_21 = ((uint64_t *)v2->p)[t_20];
v33 = ((int64_t)t_21);
tn_str * t_22 = tn_str_int(v33);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_23 = tn_arr_new(0, 8, 92241133631);
tn_arr * t_24 = tn_arr_new(0, 8, 92241133631);
#else
tn_arr * t_23 = tn_arr_new(0, 4, 92241133631);
tn_arr * t_24 = tn_arr_new(0, 4, 92241133631);
#endif
S_game_data_Node * t_25 = tn_alloc(sizeof(S_game_data_Node));
t_25->f0 = 2;
t_25->f1 = t_22;
t_25->f2 = t_23;
t_25->f3 = t_24;
v36 = t_25;
tn_arr * t_26 = v15->f0;
static const struct { int32_t len; char d[5]; } s_27 = { 4, { 116,121,112,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_26->len == t_26->cap, 0)) tn_grow(t_26, 8);
#else
if (__builtin_expect(t_26->len == t_26->cap, 0)) tn_grow(t_26, 4);
#endif
((tn_str * *)t_26->p)[t_26->len++] = ((tn_str *)&s_27);
tn_arr * t_28 = v15->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_28->len == t_28->cap, 0)) tn_grow(t_28, 8);
#else
if (__builtin_expect(t_28->len == t_28->cap, 0)) tn_grow(t_28, 4);
#endif
((S_game_data_Node * *)t_28->p)[t_28->len++] = v36;
tn_str * t_29;
uint8_t t_30 = (v13 == v14);
switch (t_30) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 98,111,116,104,0 } };
t_29 = ((tn_str *)&s_31);
break;
}
default: {
tn_str * t_32;
uint8_t t_33 = (v13 == v0);
switch (t_33) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_34 = { 1, { 97,0 } };
t_32 = ((tn_str *)&s_34);
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 98,0 } };
t_32 = ((tn_str *)&s_35);
break;
}
}
t_29 = t_32;
break;
}
}
v39 = t_29;
S_game_data_Node * t_36 = f_text_of_game_data(v39);
v42 = t_36;
tn_arr * t_37 = v15->f0;
static const struct { int32_t len; char d[5]; } s_38 = { 4, { 114,111,108,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow(t_37, 8);
#else
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow(t_37, 4);
#endif
((tn_str * *)t_37->p)[t_37->len++] = ((tn_str *)&s_38);
tn_arr * t_39 = v15->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_39->len == t_39->cap, 0)) tn_grow(t_39, 8);
#else
if (__builtin_expect(t_39->len == t_39->cap, 0)) tn_grow(t_39, 4);
#endif
((S_game_data_Node * *)t_39->p)[t_39->len++] = v42;
int64_t t_40 = (((int64_t)v12 * (int64_t)4) + (int64_t)3);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v2->len, 0)) tn_panic(1, 92241133736, t_40, v2->len);
uint64_t t_41 = ((uint64_t *)v2->p)[t_40];
if ((t_41 == UINT64_C(1))) {
static const struct { int32_t len; char d[15]; } s_42 = { 14, { 109,111,116,105,111,110,70,105,110,105,115,104,101,100,0 } };
S_game_data_Node * t_43 = f_text_of_game_data(((tn_str *)&s_42));
v48 = t_43;
tn_arr * t_44 = v15->f0;
static const struct { int32_t len; char d[13]; } s_45 = { 12, { 112,114,101,115,101,110,116,97,116,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_44->len == t_44->cap, 0)) tn_grow(t_44, 8);
#else
if (__builtin_expect(t_44->len == t_44->cap, 0)) tn_grow(t_44, 4);
#endif
((tn_str * *)t_44->p)[t_44->len++] = ((tn_str *)&s_45);
tn_arr * t_46 = v15->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_46->len == t_46->cap, 0)) tn_grow(t_46, 8);
#else
if (__builtin_expect(t_46->len == t_46->cap, 0)) tn_grow(t_46, 4);
#endif
((S_game_data_Node * *)t_46->p)[t_46->len++] = v48;
}
uint64_t t_47;
uint8_t t_48 = (v13 == v0);
switch (t_48) {
case INT64_C(1):
{
t_47 = v14;
break;
}
default: {
t_47 = v13;
break;
}
}
v16 = t_47;
uint8_t t_49 = f_thing_good(v16);
uint8_t t_50 = t_49;
if (t_50) {
t_50 = (v16 != v0);
}
if (t_50) {
tn_str * t_51 = f_thing(v16);
v51 = t_51;
S_game_data_Node * t_52 = f_text_of_game_data(v51);
v54 = t_52;
tn_arr * t_53 = v15->f0;
static const struct { int32_t len; char d[6]; } s_54 = { 5, { 111,116,104,101,114,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_53->len == t_53->cap, 0)) tn_grow(t_53, 8);
#else
if (__builtin_expect(t_53->len == t_53->cap, 0)) tn_grow(t_53, 4);
#endif
((tn_str * *)t_53->p)[t_53->len++] = ((tn_str *)&s_54);
tn_arr * t_55 = v15->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_55->len == t_55->cap, 0)) tn_grow(t_55, 8);
#else
if (__builtin_expect(t_55->len == t_55->cap, 0)) tn_grow(t_55, 4);
#endif
((S_game_data_Node * *)t_55->p)[t_55->len++] = v54;
}
S_game_data_Node * t_56 = f__done_markup_story(v15);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, 8);
#else
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, 4);
#endif
((S_game_data_Node * *)v11->p)[v11->len++] = t_56;
}

}

static const struct { int32_t len; char d[14]; } s_57 = { 13, { 99,97,112,116,117,114,101,69,118,101,110,116,115,0 } };
S_game_data_Node * t_58 = f_list_answer(v11);
f__put_markup_story(v10, ((tn_str *)&s_57), t_58);
static const struct { int32_t len; char d[14]; } s_59 = { 13, { 101,118,101,110,116,115,83,107,105,112,112,101,100,0 } };
f__number_markup_story(v10, ((tn_str *)&s_59), v3);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_60 = tn_arr_new(0, 8, 92241133744);
#else
tn_arr * t_60 = tn_arr_new(0, 4, 92241133744);
#endif
v17 = t_60;
int32_t t_61 = v4->len;
v18 = (t_61 / 5);
v19 = v18;
int32_t t_62 = v5->len;
v20 = t_62;
for (;;) {
uint8_t t_63 = (v19 > 0);
if (t_63) {
int32_t t_64 = v17->len;
t_63 = (t_64 < 24);
}
if (!t_63) break;
v19 = (v19 - 1);
v21 = (v19 * 5);
int64_t t_65 = ((int64_t)v21 + (int64_t)4);
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v4->len, 0)) tn_panic(1, 92241133751, t_65, v4->len);
int64_t t_66 = ((int64_t *)v4->p)[t_65];
if (__builtin_expect((int32_t)t_66 != t_66, 0)) tn_panic(17, 92241133751, t_66, 4);
int32_t t_67; if (__builtin_expect(__builtin_sub_overflow(v20, ((int32_t)t_66), &t_67), 0)) tn_panic(217, 92241133751, 0, 0);
v22 = t_67;
v23 = 0;
int32_t t_68 = v20;
int64_t l_69 = v5->len; void *d_69 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v22, t_68, l_69), 1), 1, 1.0)) {
for (v24 = v22; v24 < t_68; v24++) {
uint64_t t_70 = ((uint64_t *)d_69)[(int64_t)v24];
if ((t_70 == v0)) {
v23 = 1;
}
}
} else {
for (v24 = v22; v24 < t_68; v24++) {
int64_t t_71 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_69, 0)) tn_panic(1, 92241133753, t_71, l_69);
uint64_t t_72 = ((uint64_t *)d_69)[t_71];
if ((t_72 == v0)) {
v23 = 1;
}
}

}

v20 = v22;
int64_t t_73 = (int64_t)((int32_t)((((int64_t)v21) + INT64_C(3))));
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v4->len, 0)) tn_panic(1, 92241133755, t_73, v4->len);
int64_t t_74 = ((int64_t *)v4->p)[t_73];
v25 = (((uint64_t)t_74) == v0);
uint8_t t_75 = (!v23);
if (t_75) {
t_75 = (!v25);
}
if (t_75) {
continue;
}
S_markup_story__Row * t_76 = f__new_markup_story();
v26 = t_76;
v57 = (v8 + ((int64_t)((int64_t)v19)));
tn_str * t_77 = tn_str_int(v57);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_78 = tn_arr_new(0, 8, 92241133631);
tn_arr * t_79 = tn_arr_new(0, 8, 92241133631);
#else
tn_arr * t_78 = tn_arr_new(0, 4, 92241133631);
tn_arr * t_79 = tn_arr_new(0, 4, 92241133631);
#endif
S_game_data_Node * t_80 = tn_alloc(sizeof(S_game_data_Node));
t_80->f0 = 2;
t_80->f1 = t_77;
t_80->f2 = t_78;
t_80->f3 = t_79;
v60 = t_80;
tn_arr * t_81 = v26->f0;
static const struct { int32_t len; char d[6]; } s_82 = { 5, { 105,110,100,101,120,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_81->len == t_81->cap, 0)) tn_grow(t_81, 8);
#else
if (__builtin_expect(t_81->len == t_81->cap, 0)) tn_grow(t_81, 4);
#endif
((tn_str * *)t_81->p)[t_81->len++] = ((tn_str *)&s_82);
tn_arr * t_83 = v26->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_83->len == t_83->cap, 0)) tn_grow(t_83, 8);
#else
if (__builtin_expect(t_83->len == t_83->cap, 0)) tn_grow(t_83, 4);
#endif
((S_game_data_Node * *)t_83->p)[t_83->len++] = v60;
int64_t t_84 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v4->len, 0)) tn_panic(1, 92241133759, t_84, v4->len);
int64_t t_85 = ((int64_t *)v4->p)[t_84];
v63 = t_85;
tn_str * t_86 = tn_str_int(v63);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_87 = tn_arr_new(0, 8, 92241133631);
tn_arr * t_88 = tn_arr_new(0, 8, 92241133631);
#else
tn_arr * t_87 = tn_arr_new(0, 4, 92241133631);
tn_arr * t_88 = tn_arr_new(0, 4, 92241133631);
#endif
S_game_data_Node * t_89 = tn_alloc(sizeof(S_game_data_Node));
t_89->f0 = 2;
t_89->f1 = t_86;
t_89->f2 = t_87;
t_89->f3 = t_88;
v66 = t_89;
tn_arr * t_90 = v26->f0;
static const struct { int32_t len; char d[5]; } s_91 = { 4, { 116,105,99,107,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_90->len == t_90->cap, 0)) tn_grow(t_90, 8);
#else
if (__builtin_expect(t_90->len == t_90->cap, 0)) tn_grow(t_90, 4);
#endif
((tn_str * *)t_90->p)[t_90->len++] = ((tn_str *)&s_91);
tn_arr * t_92 = v26->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_92->len == t_92->cap, 0)) tn_grow(t_92, 8);
#else
if (__builtin_expect(t_92->len == t_92->cap, 0)) tn_grow(t_92, 4);
#endif
((S_game_data_Node * *)t_92->p)[t_92->len++] = v66;
int64_t t_93 = ((int64_t)v21 + (int64_t)1);
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v4->len, 0)) tn_panic(1, 92241133760, t_93, v4->len);
int64_t t_94 = ((int64_t *)v4->p)[t_93];
v69 = t_94;
tn_str * t_95 = tn_str_int(v69);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_96 = tn_arr_new(0, 8, 92241133631);
tn_arr * t_97 = tn_arr_new(0, 8, 92241133631);
#else
tn_arr * t_96 = tn_arr_new(0, 4, 92241133631);
tn_arr * t_97 = tn_arr_new(0, 4, 92241133631);
#endif
S_game_data_Node * t_98 = tn_alloc(sizeof(S_game_data_Node));
t_98->f0 = 2;
t_98->f1 = t_95;
t_98->f2 = t_96;
t_98->f3 = t_97;
v72 = t_98;
tn_arr * t_99 = v26->f0;
static const struct { int32_t len; char d[5]; } s_100 = { 4, { 116,121,112,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_99->len == t_99->cap, 0)) tn_grow(t_99, 8);
#else
if (__builtin_expect(t_99->len == t_99->cap, 0)) tn_grow(t_99, 4);
#endif
((tn_str * *)t_99->p)[t_99->len++] = ((tn_str *)&s_100);
tn_arr * t_101 = v26->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_101->len == t_101->cap, 0)) tn_grow(t_101, 8);
#else
if (__builtin_expect(t_101->len == t_101->cap, 0)) tn_grow(t_101, 4);
#endif
((S_game_data_Node * *)t_101->p)[t_101->len++] = v72;
int64_t t_102 = ((int64_t)v21 + (int64_t)2);
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v4->len, 0)) tn_panic(1, 92241133761, t_102, v4->len);
int64_t t_103 = ((int64_t *)v4->p)[t_102];
v75 = t_103;
tn_str * t_104 = tn_str_int(v75);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_105 = tn_arr_new(0, 8, 92241133631);
tn_arr * t_106 = tn_arr_new(0, 8, 92241133631);
#else
tn_arr * t_105 = tn_arr_new(0, 4, 92241133631);
tn_arr * t_106 = tn_arr_new(0, 4, 92241133631);
#endif
S_game_data_Node * t_107 = tn_alloc(sizeof(S_game_data_Node));
t_107->f0 = 2;
t_107->f1 = t_104;
t_107->f2 = t_105;
t_107->f3 = t_106;
v78 = t_107;
tn_arr * t_108 = v26->f0;
static const struct { int32_t len; char d[7]; } s_109 = { 6, { 112,108,97,121,101,114,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_108->len == t_108->cap, 0)) tn_grow(t_108, 8);
#else
if (__builtin_expect(t_108->len == t_108->cap, 0)) tn_grow(t_108, 4);
#endif
((tn_str * *)t_108->p)[t_108->len++] = ((tn_str *)&s_109);
tn_arr * t_110 = v26->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_110->len == t_110->cap, 0)) tn_grow(t_110, 8);
#else
if (__builtin_expect(t_110->len == t_110->cap, 0)) tn_grow(t_110, 4);
#endif
((S_game_data_Node * *)t_110->p)[t_110->len++] = v78;
tn_str * t_111;
uint8_t t_112 = v23;
if (t_112) {
t_112 = v25;
}
uint8_t t_113 = t_112;
switch (t_113) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_114 = { 4, { 98,111,116,104,0 } };
t_111 = ((tn_str *)&s_114);
break;
}
default: {
tn_str * t_115;
uint8_t t_116 = v23;
switch (t_116) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_117 = { 6, { 115,111,117,114,99,101,0 } };
t_115 = ((tn_str *)&s_117);
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_118 = { 6, { 116,97,114,103,101,116,0 } };
t_115 = ((tn_str *)&s_118);
break;
}
}
t_111 = t_115;
break;
}
}
v81 = t_111;
S_game_data_Node * t_119 = f_text_of_game_data(v81);
v84 = t_119;
tn_arr * t_120 = v26->f0;
static const struct { int32_t len; char d[5]; } s_121 = { 4, { 114,111,108,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_120->len == t_120->cap, 0)) tn_grow(t_120, 8);
#else
if (__builtin_expect(t_120->len == t_120->cap, 0)) tn_grow(t_120, 4);
#endif
((tn_str * *)t_120->p)[t_120->len++] = ((tn_str *)&s_121);
tn_arr * t_122 = v26->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_122->len == t_122->cap, 0)) tn_grow(t_122, 8);
#else
if (__builtin_expect(t_122->len == t_122->cap, 0)) tn_grow(t_122, 4);
#endif
((S_game_data_Node * *)t_122->p)[t_122->len++] = v84;
int32_t t_123 = v6->len;
int32_t t_124 = (t_123 / 2);
tn_side sv0; tn_side_enter(&sv0);
char *m_125 = tn_mark();
int64_t dr_126 = tn_del_in();
{
for (v27 = 0; v27 < t_124; v27++) { tn_release(m_125); tn_del_round(dr_126);
int64_t t_127 = ((int64_t)v27 * (int64_t)2);
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)v6->len, 0)) tn_panic(1, 92241133764, t_127, v6->len);
int32_t t_128 = ((int32_t *)v6->p)[t_127];
if ((t_128 != v19)) {
continue;
}
int64_t t_129 = (((int64_t)v27 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)v6->len, 0)) tn_panic(1, 92241133765, t_129, v6->len);
int32_t t_130 = ((int32_t *)v6->p)[t_129];
v28 = t_130;
uint8_t t_131 = (v28 > 0);
if (t_131) {
S_0globals * t_132 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_133 = t_132->f33;
int32_t t_134 = t_133->len;
t_131 = (v28 < t_134);
}
uint8_t t_135 = t_131;
if (t_135) {
S_0globals * t_136 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_137 = t_136->f33;
int64_t t_138 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)t_137->len, 0)) tn_panic(1, 92241133766, t_138, t_137->len);
tn_str * t_139 = ((tn_str * *)t_137->p)[t_138];
static const struct { int32_t len; char d[1]; } s_140 = { 0, { 0 } };
t_135 = ((uint8_t)!tn_streq(t_139, ((tn_str *)&s_140)));
}
if (t_135) {
S_0globals * t_141 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_142 = t_141->f33;
int64_t t_143 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_143 >= (uint64_t)t_142->len, 0)) tn_panic(1, 92241133766, t_143, t_142->len);
tn_str * t_144 = ((tn_str * *)t_142->p)[t_143];
v87 = t_144;
S_game_data_Node * t_145 = f_text_of_game_data(v87);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_146[] = { 0, 3, 28, 3, 0, 11, 8, 12, 16, 16, -1, 1, 2, 8, 11, -1, 2, 8, 1, -1 };
#else
static const int32_t D_146[] = { 0, 3, 16, 3, 4, 11, 8, 12, 12, 16, -1, 1, 2, 4, 11, -1, 2, 4, 1, -1 };
#endif
S_game_data_Node * t_147 = tn_keep_made(t_145, &sv0, D_146);
v90 = t_147;
tn_arr * t_148 = v26->f0;
static const struct { int32_t len; char d[5]; } s_149 = { 4, { 101,100,105,116,0 } };
tn_str * t_150 = tn_keep_str(((tn_str *)&s_149), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_148->len == t_148->cap, 0)) tn_grow_in(t_148, 8, &sv0);
#else
if (__builtin_expect(t_148->len == t_148->cap, 0)) tn_grow_in(t_148, 4, &sv0);
#endif
((tn_str * *)t_148->p)[t_148->len++] = t_150;
tn_arr * t_151 = v26->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_151->len == t_151->cap, 0)) tn_grow_in(t_151, 8, &sv0);
#else
if (__builtin_expect(t_151->len == t_151->cap, 0)) tn_grow_in(t_151, 4, &sv0);
#endif
((S_game_data_Node * *)t_151->p)[t_151->len++] = v90;
}
int64_t t_152 = ((int64_t)v27 * (int64_t)2);
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)v7->len, 0)) tn_panic(1, 92241133767, t_152, v7->len);
tn_str * t_153 = ((tn_str * *)v7->p)[t_152];
static const struct { int32_t len; char d[1]; } s_154 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_153, ((tn_str *)&s_154)))) {
int64_t t_155 = ((int64_t)v27 * (int64_t)2);
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v7->len, 0)) tn_panic(1, 92241133767, t_155, v7->len);
tn_str * t_156 = ((tn_str * *)v7->p)[t_155];
tn_str * t_157 = f_text_redact(t_156, v9);
v93 = t_157;
S_game_data_Node * t_158 = f_text_of_game_data(v93);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_159[] = { 0, 3, 28, 3, 0, 11, 8, 12, 16, 16, -1, 1, 2, 8, 11, -1, 2, 8, 1, -1 };
#else
static const int32_t D_159[] = { 0, 3, 16, 3, 4, 11, 8, 12, 12, 16, -1, 1, 2, 4, 11, -1, 2, 4, 1, -1 };
#endif
S_game_data_Node * t_160 = tn_keep_made(t_158, &sv0, D_159);
v96 = t_160;
tn_arr * t_161 = v26->f0;
static const struct { int32_t len; char d[10]; } s_162 = { 9, { 99,111,109,112,111,110,101,110,116,0 } };
tn_str * t_163 = tn_keep_str(((tn_str *)&s_162), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_161->len == t_161->cap, 0)) tn_grow_in(t_161, 8, &sv0);
#else
if (__builtin_expect(t_161->len == t_161->cap, 0)) tn_grow_in(t_161, 4, &sv0);
#endif
((tn_str * *)t_161->p)[t_161->len++] = t_163;
tn_arr * t_164 = v26->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_164->len == t_164->cap, 0)) tn_grow_in(t_164, 8, &sv0);
#else
if (__builtin_expect(t_164->len == t_164->cap, 0)) tn_grow_in(t_164, 4, &sv0);
#endif
((S_game_data_Node * *)t_164->p)[t_164->len++] = v96;
}
int64_t t_165 = (((int64_t)v27 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)v7->len, 0)) tn_panic(1, 92241133768, t_165, v7->len);
tn_str * t_166 = ((tn_str * *)v7->p)[t_165];
static const struct { int32_t len; char d[1]; } s_167 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_166, ((tn_str *)&s_167)))) {
int64_t t_168 = (((int64_t)v27 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_168 >= (uint64_t)v7->len, 0)) tn_panic(1, 92241133768, t_168, v7->len);
tn_str * t_169 = ((tn_str * *)v7->p)[t_168];
tn_str * t_170 = f_text_redact(t_169, v9);
v99 = t_170;
S_game_data_Node * t_171 = f_text_of_game_data(v99);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_172[] = { 0, 3, 28, 3, 0, 11, 8, 12, 16, 16, -1, 1, 2, 8, 11, -1, 2, 8, 1, -1 };
#else
static const int32_t D_172[] = { 0, 3, 16, 3, 4, 11, 8, 12, 12, 16, -1, 1, 2, 4, 11, -1, 2, 4, 1, -1 };
#endif
S_game_data_Node * t_173 = tn_keep_made(t_171, &sv0, D_172);
v102 = t_173;
tn_arr * t_174 = v26->f0;
static const struct { int32_t len; char d[6]; } s_175 = { 5, { 102,105,101,108,100,0 } };
tn_str * t_176 = tn_keep_str(((tn_str *)&s_175), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_174->len == t_174->cap, 0)) tn_grow_in(t_174, 8, &sv0);
#else
if (__builtin_expect(t_174->len == t_174->cap, 0)) tn_grow_in(t_174, 4, &sv0);
#endif
((tn_str * *)t_174->p)[t_174->len++] = t_176;
tn_arr * t_177 = v26->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_177->len == t_177->cap, 0)) tn_grow_in(t_177, 8, &sv0);
#else
if (__builtin_expect(t_177->len == t_177->cap, 0)) tn_grow_in(t_177, 4, &sv0);
#endif
((S_game_data_Node * *)t_177->p)[t_177->len++] = v102;
}
}
tn_release(m_125); tn_del_round(dr_126);
}
tn_side_exit(&sv0); tn_del_out(dr_126);
S_game_data_Node * t_178 = f__done_markup_story(v26);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, 8);
#else
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, 4);
#endif
((S_game_data_Node * *)v17->p)[v17->len++] = t_178;
}


#if __SIZEOF_POINTER__ == 8
tn_arr * t_179 = tn_arr_new(0, 8, 92241133772);
#else
tn_arr * t_179 = tn_arr_new(0, 4, 92241133772);
#endif
v29 = t_179;
int32_t t_180 = v17->len;
int32_t t_181 = t_180;
{
for (v30 = 0; v30 < t_181; v30++) {
int32_t t_182 = v17->len;
int64_t t_183 = (((int64_t)t_182 - (int64_t)1) - (int64_t)v30);
if (__builtin_expect((uint64_t)t_183 >= (uint64_t)v17->len, 0)) tn_panic(1, 92241133773, t_183, v17->len);
S_game_data_Node * t_184 = ((S_game_data_Node * *)v17->p)[t_183];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v29->len == v29->cap, 0)) tn_grow(v29, 8);
#else
if (__builtin_expect(v29->len == v29->cap, 0)) tn_grow(v29, 4);
#endif
((S_game_data_Node * *)v29->p)[v29->len++] = t_184;
}

}

static const struct { int32_t len; char d[9]; } s_185 = { 8, { 99,111,109,109,97,110,100,115,0 } };
S_game_data_Node * t_186 = f_list_answer(v29);
f__put_markup_story(v10, ((tn_str *)&s_185), t_186);
static const struct { int32_t len; char d[16]; } s_187 = { 15, { 99,111,109,109,97,110,100,115,83,107,105,112,112,101,100,0 } };
f__number_markup_story(v10, ((tn_str *)&s_187), (v8 + ((int64_t)((int64_t)v19))));
S_game_data_Node * t_188 = f__done_markup_story(v10);
return t_188;
}
static tn_str * f__hex_markup_story(uint64_t v0) {
tn_str * v1;
int32_t v2;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
{
for (v2 = 0; v2 < 16; v2++) {
static const struct { int32_t len; char d[17]; } s_2 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
uint64_t t_3 = ((v0 >> (((15 - v2) * 4) & 63)) & ((uint64_t)UINT64_C(15)));
if (__builtin_expect(t_3 > INT32_MAX, 0)) tn_panic(117, 92241133781, t_3, 4);
uint64_t t_4 = ((v0 >> (((15 - v2) * 4) & 63)) & ((uint64_t)UINT64_C(15)));
if (__builtin_expect(t_4 > INT32_MAX, 0)) tn_panic(117, 92241133781, t_4, 4);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(((int32_t)t_4), 1, &t_5), 0)) tn_panic(217, 92241133781, 0, 0);
tn_str * t_6 = tn_slice(((tn_str *)&s_2), ((int32_t)t_3), (int64_t)t_5, 92241133781);
v1 = tn_append(v1, own1, t_6); own1 = 1;
}

}

own1 = 0;
return v1;
}
static tn_str * f__quoted_markup_story(tn_str * v0) {
S_game_data_Node * t_1 = f_text_of_game_data(v0);
tn_str * t_2 = f_write_game_data(t_1);
return t_2;
}
static tn_str * f_manifest_markup_story(tn_arr * v0, tn_arr * v1, tn_str * v2, tn_str * v3) {
tn_str * v4;
static const struct { int32_t len; char d[64]; } s_1 = { 63, { 123,10,32,32,34,115,99,104,101,109,97,34,58,32,49,44,10,32,32,34,107,105,110,100,34,58,32,34,97,105,118,101,114,115,101,45,109,97,114,107,117,112,45,114,101,112,114,111,34,44,10,32,32,34,114,101,112,108,97,121,34,58,32,0 } };
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133790, t_2, v0->len);
tn_str * t_3 = ((tn_str * *)v0->p)[t_2];
tn_str * t_4 = f__quoted_markup_story(t_3);
static const struct { int32_t len; char d[15]; } s_5 = { 14, { 44,10,32,32,34,109,111,100,117,108,101,34,58,32,0 } };
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133790, t_6, v0->len);
tn_str * t_7 = ((tn_str * *)v0->p)[t_6];
tn_str * t_8 = f__quoted_markup_story(t_7);
static const struct { int32_t len; char d[14]; } s_9 = { 13, { 44,10,32,32,34,114,117,108,101,115,34,58,32,0 } };
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133790, t_10, v0->len);
tn_str * t_11 = ((tn_str * *)v0->p)[t_10];
tn_str * t_12 = f__quoted_markup_story(t_11);
static const struct { int32_t len; char d[12]; } s_13 = { 11, { 44,10,32,32,34,109,97,112,34,58,32,0 } };
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133790, t_14, v0->len);
tn_str * t_15 = ((tn_str * *)v0->p)[t_14];
tn_str * t_16 = f__quoted_markup_story(t_15);
static const struct { int32_t len; char d[3]; } s_17 = { 2, { 44,10,0 } };
tn_str * t_18 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_4, ((tn_str *)&s_5), t_8, ((tn_str *)&s_9), t_12, ((tn_str *)&s_13), t_16, ((tn_str *)&s_17) }, 9);
v4 = t_18;
int32_t t_19 = v1->len;
if ((t_19 > 9)) {
static const struct { int32_t len; char d[15]; } s_20 = { 14, { 32,32,34,109,97,112,73,110,100,101,120,34,58,32,0 } };
int64_t t_21 = (int64_t)9;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133791, t_21, v1->len);
uint64_t t_22 = ((uint64_t *)v1->p)[t_21];
tn_str * t_23 = tn_str_u64(t_22);
static const struct { int32_t len; char d[3]; } s_24 = { 2, { 44,10,0 } };
tn_str * t_25 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_20), t_23, ((tn_str *)&s_24) }, 4);
v4 = t_25;
}
static const struct { int32_t len; char d[11]; } s_26 = { 10, { 32,32,34,115,101,101,100,34,58,32,0 } };
int64_t t_27 = (int64_t)0;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133792, t_27, v1->len);
uint64_t t_28 = ((uint64_t *)v1->p)[t_27];
tn_str * t_29 = tn_str_u64(t_28);
static const struct { int32_t len; char d[17]; } s_30 = { 16, { 44,10,32,32,34,116,105,99,107,82,97,116,101,34,58,32,0 } };
int64_t t_31 = (int64_t)1;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133792, t_31, v1->len);
uint64_t t_32 = ((uint64_t *)v1->p)[t_31];
tn_str * t_33 = tn_str_u64(t_32);
static const struct { int32_t len; char d[13]; } s_34 = { 12, { 44,10,32,32,34,116,105,99,107,34,58,32,0 } };
int64_t t_35 = (int64_t)2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133792, t_35, v1->len);
uint64_t t_36 = ((uint64_t *)v1->p)[t_35];
tn_str * t_37 = tn_str_u64(t_36);
static const struct { int32_t len; char d[18]; } s_38 = { 17, { 44,10,32,32,34,99,104,101,99,107,115,117,109,34,58,32,34,0 } };
int64_t t_39 = (int64_t)3;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133792, t_39, v1->len);
uint64_t t_40 = ((uint64_t *)v1->p)[t_39];
tn_str * t_41 = f__hex_markup_story(t_40);
static const struct { int32_t len; char d[18]; } s_42 = { 17, { 34,44,10,32,32,34,99,111,109,109,97,110,100,115,34,58,32,0 } };
int64_t t_43 = (int64_t)4;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133792, t_43, v1->len);
uint64_t t_44 = ((uint64_t *)v1->p)[t_43];
tn_str * t_45 = tn_str_u64(t_44);
static const struct { int32_t len; char d[3]; } s_46 = { 2, { 44,10,0 } };
tn_str * t_47 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_26), t_29, ((tn_str *)&s_30), t_33, ((tn_str *)&s_34), t_37, ((tn_str *)&s_38), t_41, ((tn_str *)&s_42), t_45, ((tn_str *)&s_46) }, 12);
v4 = t_47;
static const struct { int32_t len; char d[22]; } s_48 = { 21, { 32,32,34,102,114,97,109,101,34,58,32,123,34,101,112,111,99,104,34,58,32,0 } };
int64_t t_49 = (int64_t)5;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133793, t_49, v1->len);
uint64_t t_50 = ((uint64_t *)v1->p)[t_49];
tn_str * t_51 = tn_str_u64(t_50);
static const struct { int32_t len; char d[13]; } s_52 = { 12, { 44,32,34,115,101,114,105,97,108,34,58,32,0 } };
int64_t t_53 = (int64_t)6;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133793, t_53, v1->len);
uint64_t t_54 = ((uint64_t *)v1->p)[t_53];
tn_str * t_55 = tn_str_u64(t_54);
static const struct { int32_t len; char d[12]; } s_56 = { 11, { 44,32,34,119,105,100,116,104,34,58,32,0 } };
int64_t t_57 = (int64_t)7;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133793, t_57, v1->len);
uint64_t t_58 = ((uint64_t *)v1->p)[t_57];
tn_str * t_59 = tn_str_u64(t_58);
static const struct { int32_t len; char d[13]; } s_60 = { 12, { 44,32,34,104,101,105,103,104,116,34,58,32,0 } };
int64_t t_61 = (int64_t)8;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133793, t_61, v1->len);
uint64_t t_62 = ((uint64_t *)v1->p)[t_61];
tn_str * t_63 = tn_str_u64(t_62);
static const struct { int32_t len; char d[4]; } s_64 = { 3, { 125,44,10,0 } };
tn_str * t_65 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_48), t_51, ((tn_str *)&s_52), t_55, ((tn_str *)&s_56), t_59, ((tn_str *)&s_60), t_63, ((tn_str *)&s_64) }, 10);
v4 = t_65;
static const struct { int32_t len; char d[1]; } s_66 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v2, ((tn_str *)&s_66)))) {
static const struct { int32_t len; char d[18]; } s_67 = { 17, { 32,32,34,101,110,116,105,116,121,84,114,97,99,101,34,58,32,0 } };
static const struct { int32_t len; char d[3]; } s_68 = { 2, { 44,10,0 } };
tn_str * t_69 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_67), v2, ((tn_str *)&s_68) }, 4);
v4 = t_69;
}
static const struct { int32_t len; char d[1]; } s_70 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_70)))) {
static const struct { int32_t len; char d[18]; } s_71 = { 17, { 32,32,34,99,97,117,115,97,108,84,114,97,99,101,34,58,32,0 } };
static const struct { int32_t len; char d[3]; } s_72 = { 2, { 44,10,0 } };
tn_str * t_73 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_71), v3, ((tn_str *)&s_72) }, 4);
v4 = t_73;
}
static const struct { int32_t len; char d[126]; } s_74 = { 125, { 32,32,34,118,101,114,105,102,121,34,58,32,34,82,101,112,108,97,121,32,116,111,32,116,105,99,107,32,97,110,100,32,99,111,109,112,97,114,101,32,99,104,101,99,107,115,117,109,59,32,116,104,101,32,99,108,105,101,110,116,32,114,101,112,108,97,121,32,115,108,111,116,32,102,97,105,108,115,32,119,105,116,104,32,39,82,101,112,108,97,121,32,99,104,101,99,107,115,117,109,32,109,105,115,109,97,116,99,104,39,32,111,116,104,101,114,119,105,115,101,46,34,10,125,10,0 } };
tn_str * t_75 = tn_concat(v4, ((tn_str *)&s_74));
return t_75;
}
static tn_arr * f_trail_markup_story(tn_arr * v0, tn_arr * v1, int32_t v2) {
tn_arr * v3;
int64_t v4;
int32_t v5;
int32_t v6;
tn_str * v7;
int64_t v8;
int64_t v9;
int32_t v10;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 92241133804);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 92241133804);
#endif
v3 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v2, 20, &t_2), 0)) tn_panic(217, 92241133805, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 3, &t_3), 0)) tn_panic(217, 92241133805, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133805, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
v4 = t_5;
if ((v4 == INT64_C(0))) {
static const struct { int32_t len; char d[24]; } s_6 = { 23, { 109,97,114,107,117,112,46,116,114,97,99,101,46,117,110,111,98,115,101,114,118,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((tn_str * *)v3->p)[v3->len++] = ((tn_str *)&s_6);
}
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
for (;;) { tn_release(m_7); tn_del_round(dr_8);
if (!(v4 != INT64_C(0))) break;
int32_t t_9 = f__find_markup_story(v0, v4);
v5 = t_9;
if ((v5 < 0)) {
static const struct { int32_t len; char d[26]; } s_10 = { 25, { 109,97,114,107,117,112,46,116,114,97,99,101,46,101,120,112,105,114,101,100,10,35,105,100,10,0 } };
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, v4);
tn_str * t_13 = tn_concat(((tn_str *)&s_10), t_12);
tn_str * t_14 = tn_keep_str(t_13, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_14;
break;
}
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(v5, 20, &t_15), 0)) tn_panic(217, 92241133813, 0, 0);
v6 = t_15;
static const struct { int32_t len; char d[8]; } s_16 = { 7, { 10,35,116,105,99,107,10,0 } };
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_17), 0)) tn_panic(217, 92241133814, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133814, t_18, v0->len);
int64_t t_19 = ((int64_t *)v0->p)[t_18];
_Alignas(8) char b_20[72];
tn_str * t_21 = tn_str_int_at(b_20, t_19);
static const struct { int32_t len; char d[9]; } s_22 = { 8, { 10,35,105,110,100,101,120,10,0 } };
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v6, 9, &t_23), 0)) tn_panic(217, 92241133814, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133814, t_24, v0->len);
int64_t t_25 = ((int64_t *)v0->p)[t_24];
_Alignas(8) char b_26[72];
tn_str * t_27 = tn_str_int_at(b_26, t_25);
static const struct { int32_t len; char d[8]; } s_28 = { 7, { 10,35,116,121,112,101,10,0 } };
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v6, 6, &t_29), 0)) tn_panic(217, 92241133814, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133814, t_30, v0->len);
int64_t t_31 = ((int64_t *)v0->p)[t_30];
_Alignas(8) char b_32[72];
tn_str * t_33 = tn_str_int_at(b_32, t_31);
tn_str * t_34 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_16), t_21, ((tn_str *)&s_22), t_27, ((tn_str *)&s_28), t_33 }, 6);
v7 = t_34;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_35), 0)) tn_panic(217, 92241133815, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133815, t_36, v0->len);
int64_t t_37 = ((int64_t *)v0->p)[t_36];
v8 = t_37;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_38), 0)) tn_panic(217, 92241133816, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133816, t_39, v0->len);
int64_t t_40 = ((int64_t *)v0->p)[t_39];
if (__builtin_expect((int32_t)t_40 != t_40, 0)) tn_panic(17, 92241133816, t_40, 4);
int32_t t_41 = ((int32_t)t_40);
switch (t_41) {
case INT64_C(3):
{
tn_ks = &sv0; tn_ksd = 0;
f__delivery(v3, v0, v1, v6, v7);
break;
}
case INT64_C(0):
{
static const struct { int32_t len; char d[20]; } s_42 = { 19, { 109,97,114,107,117,112,46,116,114,97,99,101,46,115,121,115,116,101,109,0 } };
static const struct { int32_t len; char d[9]; } s_43 = { 8, { 10,115,121,115,116,101,109,10,0 } };
int64_t t_44 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133819, t_44, v1->len);
tn_str * t_45 = ((tn_str * *)v1->p)[t_44];
tn_str * t_46 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_42), v7, ((tn_str *)&s_43), t_45 }, 4);
tn_str * t_47 = tn_keep_str(t_46, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_47;
static const struct { int32_t len; char d[20]; } s_48 = { 19, { 109,97,114,107,117,112,46,116,114,97,99,101,46,105,110,112,117,116,115,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_49;
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[19]; } s_50 = { 18, { 109,97,114,107,117,112,46,116,114,97,99,101,46,101,118,101,110,116,0 } };
tn_str * t_51 = tn_concat(((tn_str *)&s_50), v7);
tn_str * t_52 = tn_keep_str(t_51, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_52;
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v6, 10, &t_53), 0)) tn_panic(217, 92241133824, 0, 0);
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133824, t_54, v0->len);
int64_t t_55 = ((int64_t *)v0->p)[t_54];
if ((t_55 != INT64_C(0))) {
static const struct { int32_t len; char d[5]; } s_56 = { 4, { 61,65,32,32,0 } };
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(v6, 11, &t_57), 0)) tn_panic(217, 92241133824, 0, 0);
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133824, t_58, v0->len);
int64_t t_59 = ((int64_t *)v0->p)[t_58];
tn_str * t_60 = f_thing(((uint64_t)t_59));
tn_str * t_61 = tn_concat(((tn_str *)&s_56), t_60);
tn_str * t_62 = tn_keep_str(t_61, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_62;
}
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v6, 12, &t_63), 0)) tn_panic(217, 92241133825, 0, 0);
int64_t t_64 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133825, t_64, v0->len);
int64_t t_65 = ((int64_t *)v0->p)[t_64];
if ((t_65 != INT64_C(0))) {
static const struct { int32_t len; char d[5]; } s_66 = { 4, { 61,66,32,32,0 } };
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(v6, 13, &t_67), 0)) tn_panic(217, 92241133825, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133825, t_68, v0->len);
int64_t t_69 = ((int64_t *)v0->p)[t_68];
tn_str * t_70 = f_thing(((uint64_t)t_69));
tn_str * t_71 = tn_concat(((tn_str *)&s_66), t_70);
tn_str * t_72 = tn_keep_str(t_71, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_72;
}
if ((v8 == INT64_C(0))) {
static const struct { int32_t len; char d[29]; } s_73 = { 28, { 109,97,114,107,117,112,46,116,114,97,99,101,46,109,105,115,115,105,110,103,80,114,111,100,117,99,101,114,0 } };
tn_str * t_74 = tn_keep_str(((tn_str *)&s_73), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_74;
}
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[21]; } s_75 = { 20, { 109,97,114,107,117,112,46,116,114,97,99,101,46,99,111,109,109,97,110,100,0 } };
static const struct { int32_t len; char d[8]; } s_76 = { 7, { 10,35,115,108,111,116,10,0 } };
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(v6, 7, &t_77), 0)) tn_panic(217, 92241133829, 0, 0);
int64_t t_78 = (int64_t)t_77;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133829, t_78, v0->len);
int64_t t_79 = ((int64_t *)v0->p)[t_78];
_Alignas(8) char b_80[72];
tn_str * t_81 = tn_str_int_at(b_80, t_79);
static const struct { int32_t len; char d[7]; } s_82 = { 6, { 10,35,115,101,113,10,0 } };
int32_t t_83; if (__builtin_expect(__builtin_add_overflow(v6, 8, &t_83), 0)) tn_panic(217, 92241133829, 0, 0);
int64_t t_84 = (int64_t)t_83;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133829, t_84, v0->len);
int64_t t_85 = ((int64_t *)v0->p)[t_84];
_Alignas(8) char b_86[72];
tn_str * t_87 = tn_str_int_at(b_86, t_85);
tn_str * t_88 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_75), v7, ((tn_str *)&s_76), t_81, ((tn_str *)&s_82), t_87 }, 6);
tn_str * t_89 = tn_keep_str(t_88, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_89;
if ((v8 == INT64_C(0))) {
static const struct { int32_t len; char d[23]; } s_90 = { 22, { 109,97,114,107,117,112,46,116,114,97,99,101,46,115,117,98,109,105,116,116,101,114,0 } };
tn_str * t_91 = tn_keep_str(((tn_str *)&s_90), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_91;
}
break;
}
default: {
break;
}
}
v4 = v8;
}
tn_release(m_7); tn_del_round(dr_8);
tn_side_exit(&sv0); tn_del_out(dr_8);
int32_t t_92; if (__builtin_expect(__builtin_mul_overflow(v2, 20, &t_92), 0)) tn_panic(217, 92241133836, 0, 0);
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(t_92, 5, &t_93), 0)) tn_panic(217, 92241133836, 0, 0);
int64_t t_94 = (int64_t)t_93;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133836, t_94, v0->len);
int64_t t_95 = ((int64_t *)v0->p)[t_94];
v9 = t_95;
if ((v9 != INT64_C(0))) {
int32_t t_96 = f__find_markup_story(v0, v9);
v10 = t_96;
tn_str * t_97;
uint8_t t_98 = (v10 < 0);
switch (t_98) {
case INT64_C(1):
{
static const struct { int32_t len; char d[29]; } s_99 = { 28, { 109,97,114,107,117,112,46,116,114,97,99,101,46,109,105,115,115,105,110,103,80,114,101,118,105,111,117,115,0 } };
t_97 = ((tn_str *)&s_99);
break;
}
default: {
static const struct { int32_t len; char d[29]; } s_100 = { 28, { 109,97,114,107,117,112,46,116,114,97,99,101,46,112,114,101,118,105,111,117,115,10,35,116,105,99,107,10,0 } };
int32_t t_101; if (__builtin_expect(__builtin_mul_overflow(v10, 20, &t_101), 0)) tn_panic(217, 92241133839, 0, 0);
int32_t t_102; if (__builtin_expect(__builtin_add_overflow(t_101, 1, &t_102), 0)) tn_panic(217, 92241133839, 0, 0);
int64_t t_103 = (int64_t)t_102;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133839, t_103, v0->len);
int64_t t_104 = ((int64_t *)v0->p)[t_103];
_Alignas(8) char b_105[72];
tn_str * t_106 = tn_str_int_at(b_105, t_104);
static const struct { int32_t len; char d[6]; } s_107 = { 5, { 10,35,105,100,10,0 } };
_Alignas(8) char b_108[72];
tn_str * t_109 = tn_str_int_at(b_108, v9);
tn_str * t_110 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_100), t_106, ((tn_str *)&s_107), t_109 }, 4);
t_97 = t_110;
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((tn_str * *)v3->p)[v3->len++] = t_97;
}
return v3;
}
static inline int32_t f__find_markup_story(tn_arr * v0, int64_t v1) {
int32_t t_1;
int32_t t_2 = v0->len;
uint8_t t_3 = (t_2 > 0);
if (t_3) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133845, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
int32_t t_6 = v0->len;
uint8_t t_7 = f__there_markup_story(v1, t_5, (t_6 / 20));
t_3 = t_7;
}
uint8_t t_8 = t_3;
switch (t_8) {
case INT64_C(1):
{
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 92241133845, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
int64_t t_11 = (v1 - t_10);
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 92241133845, t_11, 4);
t_1 = ((int32_t)t_11);
break;
}
default: {
t_1 = (-1);
break;
}
}
return t_1;
}
static void f__delivery(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_str * v4) {
int64_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_1), 0)) tn_panic(217, 92241133848, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133848, t_2, v1->len);
int64_t t_3 = ((int64_t *)v1->p)[t_2];
v5 = t_3;
int32_t t_4 = f__find_markup_story(v1, v5);
v6 = t_4;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
for (;;) {
uint8_t t_6 = (v6 >= 0);
if (t_6) {
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v6, 20, &t_7), 0)) tn_panic(217, 92241133850, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 2, &t_8), 0)) tn_panic(217, 92241133850, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 92241133850, t_9, l_5);
int64_t t_10 = ((int64_t *)d_5)[t_9];
t_6 = (t_10 == INT64_C(3));
}
if (!t_6) break;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v6, 20, &t_11), 0)) tn_panic(217, 92241133850, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 4, &t_12), 0)) tn_panic(217, 92241133850, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_5, 0)) tn_panic(1, 92241133850, t_13, l_5);
int64_t t_14 = ((int64_t *)d_5)[t_13];
int32_t t_15 = f__find_markup_story(v1, t_14);
v6 = t_15;
}


uint8_t t_16 = (v6 >= 0);
if (t_16) {
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(v6, 20, &t_17), 0)) tn_panic(217, 92241133851, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, 2, &t_18), 0)) tn_panic(217, 92241133851, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133851, t_19, v1->len);
int64_t t_20 = ((int64_t *)v1->p)[t_19];
t_16 = (t_20 == INT64_C(0));
}
if (t_16) {
static const struct { int32_t len; char d[22]; } s_21 = { 21, { 109,97,114,107,117,112,46,116,114,97,99,101,46,100,101,108,105,118,101,114,121,0 } };
static const struct { int32_t len; char d[9]; } s_22 = { 8, { 10,115,121,115,116,101,109,10,0 } };
int64_t t_23 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 92241133851, t_23, v2->len);
tn_str * t_24 = ((tn_str * *)v2->p)[t_23];
tn_str * t_25 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_21), v4, ((tn_str *)&s_22), t_24 }, 4);
tn_str * t_26 = tn_keep_ks(t_25, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_26;
} else {
tn_str * t_27;
uint8_t t_28 = (v6 < 0);
if (t_28) {
t_28 = (v5 != INT64_C(0));
}
uint8_t t_29 = t_28;
switch (t_29) {
case INT64_C(1):
{
static const struct { int32_t len; char d[21]; } s_30 = { 20, { 109,97,114,107,117,112,46,116,114,97,99,101,46,101,120,112,105,114,101,100,0 } };
t_27 = ((tn_str *)&s_30);
break;
}
default: {
static const struct { int32_t len; char d[21]; } s_31 = { 20, { 109,97,114,107,117,112,46,116,114,97,99,101,46,104,97,110,100,108,101,114,0 } };
t_27 = ((tn_str *)&s_31);
break;
}
}
static const struct { int32_t len; char d[6]; } s_32 = { 5, { 10,35,105,100,10,0 } };
_Alignas(8) char b_33[72];
tn_str * t_34 = tn_str_int_at(b_33, v5);
tn_str * t_35 = tn_concat_n((tn_str *[]){ t_27, v4, ((tn_str *)&s_32), t_34 }, 4);
tn_str * t_36 = tn_keep_ks(t_35, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_36;
}
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_37), 0)) tn_panic(217, 92241133854, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 92241133854, t_38, v1->len);
int64_t t_39 = ((int64_t *)v1->p)[t_38];
if ((t_39 == INT64_C(0))) {
static const struct { int32_t len; char d[26]; } s_40 = { 25, { 109,97,114,107,117,112,46,116,114,97,99,101,46,109,105,115,115,105,110,103,69,118,101,110,116,0 } };
tn_str * t_41 = tn_keep_str(((tn_str *)&s_40), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_41;
}
}
static inline uint8_t f_near_markup_window(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035596, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
return (t_2 > (1.001f));
}
static void f_shown_markup_window(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
double v3;
double v4;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035600, t_1, v1->len);
double t_2 = ((double *)v1->p)[t_1];
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035600, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
v3 = (t_2 * ((double)t_4));
int64_t t_5 = (int64_t)3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035601, t_5, v1->len);
double t_6 = ((double *)v1->p)[t_5];
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035601, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
v4 = (t_6 * ((double)t_8));
int64_t t_9 = (int64_t)0;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035602, t_10, v1->len);
double t_11 = ((double *)v1->p)[t_10];
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035602, t_12, v1->len);
double t_13 = ((double *)v1->p)[t_12];
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035602, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 55348035602, t_9, v2->len);
((double *)v2->p)[t_9] = ((t_11 + (t_13 * (0.5))) - (((double)t_15) * v3));
int64_t t_16 = (int64_t)1;
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035603, t_17, v1->len);
double t_18 = ((double *)v1->p)[t_17];
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035603, t_19, v1->len);
double t_20 = ((double *)v1->p)[t_19];
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035603, t_21, v0->len);
float t_22 = ((float *)v0->p)[t_21];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 55348035603, t_16, v2->len);
((double *)v2->p)[t_16] = ((t_18 + (t_20 * (0.5))) - (((double)t_22) * v4));
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 55348035604, t_23, v2->len);
((double *)v2->p)[t_23] = v3;
int64_t t_24 = (int64_t)3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 55348035605, t_24, v2->len);
((double *)v2->p)[t_24] = v4;
}
static inline uint8_t f__good_markup_window(tn_arr * v0) {
double v1;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v1 = ((double *)t_1->p)[it_1];
if (((v1 - v1) != (0.0))) {
return 0;
}
}


int64_t t_3 = (int64_t)2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035610, t_3, v0->len);
double t_4 = ((double *)v0->p)[t_3];
uint8_t t_5 = ((uint8_t)tn_lt_f64((0.0), t_4));
if (t_5) {
int64_t t_6 = (int64_t)3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035610, t_6, v0->len);
double t_7 = ((double *)v0->p)[t_6];
t_5 = ((uint8_t)tn_lt_f64((0.0), t_7));
}
return t_5;
}
static void f_draw_near(tn_arr * v0, tn_arr * v1, float v2, double v3, double v4) {
double v5;
double v6;
tn_arr * v7;
double v8;
double v9;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
uint8_t t_2 = f__good_markup_window(v1);
uint8_t t_3 = (!t_2);
if (!t_3) {
t_3 = ((v2 - v2) != (0.0f));
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v2 <= (0.0f));
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = ((v3 - v3) != (0.0));
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = ((v4 - v4) != (0.0));
}
if (t_6) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035616, t_7, v1->len);
double t_8 = ((double *)v1->p)[t_7];
double t_9 = tn_max_f64(v3, t_8);
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035616, t_10, v1->len);
double t_11 = ((double *)v1->p)[t_10];
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035616, t_12, v1->len);
double t_13 = ((double *)v1->p)[t_12];
double t_14 = tn_min_f64(t_9, (t_11 + t_13));
v5 = t_14;
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035617, t_15, v1->len);
double t_16 = ((double *)v1->p)[t_15];
double t_17 = tn_max_f64(v4, t_16);
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035617, t_18, v1->len);
double t_19 = ((double *)v1->p)[t_18];
int64_t t_20 = (int64_t)3;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035617, t_20, v1->len);
double t_21 = ((double *)v1->p)[t_20];
double t_22 = tn_min_f64(t_17, (t_19 + t_21));
v6 = t_22;
tn_arr * t_23 = tn_del_arr_new(0, 4, 8, 5185, 55348035618);
((double *)t_23->p)[0] = (0.0);
((double *)t_23->p)[1] = (0.0);
((double *)t_23->p)[2] = (0.0);
((double *)t_23->p)[3] = (0.0);
v7 = t_23;
f_shown_markup_window(v0, v1, v7);
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v7->len, 0)) tn_panic(1, 55348035620, t_24, v7->len);
double t_25 = ((double *)v7->p)[t_24];
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v7->len, 0)) tn_panic(1, 55348035620, t_26, v7->len);
double t_27 = ((double *)v7->p)[t_26];
v8 = ((v5 - t_25) / t_27);
int64_t t_28 = (int64_t)1;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v7->len, 0)) tn_panic(1, 55348035621, t_28, v7->len);
double t_29 = ((double *)v7->p)[t_28];
int64_t t_30 = (int64_t)3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v7->len, 0)) tn_panic(1, 55348035621, t_30, v7->len);
double t_31 = ((double *)v7->p)[t_30];
v9 = ((v6 - t_29) / t_31);
int64_t t_32 = (int64_t)0;
int64_t t_33 = (int64_t)0;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035622, t_33, v0->len);
float t_34 = ((float *)v0->p)[t_33];
float t_35 = tn_max_f32((t_34 * v2), (1.0f));
float t_36 = tn_min_f32(t_35, (8.0f));
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035622, t_32, v0->len);
((float *)v0->p)[t_32] = t_36;
int64_t t_37 = (int64_t)1;
int64_t t_38 = (int64_t)0;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035623, t_38, v1->len);
double t_39 = ((double *)v1->p)[t_38];
int64_t t_40 = (int64_t)2;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035623, t_40, v1->len);
double t_41 = ((double *)v1->p)[t_40];
int64_t t_42 = (int64_t)2;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035623, t_42, v1->len);
double t_43 = ((double *)v1->p)[t_42];
int64_t t_44 = (int64_t)0;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035623, t_44, v0->len);
float t_45 = ((float *)v0->p)[t_44];
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035623, t_37, v0->len);
((float *)v0->p)[t_37] = ((float)(v8 - (((v5 - t_39) - (t_41 * (0.5))) / (t_43 * ((double)t_45)))));
int64_t t_46 = (int64_t)2;
int64_t t_47 = (int64_t)1;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035624, t_47, v1->len);
double t_48 = ((double *)v1->p)[t_47];
int64_t t_49 = (int64_t)3;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035624, t_49, v1->len);
double t_50 = ((double *)v1->p)[t_49];
int64_t t_51 = (int64_t)3;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035624, t_51, v1->len);
double t_52 = ((double *)v1->p)[t_51];
int64_t t_53 = (int64_t)0;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035624, t_53, v0->len);
float t_54 = ((float *)v0->p)[t_53];
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035624, t_46, v0->len);
((float *)v0->p)[t_46] = ((float)(v9 - (((v6 - t_48) - (t_50 * (0.5))) / (t_52 * ((double)t_54)))));
f__keep_inside(v0);
tn_release(mark); tn_del_out(dr_1);
}
static void f_pull_markup_window(tn_arr * v0, tn_arr * v1, double v2, double v3) {
uint8_t t_1 = f__good_markup_window(v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
t_2 = ((v2 - v2) != (0.0));
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = ((v3 - v3) != (0.0));
}
if (t_3) {
return;
}
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035630, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035630, t_6, v1->len);
double t_7 = ((double *)v1->p)[t_6];
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035630, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035630, t_4, v0->len);
((float *)v0->p)[t_4] = (t_5 - ((float)(v2 / (t_7 * ((double)t_9)))));
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035631, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int64_t t_12 = (int64_t)3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 55348035631, t_12, v1->len);
double t_13 = ((double *)v1->p)[t_12];
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035631, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035631, t_10, v0->len);
((float *)v0->p)[t_10] = (t_11 - ((float)(v3 / (t_13 * ((double)t_15)))));
f__keep_inside(v0);
}
static void f__keep_inside(tn_arr * v0) {
float v1;
int32_t v2;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035636, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
v1 = ((0.5f) / t_2);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, 3, l_3), 1), 1, 1.0)) {
for (v2 = 1; v2 < 3; v2++) {
int64_t t_4 = (int64_t)v2;
float t_5 = ((float *)d_3)[(int64_t)v2];
float t_6 = tn_max_f32(t_5, v1);
float t_7 = tn_min_f32(t_6, ((1.0f) - v1));
((float *)d_3)[t_4] = t_7;
}
} else {
for (v2 = 1; v2 < 3; v2++) {
int64_t t_8 = (int64_t)v2;
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 55348035637, t_9, l_3);
float t_10 = ((float *)d_3)[t_9];
float t_11 = tn_max_f32(t_10, v1);
float t_12 = tn_min_f32(t_11, ((1.0f) - v1));
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 55348035637, t_8, l_3);
((float *)d_3)[t_8] = t_12;
}

}

uint8_t t_13 = f_near_markup_window(v0);
if ((!t_13)) {
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035639, t_14, v0->len);
((float *)v0->p)[t_14] = (1.0f);
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035640, t_15, v0->len);
((float *)v0->p)[t_15] = (0.5f);
int64_t t_16 = (int64_t)2;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035641, t_16, v0->len);
((float *)v0->p)[t_16] = (0.5f);
}
}
static S_markup_window_MarkupLayout * f_layout_markup_window(S_markup_window_MarkupRoom * v0) {
float v1;
uint8_t v2;
uint8_t v3;
uint8_t v4;
uint8_t v5;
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
float t_1 = v0->f7;
v1 = t_1;
float t_2 = v0->f1;
float t_3 = v0->f0;
v2 = ((uint8_t)tn_lt_f32((t_3 * (1.1f)), t_2));
uint8_t t_4 = v0->f13;
uint8_t t_5 = t_4;
if (t_5) {
t_5 = (!v2);
}
v3 = t_5;
float t_6 = v0->f0;
v4 = ((uint8_t)tn_lt_f32(t_6, (v1 * (34.0f))));
float t_7 = v0->f1;
v5 = ((uint8_t)tn_lt_f32(t_7, (v1 * (22.0f))));
float t_8;
uint8_t t_9 = v3;
switch (t_9) {
case INT64_C(1):
{
t_8 = (0.45f);
break;
}
default: {
t_8 = (0.8f);
break;
}
}
v6 = (v1 * t_8);
float t_10 = v0->f8;
float t_11;
uint8_t t_12 = v3;
switch (t_12) {
case INT64_C(1):
{
t_11 = (1.1f);
break;
}
default: {
t_11 = (1.35f);
break;
}
}
float t_13;
uint8_t t_14 = v3;
switch (t_14) {
case INT64_C(1):
{
t_13 = (0.9f);
break;
}
default: {
t_13 = (1.2f);
break;
}
}
v7 = (((t_10 * t_11) + (v1 * t_13)) + v6);
float t_15;
uint8_t t_16 = v3;
switch (t_16) {
case INT64_C(1):
{
float t_17 = v0->f8;
float t_18 = v0->f1;
float t_19 = v0->f3;
float t_20 = v0->f5;
float t_21 = v0->f6;
float t_22 = v0->f10;
float t_23 = tn_min_f32((t_17 * (1.1f)), ((((((((t_18 - t_19) - t_20) - v7) - v6) - t_21) - (v1 * (1.2f))) / (8.0f)) - t_22));
t_15 = t_23;
break;
}
default: {
float t_24 = v0->f8;
float t_25 = v0->f0;
float t_26 = v0->f2;
float t_27 = v0->f4;
float t_28 = v0->f9;
float t_29 = tn_min_f32((t_24 * (1.35f)), ((((((t_25 - t_26) - t_27) - ((2.0f) * v6)) - (v1 * (1.2f))) / (8.0f)) - t_28));
t_15 = t_29;
break;
}
}
v8 = t_15;
v9 = (v8 + (v1 * (1.2f)));
float t_30;
uint8_t t_31 = v4;
switch (t_31) {
case INT64_C(1):
{
float t_32 = v0->f8;
t_30 = ((t_32 * (3.4f)) + (v1 * (1.4f)));
break;
}
default: {
float t_33;
uint8_t t_34 = v3;
switch (t_34) {
case INT64_C(1):
{
float t_35 = v0->f8;
t_33 = ((t_35 * (1.25f)) + (v1 * (0.9f)));
break;
}
default: {
float t_36;
uint8_t t_37 = v5;
switch (t_37) {
case INT64_C(1):
{
float t_38 = v0->f8;
t_36 = ((t_38 * (1.6f)) + v1);
break;
}
default: {
float t_39 = v0->f8;
float t_40;
uint8_t t_41 = v0->f13;
uint8_t t_42 = t_41;
switch (t_42) {
case INT64_C(1):
{
t_40 = (2.2f);
break;
}
default: {
t_40 = (2.0f);
break;
}
}
t_36 = ((t_39 * t_40) + v1);
break;
}
}
t_33 = t_36;
break;
}
}
t_30 = t_33;
break;
}
}
v10 = t_30;
float t_43;
uint8_t t_44 = v2;
switch (t_44) {
case INT64_C(1):
{
float t_45 = v0->f8;
float t_46 = v0->f10;
t_43 = ((((3.0f) * (t_45 + t_46)) + v1) + v6);
break;
}
default: {
t_43 = (0.0f);
break;
}
}
v11 = t_43;
float t_47 = v0->f2;
v12 = t_47;
float t_48 = v0->f3;
v13 = t_48;
float t_49 = v0->f0;
float t_50 = v0->f4;
v14 = (t_49 - t_50);
float t_51 = v0->f1;
float t_52 = v0->f5;
v15 = (t_51 - t_52);
if (v2) {
float t_53 = v0->f8;
v13 = (v13 + (t_53 + (v6 * (2.5f))));
float t_54 = v0->f6;
v15 = (v15 - ((((v9 + v10) + (v6 * (3.0f))) + t_54) + v11));
} else {
if (v3) {
v13 = (v13 + v7);
float t_55 = v0->f6;
v15 = (v15 - ((v10 + (v6 * (2.0f))) + t_55));
v14 = (v14 - (v9 + v6));
}
}
float t_56 = tn_max_f32((1.0f), (v14 - v12));
v16 = t_56;
float t_57 = tn_max_f32((1.0f), (v15 - v13));
v17 = t_57;
int32_t t_58 = v0->f11;
int32_t t_59 = v0->f12;
float t_60 = tn_min_f32((v16 / ((float)t_58)), (v17 / ((float)t_59)));
float t_61 = tn_max_f32((0.001f), t_60);
v18 = t_61;
int32_t t_62 = v0->f11;
v19 = (((float)t_62) * v18);
int32_t t_63 = v0->f12;
v20 = (((float)t_63) * v18);
float t_64 = v0->f1;
float t_65 = v0->f5;
float t_66 = v0->f6;
v21 = (((t_64 - t_65) - v6) - t_66);
v22 = ((v21 - v10) - v6);
float t_67 = v0->f0;
float t_68 = v0->f2;
float t_69 = v0->f4;
v23 = (((t_67 - t_68) - t_69) - ((2.0f) * v6));
float t_70;
uint8_t t_71 = v3;
switch (t_71) {
case INT64_C(1):
{
float t_72 = v0->f3;
t_70 = (t_72 + v7);
break;
}
default: {
float t_73 = v0->f3;
float t_74 = v0->f8;
t_70 = (((t_73 + (v6 * (2.0f))) + (t_74 * (1.35f))) + v1);
break;
}
}
v24 = t_70;
uint8_t t_75 = v4;
if (!t_75) {
t_75 = v3;
}
float t_76;
uint8_t t_77 = v2;
switch (t_77) {
case INT64_C(1):
{
t_76 = v13;
break;
}
default: {
t_76 = (v13 + ((v17 - v20) * (0.5f)));
break;
}
}
float t_78;
uint8_t t_79 = v3;
switch (t_79) {
case INT64_C(1):
{
t_78 = (v23 - (v9 + v6));
break;
}
default: {
float t_80;
uint8_t t_81 = v2;
switch (t_81) {
case INT64_C(1):
{
t_80 = v23;
break;
}
default: {
float t_82 = v0->f0;
float t_83 = tn_max_f32((v1 * (28.0f)), (t_82 * (0.55f)));
float t_84 = tn_min_f32(v23, t_83);
t_80 = t_84;
break;
}
}
t_78 = t_80;
break;
}
}
float t_85 = v0->f8;
float t_86;
uint8_t t_87 = v3;
switch (t_87) {
case INT64_C(1):
{
t_86 = (1.1f);
break;
}
default: {
float t_88;
uint8_t t_89 = v5;
switch (t_89) {
case INT64_C(1):
{
t_88 = (1.15f);
break;
}
default: {
float t_90;
uint8_t t_91 = v0->f13;
uint8_t t_92 = t_91;
switch (t_92) {
case INT64_C(1):
{
t_90 = (1.6f);
break;
}
default: {
t_90 = (1.45f);
break;
}
}
t_88 = t_90;
break;
}
}
t_86 = t_88;
break;
}
}
float t_93;
uint8_t t_94 = v2;
switch (t_94) {
case INT64_C(1):
{
t_93 = v23;
break;
}
default: {
float t_95 = v0->f0;
float t_96 = tn_min_f32((v1 * (24.0f)), (t_95 * (0.4f)));
t_93 = t_96;
break;
}
}
float t_97;
uint8_t t_98 = v2;
switch (t_98) {
case INT64_C(1):
{
float t_99 = tn_max_f32((v1 * (8.0f)), (((v22 - v9) - v6) - v24));
t_97 = t_99;
break;
}
default: {
float t_100;
uint8_t t_101 = v3;
switch (t_101) {
case INT64_C(1):
{
t_100 = (v21 - v10);
break;
}
default: {
t_100 = (v22 - v9);
break;
}
}
float t_102 = tn_max_f32((v1 * (8.0f)), ((t_100 - v6) - v24));
t_97 = t_102;
break;
}
}
S_markup_window_MarkupLayout * t_103 = tn_alloc(sizeof(S_markup_window_MarkupLayout));
t_103->f0 = v2;
t_103->f1 = v4;
t_103->f2 = v3;
t_103->f3 = t_75;
t_103->f4 = v6;
t_103->f5 = v7;
t_103->f6 = v8;
t_103->f7 = v9;
t_103->f8 = v10;
t_103->f9 = v11;
t_103->f10 = (v12 + ((v16 - v19) * (0.5f)));
t_103->f11 = t_76;
t_103->f12 = v19;
t_103->f13 = v20;
t_103->f14 = v21;
t_103->f15 = v22;
t_103->f16 = t_78;
t_103->f17 = (t_85 * t_86);
t_103->f18 = v24;
t_103->f19 = t_93;
t_103->f20 = t_97;
return t_103;
}
static inline void f_opener_markup_window(float v0, float v1, float v2, float v3, float v4, tn_arr * v5) {
float v6;
v6 = (v1 - v4);
int64_t t_1 = (int64_t)0;
float t_2 = tn_max_f32((0.0f), (((v0 - v3) - (48.0f)) - (10.0f)));
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v5->len, 0)) tn_panic(1, 55348035716, t_1, v5->len);
((double *)v5->p)[t_1] = ((double)t_2);
int64_t t_3 = (int64_t)1;
float t_4 = tn_max_f32((v2 + (8.0f)), ((v2 + ((v6 - v2) * (0.42f))) - ((48.0f) * (0.5f))));
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v5->len, 0)) tn_panic(1, 55348035717, t_3, v5->len);
((double *)v5->p)[t_3] = ((double)t_4);
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v5->len, 0)) tn_panic(1, 55348035718, t_5, v5->len);
((double *)v5->p)[t_5] = (48.0);
int64_t t_6 = (int64_t)3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v5->len, 0)) tn_panic(1, 55348035719, t_6, v5->len);
((double *)v5->p)[t_6] = (48.0);
}
static tn_arr * f_evidence(tn_arr * v0) {
tn_arr * v1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 55348035731);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 55348035731);
#endif
v1 = t_1;
tn_str * t_2;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035732, t_3, v0->len);
int32_t t_4 = ((int32_t *)v0->p)[t_3];
uint8_t t_5 = (t_4 == 2);
switch (t_5) {
case INT64_C(1):
{
static const struct { int32_t len; char d[37]; } s_6 = { 36, { 43,83,99,101,110,101,32,111,98,106,101,99,116,115,58,32,112,114,111,106,101,99,116,101,100,32,99,97,110,100,105,100,97,116,101,115,0 } };
t_2 = ((tn_str *)&s_6);
break;
}
default: {
static const struct { int32_t len; char d[28]; } s_7 = { 27, { 45,83,99,101,110,101,32,111,98,106,101,99,116,115,58,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_2 = ((tn_str *)&s_7);
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = t_2;
tn_str * t_8;
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035733, t_9, v0->len);
int32_t t_10 = ((int32_t *)v0->p)[t_9];
uint8_t t_11 = (t_10 == 1);
switch (t_11) {
case INT64_C(1):
{
static const struct { int32_t len; char d[31]; } s_12 = { 30, { 45,71,80,85,32,111,112,97,113,117,101,32,111,119,110,101,114,115,104,105,112,58,32,112,101,110,100,105,110,103,0 } };
t_8 = ((tn_str *)&s_12);
break;
}
default: {
tn_str * t_13;
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035733, t_14, v0->len);
int32_t t_15 = ((int32_t *)v0->p)[t_14];
uint8_t t_16 = (t_15 == 2);
switch (t_16) {
case INT64_C(1):
{
static const struct { int32_t len; char d[52]; } s_17 = { 51, { 43,71,80,85,32,111,112,97,113,117,101,32,111,119,110,101,114,115,104,105,112,58,32,97,118,97,105,108,97,98,108,101,32,40,110,111,116,32,102,105,110,97,108,32,99,111,108,111,117,114,41,0 } };
t_13 = ((tn_str *)&s_17);
break;
}
default: {
static const struct { int32_t len; char d[62]; } s_18 = { 61, { 45,71,80,85,32,111,112,97,113,117,101,32,111,119,110,101,114,115,104,105,112,58,32,117,110,97,118,97,105,108,97,98,108,101,59,32,112,114,111,106,101,99,116,101,100,32,99,97,110,100,105,100,97,116,101,115,32,111,110,108,121,0 } };
t_13 = ((tn_str *)&s_18);
break;
}
}
t_8 = t_13;
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = t_8;
tn_str * t_19;
int64_t t_20 = (int64_t)2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035735, t_20, v0->len);
int32_t t_21 = ((int32_t *)v0->p)[t_20];
uint8_t t_22 = (t_21 == 2);
switch (t_22) {
case INT64_C(1):
{
static const struct { int32_t len; char d[52]; } s_23 = { 51, { 43,80,82,73,83,77,65,32,114,101,97,99,116,105,118,101,32,109,97,115,107,58,32,97,118,97,105,108,97,98,108,101,32,40,119,101,105,103,104,116,115,44,32,110,111,116,32,73,68,115,41,0 } };
t_19 = ((tn_str *)&s_23);
break;
}
default: {
tn_str * t_24;
int64_t t_25 = (int64_t)2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035735, t_25, v0->len);
int32_t t_26 = ((int32_t *)v0->p)[t_25];
uint8_t t_27 = (t_26 == 1);
switch (t_27) {
case INT64_C(1):
{
static const struct { int32_t len; char d[31]; } s_28 = { 30, { 45,80,82,73,83,77,65,32,114,101,97,99,116,105,118,101,32,109,97,115,107,58,32,112,101,110,100,105,110,103,0 } };
t_24 = ((tn_str *)&s_28);
break;
}
default: {
static const struct { int32_t len; char d[35]; } s_29 = { 34, { 45,80,82,73,83,77,65,32,114,101,97,99,116,105,118,101,32,109,97,115,107,58,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_24 = ((tn_str *)&s_29);
break;
}
}
t_19 = t_24;
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = t_19;
tn_str * t_30;
int64_t t_31 = (int64_t)3;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035736, t_31, v0->len);
int32_t t_32 = ((int32_t *)v0->p)[t_31];
uint8_t t_33 = (t_32 == 2);
switch (t_33) {
case INT64_C(1):
{
static const struct { int32_t len; char d[50]; } s_34 = { 49, { 43,80,82,73,83,77,65,32,101,102,102,101,99,116,115,58,32,102,114,97,109,101,32,101,120,101,99,117,116,105,111,110,32,114,101,112,111,114,116,32,97,118,97,105,108,97,98,108,101,0 } };
t_30 = ((tn_str *)&s_34);
break;
}
default: {
static const struct { int32_t len; char d[52]; } s_35 = { 51, { 45,80,82,73,83,77,65,32,101,102,102,101,99,116,115,58,32,102,114,97,109,101,32,101,120,101,99,117,116,105,111,110,32,114,101,112,111,114,116,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_30 = ((tn_str *)&s_35);
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = t_30;
int64_t t_36 = (int64_t)4;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035737, t_36, v0->len);
int32_t t_37 = ((int32_t *)v0->p)[t_36];
if ((t_37 == 0)) {
static const struct { int32_t len; char d[27]; } s_38 = { 26, { 45,82,109,108,85,105,32,98,111,117,110,100,115,58,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = ((tn_str *)&s_38);
} else {
tn_str * t_39;
int64_t t_40 = (int64_t)4;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035738, t_40, v0->len);
int32_t t_41 = ((int32_t *)v0->p)[t_40];
uint8_t t_42 = (t_41 == 1);
switch (t_42) {
case INT64_C(1):
{
static const struct { int32_t len; char d[48]; } s_43 = { 47, { 43,82,109,108,85,105,32,98,111,117,110,100,115,58,32,102,117,108,108,45,102,114,97,109,101,32,99,111,110,115,101,114,118,97,116,105,118,101,32,102,97,108,108,98,97,99,107,0 } };
t_39 = ((tn_str *)&s_43);
break;
}
default: {
static const struct { int32_t len; char d[53]; } s_44 = { 52, { 43,82,109,108,85,105,32,98,111,117,110,100,115,58,32,97,118,97,105,108,97,98,108,101,32,40,112,111,115,115,105,98,108,101,32,111,118,101,114,108,97,112,44,32,110,111,116,32,73,68,115,41,0 } };
t_39 = ((tn_str *)&s_44);
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = t_39;
tn_str * t_45;
int64_t t_46 = (int64_t)5;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035739, t_46, v0->len);
int32_t t_47 = ((int32_t *)v0->p)[t_46];
uint8_t t_48 = (t_47 == 2);
switch (t_48) {
case INT64_C(1):
{
static const struct { int32_t len; char d[50]; } s_49 = { 49, { 43,82,109,108,85,105,32,108,105,110,101,97,114,32,108,97,121,101,114,32,97,108,112,104,97,58,32,97,118,97,105,108,97,98,108,101,32,40,100,105,97,103,110,111,115,116,105,99,41,0 } };
t_45 = ((tn_str *)&s_49);
break;
}
default: {
tn_str * t_50;
int64_t t_51 = (int64_t)5;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035739, t_51, v0->len);
int32_t t_52 = ((int32_t *)v0->p)[t_51];
uint8_t t_53 = (t_52 == 1);
switch (t_53) {
case INT64_C(1):
{
static const struct { int32_t len; char d[35]; } s_54 = { 34, { 45,82,109,108,85,105,32,108,105,110,101,97,114,32,108,97,121,101,114,32,97,108,112,104,97,58,32,112,101,110,100,105,110,103,0 } };
t_50 = ((tn_str *)&s_54);
break;
}
default: {
static const struct { int32_t len; char d[53]; } s_55 = { 52, { 45,82,109,108,85,105,32,108,105,110,101,97,114,32,108,97,121,101,114,32,97,108,112,104,97,58,32,117,110,97,118,97,105,108,97,98,108,101,32,40,98,111,117,110,100,115,32,111,110,108,121,41,0 } };
t_50 = ((tn_str *)&s_55);
break;
}
}
t_45 = t_50;
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = t_45;
}
tn_str * t_56;
int64_t t_57 = (int64_t)6;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v0->len, 0)) tn_panic(1, 55348035742, t_57, v0->len);
int32_t t_58 = ((int32_t *)v0->p)[t_57];
uint8_t t_59 = (t_58 == 2);
switch (t_59) {
case INT64_C(1):
{
static const struct { int32_t len; char d[29]; } s_60 = { 28, { 43,70,114,97,109,101,32,112,101,114,102,111,114,109,97,110,99,101,58,32,99,97,112,116,117,114,101,100,0 } };
t_56 = ((tn_str *)&s_60);
break;
}
default: {
static const struct { int32_t len; char d[32]; } s_61 = { 31, { 45,70,114,97,109,101,32,112,101,114,102,111,114,109,97,110,99,101,58,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_56 = ((tn_str *)&s_61);
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
#endif
((tn_str * *)v1->p)[v1->len++] = t_56;
return v1;
}
static tn_enum * f_state_of_edit(tn_str * v0) {
tn_str * v1;
tn_enum * v2;
tn_enum * v3;
tn_arr * v4;
tn_enum * v5;
tn_arr * v6;
tn_str * v7;
tn_arr * v8;
tn_enum * v9;
tn_str * v10;
int32_t v11;
tn_str * v12;
uint8_t v13;
int own10 = 0;
tn_enum * t_1;
tn_enum * t_2 = f_parse_json(v0);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_3d7777c7_5 *)t_3)->f0;
#else
v2 = ((V_96f672ca_5 *)t_3)->f0;
#endif
t_1 = v2;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_93a359bc_122 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_23));
#else
v1 = ((V_ea9277c9_122 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_23));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_23 *)t_4)->f0 = v1;
#else
((V_ea9277c9_23 *)t_4)->f0 = v1;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v3 = t_1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 55348035751);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 55348035751);
#endif
v4 = t_5;
static const struct { int32_t len; char d[11]; } s_6 = { 10, { 99,97,114,114,121,95,111,118,101,114,0 } };
tn_enum * t_7 = f____json(v3, ((tn_str *)&s_6));
v5 = t_7;
static const struct { int32_t len; char d[18]; } s_8 = { 17, { 66,114,105,100,103,101,32,115,110,97,112,115,104,111,116,58,32,0 } };
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 115,116,97,116,117,115,0 } };
tn_enum * t_10 = f____json(v3, ((tn_str *)&s_9));
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
tn_str * t_12 = f_text_json_values(t_10, ((tn_str *)&s_11));
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 113,117,101,117,101,100,0 } };
static const struct { int32_t len; char d[9]; } s_14 = { 8, { 97,99,99,101,112,116,101,100,0 } };
static const struct { int32_t len; char d[9]; } s_15 = { 8, { 114,101,106,101,99,116,101,100,0 } };
static const struct { int32_t len; char d[12]; } s_16 = { 11, { 114,111,108,108,101,100,95,98,97,99,107,0 } };
static const struct { int32_t len; char d[7]; } s_17 = { 6, { 102,97,105,108,101,100,0 } };
static const struct { int32_t len; char d[9]; } s_18 = { 8, { 114,101,108,97,117,110,99,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_19 = tn_arr_new(6, 8, 55348035753);
#else
tn_arr * t_19 = tn_arr_new(6, 4, 55348035753);
#endif
((tn_str * *)t_19->p)[0] = ((tn_str *)&s_13);
((tn_str * *)t_19->p)[1] = ((tn_str *)&s_14);
((tn_str * *)t_19->p)[2] = ((tn_str *)&s_15);
((tn_str * *)t_19->p)[3] = ((tn_str *)&s_16);
((tn_str * *)t_19->p)[4] = ((tn_str *)&s_17);
((tn_str * *)t_19->p)[5] = ((tn_str *)&s_18);
tn_str * t_20 = f__one_of_markup_window(t_12, t_19);
static const struct { int32_t len; char d[23]; } s_21 = { 22, { 59,32,112,114,111,106,101,99,116,32,99,97,114,114,121,45,111,118,101,114,58,32,0 } };
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 115,116,97,116,101,0 } };
tn_enum * t_23 = f____json(v5, ((tn_str *)&s_22));
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
tn_str * t_25 = f_text_json_values(t_23, ((tn_str *)&s_24));
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 110,111,110,101,0 } };
static const struct { int32_t len; char d[9]; } s_27 = { 8, { 112,114,111,112,111,115,101,100,0 } };
static const struct { int32_t len; char d[8]; } s_28 = { 7, { 97,112,112,108,105,101,100,0 } };
static const struct { int32_t len; char d[13]; } s_29 = { 12, { 99,97,114,114,105,101,100,95,111,118,101,114,0 } };
static const struct { int32_t len; char d[8]; } s_30 = { 7, { 114,101,102,117,115,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_31 = tn_arr_new(5, 8, 55348035754);
#else
tn_arr * t_31 = tn_arr_new(5, 4, 55348035754);
#endif
((tn_str * *)t_31->p)[0] = ((tn_str *)&s_26);
((tn_str * *)t_31->p)[1] = ((tn_str *)&s_27);
((tn_str * *)t_31->p)[2] = ((tn_str *)&s_28);
((tn_str * *)t_31->p)[3] = ((tn_str *)&s_29);
((tn_str * *)t_31->p)[4] = ((tn_str *)&s_30);
tn_str * t_32 = f__one_of_markup_window(t_25, t_31);
tn_str * t_33 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_8), t_20, ((tn_str *)&s_21), t_32 }, 4);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_33;
static const struct { int32_t len; char d[6]; } s_34 = { 5, { 98,117,105,108,100,0 } };
static const struct { int32_t len; char d[8]; } s_35 = { 7, { 66,117,105,108,100,58,32,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_36 = tn_arr_new(2, 8, 55348035755);
#else
tn_arr * t_36 = tn_arr_new(2, 4, 55348035755);
#endif
((tn_str * *)t_36->p)[0] = ((tn_str *)&s_34);
((tn_str * *)t_36->p)[1] = ((tn_str *)&s_35);
static const struct { int32_t len; char d[7]; } s_37 = { 6, { 99,111,109,109,105,116,0 } };
static const struct { int32_t len; char d[9]; } s_38 = { 8, { 67,111,109,109,105,116,58,32,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_39 = tn_arr_new(2, 8, 55348035755);
#else
tn_arr * t_39 = tn_arr_new(2, 4, 55348035755);
#endif
((tn_str * *)t_39->p)[0] = ((tn_str *)&s_37);
((tn_str * *)t_39->p)[1] = ((tn_str *)&s_38);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_40 = tn_arr_new(2, 8, 55348035755);
#else
tn_arr * t_40 = tn_arr_new(2, 4, 55348035755);
#endif
((tn_arr * *)t_40->p)[0] = t_36;
((tn_arr * *)t_40->p)[1] = t_39;
tn_arr * t_41 = t_40;
for (int64_t it_41 = 0; it_41 < t_41->len; it_41++) {
v6 = ((tn_arr * *)t_41->p)[it_41];
int64_t t_42 = (int64_t)0;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v6->len, 0)) tn_panic(1, 55348035756, t_42, v6->len);
tn_str * t_43 = ((tn_str * *)v6->p)[t_42];
tn_enum * t_44 = f____json(v5, t_43);
static const struct { int32_t len; char d[1]; } s_45 = { 0, { 0 } };
tn_str * t_46 = f_text_json_values(t_44, ((tn_str *)&s_45));
v7 = t_46;
uint8_t t_47 = f__name_markup_window(v7);
if (t_47) {
int64_t t_48 = (int64_t)1;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v6->len, 0)) tn_panic(1, 55348035757, t_48, v6->len);
tn_str * t_49 = ((tn_str * *)v6->p)[t_48];
tn_str * t_50 = tn_concat(t_49, v7);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_50;
}
}


static const struct { int32_t len; char d[8]; } s_51 = { 7, { 112,114,101,118,105,101,119,0 } };
static const struct { int32_t len; char d[9]; } s_52 = { 8, { 114,101,108,97,117,110,99,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_53 = tn_arr_new(2, 8, 55348035759);
#else
tn_arr * t_53 = tn_arr_new(2, 4, 55348035759);
#endif
((tn_str * *)t_53->p)[0] = ((tn_str *)&s_51);
((tn_str * *)t_53->p)[1] = ((tn_str *)&s_52);
v8 = t_53;
static const struct { int32_t len; char d[8]; } s_54 = { 7, { 111,112,116,105,111,110,115,0 } };
tn_enum * t_55 = f____json(v3, ((tn_str *)&s_54));
v9 = t_55;
uint8_t t_56 = f_is_array(v9);
uint8_t t_57 = t_56;
if (t_57) {
int32_t t_58 = f_count_json_values(v9);
t_57 = (t_58 > 0);
}
uint8_t t_59 = t_57;
if (t_59) {
int32_t t_60 = f_count_json_values(v9);
t_59 = (t_60 <= 2);
}
if (t_59) {
static const struct { int32_t len; char d[1]; } s_61 = { 0, { 0 } };
v10 = ((tn_str *)&s_61);
own10 = 0;
v13 = 0;
int32_t t_62 = f_count_json_values(v9);
int32_t t_63 = t_62;
{
for (v11 = 0; v11 < t_63; v11++) {
if (1) {
if (v13) {
static const struct { int32_t len; char d[3]; } s_64 = { 2, { 44,32,0 } };
v10 = tn_append(v10, own10, ((tn_str *)&s_64)); own10 = 1;
}
tn_enum * t_65 = f_at_json(v9, v11);
static const struct { int32_t len; char d[1]; } s_66 = { 0, { 0 } };
tn_str * t_67 = f_text_json_values(t_65, ((tn_str *)&s_66));
tn_str * t_68 = f__one_of_markup_window(t_67, v8);
v10 = tn_append(v10, own10, t_68); own10 = 1;
v13 = 1;
}
}

}

static const struct { int32_t len; char d[10]; } s_69 = { 9, { 79,102,102,101,114,101,100,58,32,0 } };
tn_str * t_70 = tn_concat(((tn_str *)&s_69), v10);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_70;
}
static const struct { int32_t len; char d[7]; } s_71 = { 6, { 111,112,116,105,111,110,0 } };
tn_enum * t_72 = f____json(v3, ((tn_str *)&s_71));
static const struct { int32_t len; char d[1]; } s_73 = { 0, { 0 } };
tn_str * t_74 = f_text_json_values(t_72, ((tn_str *)&s_73));
v12 = t_74;
static const struct { int32_t len; char d[1]; } s_75 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v12, ((tn_str *)&s_75)))) {
static const struct { int32_t len; char d[11]; } s_76 = { 10, { 83,101,108,101,99,116,101,100,58,32,0 } };
tn_str * t_77 = f__one_of_markup_window(v12, v8);
tn_str * t_78 = tn_concat(((tn_str *)&s_76), t_77);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_78;
}
static const struct { int32_t len; char d[6]; } s_79 = { 5, { 108,111,103,105,99,0 } };
tn_enum * t_80 = f____json(v3, ((tn_str *)&s_79));
uint8_t t_81 = f_is_object_json_values(t_80);
if (t_81) {
static const struct { int32_t len; char d[6]; } s_82 = { 5, { 108,111,103,105,99,0 } };
tn_enum * t_83 = f____json(v3, ((tn_str *)&s_82));
f__logic_markup_window(t_83, v4);
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_84 = tn_alloc(sizeof(V_caa9cd69_14));
#else
tn_enum * t_84 = tn_alloc(sizeof(V_9cbc26ad_14));
#endif
t_84->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_14 *)t_84)->f0 = v4;
#else
((V_9cbc26ad_14 *)t_84)->f0 = v4;
#endif
return t_84;
}
static void f__logic_markup_window(tn_enum * v0, tn_arr * v1) {
tn_str * v2;
tn_enum * v3;
tn_enum * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[6]; } s_1 = { 5, { 115,116,97,116,101,0 } };
tn_enum * t_2 = f____json(v0, ((tn_str *)&s_1));
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
tn_str * t_4 = f_text_json_values(t_2, ((tn_str *)&s_3));
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 112,101,110,100,105,110,103,0 } };
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 108,105,118,101,95,100,97,116,97,0 } };
static const struct { int32_t len; char d[12]; } s_7 = { 11, { 108,105,118,101,95,109,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[19]; } s_8 = { 18, { 108,105,118,101,95,109,111,100,117,108,101,95,115,116,97,116,105,99,0 } };
static const struct { int32_t len; char d[10]; } s_9 = { 9, { 108,105,118,101,95,116,119,105,110,0 } };
static const struct { int32_t len; char d[17]; } s_10 = { 16, { 108,105,118,101,95,116,119,105,110,95,115,116,97,116,105,99,0 } };
static const struct { int32_t len; char d[13]; } s_11 = { 12, { 112,114,101,118,105,101,119,95,111,110,108,121,0 } };
static const struct { int32_t len; char d[22]; } s_12 = { 21, { 104,111,116,95,114,101,108,97,117,110,99,104,95,114,101,113,117,105,114,101,100,0 } };
static const struct { int32_t len; char d[11]; } s_13 = { 10, { 114,101,108,97,117,110,99,104,101,100,0 } };
static const struct { int32_t len; char d[9]; } s_14 = { 8, { 114,101,106,101,99,116,101,100,0 } };
static const struct { int32_t len; char d[12]; } s_15 = { 11, { 114,111,108,108,101,100,95,98,97,99,107,0 } };
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 102,97,105,108,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_17 = tn_arr_new(12, 8, 55348035773);
#else
tn_arr * t_17 = tn_arr_new(12, 4, 55348035773);
#endif
((tn_str * *)t_17->p)[0] = ((tn_str *)&s_5);
((tn_str * *)t_17->p)[1] = ((tn_str *)&s_6);
((tn_str * *)t_17->p)[2] = ((tn_str *)&s_7);
((tn_str * *)t_17->p)[3] = ((tn_str *)&s_8);
((tn_str * *)t_17->p)[4] = ((tn_str *)&s_9);
((tn_str * *)t_17->p)[5] = ((tn_str *)&s_10);
((tn_str * *)t_17->p)[6] = ((tn_str *)&s_11);
((tn_str * *)t_17->p)[7] = ((tn_str *)&s_12);
((tn_str * *)t_17->p)[8] = ((tn_str *)&s_13);
((tn_str * *)t_17->p)[9] = ((tn_str *)&s_14);
((tn_str * *)t_17->p)[10] = ((tn_str *)&s_15);
((tn_str * *)t_17->p)[11] = ((tn_str *)&s_16);
tn_str * t_18 = f__one_of_markup_window(t_4, t_17);
v2 = t_18;
static const struct { int32_t len; char d[8]; } s_19 = { 7, { 76,111,103,105,99,58,32,0 } };
tn_str * t_20 = tn_concat(((tn_str *)&s_19), v2);
tn_str * t_21 = tn_keep_ks(t_20, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_21;
static const struct { int32_t len; char d[10]; } s_22 = { 9, { 108,105,118,101,95,116,119,105,110,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_22)))) {
static const struct { int32_t len; char d[11]; } s_23 = { 10, { 67,43,43,32,112,111,114,116,58,32,0 } };
static const struct { int32_t len; char d[9]; } s_24 = { 8, { 99,112,112,95,112,111,114,116,0 } };
tn_enum * t_25 = f____json(v0, ((tn_str *)&s_24));
static const struct { int32_t len; char d[1]; } s_26 = { 0, { 0 } };
tn_str * t_27 = f_text_json_values(t_25, ((tn_str *)&s_26));
static const struct { int32_t len; char d[9]; } s_28 = { 8, { 114,101,113,117,105,114,101,100,0 } };
static const struct { int32_t len; char d[9]; } s_29 = { 8, { 114,101,99,111,114,100,101,100,0 } };
static const struct { int32_t len; char d[10]; } s_30 = { 9, { 99,111,109,109,105,116,116,101,100,0 } };
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 105,110,95,98,117,105,108,100,0 } };
static const struct { int32_t len; char d[8]; } s_32 = { 7, { 114,101,102,117,115,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_33 = tn_arr_new(5, 8, 55348035778);
#else
tn_arr * t_33 = tn_arr_new(5, 4, 55348035778);
#endif
((tn_str * *)t_33->p)[0] = ((tn_str *)&s_28);
((tn_str * *)t_33->p)[1] = ((tn_str *)&s_29);
((tn_str * *)t_33->p)[2] = ((tn_str *)&s_30);
((tn_str * *)t_33->p)[3] = ((tn_str *)&s_31);
((tn_str * *)t_33->p)[4] = ((tn_str *)&s_32);
tn_str * t_34 = f__one_of_markup_window(t_27, t_33);
tn_str * t_35 = tn_concat(((tn_str *)&s_23), t_34);
tn_str * t_36 = tn_keep_ks(t_35, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_36;
static const struct { int32_t len; char d[12]; } s_37 = { 11, { 116,119,105,110,95,112,97,114,105,116,121,0 } };
tn_enum * t_38 = f____json(v0, ((tn_str *)&s_37));
v3 = t_38;
uint8_t t_39 = f_is_object_json_values(v3);
uint8_t t_40 = t_39;
if (t_40) {
static const struct { int32_t len; char d[3]; } s_41 = { 2, { 111,107,0 } };
tn_enum * t_42 = f____json(v3, ((tn_str *)&s_41));
uint8_t t_43 = f_truth_json_values(t_42);
t_40 = t_43;
}
uint8_t t_44 = t_40;
if (t_44) {
static const struct { int32_t len; char d[6]; } s_45 = { 5, { 116,105,99,107,115,0 } };
tn_enum * t_46 = f____json(v3, ((tn_str *)&s_45));
uint8_t t_47 = f_is_number_json_values(t_46);
t_44 = t_47;
}
if (t_44) {
static const struct { int32_t len; char d[20]; } s_48 = { 19, { 76,117,97,32,116,119,105,110,32,61,32,67,43,43,32,102,111,114,32,0 } };
static const struct { int32_t len; char d[6]; } s_49 = { 5, { 116,105,99,107,115,0 } };
tn_enum * t_50 = f____json(v3, ((tn_str *)&s_49));
tn_str * t_51 = f__whole_markup_window(t_50);
static const struct { int32_t len; char d[7]; } s_52 = { 6, { 32,116,105,99,107,115,0 } };
tn_str * t_53 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_48), t_51, ((tn_str *)&s_52) }, 3);
tn_str * t_54 = tn_keep_ks(t_53, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_54;
}
}
static const struct { int32_t len; char d[12]; } s_55 = { 11, { 108,105,118,101,95,109,111,100,117,108,101,0 } };
uint8_t t_56 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_55)));
if (t_56) {
static const struct { int32_t len; char d[8]; } s_57 = { 7, { 118,101,114,115,105,111,110,0 } };
tn_enum * t_58 = f____json(v0, ((tn_str *)&s_57));
double t_59 = f_number_json_values(t_58, (0.0));
t_56 = (t_59 >= (1.0));
}
if (t_56) {
static const struct { int32_t len; char d[17]; } s_60 = { 16, { 77,111,100,117,108,101,32,118,101,114,115,105,111,110,58,32,0 } };
static const struct { int32_t len; char d[8]; } s_61 = { 7, { 118,101,114,115,105,111,110,0 } };
tn_enum * t_62 = f____json(v0, ((tn_str *)&s_61));
tn_str * t_63 = f__whole_markup_window(t_62);
tn_str * t_64 = tn_concat(((tn_str *)&s_60), t_63);
tn_str * t_65 = tn_keep_ks(t_64, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_65;
}
static const struct { int32_t len; char d[14]; } s_66 = { 13, { 112,114,101,118,105,111,117,115,95,107,101,112,116,0 } };
tn_enum * t_67 = f____json(v0, ((tn_str *)&s_66));
uint8_t t_68 = f_truth_json_values(t_67);
if (t_68) {
static const struct { int32_t len; char d[26]; } s_69 = { 25, { 80,114,101,118,105,111,117,115,32,109,111,100,117,108,101,32,114,101,116,97,105,110,101,100,46,0 } };
tn_str * t_70 = tn_keep_str(((tn_str *)&s_69), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_70;
}
static const struct { int32_t len; char d[16]; } s_71 = { 15, { 110,101,120,116,95,98,117,105,108,100,95,111,110,108,121,0 } };
tn_enum * t_72 = f____json(v0, ((tn_str *)&s_71));
uint8_t t_73 = f_truth_json_values(t_72);
if (t_73) {
static const struct { int32_t len; char d[34]; } s_74 = { 33, { 67,43,43,32,99,104,97,110,103,101,32,105,110,32,97,32,108,97,116,101,114,32,98,117,105,108,100,32,111,110,108,121,46,0 } };
tn_str * t_75 = tn_keep_str(((tn_str *)&s_74), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_75;
}
static const struct { int32_t len; char d[7]; } s_76 = { 6, { 112,97,114,105,116,121,0 } };
tn_enum * t_77 = f____json(v0, ((tn_str *)&s_76));
v4 = t_77;
uint8_t t_78 = f_is_object_json_values(v4);
if ((!t_78)) {
return;
}
static const struct { int32_t len; char d[9]; } s_79 = { 8, { 114,101,115,116,111,114,101,100,0 } };
tn_enum * t_80 = f____json(v4, ((tn_str *)&s_79));
uint8_t t_81 = f_truth_json_values(t_80);
uint8_t t_82 = (!t_81);
if (!t_82) {
static const struct { int32_t len; char d[11]; } s_83 = { 10, { 99,111,109,112,97,114,97,98,108,101,0 } };
tn_enum * t_84 = f____json(v4, ((tn_str *)&s_83));
uint8_t t_85 = f_truth_json_values(t_84);
t_82 = (!t_85);
}
uint8_t t_86 = t_82;
if (!t_86) {
static const struct { int32_t len; char d[6]; } s_87 = { 5, { 101,113,117,97,108,0 } };
tn_enum * t_88 = f____json(v4, ((tn_str *)&s_87));
uint8_t t_89 = f_truth_json_values(t_88);
uint8_t t_90 = (!t_89);
if (t_90) {
static const struct { int32_t len; char d[6]; } s_91 = { 5, { 101,113,117,97,108,0 } };
tn_enum * t_92 = f____json(v4, ((tn_str *)&s_91));
uint8_t t_93 = f__is_no(t_92);
t_90 = (!t_93);
}
t_86 = t_90;
}
if (t_86) {
static const struct { int32_t len; char d[48]; } s_94 = { 47, { 76,117,97,47,67,43,43,32,112,97,114,105,116,121,58,32,110,111,116,32,99,111,109,112,97,114,97,98,108,101,32,111,114,32,110,111,116,32,114,101,112,111,114,116,101,100,46,0 } };
tn_str * t_95 = tn_keep_str(((tn_str *)&s_94), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_95;
return;
}
static const struct { int32_t len; char d[17]; } s_96 = { 16, { 76,117,97,47,67,43,43,32,112,97,114,105,116,121,58,32,0 } };
tn_str * t_97;
static const struct { int32_t len; char d[6]; } s_98 = { 5, { 101,113,117,97,108,0 } };
tn_enum * t_99 = f____json(v4, ((tn_str *)&s_98));
uint8_t t_100 = f_truth_json_values(t_99);
uint8_t t_101 = t_100;
switch (t_101) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_102 = { 5, { 109,97,116,99,104,0 } };
t_97 = ((tn_str *)&s_102);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_103 = { 7, { 100,105,102,102,101,114,115,0 } };
t_97 = ((tn_str *)&s_103);
break;
}
}
tn_str * t_104 = tn_concat(((tn_str *)&s_96), t_97);
tn_str * t_105 = tn_keep_ks(t_104, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_105;
static const struct { int32_t len; char d[12]; } s_106 = { 11, { 100,105,102,102,101,114,101,110,99,101,115,0 } };
tn_enum * t_107 = f____json(v4, ((tn_str *)&s_106));
uint8_t t_108 = f_is_array(t_107);
if (t_108) {
static const struct { int32_t len; char d[23]; } s_109 = { 22, { 82,101,112,111,114,116,101,100,32,100,105,102,102,101,114,101,110,99,101,115,58,32,0 } };
static const struct { int32_t len; char d[12]; } s_110 = { 11, { 100,105,102,102,101,114,101,110,99,101,115,0 } };
tn_enum * t_111 = f____json(v4, ((tn_str *)&s_110));
int32_t t_112 = f_count_json_values(t_111);
_Alignas(8) char b_113[72];
tn_str * t_114 = tn_str_int_at(b_113, t_112);
tn_str * t_115 = tn_concat(((tn_str *)&s_109), t_114);
tn_str * t_116 = tn_keep_ks(t_115, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 8, ks);
#else
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, ks);
#endif
((tn_str * *)v1->p)[v1->len++] = t_116;
}
}
static tn_str * f__whole_markup_window(tn_enum * v0) {
double t_1 = f_number_json_values(v0, (0.0));
int64_t t_2 = tn_f2i(t_1);
tn_str * t_3 = tn_str_int(t_2);
return t_3;
}
static inline uint8_t f__is_no(tn_enum * v0) {
uint8_t v1;
tn_enum * t_1 = v0;
switch (t_1->tag) {
case INT64_C(1):
{
v1 = ((V_a7381ed0 *)t_1)->f0;
return (!v1);
break;
}
default: {
return 0;
break;
}
}
}
static inline tn_str * f__one_of_markup_window(tn_str * v0, tn_arr * v1) {
tn_str * t_1;
uint8_t t_2 = tn_index_str(v1, (int64_t)v0) >= 0;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 117,110,107,110,111,119,110,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
return t_1;
}
static inline uint8_t f__name_markup_window(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t t_1 = v0->len;
uint8_t t_2 = (t_1 == 0);
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 > 64);
}
if (t_2) {
return 0;
}
int32_t t_4 = v0->len;
int32_t t_5 = t_4;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
{
for (v1 = 0; v1 < t_5; v1++) {
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_6, 0)) tn_panic(1, 55348035810, t_7, l_6);
int32_t t_8 = (uint8_t)((char *)d_6)[t_7];
v2 = t_8;
uint8_t t_9 = (v2 >= 97);
if (t_9) {
t_9 = (v2 <= 122);
}
uint8_t t_10 = t_9;
if (!t_10) {
uint8_t t_11 = (v2 >= 65);
if (t_11) {
t_11 = (v2 <= 90);
}
t_10 = t_11;
}
uint8_t t_12 = t_10;
if (!t_12) {
uint8_t t_13 = (v2 >= 48);
if (t_13) {
t_13 = (v2 <= 57);
}
t_12 = t_13;
}
uint8_t t_14 = t_12;
if (!t_14) {
t_14 = (v2 == 45);
}
uint8_t t_15 = t_14;
if (!t_15) {
t_15 = (v2 == 95);
}
uint8_t t_16 = t_15;
if (!t_16) {
t_16 = (v2 == 46);
}
uint8_t t_17 = t_16;
if (!t_17) {
t_17 = (v2 == 43);
}
if ((!t_17)) {
return 0;
}
}

}

return 1;
}
static inline S_json_Reader * f_reader_json(tn_str * v0) {
int32_t t_1 = v0->len;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_arr * t_5 = tn_del_arr_new(0, 1, 8, 5185, 27581743132);
((double *)t_5->p)[0] = (0.0);
tn_arr * t_6 = tn_del_arr_new(0, 1, 8, 5184, 27581743132);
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
static inline double f_sin2(double v0) { return x_fdg_math_sin2(v0); }
static inline double f_cos2(double v0) { return x_fdg_math_cos2(v0); }
static inline double f_f32_from_core(uint64_t v0) { return x_fdg_encoding_f32_from(v0); }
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
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 19444793360, t_8, t_7->len);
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
if (__builtin_expect(t_18 > INT32_MAX, 0)) tn_panic(117, 19444793369, t_18, 4);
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
if (__builtin_expect(t_23 == 0, 0)) tn_panic(2, 19444793372, 0, 0);
uint64_t t_24 = (v3 % t_23);
if (__builtin_expect(t_24 > INT32_MAX, 0)) tn_panic(117, 19444793372, t_24, 4);
t_21 = ((int32_t)t_24);
break;
}
}
t_20 = (t_21 == 1);
}
t_19 = t_20;
}
if (t_19) {
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_25), 0)) tn_panic(217, 19444793372, 0, 0);
v7 = t_25;
}
} else {
if ((v8 > (0.5))) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_26), 0)) tn_panic(217, 19444793373, 0, 0);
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
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, t_4, &t_5), 0)) tn_panic(217, 19444793383, 0, 0);
tn_str * t_6 = tn_slice(((tn_str *)&s_3), 0, (int64_t)t_5, 19444793383);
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
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(v5, 1, &t_16), 0)) tn_panic(217, 19444793395, 0, 0);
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
static inline S_game_data_Node * f_list_answer(tn_arr * v0) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 19478347785);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 19478347785);
#endif
S_game_data_Node * t_3 = tn_alloc(sizeof(S_game_data_Node));
t_3->f0 = 4;
t_3->f1 = ((tn_str *)&s_1);
t_3->f2 = t_2;
t_3->f3 = v0;
return t_3;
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
static inline S_game_data_Node * f_object_answer(tn_arr * v0, tn_arr * v1) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
S_game_data_Node * t_2 = tn_alloc(sizeof(S_game_data_Node));
t_2->f0 = 5;
t_2->f1 = ((tn_str *)&s_1);
t_2->f2 = v0;
t_2->f3 = v1;
return t_2;
}
static inline S_game_data_Node * f_flag_answer(uint8_t v0) {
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
tn_arr * t_5 = tn_arr_new(0, 8, 19478347863);
tn_arr * t_6 = tn_arr_new(0, 8, 19478347863);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 19478347863);
tn_arr * t_6 = tn_arr_new(0, 4, 19478347863);
#endif
S_game_data_Node * t_7 = tn_alloc(sizeof(S_game_data_Node));
t_7->f0 = 1;
t_7->f1 = t_1;
t_7->f2 = t_5;
t_7->f3 = t_6;
return t_7;
}
static inline uint8_t f_is_number_json_values(tn_enum * v0) {
double v1;
uint8_t t_1;
tn_enum * t_2 = v0;
switch (t_2->tag) {
case INT64_C(2):
{
v1 = ((V_70b88fff *)t_2)->f0;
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
static void f_write_lambda_game_data(void * v0, S_game_data__Out * v1) {
S_game_data_Node * t_1 = *(S_game_data_Node * *)((char *)v0 + 8);
f__write_game_data(v1, t_1);
}
typedef struct MarkupChange { int32_t author; int32_t domain; int32_t outcome; int32_t carry; int32_t apply; int32_t chosen; int32_t same; int32_t options; uint32_t version; int32_t differences; int32_t keep; } MarkupChange; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MarkupChange) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(MarkupChange) == 4);
FL_STATIC_ASSERT(offsetof(MarkupChange, author) == 0);
FL_STATIC_ASSERT(offsetof(MarkupChange, domain) == 4);
FL_STATIC_ASSERT(offsetof(MarkupChange, outcome) == 8);
FL_STATIC_ASSERT(offsetof(MarkupChange, carry) == 12);
FL_STATIC_ASSERT(offsetof(MarkupChange, apply) == 16);
FL_STATIC_ASSERT(offsetof(MarkupChange, chosen) == 20);
FL_STATIC_ASSERT(offsetof(MarkupChange, same) == 24);
FL_STATIC_ASSERT(offsetof(MarkupChange, options) == 28);
FL_STATIC_ASSERT(offsetof(MarkupChange, version) == 32);
FL_STATIC_ASSERT(offsetof(MarkupChange, differences) == 36);
FL_STATIC_ASSERT(offsetof(MarkupChange, keep) == 40);
typedef struct PaintPiece { int32_t what; uint32_t colour; float ax; float ay; float bx; float by; float cx; float cy; float dx; float dy; float wide; float soft; int32_t sides; } PaintPiece; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PaintPiece) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(PaintPiece) == 4);
FL_STATIC_ASSERT(offsetof(PaintPiece, what) == 0);
FL_STATIC_ASSERT(offsetof(PaintPiece, colour) == 4);
FL_STATIC_ASSERT(offsetof(PaintPiece, ax) == 8);
FL_STATIC_ASSERT(offsetof(PaintPiece, ay) == 12);
FL_STATIC_ASSERT(offsetof(PaintPiece, bx) == 16);
FL_STATIC_ASSERT(offsetof(PaintPiece, by) == 20);
FL_STATIC_ASSERT(offsetof(PaintPiece, cx) == 24);
FL_STATIC_ASSERT(offsetof(PaintPiece, cy) == 28);
FL_STATIC_ASSERT(offsetof(PaintPiece, dx) == 32);
FL_STATIC_ASSERT(offsetof(PaintPiece, dy) == 36);
FL_STATIC_ASSERT(offsetof(PaintPiece, wide) == 40);
FL_STATIC_ASSERT(offsetof(PaintPiece, soft) == 44);
FL_STATIC_ASSERT(offsetof(PaintPiece, sides) == 48);
typedef struct MarkupLayout { float gap; float over; float side; float bar; float composer; float notes; float fit_x; float fit_y; float fit_wide; float fit_high; float composer_end; float tools_end; float composer_wide; float button; float panel_top; float panel_wide; float panel_high; bool portrait; bool narrow; bool rail; bool compact; } MarkupLayout; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MarkupLayout) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(MarkupLayout) == 4);
FL_STATIC_ASSERT(offsetof(MarkupLayout, gap) == 0);
FL_STATIC_ASSERT(offsetof(MarkupLayout, over) == 4);
FL_STATIC_ASSERT(offsetof(MarkupLayout, side) == 8);
FL_STATIC_ASSERT(offsetof(MarkupLayout, bar) == 12);
FL_STATIC_ASSERT(offsetof(MarkupLayout, composer) == 16);
FL_STATIC_ASSERT(offsetof(MarkupLayout, notes) == 20);
FL_STATIC_ASSERT(offsetof(MarkupLayout, fit_x) == 24);
FL_STATIC_ASSERT(offsetof(MarkupLayout, fit_y) == 28);
FL_STATIC_ASSERT(offsetof(MarkupLayout, fit_wide) == 32);
FL_STATIC_ASSERT(offsetof(MarkupLayout, fit_high) == 36);
FL_STATIC_ASSERT(offsetof(MarkupLayout, composer_end) == 40);
FL_STATIC_ASSERT(offsetof(MarkupLayout, tools_end) == 44);
FL_STATIC_ASSERT(offsetof(MarkupLayout, composer_wide) == 48);
FL_STATIC_ASSERT(offsetof(MarkupLayout, button) == 52);
FL_STATIC_ASSERT(offsetof(MarkupLayout, panel_top) == 56);
FL_STATIC_ASSERT(offsetof(MarkupLayout, panel_wide) == 60);
FL_STATIC_ASSERT(offsetof(MarkupLayout, panel_high) == 64);
FL_STATIC_ASSERT(offsetof(MarkupLayout, portrait) == 68);
FL_STATIC_ASSERT(offsetof(MarkupLayout, narrow) == 69);
FL_STATIC_ASSERT(offsetof(MarkupLayout, rail) == 70);
FL_STATIC_ASSERT(offsetof(MarkupLayout, compact) == 71);
typedef struct MarkupRoom { float wide; float high; float left; float top; float right; float bottom; float keys; float letter; float line; float gap_x; float gap_y; int32_t picture_x; int32_t picture_y; bool touch; } MarkupRoom; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MarkupRoom) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(MarkupRoom) == 4);
FL_STATIC_ASSERT(offsetof(MarkupRoom, wide) == 0);
FL_STATIC_ASSERT(offsetof(MarkupRoom, high) == 4);
FL_STATIC_ASSERT(offsetof(MarkupRoom, left) == 8);
FL_STATIC_ASSERT(offsetof(MarkupRoom, top) == 12);
FL_STATIC_ASSERT(offsetof(MarkupRoom, right) == 16);
FL_STATIC_ASSERT(offsetof(MarkupRoom, bottom) == 20);
FL_STATIC_ASSERT(offsetof(MarkupRoom, keys) == 24);
FL_STATIC_ASSERT(offsetof(MarkupRoom, letter) == 28);
FL_STATIC_ASSERT(offsetof(MarkupRoom, line) == 32);
FL_STATIC_ASSERT(offsetof(MarkupRoom, gap_x) == 36);
FL_STATIC_ASSERT(offsetof(MarkupRoom, gap_y) == 40);
FL_STATIC_ASSERT(offsetof(MarkupRoom, picture_x) == 44);
FL_STATIC_ASSERT(offsetof(MarkupRoom, picture_y) == 48);
FL_STATIC_ASSERT(offsetof(MarkupRoom, touch) == 52);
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
#ifndef FL_TYPE_fl_fn_int_f32_f32__void
#define FL_TYPE_fl_fn_int_f32_f32__void
typedef struct { void (*fn)(void *ctx, int32_t, float, float); void *ctx; } fl_fn_int_f32_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_f32_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_PaintPiece
#define FL_TYPE_fl_arr_PaintPiece
typedef struct { PaintPiece *ptr; int64_t len; } fl_arr_PaintPiece;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PaintPiece) == FL_ALIGNOF(int64_t));
#endif
bool nemi_fdg_mark_point(fl_arr_f64 r, double x, double y, fl_arr_f32 a3);
bool nemi_fdg_mark_bounds(fl_arr_f32 points, fl_arr_f32 a1);
bool nemi_fdg_mark_reach(fl_arr_u64 frame, int32_t tool, fl_arr_f32 points, fl_arr_f32 a3);
bool nemi_fdg_mark_owned_good(fl_arr_u64 map_, fl_arr_u64 frame, int32_t domain, int32_t wanted, int32_t covers, fl_arr_u64 owners, int32_t bytes, int32_t depths);
fl_arr_u64 nemi_fdg_mark_region(fl_arr_u64 frame, int32_t tool, fl_arr_f32 points, fl_arr_u8 rgba, fl_arr_f32 depth, fl_arr_u64 owners, fl_arr_u64 work, fl_fn_int_f32_f32__void near_far);
void nemi_fdg_mark_owned(fl_arr_f32 drawn, fl_arr_f32 depth, int32_t owners, fl_arr_u8 rgba, fl_arr_f32 a4);
bool nemi_fdg_mark_mask_size(int64_t w, int64_t h);
void nemi_fdg_mark_channel(fl_arr_u8 rgba, int32_t which, fl_arr_u8 a2);
bool nemi_fdg_mark_mask_region(int64_t w, int64_t h, fl_arr_u8 mask, int64_t x0, int64_t y0, int64_t x1, int64_t y1, fl_arr_u64 work, fl_arr_u64 a8);
bool nemi_fdg_mark_mask(fl_arr_u64 frame, int32_t tool, fl_arr_f32 points, fl_arr_u8 mask, fl_arr_u64 work, fl_arr_u64 a5);
int32_t nemi_fdg_mark_drawn(fl_arr_u64 frame, double left, double top, double right, double bottom, bool turned, bool room, fl_arr_f32 a7);
int32_t nemi_fdg_mark_overlaps(fl_arr_u64 frame, int32_t tool, fl_arr_f32 points, bool everywhere, fl_arr_f32 boxes);
bool nemi_fdg_mark_note_good(fl_str s);
bool nemi_fdg_mark_words_good(fl_str s);
bool nemi_fdg_mark_says(fl_str s);
bool nemi_fdg_mark_seen_good(fl_arr_u64 frames, uint64_t frame, fl_arr_f32 camera, fl_arr_u64 ids, fl_arr_f32 places, fl_arr_u32 types);
fl_str nemi_fdg_mark_brief(fl_arr_u64 about, fl_arr_int tools, fl_arr_int counts, fl_arr_f32 points, fl_arr_str notes, fl_str comment, fl_arr_u64 tick, fl_arr_u64 map_, fl_str commit, uint64_t frame, fl_arr_f32 camera, bool flat, bool cut, fl_arr_u64 ids, fl_arr_f32 places, fl_arr_u32 types);
fl_str nemi_fdg_mark_owners(fl_arr_u64 frame, fl_arr_int tools, fl_arr_int counts, fl_arr_f32 points, int32_t covers, fl_arr_u8 rgba, fl_arr_f32 depth, fl_arr_u64 who, fl_arr_u32 draws);
fl_str nemi_fdg_mark_interface(fl_arr_u64 frame, fl_arr_int tools, fl_arr_int counts, fl_arr_f32 points, int64_t draws, bool everywhere, fl_arr_f32 boxes, int32_t alpha, fl_arr_u8 mask);
fl_str nemi_fdg_mark_reactive(fl_arr_u64 frame, fl_arr_int tools, fl_arr_int counts, fl_arr_f32 points, fl_arr_u32 draws, int32_t ready, fl_arr_u8 mask);
bool nemi_fdg_mark_effect_name(fl_str s);
bool nemi_fdg_mark_effects_good(fl_arr_u64 frame, fl_arr_u64 mine, fl_arr_u64 n, bool by_hand, float exposure, int32_t count);
fl_str nemi_fdg_mark_effects(fl_arr_u64 frame, fl_arr_u64 n, fl_arr_bool is, float exposure, fl_arr_str names, fl_arr_u8 did);
fl_str nemi_fdg_mark_label(fl_str s);
fl_arr_str nemi_fdg_mark_parts(fl_arr_str names, fl_arr_f64 ms);
fl_str nemi_fdg_mark_time(uint64_t frame, fl_str device, fl_arr_str names, fl_arr_f64 ms, fl_arr_u32 n, double whole, fl_arr_str passes, fl_arr_f64 pass_ms);
bool nemi_fdg_mark_sheet_size(fl_arr_u64 frame, int64_t bytes, fl_arr_int tools, fl_arr_int counts, fl_arr_f32 points, int32_t most, fl_arr_int a6);
bool nemi_fdg_mark_sheet(fl_arr_u64 frame, fl_arr_u8 rgba, fl_arr_int tools, fl_arr_int counts, fl_arr_f32 points, int32_t wide, int32_t high, fl_arr_u8 a7);
int32_t nemi_fdg_mark_small(int32_t w, int32_t h, int64_t bytes, int32_t most, fl_arr_int a4);
void nemi_fdg_mark_shrink(fl_arr_u8 rgba, int32_t w, int32_t h, int32_t n, fl_arr_u8 a4);
int32_t nemi_fdg_mark_room(fl_arr_u64 frames, fl_arr_u64 bytes, fl_arr_f64 times, int32_t w, int32_t h, uint64_t size, uint64_t frame, double time, double seconds, uint64_t pictures, uint64_t room);
bool nemi_fdg_mark_name_good(fl_str s);
bool nemi_fdg_mark_values_good(int32_t kind, fl_arr_f64 v);
fl_str nemi_fdg_mark_decimal(double v, bool whole);
fl_str nemi_fdg_mark_set(int32_t n, fl_str part, fl_str field, int32_t kind, fl_arr_f64 v);
fl_str nemi_fdg_mark_make(int32_t n, fl_str kind, int64_t owner, fl_arr_f64 at);
fl_str nemi_fdg_mark_payload(fl_arr_str ops);
bool nemi_fdg_mark_may_keep(int32_t domain, fl_str language);
bool nemi_fdg_mark_may_add(int32_t n, fl_str id, fl_str target, fl_str words, bool known, MarkupChange e);
bool nemi_fdg_mark_may(MarkupChange e, int32_t ask, int32_t x, int64_t y);
bool nemi_fdg_mark_may_compare(MarkupChange e, fl_arr_int lengths);
fl_str nemi_fdg_mark_state_name(int32_t which, int32_t i);
fl_str nemi_fdg_mark_change_line(MarkupChange e, fl_str target, fl_str build);
int32_t nemi_fdg_mark_pause(fl_arr_u64 s, int32_t step, uint64_t run, bool yes, bool still, fl_arr_u64 frame);
fl_str nemi_fdg_mark_value(int32_t kind, fl_arr_long v);
fl_str nemi_fdg_mark_cause_name(bool state, int32_t i);
fl_str nemi_fdg_mark_causes(fl_arr_long facts, fl_str part, fl_str field, fl_arr_long nodes, fl_arr_str systems, fl_arr_str terms);
bool nemi_fdg_mark_path_good(fl_str p);
fl_str nemi_fdg_mark_trace(uint64_t id, bool projected, fl_arr_u64 events, int64_t left_out, fl_arr_long commands, fl_arr_u64 units, fl_arr_int edits, fl_arr_str edit_names, int64_t before, fl_arr_str terms);
fl_str nemi_fdg_mark_manifest(fl_arr_str words, fl_arr_u64 n, fl_str about, fl_str why);
fl_arr_str nemi_fdg_mark_trail(fl_arr_long nodes, fl_arr_str systems, int32_t at);
fl_arr_PaintPiece nemi_fdg_mark_paint(int32_t tool, fl_arr_f32 points, float x, float y, float wide, float high, float letter, int32_t number);
fl_arr_PaintPiece nemi_fdg_mark_paint_opener(float x, float y, float wide, float high);
fl_arr_PaintPiece nemi_fdg_mark_paint_icon(int32_t which, bool on, bool under, float x0, float y0, float x1, float y1, float side);
fl_arr_PaintPiece nemi_fdg_mark_paint_fold(float x, float y, float size, bool open, int64_t colour);
void nemi_fdg_mark_shown(fl_arr_f32 view, fl_arr_f64 fit, fl_arr_f64 a2);
void nemi_fdg_mark_nearer(fl_arr_f32 view, fl_arr_f64 fit, float times, double x, double y);
void nemi_fdg_mark_pull(fl_arr_f32 view, fl_arr_f64 fit, double dx, double dy);
MarkupLayout nemi_fdg_mark_layout(MarkupRoom room);
void nemi_fdg_mark_opener(float wide, float high, float top, float right, float bottom, fl_arr_f64 a5);
fl_arr_str nemi_fdg_mark_evidence(fl_arr_int known);
fl_arr_str nemi_fdg_mark_bridge_edit(fl_str state);
fl_str nemi_fdg_mark_guide(bool things);
static inline S_markup_changes_MarkupChange fl_in_MarkupChange(MarkupChange v) { S_markup_changes_MarkupChange r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(MarkupChange) == sizeof(S_markup_changes_MarkupChange));
static inline MarkupLayout fl_out_MarkupLayout(S_markup_window_MarkupLayout v) { MarkupLayout r; memcpy(&r, &v, sizeof r); return r; }
static inline S_markup_window_MarkupRoom *fl_inp_MarkupRoom(MarkupRoom v) { S_markup_window_MarkupRoom *r = tn_alloc(sizeof *r); memcpy(r, &v, sizeof *r); return r; }
FL_STATIC_ASSERT(sizeof(MarkupRoom) == sizeof(S_markup_window_MarkupRoom));
static void fl_tramp_d4d1abca(void *self, int32_t b0, float b1, float b2) {
	((void (*)(void *, int32_t, float, float))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (float)(b1), (float)(b2));
}
__attribute__((visibility("default"))) bool nemi_fdg_mark_point(fl_arr_f64 fl_a0, double fl_a1, double fl_a2, fl_arr_f32 fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_point(&s0, (double)(fl_a1), (double)(fl_a2), &s3);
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
		double q1 = (double)(fl_a1);
		double q2 = (double)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(double));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		uint8_t x = f_mark_point(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_bounds(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		uint8_t x = f_mark_bounds(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_reach(fl_arr_u64 fl_a0, int32_t fl_a1, fl_arr_f32 fl_a2, fl_arr_f32 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		uint8_t x = f_mark_reach(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_owned_good(fl_arr_u64 fl_a0, fl_arr_u64 fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, fl_arr_u64 fl_a5, int32_t fl_a6, int32_t fl_a7) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a5.ptr, fl_a5.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s5 = { (tn_len)fl_a5.len, (tn_len)fl_a5.len, (void *)fl_a5.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_owned_good(&s0, &s1, (int32_t)(fl_a2), (int32_t)(fl_a3), (int32_t)(fl_a4), &s5, (int32_t)(fl_a6), (int32_t)(fl_a7));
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
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q6 = (int32_t)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint64_t));
		uint8_t x = f_mark_owned_good(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) fl_arr_u64 nemi_fdg_mark_region(fl_arr_u64 fl_a0, int32_t fl_a1, fl_arr_f32 fl_a2, fl_arr_u8 fl_a3, fl_arr_f32 fl_a4, fl_arr_u64 fl_a5, fl_arr_u64 fl_a6, fl_fn_int_f32_f32__void fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		void * q7 = tn_lib_closure((void *)fl_tramp_d4d1abca, (void *)(fl_a7).fn, (fl_a7).ctx);
		int room = tn_lib_room(6);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint64_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint64_t));
		tn_arr * x = f_mark_region(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		fl_arr_u64 r = (fl_arr_u64){ (uint64_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_u64 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_mark_owned(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, int32_t fl_a2, fl_arr_u8 fl_a3, fl_arr_f32 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		f_mark_owned(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_mark_mask_size(int64_t fl_a0, int64_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_mask_size((int64_t)(fl_a0), (int64_t)(fl_a1));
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
		int64_t q0 = (int64_t)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		uint8_t x = f_mark_mask_size(q0, q1);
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
__attribute__((visibility("default"))) void nemi_fdg_mark_channel(fl_arr_u8 fl_a0, int32_t fl_a1, fl_arr_u8 fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_mark_channel(&s0, (int32_t)(fl_a1), &s2);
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
		int32_t q1 = (int32_t)(fl_a1);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		f_mark_channel(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_mark_mask_region(int64_t fl_a0, int64_t fl_a1, fl_arr_u8 fl_a2, int64_t fl_a3, int64_t fl_a4, int64_t fl_a5, int64_t fl_a6, fl_arr_u64 fl_a7, fl_arr_u64 fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		int64_t q5 = (int64_t)(fl_a5);
		int64_t q6 = (int64_t)(fl_a6);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint64_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint64_t));
		uint8_t x = f_mark_mask_region(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_mask(fl_arr_u64 fl_a0, int32_t fl_a1, fl_arr_f32 fl_a2, fl_arr_u8 fl_a3, fl_arr_u64 fl_a4, fl_arr_u64 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint64_t));
		uint8_t x = f_mark_mask(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_mark_drawn(fl_arr_u64 fl_a0, double fl_a1, double fl_a2, double fl_a3, double fl_a4, bool fl_a5, bool fl_a6, fl_arr_f32 fl_a7) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a7.ptr, fl_a7.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s7 = { (tn_len)fl_a7.len, (tn_len)fl_a7.len, (void *)fl_a7.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_mark_drawn(&s0, (double)(fl_a1), (double)(fl_a2), (double)(fl_a3), (double)(fl_a4), (uint8_t)((fl_a5) != 0), (uint8_t)((fl_a6) != 0), &s7);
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
		double q1 = (double)(fl_a1);
		double q2 = (double)(fl_a2);
		double q3 = (double)(fl_a3);
		double q4 = (double)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(float));
		int32_t x = f_mark_drawn(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_mark_overlaps(fl_arr_u64 fl_a0, int32_t fl_a1, fl_arr_f32 fl_a2, bool fl_a3, fl_arr_f32 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		int32_t x = f_mark_overlaps(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_note_good(fl_str fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_brief(fl_a0.ptr, fl_a0.len))) {
		tn_lib_text s0;
		tn_lib_fill(&s0, fl_a0.ptr, fl_a0.len);
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_note_good((tn_str *)&s0);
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
		uint8_t x = f_mark_note_good(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_words_good(fl_str fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_brief(fl_a0.ptr, fl_a0.len))) {
		tn_lib_text s0;
		tn_lib_fill(&s0, fl_a0.ptr, fl_a0.len);
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_words_good((tn_str *)&s0);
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
		uint8_t x = f_mark_words_good(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_says(fl_str fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_brief(fl_a0.ptr, fl_a0.len))) {
		tn_lib_text s0;
		tn_lib_fill(&s0, fl_a0.ptr, fl_a0.len);
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_says((tn_str *)&s0);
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
		uint8_t x = f_mark_says(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_seen_good(fl_arr_u64 fl_a0, uint64_t fl_a1, fl_arr_f32 fl_a2, fl_arr_u64 fl_a3, fl_arr_f32 fl_a4, fl_arr_u32 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q1 = (uint64_t)(fl_a1);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint32_t));
		uint8_t x = f_mark_seen_good(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_brief(fl_arr_u64 fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2, fl_arr_f32 fl_a3, fl_arr_str fl_a4, fl_str fl_a5, fl_arr_u64 fl_a6, fl_arr_u64 fl_a7, fl_str fl_a8, uint64_t fl_a9, fl_arr_f32 fl_a10, bool fl_a11, bool fl_a12, fl_arr_u64 fl_a13, fl_arr_f32 fl_a14, fl_arr_u32 fl_a15) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q4 = tn_lib_strs((fl_a4).ptr, (fl_a4).len);
		tn_str * q5 = tn_lib_str((fl_a5).ptr, (fl_a5).len);
		tn_str * q8 = tn_lib_str((fl_a8).ptr, (fl_a8).len);
		uint64_t q9 = (uint64_t)(fl_a9);
		uint8_t q11 = (uint8_t)((fl_a11) != 0);
		uint8_t q12 = (uint8_t)((fl_a12) != 0);
		int room = tn_lib_room(10);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint64_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint64_t));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(float));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(uint64_t));
		tn_arr * q14 = tn_lib_view_in(&room, (fl_a14).ptr, (fl_a14).len, sizeof(float));
		tn_arr * q15 = tn_lib_view_in(&room, (fl_a15).ptr, (fl_a15).len, sizeof(uint32_t));
		tn_str * x = f_mark_brief(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_owners(fl_arr_u64 fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2, fl_arr_f32 fl_a3, int32_t fl_a4, fl_arr_u8 fl_a5, fl_arr_f32 fl_a6, fl_arr_u64 fl_a7, fl_arr_u32 fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(8);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint64_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint32_t));
		tn_str * x = f_mark_owners(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_interface(fl_arr_u64 fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2, fl_arr_f32 fl_a3, int64_t fl_a4, bool fl_a5, fl_arr_f32 fl_a6, int32_t fl_a7, fl_arr_u8 fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q4 = (int64_t)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		int32_t q7 = (int32_t)(fl_a7);
		int room = tn_lib_room(6);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint8_t));
		tn_str * x = f_mark_interface(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_reactive(fl_arr_u64 fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2, fl_arr_f32 fl_a3, fl_arr_u32 fl_a4, int32_t fl_a5, fl_arr_u8 fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(6);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(uint8_t));
		tn_str * x = f_mark_reactive(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_effect_name(fl_str fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_brief(fl_a0.ptr, fl_a0.len))) {
		tn_lib_text s0;
		tn_lib_fill(&s0, fl_a0.ptr, fl_a0.len);
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_effect_name((tn_str *)&s0);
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
		uint8_t x = f_mark_effect_name(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_effects_good(fl_arr_u64 fl_a0, fl_arr_u64 fl_a1, fl_arr_u64 fl_a2, bool fl_a3, float fl_a4, int32_t fl_a5) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_effects_good(&s0, &s1, &s2, (uint8_t)((fl_a3) != 0), (float)(fl_a4), (int32_t)(fl_a5));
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
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		float q4 = (float)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint64_t));
		uint8_t x = f_mark_effects_good(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_effects(fl_arr_u64 fl_a0, fl_arr_u64 fl_a1, fl_arr_bool fl_a2, float fl_a3, fl_arr_str fl_a4, fl_arr_u8 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q3 = (float)(fl_a3);
		tn_arr * q4 = tn_lib_strs((fl_a4).ptr, (fl_a4).len);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(bool));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_str * x = f_mark_effects(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_label(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * x = f_mark_label(q0);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_mark_parts(fl_arr_str fl_a0, fl_arr_f64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(double));
		tn_arr * x = f_mark_parts(q0, q1);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_time(uint64_t fl_a0, fl_str fl_a1, fl_arr_str fl_a2, fl_arr_f64 fl_a3, fl_arr_u32 fl_a4, double fl_a5, fl_arr_str fl_a6, fl_arr_f64 fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q0 = (uint64_t)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		double q5 = (double)(fl_a5);
		tn_arr * q6 = tn_lib_strs((fl_a6).ptr, (fl_a6).len);
		int room = tn_lib_room(3);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(double));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(double));
		tn_str * x = f_mark_time(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_sheet_size(fl_arr_u64 fl_a0, int64_t fl_a1, fl_arr_int fl_a2, fl_arr_int fl_a3, fl_arr_f32 fl_a4, int32_t fl_a5, fl_arr_int fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		uint8_t x = f_mark_sheet_size(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_sheet(fl_arr_u64 fl_a0, fl_arr_u8 fl_a1, fl_arr_int fl_a2, fl_arr_int fl_a3, fl_arr_f32 fl_a4, int32_t fl_a5, int32_t fl_a6, fl_arr_u8 fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		int room = tn_lib_room(6);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint8_t));
		uint8_t x = f_mark_sheet(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_mark_small(int32_t fl_a0, int32_t fl_a1, int64_t fl_a2, int32_t fl_a3, fl_arr_int fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a4.ptr, fl_a4.len))) {
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_mark_small((int32_t)(fl_a0), (int32_t)(fl_a1), (int64_t)(fl_a2), (int32_t)(fl_a3), &s4);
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
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		int32_t x = f_mark_small(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) void nemi_fdg_mark_shrink(fl_arr_u8 fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3, fl_arr_u8 fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a4.ptr, fl_a4.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_mark_shrink(&s0, (int32_t)(fl_a1), (int32_t)(fl_a2), (int32_t)(fl_a3), &s4);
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
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		f_mark_shrink(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_mark_room(fl_arr_u64 fl_a0, fl_arr_u64 fl_a1, fl_arr_f64 fl_a2, int32_t fl_a3, int32_t fl_a4, uint64_t fl_a5, uint64_t fl_a6, double fl_a7, double fl_a8, uint64_t fl_a9, uint64_t fl_a10) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_mark_room(&s0, &s1, &s2, (int32_t)(fl_a3), (int32_t)(fl_a4), (uint64_t)(fl_a5), (uint64_t)(fl_a6), (double)(fl_a7), (double)(fl_a8), (uint64_t)(fl_a9), (uint64_t)(fl_a10));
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
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		uint64_t q5 = (uint64_t)(fl_a5);
		uint64_t q6 = (uint64_t)(fl_a6);
		double q7 = (double)(fl_a7);
		double q8 = (double)(fl_a8);
		uint64_t q9 = (uint64_t)(fl_a9);
		uint64_t q10 = (uint64_t)(fl_a10);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		int32_t x = f_mark_room(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_name_good(fl_str fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_brief(fl_a0.ptr, fl_a0.len))) {
		tn_lib_text s0;
		tn_lib_fill(&s0, fl_a0.ptr, fl_a0.len);
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_name_good((tn_str *)&s0);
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
		uint8_t x = f_mark_name_good(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_values_good(int32_t fl_a0, fl_arr_f64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(double));
		uint8_t x = f_mark_values_good(q0, q1);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_decimal(double fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		tn_str * x = f_mark_decimal(q0, q1);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_set(int32_t fl_a0, fl_str fl_a1, fl_str fl_a2, int32_t fl_a3, fl_arr_f64 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		int32_t q3 = (int32_t)(fl_a3);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(double));
		tn_str * x = f_mark_set(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_make(int32_t fl_a0, fl_str fl_a1, int64_t fl_a2, fl_arr_f64 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(double));
		tn_str * x = f_mark_make(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_payload(fl_arr_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_str * x = f_mark_payload(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_may_keep(int32_t fl_a0, fl_str fl_a1) {
	if (TN_LIKELY(tn_lib_brief(fl_a1.ptr, fl_a1.len))) {
		tn_lib_text s1;
		tn_lib_fill(&s1, fl_a1.ptr, fl_a1.len);
		tn_lib_ok(); // a short call
		uint8_t x = f_mark_may_keep((int32_t)(fl_a0), (tn_str *)&s1);
		return ((x) != 0);
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint8_t x = f_mark_may_keep(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_may_add(int32_t fl_a0, fl_str fl_a1, fl_str fl_a2, fl_str fl_a3, bool fl_a4, MarkupChange fl_a5) {
	if (TN_LIKELY(tn_lib_brief(fl_a1.ptr, fl_a1.len) && tn_lib_brief(fl_a2.ptr, fl_a2.len) && tn_lib_brief(fl_a3.ptr, fl_a3.len))) {
		tn_lib_text s1;
		tn_lib_fill(&s1, fl_a1.ptr, fl_a1.len);
		tn_lib_text s2;
		tn_lib_fill(&s2, fl_a2.ptr, fl_a2.len);
		tn_lib_text s3;
		tn_lib_fill(&s3, fl_a3.ptr, fl_a3.len);
		tn_lib_ok(); // a short call
		uint8_t x = f_mark_may_add((int32_t)(fl_a0), (tn_str *)&s1, (tn_str *)&s2, (tn_str *)&s3, (uint8_t)((fl_a4) != 0), fl_in_MarkupChange(fl_a5));
		return ((x) != 0);
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		S_markup_changes_MarkupChange q5 = fl_in_MarkupChange(fl_a5);
		uint8_t x = f_mark_may_add(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_may(MarkupChange fl_a0, int32_t fl_a1, int32_t fl_a2, int64_t fl_a3) {
	if (TN_LIKELY(tn_lib_ready)) {
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_mark_may(fl_in_MarkupChange(fl_a0), (int32_t)(fl_a1), (int32_t)(fl_a2), (int64_t)(fl_a3));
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
		S_markup_changes_MarkupChange q0 = fl_in_MarkupChange(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		uint8_t x = f_mark_may(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_may_compare(MarkupChange fl_a0, fl_arr_int fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_markup_changes_MarkupChange q0 = fl_in_MarkupChange(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		uint8_t x = f_mark_may_compare(q0, q1);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_state_name(int32_t fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		tn_str * x = f_mark_state_name(q0, q1);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_change_line(MarkupChange fl_a0, fl_str fl_a1, fl_str fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_markup_changes_MarkupChange q0 = fl_in_MarkupChange(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_str * x = f_mark_change_line(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_mark_pause(fl_arr_u64 fl_a0, int32_t fl_a1, uint64_t fl_a2, bool fl_a3, bool fl_a4, fl_arr_u64 fl_a5) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a5.ptr, fl_a5.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s5 = { (tn_len)fl_a5.len, (tn_len)fl_a5.len, (void *)fl_a5.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_mark_pause(&s0, (int32_t)(fl_a1), (uint64_t)(fl_a2), (uint8_t)((fl_a3) != 0), (uint8_t)((fl_a4) != 0), &s5);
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
		int32_t q1 = (int32_t)(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint64_t));
		int32_t x = f_mark_pause(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_value(int32_t fl_a0, fl_arr_long fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_str * x = f_mark_value(q0, q1);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_cause_name(bool fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		int32_t q1 = (int32_t)(fl_a1);
		tn_str * x = f_mark_cause_name(q0, q1);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_causes(fl_arr_long fl_a0, fl_str fl_a1, fl_str fl_a2, fl_arr_long fl_a3, fl_arr_str fl_a4, fl_arr_str fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_arr * q4 = tn_lib_strs((fl_a4).ptr, (fl_a4).len);
		tn_arr * q5 = tn_lib_strs((fl_a5).ptr, (fl_a5).len);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		tn_str * x = f_mark_causes(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_mark_path_good(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_mark_path_good(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_trace(uint64_t fl_a0, bool fl_a1, fl_arr_u64 fl_a2, int64_t fl_a3, fl_arr_long fl_a4, fl_arr_u64 fl_a5, fl_arr_int fl_a6, fl_arr_str fl_a7, int64_t fl_a8, fl_arr_str fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q0 = (uint64_t)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int64_t q3 = (int64_t)(fl_a3);
		tn_arr * q7 = tn_lib_strs((fl_a7).ptr, (fl_a7).len);
		int64_t q8 = (int64_t)(fl_a8);
		tn_arr * q9 = tn_lib_strs((fl_a9).ptr, (fl_a9).len);
		int room = tn_lib_room(4);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint64_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_str * x = f_mark_trace(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_manifest(fl_arr_str fl_a0, fl_arr_u64 fl_a1, fl_str fl_a2, fl_str fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint64_t));
		tn_str * x = f_mark_manifest(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_mark_trail(fl_arr_long fl_a0, fl_arr_str fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		int32_t q2 = (int32_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * x = f_mark_trail(q0, q1, q2);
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
__attribute__((visibility("default"))) fl_arr_PaintPiece nemi_fdg_mark_paint(int32_t fl_a0, fl_arr_f32 fl_a1, float fl_a2, float fl_a3, float fl_a4, float fl_a5, float fl_a6, int32_t fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * x = f_mark_paint(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		fl_arr_PaintPiece r = (fl_arr_PaintPiece){ (PaintPiece *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_PaintPiece r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_PaintPiece nemi_fdg_mark_paint_opener(float fl_a0, float fl_a1, float fl_a2, float fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		tn_arr * x = f_mark_paint_opener(q0, q1, q2, q3);
		tn_lib_ok();
		fl_arr_PaintPiece r = (fl_arr_PaintPiece){ (PaintPiece *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_PaintPiece r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_PaintPiece nemi_fdg_mark_paint_icon(int32_t fl_a0, bool fl_a1, bool fl_a2, float fl_a3, float fl_a4, float fl_a5, float fl_a6, float fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		float q7 = (float)(fl_a7);
		tn_arr * x = f_mark_paint_icon(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		fl_arr_PaintPiece r = (fl_arr_PaintPiece){ (PaintPiece *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_PaintPiece r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_PaintPiece nemi_fdg_mark_paint_fold(float fl_a0, float fl_a1, float fl_a2, bool fl_a3, int64_t fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int64_t q4 = (int64_t)(fl_a4);
		tn_arr * x = f_mark_paint_fold(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_PaintPiece r = (fl_arr_PaintPiece){ (PaintPiece *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_PaintPiece r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_mark_shown(fl_arr_f32 fl_a0, fl_arr_f64 fl_a1, fl_arr_f64 fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_mark_shown(&s0, &s1, &s2);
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
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		f_mark_shown(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_mark_nearer(fl_arr_f32 fl_a0, fl_arr_f64 fl_a1, float fl_a2, double fl_a3, double fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q2 = (float)(fl_a2);
		double q3 = (double)(fl_a3);
		double q4 = (double)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		f_mark_nearer(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_mark_pull(fl_arr_f32 fl_a0, fl_arr_f64 fl_a1, double fl_a2, double fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_mark_pull(&s0, &s1, (double)(fl_a2), (double)(fl_a3));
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
		double q2 = (double)(fl_a2);
		double q3 = (double)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		f_mark_pull(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) MarkupLayout nemi_fdg_mark_layout(MarkupRoom fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_markup_window_MarkupRoom * q0 = fl_inp_MarkupRoom(fl_a0);
		S_markup_window_MarkupLayout * x = f_mark_layout(q0);
		tn_lib_ok();
		MarkupLayout r = fl_out_MarkupLayout(*(x));
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	MarkupLayout r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_mark_opener(float fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4, fl_arr_f64 fl_a5) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a5.ptr, fl_a5.len))) {
		tn_arr s5 = { (tn_len)fl_a5.len, (tn_len)fl_a5.len, (void *)fl_a5.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_mark_opener((float)(fl_a0), (float)(fl_a1), (float)(fl_a2), (float)(fl_a3), (float)(fl_a4), &s5);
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
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(double));
		f_mark_opener(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_mark_evidence(fl_arr_int fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * x = f_mark_evidence(q0);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_mark_bridge_edit(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * x = f_mark_bridge_edit(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_guide(bool fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		tn_str * x = f_mark_guide(q0);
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
