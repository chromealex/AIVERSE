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
typedef struct S_game_data__Reader S_game_data__Reader;
typedef struct S_real_Float S_real_Float;
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_game_rows_At S_game_rows_At;
typedef struct S_game_rows_Object S_game_rows_Object;
typedef struct S_city_CityTold S_city_CityTold;
typedef struct S_input_flow_InputAmount S_input_flow_InputAmount;
typedef struct S_input_flow_InputModifier S_input_flow_InputModifier;
typedef struct S_input_flow_InputTrigger S_input_flow_InputTrigger;
typedef struct S_input_flow_InputAction S_input_flow_InputAction;
typedef struct S_input_flow_InputBinding S_input_flow_InputBinding;
typedef struct S_input_flow_InputContext S_input_flow_InputContext;
typedef struct S_input_flow_InputControl S_input_flow_InputControl;
typedef struct S_input_flow_InputRun S_input_flow_InputRun;
typedef struct S_input_flow_InputState S_input_flow_InputState;
typedef struct S_input_flow_InputEvent S_input_flow_InputEvent;
typedef struct S_input_flow__Frame S_input_flow__Frame;
typedef struct S_input_flow__Fired S_input_flow__Fired;
typedef struct S_input_flow__Sum S_input_flow__Sum;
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
typedef struct S_ui_layer__Swipe S_ui_layer__Swipe;
typedef struct S_ui_layer_Layer S_ui_layer_Layer;
typedef struct S_ui_layer_Happened S_ui_layer_Happened;
typedef struct S_ui_keyboard__Layout S_ui_keyboard__Layout;
typedef struct S_ui_keyboard_Keyboard S_ui_keyboard_Keyboard;
typedef struct S_ui_keyboard_KeyboardState S_ui_keyboard_KeyboardState;
typedef struct S_ui_keyboard_KeyboardKey S_ui_keyboard_KeyboardKey;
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
struct S_input_flow_InputAmount { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputAmount) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputAmount, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputAmount, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputAmount, f2) == 8, "layout");
_Static_assert(sizeof(struct S_input_flow_InputAmount) == 12, "layout");
#endif
struct S_input_flow_InputModifier { float f0; float f1; float f2; float f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputModifier) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputModifier, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputModifier, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputModifier, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputModifier, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputModifier, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputModifier, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputModifier, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputModifier, f7) == 28, "layout");
_Static_assert(sizeof(struct S_input_flow_InputModifier) == 32, "layout");
#endif
struct S_input_flow_InputTrigger { int32_t f0; float f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputTrigger) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputTrigger, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputTrigger, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputTrigger, f2) == 8, "layout");
_Static_assert(sizeof(struct S_input_flow_InputTrigger) == 12, "layout");
#endif
struct S_input_flow_InputAction { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputAction) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputAction, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputAction, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputAction, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputAction, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputAction, f4) == 16, "layout");
_Static_assert(sizeof(struct S_input_flow_InputAction) == 20, "layout");
#endif
struct S_input_flow_InputBinding { uint64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputBinding) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputBinding, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputBinding, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputBinding, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputBinding, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputBinding, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputBinding, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputBinding, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputBinding, f7) == 32, "layout");
_Static_assert(sizeof(struct S_input_flow_InputBinding) == 40, "layout");
#endif
struct S_input_flow_InputContext { int32_t f0; int32_t f1; int32_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputContext) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputContext, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputContext, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputContext, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputContext, f3) == 12, "layout");
_Static_assert(sizeof(struct S_input_flow_InputContext) == 16, "layout");
#endif
struct S_input_flow_InputControl { float f0; uint8_t f1; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputControl) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputControl, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputControl, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputControl, f2) == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputControl, f3) == 6, "layout");
_Static_assert(sizeof(struct S_input_flow_InputControl) == 8, "layout");
#endif
struct S_input_flow_InputRun { float f0; float f1; float f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; uint8_t f8; uint8_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputRun) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f4) == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f5) == 14, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f6) == 15, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f7) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f8) == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputRun, f9) == 18, "layout");
_Static_assert(sizeof(struct S_input_flow_InputRun) == 20, "layout");
#endif
struct S_input_flow_InputState { float f0; float f1; float f2; uint8_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputState) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputState, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputState, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputState, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputState, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputState, f4) == 13, "layout");
_Static_assert(sizeof(struct S_input_flow_InputState) == 16, "layout");
#endif
struct S_input_flow_InputEvent { float f0; float f1; float f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow_InputEvent) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputEvent, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputEvent, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputEvent, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputEvent, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow_InputEvent, f4) == 16, "layout");
_Static_assert(sizeof(struct S_input_flow_InputEvent) == 20, "layout");
#endif
struct S_input_flow__Fired { S_input_flow_InputRun f0; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow__Fired) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Fired, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Fired, f1) == 20, "layout");
_Static_assert(sizeof(struct S_input_flow__Fired) == 24, "layout");
#endif
struct S_input_flow__Sum { S_input_flow_InputAmount f0; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow__Sum) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Sum, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Sum, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Sum, f2) == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Sum, f3) == 14, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Sum, f4) == 15, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Sum, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Sum, f6) == 17, "layout");
_Static_assert(sizeof(struct S_input_flow__Sum) == 20, "layout");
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
struct S_ui_layer_Happened { int64_t f2; int32_t f0; int32_t f1; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_layer_Happened) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Happened, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Happened, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Happened, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Happened, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Happened, f4) == 20, "layout");
_Static_assert(sizeof(struct S_ui_layer_Happened) == 24, "layout");
#endif
struct S_ui_keyboard_KeyboardState { double f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_keyboard_KeyboardState) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardState, f4) == 20, "layout");
_Static_assert(sizeof(struct S_ui_keyboard_KeyboardState) == 24, "layout");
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
struct S_game_data__Reader { tn_arr * f0; int32_t f1; int32_t f2; tn_str * f3; tn_arr * f4; int32_t f5; tn_arr * f6; int32_t f7; };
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
struct S_input_flow__Frame { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_input_flow__Frame) + 7) / 8 == 15, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_input_flow__Frame, f14) == 112, "layout");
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
#endif
struct S_ui_layer__Swipe { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; float f9; float f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_layer__Swipe) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer__Swipe, f10) == 76, "layout");
struct S_ui_layer_Layer { void * f0; S_ui_layer__Swipe * f1; tn_arr * f2; int64_t f3; double f7; double f8; int64_t f10; S_ui_keyboard_Keyboard * f11; S_ui_keyboard_KeyboardState f12; int64_t f13; float f5; float f6; float f18; uint8_t f4; uint8_t f9; uint8_t f14; uint8_t f15; uint8_t f16; uint8_t f17; };
_Static_assert((sizeof(struct S_ui_layer_Layer) + 7) / 8 == 15, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f11) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f12) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f13) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f5) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f6) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f18) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f4) == 108, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f9) == 109, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f14) == 110, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f15) == 111, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f16) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_layer_Layer, f17) == 113, "layout");
#else
struct S_ui_layer_Layer { int64_t f3; double f7; double f8; int64_t f10; S_ui_keyboard_KeyboardState f12; int64_t f13; void * f0; S_ui_layer__Swipe * f1; tn_arr * f2; float f5; float f6; S_ui_keyboard_Keyboard * f11; float f18; uint8_t f4; uint8_t f9; uint8_t f14; uint8_t f15; uint8_t f16; uint8_t f17; };
#endif
struct S_ui_keyboard__Layout { tn_str * f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_keyboard__Layout) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard__Layout, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard__Layout, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard__Layout, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard__Layout, f3) == 24, "layout");
#endif
struct S_ui_keyboard_Keyboard { tn_arr * f0; tn_arr * f1; tn_str * f2; S_game_rows_Doc * f3; S_game_rows_Object * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ui_keyboard_Keyboard) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_Keyboard, f4) == 32, "layout");
struct S_ui_keyboard_KeyboardKey { tn_str * f1; tn_str * f2; tn_str * f3; int32_t f0; };
_Static_assert((sizeof(struct S_ui_keyboard_KeyboardKey) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardKey, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardKey, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardKey, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ui_keyboard_KeyboardKey, f0) == 24, "layout");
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
struct S_ui_keyboard_KeyboardKey { int32_t f0; tn_str * f1; tn_str * f2; tn_str * f3; };
struct S_0globals { S_city_CityTold f52; S_replica_layout_ReplicaValue f88; S_replica_server_ReplicaThing f89; S_replica_host_ReplicaMore f90; S_replica_server_ReplicaTrack f91; S_replica_host_ReplicaPeerCounts f92; S_replica_server_ReplicaPick f94; S_replica_server_ReplicaEvent f96; S_replica_layout_ReplicaValue f97; S_sound_mixer_MixField f102; double f156; double f157; double f158; double f159; double f160; double f171; int64_t f175; S_trees_Spot f188; S_real_Float f201; int64_t f253; tn_u128 f255 TN_WIDE_MEMBER; tn_u128 f256 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_map * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f53; tn_arr * f54; tn_arr * f55; tn_arr * f56; tn_arr * f57; tn_arr * f58; tn_arr * f59; tn_arr * f60; tn_arr * f61; tn_arr * f62; tn_arr * f63; tn_arr * f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; tn_arr * f68; tn_arr * f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; S_replica_server_ReplicaSpot f93; S_replica_server_ReplicaRank f95; tn_arr * f98; tn_arr * f99; tn_arr * f100; S_sound_space_SoundGrid f101; tn_arr * f103; tn_arr * f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_arr * f113; tn_arr * f114; tn_arr * f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_arr * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; tn_arr * f136; tn_arr * f137; tn_arr * f138; tn_arr * f139; int32_t f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; int32_t f153; int32_t f154; int32_t f155; int32_t f161; tn_str * f162; int32_t f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_str * f170; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; int32_t f185; int32_t f186; tn_arr * f187; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f202; tn_arr * f203; tn_arr * f204; tn_arr * f205; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_map * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; tn_arr * f214; tn_arr * f215; tn_arr * f216; tn_arr * f217; tn_arr * f218; tn_arr * f219; tn_arr * f220; tn_arr * f221; tn_arr * f222; tn_arr * f223; tn_arr * f224; tn_arr * f225; tn_arr * f226; tn_arr * f227; tn_arr * f228; tn_arr * f229; tn_arr * f230; tn_arr * f231; tn_arr * f232; tn_arr * f233; tn_arr * f234; tn_arr * f235; tn_arr * f236; tn_arr * f237; tn_arr * f238; tn_arr * f239; tn_arr * f240; tn_map * f241; tn_arr * f242; tn_arr * f243; tn_arr * f244; tn_arr * f245; tn_arr * f246; tn_arr * f247; tn_arr * f248; tn_arr * f249; tn_arr * f250; tn_arr * f251; tn_arr * f252; int32_t f254; tn_arr * f257; tn_arr * f258; tn_arr * f259; tn_arr * f260; tn_arr * f261; tn_arr * f262; tn_arr * f263; tn_arr * f264; tn_arr * f265; tn_arr * f266; tn_arr * f267; tn_arr * f268; tn_arr * f269; tn_arr * f270; tn_arr * f271; tn_arr * f272; tn_map * f273; tn_map * f274; tn_map * f275; tn_map * f276; tn_arr * f277; tn_arr * f278; float f279; };
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_a6654ce4;
typedef struct { int32_t tag; S_game_rows_Doc * f0; } V_a6654ce4_2;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_96;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define x_expf expf
#define x_hypotf hypotf
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static void * f_reader_of(void * v0);
static void f_tight(void * v0, void * v1);
static void * f_layer_of_view_tree(void * v0);
static tn_arr * f_ui_places(tn_str * v0);
static tn_str * f_ui_text_key(tn_str * v0);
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
static tn_str * f_fault_game_data(tn_arr * v0);
static inline float f_expf_math(float v0);
static inline float f_hypotf_math(float v0, float v1);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_bits_gpu(float v0);
static inline float f_number_gpu(int64_t v0);
static void * f_inside_gpu(tn_arr * v0, int64_t v1);
static void f_copy_gpu(void * v0, void * v1, int64_t v2);
static void * f_inside_floats(tn_arr * v0, int64_t v1);
static tn_arr * f_bytes_at(void * v0, int32_t v1);
static inline int64_t f_yes_gpu(uint8_t v0);
static tn_enum * f_open_game_rows(tn_arr * v0);
static tn_enum * f_read_game_rows(tn_arr * v0);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_game_rows_At f_get_game_rows(S_game_rows_Object * v0, tn_str * v1);
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static S_game_rows_Object * f_below_game_rows(S_game_rows_Object * v0, tn_str * v1);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline S_input_flow_InputRun f__fresh_input_flow(void);
static inline float f__more_input_flow(float v0, float v1);
static inline float f__less_input_flow(float v0, float v1);
static inline float f__length_input_flow(S_input_flow_InputAmount v0);
static inline uint8_t f__moved_input_flow(S_input_flow_InputAmount v0);
static inline S_input_flow_InputAmount f__none_input_flow(void);
static inline float f__part_input_flow(S_input_flow_InputAmount v0, int32_t v1);
static inline S_input_flow_InputAmount f_modify(S_input_flow_InputAmount v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline S_input_flow_InputAmount f__shaped_input_flow(S_input_flow_InputAmount v0, int32_t v1);
static inline uint8_t f__chords_input_flow(S_input_flow__Frame * v0, int32_t v1, int32_t v2);
static inline uint8_t f__open_input_flow(S_input_flow__Frame * v0, int32_t v1, int32_t v2, tn_arr * v3);
static inline uint8_t f__gather_input_flow(S_input_flow__Frame * v0, uint8_t v1, tn_arr * v2);
static inline uint8_t f__gates_input_flow(S_input_flow__Frame * v0, int32_t v1, int32_t v2);
static inline uint8_t f__level_input_flow(S_input_flow__Frame * v0, int32_t v1);
static void f__find_levels(S_input_flow__Frame * v0);
static inline uint8_t f__same_input_flow(tn_arr * v0, tn_arr * v1, int32_t v2);
static void f__settle_input_flow(S_input_flow__Frame * v0);
static inline S_input_flow_InputRun f__reset_input_flow(S_input_flow_InputRun v0);
static inline S_input_flow__Fired f__fires(S_input_flow__Frame * v0, int32_t v1, int32_t v2, S_input_flow_InputRun v3, uint8_t v4, uint8_t v5, uint8_t v6, uint8_t v7, float v8);
static inline uint8_t f__steady_input_flow(S_input_flow__Frame * v0, int32_t v1, int32_t v2);
static tn_arr * f__ordered_input_flow(tn_arr * v0);
static inline int32_t f_frame_input_flow(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, float v10);
static tn_arr * f__bindings(S_input_flow__Frame * v0, uint8_t v1, float v2);
static inline int32_t f__action_input_flow(S_input_flow__Frame * v0, int32_t v1, S_input_flow__Sum v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, float v7);
static void f_set_input_flow(tn_arr * v0, int32_t v1, float v2);
static void f_move_input_flow(tn_arr * v0, int32_t v1, float v2);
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
static tn_arr * f_places_ui_files(tn_str * v0);
static inline uint8_t f__is_blank(int32_t v0);
static tn_str * f_key_of_ui_files(tn_str * v0);
static inline S_input_flow_InputBinding f__binding_ui_layer(uint64_t v0, int32_t v1, int32_t v2, int32_t v3);
static inline S_input_flow_InputAction f__action_ui_layer(int32_t v0);
static S_ui_layer__Swipe * f__swipe(void);
static void f__step_ui_layer(S_ui_layer__Swipe * v0, float v1);
static void f__down_ui_layer(S_ui_layer__Swipe * v0, float v1, float v2);
static void f__follow_ui_layer(S_ui_layer__Swipe * v0, float v1, float v2, int32_t v3, float v4);
static S_ui_layer_Layer * f_layer_ui_layer(void * v0);
static S_ui_keyboard_Keyboard * f__layouts(void * v0);
static inline int64_t f__sum_ui_layer(int64_t v0, tn_str * v1);
static void f__show_keys(S_ui_layer_Layer * v0);
static void f__tap(S_ui_layer_Layer * v0, int32_t v1);
static void f__press_key(S_ui_layer_Layer * v0, int32_t v1);
static inline uint8_t f__is_field(void * v0, int64_t v1, uint8_t v2);
static void f__move_board(S_ui_layer_Layer * v0, int64_t v1);
static inline uint8_t f__can_scroll(void * v0, int64_t v1, uint8_t v2);
static inline int64_t f__box_around(void * v0, int64_t v1, uint8_t v2);
static inline uint8_t f__owns_drag(void * v0, int64_t v1);
static inline uint8_t f__within_ui_layer(void * v0, int64_t v1, int64_t v2);
static inline int32_t f__phase_ui_layer(S_ui_layer_Layer * v0);
static void f__rest_ui_layer(S_ui_layer_Layer * v0);
static void f__stop_ui_layer(S_ui_layer_Layer * v0);
static inline uint8_t f__scroll(S_ui_layer_Layer * v0);
static void f__glide_ui_layer(S_ui_layer_Layer * v0);
static inline uint8_t f__touch_begins(S_ui_layer_Layer * v0, int64_t v1, float v2, float v3, int32_t v4, int32_t v5);
static inline uint8_t f__take_box(S_ui_layer_Layer * v0, uint8_t v1);
static inline uint8_t f__touch_goes_on(S_ui_layer_Layer * v0, int32_t v1, int64_t v2, float v3, float v4, int32_t v5, int32_t v6);
static inline int32_t f_key_of_ui_layer(int32_t v0);
static inline int32_t f__mods(int32_t v0);
static inline uint8_t f_has_field_ui_layer(void * v0);
static inline uint8_t f__hear_ui_layer(S_ui_layer_Layer * v0, S_ui_layer_Happened v1);
static void f__follow_field(S_ui_layer_Layer * v0);
static inline uint8_t f_hear_ui_layer(S_ui_layer_Layer * v0, S_ui_layer_Happened v1);
static void f_frame_ui_layer(S_ui_layer_Layer * v0, int32_t v1, int32_t v2, float v3, int64_t v4);
static inline int64_t f_call_ui_layer(S_ui_layer_Layer * v0, uint8_t v1, int64_t v2, int64_t v3, float v4, float v5, void * v6, int32_t v7);
static inline int64_t f__call_ui_layer(S_ui_layer_Layer * v0, uint8_t v1, int64_t v2, int64_t v3, float v4, float v5, void * v6, int32_t v7);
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
static inline uint8_t f_move_ui_tree(void * v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f_press_ui_tree(void * v0, int32_t v1, int32_t v2);
static inline uint8_t f_release_ui_tree(void * v0, int32_t v1, int32_t v2);
static inline uint8_t f_wheel(void * v0, float v1, float v2, int32_t v3);
static void f_leave_ui_tree(void * v0);
static inline uint8_t f_key_ui_tree(void * v0, int32_t v1, int32_t v2, uint8_t v3);
static inline uint8_t f_letter(void * v0, int64_t v1);
static void f_write_ui_tree(void * v0, tn_str * v1);
static void f_blur_ui_tree(void * v0, int64_t v1);
static inline int64_t f__two_ui_tree(float v0, float v1);
static void f_scroll_ui_tree(void * v0, int64_t v1, float v2, float v3);
static void f_scrolled(void * v0, int64_t v1, tn_arr * v2);
static inline uint8_t f_drags_ui_tree(void * v0, int64_t v1);
static void f_watch_ui_tree(void * v0, int32_t v1, int64_t v2);
static inline int64_t f_watched(void * v0, int32_t v1);
static void f_to_front_ui_tree(void * v0, int64_t v1);
static void f_set_class(void * v0, int64_t v1, tn_str * v2, uint8_t v3);
static void f_resize_ui_tree(void * v0, int32_t v1, int32_t v2, float v3);
static void f_update_ui_tree(void * v0);
static tn_str * f_file_ui_tree(void * v0, tn_str * v1);
static void f_log_ui_tree(void * v0, tn_str * v1);
static inline double f_time_ui_tree(void * v0);
static inline float f_scale_ui_tree(void * v0);
static void f_start_typing(void * v0, float v1, float v2, float v3, float v4);
static void f_stop_typing(void * v0);
static inline uint8_t f_is_typing(void * v0);
static void f_begin_keys(void * v0);
static void f_add_key(void * v0, int32_t v1, tn_str * v2, tn_str * v3);
static void f_end_keys(void * v0);
static void f_show_board(void * v0, uint8_t v1, uint8_t v2);
static S_ui_keyboard_Keyboard * f_open_ui_keyboard(S_game_rows_Doc * v0);
static tn_arr * f__lines_ui_keyboard(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_arr * f__words_ui_keyboard(tn_str * v0);
static inline int32_t f__number_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1);
static inline int32_t f_first_ui_keyboard(S_ui_keyboard_Keyboard * v0);
static inline int32_t f_of_language(S_ui_keyboard_Keyboard * v0, tn_str * v1);
static tn_str * f__after_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1);
static tn_str * f__label_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1);
static inline S_ui_keyboard_KeyboardState f_press_ui_keyboard(S_ui_keyboard_Keyboard * v0, S_ui_keyboard_KeyboardState v1, tn_str * v2, double v3);
static tn_arr * f_keys(S_ui_keyboard_Keyboard * v0, S_ui_keyboard_KeyboardState v1);
static tn_str * f_upper_of(tn_str * v0);
static tn_arr * f_fresh_ui_touch(void);
static inline float f__speed_ui_touch(tn_arr * v0);
static void f__pair_ui_touch(tn_arr * v0, int32_t v1, float v2, float v3);
static void f__keep_ui_touch(tn_arr * v0, double v1);
static inline uint8_t f_begin_ui_touch(tn_arr * v0, double v1);
static void f_move_ui_touch(tn_arr * v0, float v1, float v2, double v3);
static void f__measure_ui_touch(tn_arr * v0, double v1);
static inline uint8_t f_end_ui_touch(tn_arr * v0, double v1);
static void f_step_ui_touch(tn_arr * v0, float v1);
static void f_reader_of_lambda(void * v0, uint8_t v1, int64_t v2);
static inline int64_t f_layer_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, float v4, float v5, void * v6, int32_t v7);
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
struct c_mesh_reduce_931 { tn_str * * p_284; tn_str * *o_284; };
static void w_mesh_reduce_837(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_931 *c = c_;
tn_str * * p_284 = c->p_284; tn_str * *o_284 = c->o_284;
tn_str * v3;
int64_t k_284 = base + *acc;
for (int64_t i_284 = lo; i_284 < hi; i_284++) {
v3 = p_284[i_284];
static const struct { int32_t len; char d[1]; } s_285 = { 0, { 0 } };
o_284[k_284] = v3; k_284 += ((uint8_t)!tn_streq(v3, ((tn_str *)&s_285)));
}
*acc = k_284 - base;
}
struct c_mesh_reduce_932 { tn_str * * p_286; tn_str * *o_286; };
static void w_mesh_reduce_838(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_932 *c = c_;
tn_str * * p_286 = c->p_286; tn_str * *o_286 = c->o_286;
tn_str * v5;
for (int64_t i_286 = lo; i_286 < hi; i_286++) {
v5 = p_286[i_286];
static const struct { int32_t len; char d[2]; } s_287 = { 1, { 46,0 } };
tn_str * t_288 = tn_concat(((tn_str *)&s_287), v5);
o_286[i_286] = t_288;
}
}
struct c_mesh_reduce_933 { tn_str * * p_289; tn_str * *o_289; };
static void w_mesh_reduce_839(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_933 *c = c_;
tn_str * * p_289 = c->p_289; tn_str * *o_289 = c->o_289;
tn_str * v2;
int64_t k_289 = base + *acc;
for (int64_t i_289 = lo; i_289 < hi; i_289++) {
v2 = p_289[i_289];
static const struct { int32_t len; char d[1]; } s_290 = { 0, { 0 } };
o_289[k_289] = v2; k_289 += ((uint8_t)!tn_streq(v2, ((tn_str *)&s_290)));
}
*acc = k_289 - base;
}
struct c_mesh_reduce_1316 { tn_str * * p_572; tn_arr * *o_572; };
static void w_mesh_reduce_1189(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1316 *c = c_;
tn_str * * p_572 = c->p_572; tn_arr * *o_572 = c->o_572;
tn_str * v10;
for (int64_t i_572 = lo; i_572 < hi; i_572++) {
v10 = p_572[i_572];
tn_arr * t_573 = f__words_ui_keyboard(v10);
o_572[i_572] = t_573;
}
}
struct c_mesh_reduce_1317 { S_game_rows_At * p_574; tn_str * *o_574; S_game_rows_Doc * v0; };
static void w_mesh_reduce_1190(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1317 *c = c_;
S_game_rows_At * p_574 = c->p_574; tn_str * *o_574 = c->o_574;
S_game_rows_Doc * v0 = c->v0;
S_game_rows_At v11;
for (int64_t i_574 = lo; i_574 < hi; i_574++) {
v11 = p_574[i_574];
static const struct { int32_t len; char d[1]; } s_575 = { 0, { 0 } };
tn_str * t_576 = f_word_game_rows(v0, v11, ((tn_str *)&s_575));
o_574[i_574] = t_576;
}
}
struct c_mesh_reduce_1318 { S_game_rows_At * p_577; tn_arr * *o_577; S_game_rows_Doc * v0; };
static void w_mesh_reduce_1191(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1318 *c = c_;
S_game_rows_At * p_577 = c->p_577; tn_arr * *o_577 = c->o_577;
S_game_rows_Doc * v0 = c->v0;
S_game_rows_At v2;
S_game_rows_At v3;
for (int64_t i_577 = lo; i_577 < hi; i_577++) {
v2 = p_577[i_577];
tn_arr * t_578;
int32_t t_579 = f_kind_of_game_rows(v0, v2);
uint8_t t_580 = (t_579 == 4);
switch (t_580) {
case INT64_C(1):
{
tn_arr * t_581 = f_list_of_game_rows(v0, v2);
tn_arr *x_582 = t_581;
int64_t n_582 = x_582->len;
S_game_rows_At *p_582 = x_582->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_582 = tn_arr_new(n_582, 8, 21424504887);
#else
tn_arr *t_582 = tn_arr_new(n_582, 4, 21424504887);
#endif
tn_str * *o_582 = t_582->p;
for (int64_t i_582 = 0; i_582 < n_582; i_582++) {
v3 = p_582[i_582];
static const struct { int32_t len; char d[1]; } s_583 = { 0, { 0 } };
tn_str * t_584 = f_word_game_rows(v0, v3, ((tn_str *)&s_583));
o_582[i_582] = t_584;
}
t_578 = t_582;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_585 = { 0, { 0 } };
tn_str * t_586 = f_word_game_rows(v0, v2, ((tn_str *)&s_585));
tn_arr * t_587 = f__words_ui_keyboard(t_586);
t_578 = t_587;
break;
}
}
o_577[i_577] = t_578;
}
}
struct c_mesh_reduce_1319 { S_game_rows_At * p_588; tn_str * *o_588; S_game_rows_Doc * v0; };
static void w_mesh_reduce_1192(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1319 *c = c_;
S_game_rows_At * p_588 = c->p_588; tn_str * *o_588 = c->o_588;
S_game_rows_Doc * v0 = c->v0;
S_game_rows_At v3;
for (int64_t i_588 = lo; i_588 < hi; i_588++) {
v3 = p_588[i_588];
static const struct { int32_t len; char d[1]; } s_589 = { 0, { 0 } };
tn_str * t_590 = f_word_game_rows(v0, v3, ((tn_str *)&s_589));
o_588[i_588] = t_590;
}
}
struct c_mesh_reduce_1320 { tn_str * * p_591; tn_str * *o_591; };
static void w_mesh_reduce_1193(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1320 *c = c_;
tn_str * * p_591 = c->p_591; tn_str * *o_591 = c->o_591;
tn_str * v1;
int64_t k_591 = base + *acc;
for (int64_t i_591 = lo; i_591 < hi; i_591++) {
v1 = p_591[i_591];
static const struct { int32_t len; char d[1]; } s_592 = { 0, { 0 } };
o_591[k_591] = v1; k_591 += ((uint8_t)!tn_streq(v1, ((tn_str *)&s_592)));
}
*acc = k_591 - base;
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
static void * f_layer_of_view_tree(void * v0) {
S_ui_layer_Layer * v1;
uint8_t v2;
int64_t v3;
int64_t v4;
float v5;
float v6;
void * v7;
int32_t v8;
S_ui_layer_Layer * t_1 = f_layer_ui_layer(v0);
v1 = t_1;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_layer_of_lambda;
*(S_ui_layer_Layer * *)((char *)t_2 + 8) = v1;
return t_2;
}
static tn_arr * f_ui_places(tn_str * v0) {
tn_arr * t_1 = f_places_ui_files(v0);
return t_1;
}
static tn_str * f_ui_text_key(tn_str * v0) {
tn_str * t_1 = f_key_of_ui_files(v0);
return t_1;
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
static tn_str * f_fault_game_data(tn_arr * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = f_most_rows(t_1);
tn_arr * t_3 = tn_arr_fill(t_2, (S_game_data_TextSpot[]){ ((S_game_data_TextSpot){ .f0 = 0, .f1 = 0, .f2 = 0, .f3 = 0 }) }, sizeof(S_game_data_TextSpot), 9395241323);
int32_t t_4 = v0->len;
tn_arr * t_5 = tn_del_arr_fill(t_4, &(uint8_t){ 0 }, 1, 5176, 9395241323);
tn_ks = ks; tn_ksd = ksd;
tn_str * t_6 = f_scan_game_data(v0, t_3, t_5);
return t_6;
}
static inline float f_expf_math(float v0) { return x_expf(v0); }
static inline float f_hypotf_math(float v0, float v1) { return x_hypotf(v0, v1); }
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
static inline void * f_inside_gpu(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void f_copy_gpu(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f_inside_floats(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static tn_arr * f_bytes_at(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_del_arr_fill(v1, &(uint8_t){ 0 }, 1, 5176, 92073361525);
v2 = t_1;
if ((v1 > 0)) {
void * t_2 = f_inside_gpu(v2, INT64_C(0));
f_copy_gpu(t_2, v0, ((int64_t)v1));
}
return v2;
}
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
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t v2;
tn_arr * v3;
tn_arr * v4;
int32_t v5;
int32_t v6;
int32_t t_1 = f__count_game_rows(v0, v1, 5);
v2 = t_1;
tn_arr * t_2 = tn_del_arr_fill(v2, &(int32_t){ 0 }, 4, 5181, 81570824267);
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
static S_game_rows_Object * f_below_game_rows(S_game_rows_Object * v0, tn_str * v1) {
S_game_rows_Doc * t_1 = v0->f0;
S_game_rows_At t_2 = f_get_game_rows(v0, v1);
S_game_rows_Object * t_3 = f_object_of(t_1, t_2);
return t_3;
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
static inline S_input_flow_InputRun f__fresh_input_flow(void) {
S_input_flow_InputRun t_1 = (S_input_flow_InputRun){ .f0 = (0.0f), .f1 = (1000000.0f), .f2 = (0.0f), .f3 = 0, .f4 = 0, .f5 = 0, .f6 = 0, .f7 = 0, .f8 = 0, .f9 = 0 };
return t_1;
}
static inline float f__more_input_flow(float v0, float v1) {
float t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32(v0, v1));
switch (t_2) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline float f__less_input_flow(float v0, float v1) {
float t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32(v1, v0));
switch (t_2) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline float f__length_input_flow(S_input_flow_InputAmount v0) {
float t_1 = v0.f0;
float t_2 = v0.f0;
float t_3 = v0.f1;
float t_4 = v0.f1;
float t_5 = v0.f2;
float t_6 = v0.f2;
float t_7 = sqrtf((((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6)));
return t_7;
}
static inline uint8_t f__moved_input_flow(S_input_flow_InputAmount v0) {
float t_1 = f__length_input_flow(v0);
return (t_1 > (1e-5f));
}
static inline S_input_flow_InputAmount f__none_input_flow(void) {
return ((S_input_flow_InputAmount){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f) });
}
static inline float f__part_input_flow(S_input_flow_InputAmount v0, int32_t v1) {
float t_1;
uint8_t t_2 = (v1 <= 0);
switch (t_2) {
case INT64_C(1):
{
float t_3 = v0.f0;
t_1 = t_3;
break;
}
default: {
float t_4;
uint8_t t_5 = (v1 == 1);
switch (t_5) {
case INT64_C(1):
{
float t_6 = v0.f1;
t_4 = t_6;
break;
}
default: {
float t_7 = v0.f2;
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
static inline S_input_flow_InputAmount f_modify(S_input_flow_InputAmount v0, tn_arr * v1, int32_t v2, int32_t v3) {
S_input_flow_InputAmount v4;
int32_t v5;
S_input_flow_InputModifier v6;
float v7;
float v8;
float v9;
v4 = v0;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_1), 0)) tn_panic(217, 12448694433, 0, 0);
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v2, t_2, l_3), 1), 1, 1.0)) {
for (v5 = v2; v5 < t_2; v5++) {
S_input_flow_InputModifier t_4 = ((S_input_flow_InputModifier *)d_3)[(int64_t)v5];
v6 = t_4;
int32_t t_5 = v6.f4;
if ((t_5 == 0)) {
float t_6 = v4.f0;
float t_7 = v6.f0;
float t_8 = v4.f1;
float t_9 = v6.f1;
float t_10 = v4.f2;
float t_11 = v6.f2;
v4 = ((S_input_flow_InputAmount){ .f0 = (t_6 * t_7), .f1 = (t_8 * t_9), .f2 = (t_10 * t_11) });
} else {
int32_t t_12 = v6.f4;
if ((t_12 == 1)) {
float t_13 = v4.f0;
float t_14 = v4.f1;
float t_15 = v4.f2;
v4 = ((S_input_flow_InputAmount){ .f0 = (- t_13), .f1 = (- t_14), .f2 = (- t_15) });
} else {
int32_t t_16 = v6.f4;
if ((t_16 == 3)) {
int32_t t_17 = v6.f5;
float t_18 = f__part_input_flow(v4, t_17);
int32_t t_19 = v6.f6;
float t_20 = f__part_input_flow(v4, t_19);
int32_t t_21 = v6.f7;
float t_22 = f__part_input_flow(v4, t_21);
v4 = ((S_input_flow_InputAmount){ .f0 = t_18, .f1 = t_20, .f2 = t_22 });
} else {
float t_23 = f__length_input_flow(v4);
v7 = t_23;
v8 = (1.0f);
int32_t t_24 = v6.f4;
if ((t_24 == 2)) {
float t_25 = v6.f3;
float t_26 = f__more_input_flow(t_25, (0.0f));
float t_27 = f__less_input_flow(t_26, (0.9999f));
v9 = t_27;
if ((v7 <= v9)) {
S_input_flow_InputAmount t_28 = f__none_input_flow();
v4 = t_28;
continue;
}
if (((uint8_t)tn_lt_f32((0.0f), v7))) {
float t_29 = f__more_input_flow(((v7 - v9) / ((1.0f) - v9)), (0.0f));
float t_30 = f__less_input_flow(t_29, (1.0f));
v8 = (t_30 / v7);
}
float t_31 = v4.f0;
float t_32 = v4.f1;
float t_33 = v4.f2;
v4 = ((S_input_flow_InputAmount){ .f0 = (t_31 * v8), .f1 = (t_32 * v8), .f2 = (t_33 * v8) });
} else {
if ((v7 > (1.0f))) {
float t_34 = v4.f0;
float t_35 = v4.f1;
float t_36 = v4.f2;
v4 = ((S_input_flow_InputAmount){ .f0 = (t_34 / v7), .f1 = (t_35 / v7), .f2 = (t_36 / v7) });
}
}
}
}
}
}
} else {
for (v5 = v2; v5 < t_2; v5++) {
int64_t t_37 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_3, 0)) tn_panic(1, 12448694434, t_37, l_3);
S_input_flow_InputModifier t_38 = ((S_input_flow_InputModifier *)d_3)[t_37];
v6 = t_38;
int32_t t_39 = v6.f4;
if ((t_39 == 0)) {
float t_40 = v4.f0;
float t_41 = v6.f0;
float t_42 = v4.f1;
float t_43 = v6.f1;
float t_44 = v4.f2;
float t_45 = v6.f2;
v4 = ((S_input_flow_InputAmount){ .f0 = (t_40 * t_41), .f1 = (t_42 * t_43), .f2 = (t_44 * t_45) });
} else {
int32_t t_46 = v6.f4;
if ((t_46 == 1)) {
float t_47 = v4.f0;
float t_48 = v4.f1;
float t_49 = v4.f2;
v4 = ((S_input_flow_InputAmount){ .f0 = (- t_47), .f1 = (- t_48), .f2 = (- t_49) });
} else {
int32_t t_50 = v6.f4;
if ((t_50 == 3)) {
int32_t t_51 = v6.f5;
float t_52 = f__part_input_flow(v4, t_51);
int32_t t_53 = v6.f6;
float t_54 = f__part_input_flow(v4, t_53);
int32_t t_55 = v6.f7;
float t_56 = f__part_input_flow(v4, t_55);
v4 = ((S_input_flow_InputAmount){ .f0 = t_52, .f1 = t_54, .f2 = t_56 });
} else {
float t_57 = f__length_input_flow(v4);
v7 = t_57;
v8 = (1.0f);
int32_t t_58 = v6.f4;
if ((t_58 == 2)) {
float t_59 = v6.f3;
float t_60 = f__more_input_flow(t_59, (0.0f));
float t_61 = f__less_input_flow(t_60, (0.9999f));
v9 = t_61;
if ((v7 <= v9)) {
S_input_flow_InputAmount t_62 = f__none_input_flow();
v4 = t_62;
continue;
}
if (((uint8_t)tn_lt_f32((0.0f), v7))) {
float t_63 = f__more_input_flow(((v7 - v9) / ((1.0f) - v9)), (0.0f));
float t_64 = f__less_input_flow(t_63, (1.0f));
v8 = (t_64 / v7);
}
float t_65 = v4.f0;
float t_66 = v4.f1;
float t_67 = v4.f2;
v4 = ((S_input_flow_InputAmount){ .f0 = (t_65 * v8), .f1 = (t_66 * v8), .f2 = (t_67 * v8) });
} else {
if ((v7 > (1.0f))) {
float t_68 = v4.f0;
float t_69 = v4.f1;
float t_70 = v4.f2;
v4 = ((S_input_flow_InputAmount){ .f0 = (t_68 / v7), .f1 = (t_69 / v7), .f2 = (t_70 / v7) });
}
}
}
}
}
}

}

return v4;
}
static inline S_input_flow_InputAmount f__shaped_input_flow(S_input_flow_InputAmount v0, int32_t v1) {
if ((v1 == 0)) {
float t_1;
uint8_t t_2 = f__moved_input_flow(v0);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = (1.0f);
break;
}
default: {
t_1 = (0.0f);
break;
}
}
return ((S_input_flow_InputAmount){ .f0 = t_1, .f1 = (0.0f), .f2 = (0.0f) });
}
if ((v1 == 1)) {
float t_4 = v0.f0;
return ((S_input_flow_InputAmount){ .f0 = t_4, .f1 = (0.0f), .f2 = (0.0f) });
}
if ((v1 == 2)) {
float t_5 = v0.f0;
float t_6 = v0.f1;
return ((S_input_flow_InputAmount){ .f0 = t_5, .f1 = t_6, .f2 = (0.0f) });
}
return v0;
}
static inline uint8_t f__chords_input_flow(S_input_flow__Frame * v0, int32_t v1, int32_t v2) {
int32_t v3;
S_input_flow_InputTrigger v4;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_1), 0)) tn_panic(217, 12448694485, 0, 0);
int32_t t_2 = t_1;
tn_arr *r_3 = v0->f4; int64_t l_3 = r_3 ? r_3->len : 0; void *d_3 = r_3 ? r_3->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_2, l_3), 1), 1, 1.0)) {
for (v3 = v1; v3 < t_2; v3++) {
S_input_flow_InputTrigger t_4 = ((S_input_flow_InputTrigger *)d_3)[(int64_t)v3];
v4 = t_4;
int32_t t_5 = v4.f0;
uint8_t t_6 = (t_5 == 5);
if (!t_6) {
int32_t t_7 = v4.f0;
t_6 = (t_7 == 9);
}
if (t_6) {
return 1;
}
}
} else {
for (v3 = v1; v3 < t_2; v3++) {
tn_arr * t_8 = v0->f4;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 12448694486, t_9, t_8->len);
S_input_flow_InputTrigger t_10 = ((S_input_flow_InputTrigger *)t_8->p)[t_9];
v4 = t_10;
int32_t t_11 = v4.f0;
uint8_t t_12 = (t_11 == 5);
if (!t_12) {
int32_t t_13 = v4.f0;
t_12 = (t_13 == 9);
}
if (t_12) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f__open_input_flow(S_input_flow__Frame * v0, int32_t v1, int32_t v2, tn_arr * v3) {
int32_t v4;
S_input_flow_InputTrigger v5;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_1), 0)) tn_panic(217, 12448694494, 0, 0);
int32_t t_2 = t_1;
int64_t l_3 = v3->len; void *d_3 = (void *)v3->p;
tn_arr *r_4 = v0->f4; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_2, l_4), 1), 1, 1.0)) {
for (v4 = v1; v4 < t_2; v4++) {
S_input_flow_InputTrigger t_5 = ((S_input_flow_InputTrigger *)d_4)[(int64_t)v4];
v5 = t_5;
int32_t t_6 = v5.f0;
uint8_t t_7 = (t_6 == 5);
if (t_7) {
int32_t t_8 = v5.f2;
uint8_t t_9 = (t_8 < 0);
if (!t_9) {
int32_t t_10 = v5.f2;
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 12448694496, t_11, l_3);
uint8_t t_12 = ((tn_u8 *)d_3)[t_11];
t_9 = (!t_12);
}
t_7 = t_9;
}
if (t_7) {
return 0;
}
int32_t t_13 = v5.f0;
uint8_t t_14 = (t_13 == 9);
if (t_14) {
int32_t t_15 = v5.f2;
t_14 = (t_15 >= 0);
}
uint8_t t_16 = t_14;
if (t_16) {
int32_t t_17 = v5.f2;
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 12448694497, t_18, l_3);
uint8_t t_19 = ((tn_u8 *)d_3)[t_18];
t_16 = t_19;
}
if (t_16) {
return 0;
}
}
} else {
for (v4 = v1; v4 < t_2; v4++) {
tn_arr * t_20 = v0->f4;
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 12448694495, t_21, t_20->len);
S_input_flow_InputTrigger t_22 = ((S_input_flow_InputTrigger *)t_20->p)[t_21];
v5 = t_22;
int32_t t_23 = v5.f0;
uint8_t t_24 = (t_23 == 5);
if (t_24) {
int32_t t_25 = v5.f2;
uint8_t t_26 = (t_25 < 0);
if (!t_26) {
int32_t t_27 = v5.f2;
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_3, 0)) tn_panic(1, 12448694496, t_28, l_3);
uint8_t t_29 = ((tn_u8 *)d_3)[t_28];
t_26 = (!t_29);
}
t_24 = t_26;
}
if (t_24) {
return 0;
}
int32_t t_30 = v5.f0;
uint8_t t_31 = (t_30 == 9);
if (t_31) {
int32_t t_32 = v5.f2;
t_31 = (t_32 >= 0);
}
uint8_t t_33 = t_31;
if (t_33) {
int32_t t_34 = v5.f2;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_3, 0)) tn_panic(1, 12448694497, t_35, l_3);
uint8_t t_36 = ((tn_u8 *)d_3)[t_35];
t_33 = t_36;
}
if (t_33) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__gather_input_flow(S_input_flow__Frame * v0, uint8_t v1, tn_arr * v2) {
uint8_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
S_input_flow_InputBinding v8;
S_input_flow_InputAction v9;
S_input_flow_InputAmount v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v3 = 0;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f10; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_3; v4++) {
int64_t t_5 = (int64_t)v4;
((int32_t *)d_4)[t_5] = (-1);
}
} else {
for (v4 = 0; v4 < t_3; v4++) {
tn_arr * t_6 = v0->f10;
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 12448694505, t_7, t_6->len);
((int32_t *)t_6->p)[t_7] = (-1);
}

}

tn_arr * t_8 = v0->f14;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
tn_arr *r_11 = v0->f14; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_10; v5++) {
int64_t t_12 = (int64_t)v5;
((tn_u8 *)d_11)[t_12] = 0;
}
} else {
for (v5 = 0; v5 < t_10; v5++) {
tn_arr * t_13 = v0->f14;
int64_t t_14 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 12448694506, t_14, t_13->len);
((tn_u8 *)t_13->p)[t_14] = 0;
}

}

tn_arr * t_15 = v0->f7;
int32_t t_16 = t_15->len;
int32_t t_17 = t_16;
tn_arr *r_18 = v0->f7; int64_t l_18 = r_18 ? r_18->len : 0; void *d_18 = r_18 ? r_18->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_17, l_18), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_17; v6++) {
int32_t t_19 = ((int32_t *)d_18)[(int64_t)v6];
v7 = t_19;
tn_arr * t_20 = v0->f2;
int64_t t_21 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 12448694509, t_21, t_20->len);
S_input_flow_InputBinding t_22 = ((S_input_flow_InputBinding *)t_20->p)[t_21];
v8 = t_22;
int32_t t_23 = v8.f1;
uint8_t t_24 = (t_23 < 0);
if (!t_24) {
tn_arr * t_25 = v0->f14;
int32_t t_26 = v8.f2;
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_25->len, 0)) tn_panic(1, 12448694510, t_27, t_25->len);
uint8_t t_28 = ((tn_u8 *)t_25->p)[t_27];
t_24 = t_28;
}
if (t_24) {
continue;
}
if ((!v1)) {
uint8_t t_29 = v3;
if (!t_29) {
int32_t t_30 = v8.f5;
int32_t t_31 = v8.f6;
uint8_t t_32 = f__chords_input_flow(v0, t_30, t_31);
t_29 = t_32;
}
v3 = t_29;
} else {
tn_arr * t_33 = v0->f0;
int32_t t_34 = v8.f1;
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_33->len, 0)) tn_panic(1, 12448694514, t_35, t_33->len);
S_input_flow_InputAction t_36 = ((S_input_flow_InputAction *)t_33->p)[t_35];
v9 = t_36;
int32_t t_37 = v8.f5;
int32_t t_38 = v8.f6;
uint8_t t_39 = f__open_input_flow(v0, t_37, t_38, v2);
uint8_t t_40 = (!t_39);
if (!t_40) {
int32_t t_41 = v9.f3;
int32_t t_42 = v9.f4;
uint8_t t_43 = f__open_input_flow(v0, t_41, t_42, v2);
t_40 = (!t_43);
}
if (t_40) {
continue;
}
}
tn_arr * t_44 = v0->f5;
int32_t t_45 = v8.f2;
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_44->len, 0)) tn_panic(1, 12448694517, t_46, t_44->len);
float t_47 = ((S_input_flow_InputControl *)t_44->p)[t_46].f0;
tn_arr * t_48 = v0->f3;
int32_t t_49 = v8.f3;
int32_t t_50 = v8.f4;
S_input_flow_InputAmount t_51 = f_modify(((S_input_flow_InputAmount){ .f0 = t_47, .f1 = (0.0f), .f2 = (0.0f) }), t_48, t_49, t_50);
v10 = t_51;
uint8_t t_52 = f__moved_input_flow(v10);
if ((!t_52)) {
continue;
}
tn_arr * t_53 = v0->f13;
int64_t t_54 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 12448694519, t_54, t_53->len);
((S_input_flow_InputAmount *)t_53->p)[t_54] = v10;
tn_arr * t_55 = v0->f12;
int64_t t_56 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 12448694520, t_56, t_55->len);
((int32_t *)t_55->p)[t_56] = (-1);
tn_arr * t_57 = v0->f10;
int32_t t_58 = v8.f1;
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_57->len, 0)) tn_panic(1, 12448694521, t_59, t_57->len);
int32_t t_60 = ((int32_t *)t_57->p)[t_59];
if ((t_60 < 0)) {
tn_arr * t_61 = v0->f10;
int32_t t_62 = v8.f1;
int64_t t_63 = (int64_t)t_62;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_61->len, 0)) tn_panic(1, 12448694521, t_63, t_61->len);
((int32_t *)t_61->p)[t_63] = v7;
} else {
tn_arr * t_64 = v0->f12;
tn_arr * t_65 = v0->f11;
int32_t t_66 = v8.f1;
int64_t t_67 = (int64_t)t_66;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)t_65->len, 0)) tn_panic(1, 12448694521, t_67, t_65->len);
int32_t t_68 = ((int32_t *)t_65->p)[t_67];
int64_t t_69 = (int64_t)t_68;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_64->len, 0)) tn_panic(1, 12448694521, t_69, t_64->len);
((int32_t *)t_64->p)[t_69] = v7;
}
tn_arr * t_70 = v0->f11;
int32_t t_71 = v8.f1;
int64_t t_72 = (int64_t)t_71;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_70->len, 0)) tn_panic(1, 12448694522, t_72, t_70->len);
((int32_t *)t_70->p)[t_72] = v7;
uint8_t t_73 = v8.f7;
if (t_73) {
tn_arr * t_74 = v0->f14;
int32_t t_75 = v8.f2;
int64_t t_76 = (int64_t)t_75;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_74->len, 0)) tn_panic(1, 12448694523, t_76, t_74->len);
((tn_u8 *)t_74->p)[t_76] = 1;
}
}
} else {
for (v6 = 0; v6 < t_17; v6++) {
tn_arr * t_77 = v0->f7;
int64_t t_78 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 12448694508, t_78, t_77->len);
int32_t t_79 = ((int32_t *)t_77->p)[t_78];
v7 = t_79;
tn_arr * t_80 = v0->f2;
int64_t t_81 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 12448694509, t_81, t_80->len);
S_input_flow_InputBinding t_82 = ((S_input_flow_InputBinding *)t_80->p)[t_81];
v8 = t_82;
int32_t t_83 = v8.f1;
uint8_t t_84 = (t_83 < 0);
if (!t_84) {
tn_arr * t_85 = v0->f14;
int32_t t_86 = v8.f2;
int64_t t_87 = (int64_t)t_86;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)t_85->len, 0)) tn_panic(1, 12448694510, t_87, t_85->len);
uint8_t t_88 = ((tn_u8 *)t_85->p)[t_87];
t_84 = t_88;
}
if (t_84) {
continue;
}
if ((!v1)) {
uint8_t t_89 = v3;
if (!t_89) {
int32_t t_90 = v8.f5;
int32_t t_91 = v8.f6;
uint8_t t_92 = f__chords_input_flow(v0, t_90, t_91);
t_89 = t_92;
}
v3 = t_89;
} else {
tn_arr * t_93 = v0->f0;
int32_t t_94 = v8.f1;
int64_t t_95 = (int64_t)t_94;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)t_93->len, 0)) tn_panic(1, 12448694514, t_95, t_93->len);
S_input_flow_InputAction t_96 = ((S_input_flow_InputAction *)t_93->p)[t_95];
v9 = t_96;
int32_t t_97 = v8.f5;
int32_t t_98 = v8.f6;
uint8_t t_99 = f__open_input_flow(v0, t_97, t_98, v2);
uint8_t t_100 = (!t_99);
if (!t_100) {
int32_t t_101 = v9.f3;
int32_t t_102 = v9.f4;
uint8_t t_103 = f__open_input_flow(v0, t_101, t_102, v2);
t_100 = (!t_103);
}
if (t_100) {
continue;
}
}
tn_arr * t_104 = v0->f5;
int32_t t_105 = v8.f2;
int64_t t_106 = (int64_t)t_105;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)t_104->len, 0)) tn_panic(1, 12448694517, t_106, t_104->len);
float t_107 = ((S_input_flow_InputControl *)t_104->p)[t_106].f0;
tn_arr * t_108 = v0->f3;
int32_t t_109 = v8.f3;
int32_t t_110 = v8.f4;
S_input_flow_InputAmount t_111 = f_modify(((S_input_flow_InputAmount){ .f0 = t_107, .f1 = (0.0f), .f2 = (0.0f) }), t_108, t_109, t_110);
v10 = t_111;
uint8_t t_112 = f__moved_input_flow(v10);
if ((!t_112)) {
continue;
}
tn_arr * t_113 = v0->f13;
int64_t t_114 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)t_113->len, 0)) tn_panic(1, 12448694519, t_114, t_113->len);
((S_input_flow_InputAmount *)t_113->p)[t_114] = v10;
tn_arr * t_115 = v0->f12;
int64_t t_116 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)t_115->len, 0)) tn_panic(1, 12448694520, t_116, t_115->len);
((int32_t *)t_115->p)[t_116] = (-1);
tn_arr * t_117 = v0->f10;
int32_t t_118 = v8.f1;
int64_t t_119 = (int64_t)t_118;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)t_117->len, 0)) tn_panic(1, 12448694521, t_119, t_117->len);
int32_t t_120 = ((int32_t *)t_117->p)[t_119];
if ((t_120 < 0)) {
tn_arr * t_121 = v0->f10;
int32_t t_122 = v8.f1;
int64_t t_123 = (int64_t)t_122;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)t_121->len, 0)) tn_panic(1, 12448694521, t_123, t_121->len);
((int32_t *)t_121->p)[t_123] = v7;
} else {
tn_arr * t_124 = v0->f12;
tn_arr * t_125 = v0->f11;
int32_t t_126 = v8.f1;
int64_t t_127 = (int64_t)t_126;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)t_125->len, 0)) tn_panic(1, 12448694521, t_127, t_125->len);
int32_t t_128 = ((int32_t *)t_125->p)[t_127];
int64_t t_129 = (int64_t)t_128;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)t_124->len, 0)) tn_panic(1, 12448694521, t_129, t_124->len);
((int32_t *)t_124->p)[t_129] = v7;
}
tn_arr * t_130 = v0->f11;
int32_t t_131 = v8.f1;
int64_t t_132 = (int64_t)t_131;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)t_130->len, 0)) tn_panic(1, 12448694522, t_132, t_130->len);
((int32_t *)t_130->p)[t_132] = v7;
uint8_t t_133 = v8.f7;
if (t_133) {
tn_arr * t_134 = v0->f14;
int32_t t_135 = v8.f2;
int64_t t_136 = (int64_t)t_135;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)t_134->len, 0)) tn_panic(1, 12448694523, t_136, t_134->len);
((tn_u8 *)t_134->p)[t_136] = 1;
}
}

}

return v3;
}
static inline uint8_t f__gates_input_flow(S_input_flow__Frame * v0, int32_t v1, int32_t v2) {
int32_t v3;
S_input_flow_InputTrigger v4;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_1), 0)) tn_panic(217, 12448694529, 0, 0);
int32_t t_2 = t_1;
{
for (v3 = v1; v3 < t_2; v3++) {
tn_arr * t_3 = v0->f4;
int64_t t_4 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 12448694530, t_4, t_3->len);
S_input_flow_InputTrigger t_5 = ((S_input_flow_InputTrigger *)t_3->p)[t_4];
v4 = t_5;
int32_t t_6 = v4.f0;
uint8_t t_7 = (t_6 == 5);
if (t_7) {
int32_t t_8 = v4.f2;
uint8_t t_9 = f__level_input_flow(v0, t_8);
t_7 = (!t_9);
}
if (t_7) {
return 0;
}
int32_t t_10 = v4.f0;
uint8_t t_11 = (t_10 == 9);
if (t_11) {
int32_t t_12 = v4.f2;
uint8_t t_13 = f__level_input_flow(v0, t_12);
t_11 = t_13;
}
if (t_11) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__level_input_flow(S_input_flow__Frame * v0, int32_t v1) {
S_input_flow_InputAction v2;
S_input_flow_InputAmount v3;
int32_t v4;
S_input_flow_InputAmount v5;
S_input_flow_InputAmount v6;
uint8_t v7;
if ((v1 < 0)) {
return 0;
}
tn_arr * t_1 = v0->f9;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12448694540, t_2, t_1->len);
uint8_t t_3 = ((tn_u8 *)t_1->p)[t_2];
if (t_3) {
tn_arr * t_4 = v0->f8;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 12448694540, t_5, t_4->len);
uint8_t t_6 = ((tn_u8 *)t_4->p)[t_5];
return t_6;
}
tn_arr * t_7 = v0->f9;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 12448694541, t_8, t_7->len);
((tn_u8 *)t_7->p)[t_8] = 1;
tn_arr * t_9 = v0->f8;
int64_t t_10 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 12448694542, t_10, t_9->len);
((tn_u8 *)t_9->p)[t_10] = 0;
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 12448694543, t_12, t_11->len);
S_input_flow_InputAction t_13 = ((S_input_flow_InputAction *)t_11->p)[t_12];
v2 = t_13;
S_input_flow_InputAmount t_14 = f__none_input_flow();
v3 = t_14;
tn_arr * t_15 = v0->f10;
int64_t t_16 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 12448694545, t_16, t_15->len);
int32_t t_17 = ((int32_t *)t_15->p)[t_16];
v4 = t_17;
for (;;) {
if (!(v4 >= 0)) break;
tn_arr * t_18 = v0->f2;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 12448694547, t_19, t_18->len);
int32_t t_20 = ((S_input_flow_InputBinding *)t_18->p)[t_19].f5;
tn_arr * t_21 = v0->f2;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 12448694547, t_22, t_21->len);
int32_t t_23 = ((S_input_flow_InputBinding *)t_21->p)[t_22].f6;
uint8_t t_24 = f__gates_input_flow(v0, t_20, t_23);
if (t_24) {
tn_arr * t_25 = v0->f13;
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 12448694548, t_26, t_25->len);
S_input_flow_InputAmount t_27 = ((S_input_flow_InputAmount *)t_25->p)[t_26];
v5 = t_27;
float t_28 = v3.f0;
float t_29 = v5.f0;
float t_30 = v3.f1;
float t_31 = v5.f1;
float t_32 = v3.f2;
float t_33 = v5.f2;
v3 = ((S_input_flow_InputAmount){ .f0 = (t_28 + t_29), .f1 = (t_30 + t_31), .f2 = (t_32 + t_33) });
}
tn_arr * t_34 = v0->f12;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 12448694551, t_35, t_34->len);
int32_t t_36 = ((int32_t *)t_34->p)[t_35];
v4 = t_36;
}


tn_arr * t_37 = v0->f3;
int32_t t_38 = v2.f1;
int32_t t_39 = v2.f2;
S_input_flow_InputAmount t_40 = f_modify(v3, t_37, t_38, t_39);
int32_t t_41 = v2.f0;
S_input_flow_InputAmount t_42 = f__shaped_input_flow(t_40, t_41);
v6 = t_42;
uint8_t t_43 = f__moved_input_flow(v6);
uint8_t t_44 = t_43;
if (t_44) {
int32_t t_45 = v2.f3;
int32_t t_46 = v2.f4;
uint8_t t_47 = f__gates_input_flow(v0, t_45, t_46);
t_44 = t_47;
}
v7 = t_44;
tn_arr * t_48 = v0->f8;
int64_t t_49 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 12448694555, t_49, t_48->len);
((tn_u8 *)t_48->p)[t_49] = v7;
return v7;
}
static void f__find_levels(S_input_flow__Frame * v0) {
int32_t v1;
int32_t v2;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f9; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v1 = 0; v1 < t_3; v1++) {
int64_t t_5 = (int64_t)v1;
((tn_u8 *)d_4)[t_5] = 0;
}
} else {
for (v1 = 0; v1 < t_3; v1++) {
tn_arr * t_6 = v0->f9;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 12448694560, t_7, t_6->len);
((tn_u8 *)t_6->p)[t_7] = 0;
}

}

tn_arr * t_8 = v0->f0;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
{
for (v2 = 0; v2 < t_10; v2++) {
uint8_t t_11 = f__level_input_flow(v0, v2);
}

}

}
static inline uint8_t f__same_input_flow(tn_arr * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
int64_t t_5 = v2;
int64_t t_6 = INT64_C(0) + t_5;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits_int(t_6, 0, t_2) && tn_fits(t_6, 0, t_2, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) {
uint8_t t_7 = ((tn_u8 *)d_3)[(int64_t)v3];
uint8_t t_8 = ((tn_u8 *)d_4)[((int64_t)v2 + (int64_t)v3)];
if ((t_7 != t_8)) {
return 0;
}
}
} else {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 12448694565, t_9, l_3);
uint8_t t_10 = ((tn_u8 *)d_3)[t_9];
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_11), 0)) tn_panic(217, 12448694565, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_4, 0)) tn_panic(1, 12448694565, t_12, l_4);
uint8_t t_13 = ((tn_u8 *)d_4)[t_12];
if ((t_10 != t_13)) {
return 0;
}
}

}

return 1;
}
static void f__settle_input_flow(S_input_flow__Frame * v0) {
int32_t v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
uint8_t v7;
int32_t v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
v1 = t_2;
tn_arr * t_3 = tn_del_arr_new(0, 0, 1, 5188, 12448694573);
v2 = t_3;
int32_t t_4 = v1;
{
for (v3 = 0; v3 < t_4; v3++) {
tn_arr * t_5 = v0->f8;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 12448694574, t_6, t_5->len);
uint8_t t_7 = ((tn_u8 *)t_5->p)[t_6];
tn_del_alive(v2, 0, 12448694574);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 1);
((tn_u8 *)v2->p)[v2->len++] = t_7;
}

}

int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_8), 0)) tn_panic(217, 12448694575, 0, 0);
int32_t t_9 = 512 < t_8 ? 512 : t_8;
v4 = t_9;
int32_t t_10 = v4;
tn_side sv0; tn_side_enter(&sv0);
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
{
for (v5 = 0; v5 < t_10; v5++) { tn_release(m_11); tn_del_round(dr_12);
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v5, v1, &t_13), 0)) tn_panic(217, 12448694577, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v5, v1, &t_14), 0)) tn_panic(217, 12448694577, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, v1, &t_15), 0)) tn_panic(217, 12448694577, 0, 0);
tn_arr * t_16 = tn_arr_slice(v2, t_13, (int64_t)t_15, 1, 5188, 12448694577);
v6 = t_16;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_17 = f__gather_input_flow(v0, 1, v6);
f__find_levels(v0);
tn_arr * t_18 = v0->f8;
uint8_t t_19 = f__same_input_flow(t_18, v6, 0);
if (t_19) {
tn_side_exit(&sv0);
tn_del_out(dr_12);
return;
}
v7 = 0;
int32_t t_20 = v5;
{
for (v8 = 0; v8 < t_20; v8++) {
uint8_t t_21 = v7;
if (!t_21) {
tn_arr * t_22 = v0->f8;
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(v8, v1, &t_23), 0)) tn_panic(217, 12448694582, 0, 0);
uint8_t t_24 = f__same_input_flow(t_22, v2, t_23);
t_21 = t_24;
}
v7 = t_21;
}

}

if (v7) {
break;
}
int32_t t_25 = v1;
{
for (v9 = 0; v9 < t_25; v9++) {
tn_arr * t_26 = v0->f8;
int64_t t_27 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 12448694584, t_27, t_26->len);
uint8_t t_28 = ((tn_u8 *)t_26->p)[t_27];
tn_del_alive(v2, 0, 12448694584);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, &sv0);
((tn_u8 *)v2->p)[v2->len++] = t_28;
}

}

}
tn_release(m_11); tn_del_round(dr_12);
}
tn_side_exit(&sv0); tn_del_out(dr_12);
tn_arr * t_29 = v0->f8;
tn_ks = ks; tn_ksd = 0;
uint8_t t_30 = f__gather_input_flow(v0, 0, t_29);
f__find_levels(v0);
}
static inline S_input_flow_InputRun f__reset_input_flow(S_input_flow_InputRun v0) {
S_input_flow_InputRun v1;
S_input_flow_InputRun t_1 = f__fresh_input_flow();
v1 = t_1;
uint8_t t_2 = v0.f3;
v1.f3 = t_2;
uint8_t t_3 = v0.f7;
v1.f7 = t_3;
uint8_t t_4 = v0.f8;
v1.f8 = t_4;
uint8_t t_5 = v0.f9;
v1.f9 = t_5;
return v1;
}
static inline S_input_flow__Fired f__fires(S_input_flow__Frame * v0, int32_t v1, int32_t v2, S_input_flow_InputRun v3, uint8_t v4, uint8_t v5, uint8_t v6, uint8_t v7, float v8) {
S_input_flow_InputRun v9;
float v10;
float v11;
uint8_t v12;
int32_t v13;
S_input_flow_InputTrigger v14;
float v15;
uint8_t v16;
uint8_t v17;
int32_t v18;
S_input_flow_InputTrigger v19;
v9 = v3;
float t_1 = v9.f0;
v10 = t_1;
uint8_t t_2 = v5;
if (t_2) {
uint8_t t_3 = v9.f3;
t_2 = (!t_3);
}
if (t_2) {
v9.f0 = (0.0f);
v9.f4 = 0;
v9.f2 = (0.0f);
}
if (v4) {
float t_4 = v9.f0;
v9.f0 = (t_4 + v8);
} else {
float t_5 = v9.f1;
float t_6 = f__less_input_flow((1000000.0f), (t_5 + v8));
v9.f1 = t_6;
}
float t_7;
uint8_t t_8 = v7;
switch (t_8) {
case INT64_C(1):
{
t_7 = v8;
break;
}
default: {
float t_9;
uint8_t t_10 = v4;
switch (t_10) {
case INT64_C(1):
{
float t_11 = v9.f0;
t_9 = t_11;
break;
}
default: {
t_9 = v10;
break;
}
}
t_7 = t_9;
break;
}
}
v11 = t_7;
uint8_t t_12;
uint8_t t_13 = (v2 == 0);
switch (t_13) {
case INT64_C(1):
{
t_12 = v4;
break;
}
default: {
t_12 = 1;
break;
}
}
v12 = t_12;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_14), 0)) tn_panic(217, 12448694616, 0, 0);
int32_t t_15 = t_14;
tn_arr *r_16 = v0->f4; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_15, l_16), 1), 1, 1.0)) {
for (v13 = v1; v13 < t_15; v13++) {
S_input_flow_InputTrigger t_17 = ((S_input_flow_InputTrigger *)d_16)[(int64_t)v13];
v14 = t_17;
float t_18 = v14.f1;
float t_19 = f__more_input_flow((0.0f), t_18);
v15 = t_19;
v16 = 0;
int32_t t_20 = v14.f0;
if ((t_20 == 0)) {
v16 = v4;
} else {
int32_t t_21 = v14.f0;
if ((t_21 == 1)) {
v16 = v5;
} else {
int32_t t_22 = v14.f0;
if ((t_22 == 2)) {
v16 = v6;
} else {
int32_t t_23 = v14.f0;
if ((t_23 == 3)) {
uint8_t t_24 = v4;
if (t_24) {
uint8_t t_25 = v9.f4;
t_24 = (!t_25);
}
uint8_t t_26 = t_24;
if (t_26) {
float t_27 = v9.f0;
t_26 = (t_27 >= v15);
}
v16 = t_26;
} else {
int32_t t_28 = v14.f0;
if ((t_28 == 4)) {
uint8_t t_29 = v6;
if (t_29) {
uint8_t t_30 = v9.f3;
uint8_t t_31 = t_30;
if (!t_31) {
t_31 = v7;
}
t_29 = t_31;
}
uint8_t t_32 = t_29;
if (t_32) {
t_32 = (v11 <= v15);
}
v16 = t_32;
} else {
int32_t t_33 = v14.f0;
if ((t_33 == 5)) {
int32_t t_34 = v14.f2;
uint8_t t_35 = (t_34 >= 0);
if (t_35) {
tn_arr * t_36 = v0->f8;
int32_t t_37 = v14.f2;
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_36->len, 0)) tn_panic(1, 12448694631, t_38, t_36->len);
uint8_t t_39 = ((tn_u8 *)t_36->p)[t_38];
t_35 = t_39;
}
v16 = t_35;
} else {
int32_t t_40 = v14.f0;
if ((t_40 == 9)) {
int32_t t_41 = v14.f2;
uint8_t t_42 = (t_41 < 0);
if (!t_42) {
tn_arr * t_43 = v0->f8;
int32_t t_44 = v14.f2;
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_43->len, 0)) tn_panic(1, 12448694633, t_45, t_43->len);
uint8_t t_46 = ((tn_u8 *)t_43->p)[t_45];
t_42 = (!t_46);
}
v16 = t_42;
} else {
int32_t t_47 = v14.f0;
if ((t_47 == 6)) {
uint8_t t_48 = v5;
if (t_48) {
uint8_t t_49 = v9.f5;
t_48 = t_49;
}
uint8_t t_50 = t_48;
if (t_50) {
float t_51 = v9.f1;
t_50 = (t_51 <= v15);
}
v16 = t_50;
} else {
int32_t t_52 = v14.f0;
if ((t_52 == 7)) {
uint8_t t_53 = v6;
if (t_53) {
uint8_t t_54 = v9.f3;
uint8_t t_55 = t_54;
if (!t_55) {
t_55 = v7;
}
t_53 = t_55;
}
uint8_t t_56 = t_53;
if (t_56) {
t_56 = (v11 >= v15);
}
v16 = t_56;
} else {
int32_t t_57 = v14.f0;
if ((t_57 == 8)) {
uint8_t t_58 = v4;
if (t_58) {
float t_59 = v9.f0;
float t_60 = v9.f2;
float t_61 = v14.f1;
float t_62 = f__more_input_flow((0.01f), t_61);
t_58 = ((t_59 - t_60) >= t_62);
}
v16 = t_58;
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
uint8_t t_63 = v12;
if (t_63) {
t_63 = v16;
}
v12 = t_63;
}
} else {
for (v13 = v1; v13 < t_15; v13++) {
tn_arr * t_64 = v0->f4;
int64_t t_65 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 12448694617, t_65, t_64->len);
S_input_flow_InputTrigger t_66 = ((S_input_flow_InputTrigger *)t_64->p)[t_65];
v14 = t_66;
float t_67 = v14.f1;
float t_68 = f__more_input_flow((0.0f), t_67);
v15 = t_68;
v16 = 0;
int32_t t_69 = v14.f0;
if ((t_69 == 0)) {
v16 = v4;
} else {
int32_t t_70 = v14.f0;
if ((t_70 == 1)) {
v16 = v5;
} else {
int32_t t_71 = v14.f0;
if ((t_71 == 2)) {
v16 = v6;
} else {
int32_t t_72 = v14.f0;
if ((t_72 == 3)) {
uint8_t t_73 = v4;
if (t_73) {
uint8_t t_74 = v9.f4;
t_73 = (!t_74);
}
uint8_t t_75 = t_73;
if (t_75) {
float t_76 = v9.f0;
t_75 = (t_76 >= v15);
}
v16 = t_75;
} else {
int32_t t_77 = v14.f0;
if ((t_77 == 4)) {
uint8_t t_78 = v6;
if (t_78) {
uint8_t t_79 = v9.f3;
uint8_t t_80 = t_79;
if (!t_80) {
t_80 = v7;
}
t_78 = t_80;
}
uint8_t t_81 = t_78;
if (t_81) {
t_81 = (v11 <= v15);
}
v16 = t_81;
} else {
int32_t t_82 = v14.f0;
if ((t_82 == 5)) {
int32_t t_83 = v14.f2;
uint8_t t_84 = (t_83 >= 0);
if (t_84) {
tn_arr * t_85 = v0->f8;
int32_t t_86 = v14.f2;
int64_t t_87 = (int64_t)t_86;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)t_85->len, 0)) tn_panic(1, 12448694631, t_87, t_85->len);
uint8_t t_88 = ((tn_u8 *)t_85->p)[t_87];
t_84 = t_88;
}
v16 = t_84;
} else {
int32_t t_89 = v14.f0;
if ((t_89 == 9)) {
int32_t t_90 = v14.f2;
uint8_t t_91 = (t_90 < 0);
if (!t_91) {
tn_arr * t_92 = v0->f8;
int32_t t_93 = v14.f2;
int64_t t_94 = (int64_t)t_93;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)t_92->len, 0)) tn_panic(1, 12448694633, t_94, t_92->len);
uint8_t t_95 = ((tn_u8 *)t_92->p)[t_94];
t_91 = (!t_95);
}
v16 = t_91;
} else {
int32_t t_96 = v14.f0;
if ((t_96 == 6)) {
uint8_t t_97 = v5;
if (t_97) {
uint8_t t_98 = v9.f5;
t_97 = t_98;
}
uint8_t t_99 = t_97;
if (t_99) {
float t_100 = v9.f1;
t_99 = (t_100 <= v15);
}
v16 = t_99;
} else {
int32_t t_101 = v14.f0;
if ((t_101 == 7)) {
uint8_t t_102 = v6;
if (t_102) {
uint8_t t_103 = v9.f3;
uint8_t t_104 = t_103;
if (!t_104) {
t_104 = v7;
}
t_102 = t_104;
}
uint8_t t_105 = t_102;
if (t_105) {
t_105 = (v11 >= v15);
}
v16 = t_105;
} else {
int32_t t_106 = v14.f0;
if ((t_106 == 8)) {
uint8_t t_107 = v4;
if (t_107) {
float t_108 = v9.f0;
float t_109 = v9.f2;
float t_110 = v14.f1;
float t_111 = f__more_input_flow((0.01f), t_110);
t_107 = ((t_108 - t_109) >= t_111);
}
v16 = t_107;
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
uint8_t t_112 = v12;
if (t_112) {
t_112 = v16;
}
v12 = t_112;
}

}

v17 = 1;
int32_t t_113; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_113), 0)) tn_panic(217, 12448694642, 0, 0);
int32_t t_114 = t_113;
tn_arr *r_115 = v0->f4; int64_t l_115 = r_115 ? r_115->len : 0; void *d_115 = r_115 ? r_115->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_114, l_115), 1), 1, 1.0)) {
for (v18 = v1; v18 < t_114; v18++) {
S_input_flow_InputTrigger t_116 = ((S_input_flow_InputTrigger *)d_115)[(int64_t)v18];
v19 = t_116;
uint8_t t_117 = v12;
if (t_117) {
int32_t t_118 = v19.f0;
t_117 = (t_118 == 3);
}
if (t_117) {
v9.f4 = 1;
}
uint8_t t_119 = v12;
if (t_119) {
int32_t t_120 = v19.f0;
t_119 = (t_120 == 8);
}
if (t_119) {
float t_121 = v9.f0;
v9.f2 = t_121;
}
int32_t t_122 = v19.f0;
if ((t_122 == 6)) {
if (v12) {
v9.f5 = 0;
v9.f6 = 1;
}
float t_123 = v19.f1;
float t_124 = f__more_input_flow((0.0f), t_123);
if (((uint8_t)tn_lt_f32(t_124, v11))) {
v17 = 0;
}
}
}
} else {
for (v18 = v1; v18 < t_114; v18++) {
tn_arr * t_125 = v0->f4;
int64_t t_126 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)t_125->len, 0)) tn_panic(1, 12448694643, t_126, t_125->len);
S_input_flow_InputTrigger t_127 = ((S_input_flow_InputTrigger *)t_125->p)[t_126];
v19 = t_127;
uint8_t t_128 = v12;
if (t_128) {
int32_t t_129 = v19.f0;
t_128 = (t_129 == 3);
}
if (t_128) {
v9.f4 = 1;
}
uint8_t t_130 = v12;
if (t_130) {
int32_t t_131 = v19.f0;
t_130 = (t_131 == 8);
}
if (t_130) {
float t_132 = v9.f0;
v9.f2 = t_132;
}
int32_t t_133 = v19.f0;
if ((t_133 == 6)) {
if (v12) {
v9.f5 = 0;
v9.f6 = 1;
}
float t_134 = v19.f1;
float t_135 = f__more_input_flow((0.0f), t_134);
if (((uint8_t)tn_lt_f32(t_135, v11))) {
v17 = 0;
}
}
}

}

if (v6) {
uint8_t t_136 = v17;
if (t_136) {
uint8_t t_137 = v9.f6;
t_136 = (!t_137);
}
v9.f5 = t_136;
v9.f6 = 0;
v9.f1 = (0.0f);
}
v9.f3 = v4;
if ((!v4)) {
v9.f0 = (0.0f);
v9.f4 = 0;
}
return ((S_input_flow__Fired){ .f0 = v9, .f1 = v12 });
}
static inline uint8_t f__steady_input_flow(S_input_flow__Frame * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_1), 0)) tn_panic(217, 12448694669, 0, 0);
int32_t t_2 = t_1;
tn_arr *r_3 = v0->f4; int64_t l_3 = r_3 ? r_3->len : 0; void *d_3 = r_3 ? r_3->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_2, l_3), 1), 1, 1.0)) {
for (v3 = v1; v3 < t_2; v3++) {
int64_t t_4 = (int64_t)v3;
int32_t t_5 = ((S_input_flow_InputTrigger *)d_3)[t_4].f0;
v4 = t_5;
uint8_t t_6 = (v4 != 0);
if (t_6) {
t_6 = (v4 != 5);
}
uint8_t t_7 = t_6;
if (t_7) {
t_7 = (v4 != 9);
}
if (t_7) {
return 0;
}
}
} else {
for (v3 = v1; v3 < t_2; v3++) {
tn_arr * t_8 = v0->f4;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 12448694670, t_9, t_8->len);
int32_t t_10 = ((S_input_flow_InputTrigger *)t_8->p)[t_9].f0;
v4 = t_10;
uint8_t t_11 = (v4 != 0);
if (t_11) {
t_11 = (v4 != 5);
}
uint8_t t_12 = t_11;
if (t_12) {
t_12 = (v4 != 9);
}
if (t_12) {
return 0;
}
}

}

return 1;
}
static tn_arr * f__ordered_input_flow(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5181, 12448694688);
v1 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) {
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 12448694689, t_4, v0->len);
uint8_t t_5 = ((S_input_flow_InputContext *)v0->p)[t_4].f3;
if (t_5) {
tn_del_alive(v1, 0, 12448694689);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = v2;
}
}

}

int32_t t_6 = v1->len;
int32_t t_7 = t_6;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
int64_t l_9 = v0->len; void *d_9 = (void *)v0->p;
{
for (v3 = 1; v3 < t_7; v3++) {
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_8, 0)) tn_panic(1, 12448694691, t_10, l_8);
int32_t t_11 = ((int32_t *)d_8)[t_10];
v4 = t_11;
v5 = v3;
for (;;) {
uint8_t t_12 = (v5 > 0);
if (t_12) {
int64_t t_13 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_8, 0)) tn_panic(1, 12448694693, t_13, l_8);
int32_t t_14 = ((int32_t *)d_8)[t_13];
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_9, 0)) tn_panic(1, 12448694693, t_15, l_9);
int32_t t_16 = ((S_input_flow_InputContext *)d_9)[t_15].f2;
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_9, 0)) tn_panic(1, 12448694693, t_17, l_9);
int32_t t_18 = ((S_input_flow_InputContext *)d_9)[t_17].f2;
t_12 = (t_16 < t_18);
}
if (!t_12) break;
int64_t t_19 = (int64_t)v5;
int64_t t_20 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_8, 0)) tn_panic(1, 12448694694, t_20, l_8);
int32_t t_21 = ((int32_t *)d_8)[t_20];
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_8, 0)) tn_panic(1, 12448694694, t_19, l_8);
((int32_t *)d_8)[t_19] = t_21;
v5 = (v5 - 1);
}


int64_t t_22 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_8, 0)) tn_panic(1, 12448694697, t_22, l_8);
((int32_t *)d_8)[t_22] = v4;
}

}

tn_arr * t_23 = tn_del_arr_new(0, 0, 4, 5181, 12448694699);
v6 = t_23;
tn_arr * t_24 = v1;
for (int64_t it_24 = 0; it_24 < t_24->len; it_24++) {
v7 = ((int32_t *)t_24->p)[it_24];
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 12448694700, t_25, v0->len);
int32_t t_26 = ((S_input_flow_InputContext *)v0->p)[t_25].f0;
int64_t t_27 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 12448694700, t_27, v0->len);
int32_t t_28 = ((S_input_flow_InputContext *)v0->p)[t_27].f0;
int64_t t_29 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 12448694700, t_29, v0->len);
int32_t t_30 = ((S_input_flow_InputContext *)v0->p)[t_29].f1;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_28, t_30, &t_31), 0)) tn_panic(217, 12448694700, 0, 0);
int32_t t_32 = t_31;
{
for (v8 = t_26; v8 < t_32; v8++) {
tn_del_alive(v6, 0, 12448694700);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = v8;
}

}

}


return v6;
}
static inline int32_t f_frame_input_flow(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, float v10) {
float v11;
int32_t v12;
int32_t v13;
S_input_flow__Frame * v14;
uint8_t v15;
S_input_flow_InputAction v16;
uint8_t v17;
int32_t v18;
tn_arr * v19;
int32_t v20;
int32_t v21;
int32_t v22;
S_input_flow_InputControl v23;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1;
uint8_t t_2 = ((v10 - v10) == (0.0f));
switch (t_2) {
case INT64_C(1):
{
float t_3 = f__more_input_flow((0.0f), v10);
t_1 = t_3;
break;
}
default: {
t_1 = (0.0f);
break;
}
}
v11 = t_1;
int32_t t_4 = v0->len;
v12 = t_4;
int32_t t_5 = v2->len;
v13 = t_5;
tn_arr * t_6 = f__ordered_input_flow(v1);
tn_arr * t_7 = tn_del_arr_fill(v12, &(uint8_t){ 0 }, 1, 5188, 12448694709);
tn_arr * t_8 = tn_del_arr_fill(v12, &(uint8_t){ 0 }, 1, 5188, 12448694709);
tn_arr * t_9 = tn_del_arr_fill(v12, &(int32_t){ (-1) }, 4, 5181, 12448694709);
tn_arr * t_10 = tn_del_arr_fill(v12, &(int32_t){ (-1) }, 4, 5181, 12448694709);
tn_arr * t_11 = tn_del_arr_fill(v13, &(int32_t){ (-1) }, 4, 5181, 12448694709);
S_input_flow_InputAmount t_12 = f__none_input_flow();
tn_arr * t_13 = tn_arr_fill(v13, (S_input_flow_InputAmount[]){ t_12 }, sizeof(S_input_flow_InputAmount), 12448694709);
int32_t t_14 = v5->len;
tn_arr * t_15 = tn_del_arr_fill(t_14, &(uint8_t){ 0 }, 1, 5188, 12448694709);
S_input_flow__Frame * t_16 = tn_alloc(sizeof(S_input_flow__Frame));
t_16->f0 = v0;
t_16->f1 = v1;
t_16->f2 = v2;
t_16->f3 = v3;
t_16->f4 = v4;
t_16->f5 = v5;
t_16->f6 = v6;
t_16->f7 = t_6;
t_16->f8 = t_7;
t_16->f9 = t_8;
t_16->f10 = t_9;
t_16->f11 = t_10;
t_16->f12 = t_11;
t_16->f13 = t_13;
t_16->f14 = t_15;
v14 = t_16;
v15 = 0;
tn_arr * t_17 = v0;
int32_t t_18 = t_17->len;
for (int64_t it_17 = 0; it_17 < t_18; it_17++) {
v16 = ((S_input_flow_InputAction *)t_17->p)[it_17];
uint8_t t_19 = v15;
if (!t_19) {
int32_t t_20 = v16.f3;
int32_t t_21 = v16.f4;
uint8_t t_22 = f__chords_input_flow(v14, t_20, t_21);
t_19 = t_22;
}
v15 = t_19;
}


tn_arr * t_23 = v14->f8;
tn_ks = ks; tn_ksd = 0;
uint8_t t_24 = f__gather_input_flow(v14, 0, t_23);
uint8_t t_25 = t_24;
if (!t_25) {
t_25 = v15;
}
v17 = t_25;
tn_arr * t_26 = v14->f7;
tn_arr * t_27 = t_26;
int32_t t_28 = t_27->len;
int64_t l_29 = v2->len; void *d_29 = (void *)v2->p;
for (int64_t it_27 = 0; it_27 < t_28; it_27++) {
v18 = ((int32_t *)t_27->p)[it_27];
uint8_t t_30 = v15;
if (!t_30) {
int64_t t_31 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_29, 0)) tn_panic(1, 12448694713, t_31, l_29);
int32_t t_32 = ((S_input_flow_InputBinding *)d_29)[t_31].f5;
int64_t t_33 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_29, 0)) tn_panic(1, 12448694713, t_33, l_29);
int32_t t_34 = ((S_input_flow_InputBinding *)d_29)[t_33].f6;
uint8_t t_35 = f__chords_input_flow(v14, t_32, t_34);
t_30 = t_35;
}
v15 = t_30;
}


if (v15) {
f__find_levels(v14);
}
if (v17) {
tn_ks = ks; tn_ksd = 0;
f__settle_input_flow(v14);
}
tn_ks = ks; tn_ksd = 0;
tn_arr * t_36 = f__bindings(v14, v15, v11);
v19 = t_36;
v20 = 0;
int32_t t_37 = v12;
int64_t l_38 = v19->len; void *d_38 = (void *)v19->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_37, l_38), 1), 1, 1.0)) {
for (v21 = 0; v21 < t_37; v21++) {
S_input_flow__Sum t_39 = ((S_input_flow__Sum *)d_38)[(int64_t)v21];
tn_ks = ks; tn_ksd = 0;
int32_t t_40 = f__action_input_flow(v14, v21, t_39, v7, v8, v9, v20, v11);
v20 = t_40;
}
} else {
for (v21 = 0; v21 < t_37; v21++) {
int64_t t_41 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_38, 0)) tn_panic(1, 12448694719, t_41, l_38);
S_input_flow__Sum t_42 = ((S_input_flow__Sum *)d_38)[t_41];
tn_ks = ks; tn_ksd = 0;
int32_t t_43 = f__action_input_flow(v14, v21, t_42, v7, v8, v9, v20, v11);
v20 = t_43;
}

}

int32_t t_44 = v5->len;
int32_t t_45 = t_44;
int64_t l_46 = v5->len; void *d_46 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_45, l_46), 1), 1, 1.0)) {
for (v22 = 0; v22 < t_45; v22++) {
S_input_flow_InputControl t_47 = ((S_input_flow_InputControl *)d_46)[(int64_t)v22];
v23 = t_47;
uint8_t t_48 = v23.f1;
uint8_t t_49 = t_48;
if (!t_49) {
uint8_t t_50 = v23.f2;
t_49 = t_50;
}
uint8_t t_51 = t_49;
if (!t_51) {
uint8_t t_52 = v23.f3;
t_51 = t_52;
}
if (t_51) {
int64_t t_53 = (int64_t)v22;
float t_54;
uint8_t t_55 = v23.f3;
uint8_t t_56 = t_55;
switch (t_56) {
case INT64_C(1):
{
t_54 = (0.0f);
break;
}
default: {
float t_57 = v23.f0;
t_54 = t_57;
break;
}
}
((S_input_flow_InputControl *)d_46)[t_53] = ((S_input_flow_InputControl){ .f0 = t_54, .f1 = 0, .f2 = 0, .f3 = 0 });
}
}
} else {
for (v22 = 0; v22 < t_45; v22++) {
int64_t t_58 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_46, 0)) tn_panic(1, 12448694722, t_58, l_46);
S_input_flow_InputControl t_59 = ((S_input_flow_InputControl *)d_46)[t_58];
v23 = t_59;
uint8_t t_60 = v23.f1;
uint8_t t_61 = t_60;
if (!t_61) {
uint8_t t_62 = v23.f2;
t_61 = t_62;
}
uint8_t t_63 = t_61;
if (!t_63) {
uint8_t t_64 = v23.f3;
t_63 = t_64;
}
if (t_63) {
int64_t t_65 = (int64_t)v22;
float t_66;
uint8_t t_67 = v23.f3;
uint8_t t_68 = t_67;
switch (t_68) {
case INT64_C(1):
{
t_66 = (0.0f);
break;
}
default: {
float t_69 = v23.f0;
t_66 = t_69;
break;
}
}
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_46, 0)) tn_panic(1, 12448694723, t_65, l_46);
((S_input_flow_InputControl *)d_46)[t_65] = ((S_input_flow_InputControl){ .f0 = t_66, .f1 = 0, .f2 = 0, .f3 = 0 });
}
}

}

return v20;
}
static tn_arr * f__bindings(S_input_flow__Frame * v0, uint8_t v1, float v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
S_input_flow_InputBinding v7;
S_input_flow__Sum v8;
S_input_flow_InputRun v9;
S_input_flow_InputControl v10;
S_input_flow_InputAmount v11;
uint8_t v12;
S_input_flow_InputAction v13;
uint8_t v14;
uint8_t v15;
uint8_t v16;
uint8_t v17;
uint8_t v18;
uint8_t v19;
S_input_flow__Fired v20;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
S_input_flow_InputAmount t_3 = f__none_input_flow();
tn_arr * t_4 = tn_arr_fill(t_2, (S_input_flow__Sum[]){ ((S_input_flow__Sum){ .f0 = t_3, .f1 = 0, .f2 = 0, .f3 = 0, .f4 = 0, .f5 = 0, .f6 = 0 }) }, sizeof(S_input_flow__Sum), 12448694730);
v3 = t_4;
tn_arr * t_5 = v0->f14;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
tn_arr *r_8 = v0->f14; int64_t l_8 = r_8 ? r_8->len : 0; void *d_8 = r_8 ? r_8->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_7, l_8), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_7; v4++) {
int64_t t_9 = (int64_t)v4;
((tn_u8 *)d_8)[t_9] = 0;
}
} else {
for (v4 = 0; v4 < t_7; v4++) {
tn_arr * t_10 = v0->f14;
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 12448694731, t_11, t_10->len);
((tn_u8 *)t_10->p)[t_11] = 0;
}

}

tn_arr * t_12 = v0->f7;
int32_t t_13 = t_12->len;
int32_t t_14 = t_13;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
{
for (v5 = 0; v5 < t_14; v5++) {
tn_arr * t_16 = v0->f7;
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 12448694733, t_17, t_16->len);
int32_t t_18 = ((int32_t *)t_16->p)[t_17];
v6 = t_18;
tn_arr * t_19 = v0->f2;
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 12448694734, t_20, t_19->len);
S_input_flow_InputBinding t_21 = ((S_input_flow_InputBinding *)t_19->p)[t_20];
v7 = t_21;
int32_t t_22 = v7.f1;
if ((t_22 < 0)) {
continue;
}
int32_t t_23 = v7.f1;
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_15, 0)) tn_panic(1, 12448694736, t_24, l_15);
S_input_flow__Sum t_25 = ((S_input_flow__Sum *)d_15)[t_24];
v8 = t_25;
tn_arr * t_26 = v0->f6;
int64_t t_27 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 12448694737, t_27, t_26->len);
S_input_flow_InputRun t_28 = ((S_input_flow_InputRun *)t_26->p)[t_27];
v9 = t_28;
v8.f6 = 1;
tn_arr * t_29 = v0->f5;
int32_t t_30 = v7.f2;
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_29->len, 0)) tn_panic(1, 12448694739, t_31, t_29->len);
S_input_flow_InputControl t_32 = ((S_input_flow_InputControl *)t_29->p)[t_31];
v10 = t_32;
float t_33 = v10.f0;
tn_arr * t_34 = v0->f3;
int32_t t_35 = v7.f3;
int32_t t_36 = v7.f4;
S_input_flow_InputAmount t_37 = f_modify(((S_input_flow_InputAmount){ .f0 = t_33, .f1 = (0.0f), .f2 = (0.0f) }), t_34, t_35, t_36);
v11 = t_37;
uint8_t t_38 = f__moved_input_flow(v11);
v12 = t_38;
tn_arr * t_39 = v0->f0;
int32_t t_40 = v7.f1;
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_39->len, 0)) tn_panic(1, 12448694742, t_41, t_39->len);
S_input_flow_InputAction t_42 = ((S_input_flow_InputAction *)t_39->p)[t_41];
v13 = t_42;
uint8_t t_43 = (!v1);
if (!t_43) {
int32_t t_44 = v7.f5;
int32_t t_45 = v7.f6;
tn_arr * t_46 = v0->f8;
uint8_t t_47 = f__open_input_flow(v0, t_44, t_45, t_46);
uint8_t t_48 = t_47;
if (t_48) {
int32_t t_49 = v13.f3;
int32_t t_50 = v13.f4;
tn_arr * t_51 = v0->f8;
uint8_t t_52 = f__open_input_flow(v0, t_49, t_50, t_51);
t_48 = t_52;
}
t_43 = t_48;
}
v14 = t_43;
uint8_t t_53 = v14;
if (t_53) {
tn_arr * t_54 = v0->f14;
int32_t t_55 = v7.f2;
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_54->len, 0)) tn_panic(1, 12448694744, t_56, t_54->len);
uint8_t t_57 = ((tn_u8 *)t_54->p)[t_56];
t_53 = (!t_57);
}
v15 = t_53;
uint8_t t_58 = v15;
if (t_58) {
t_58 = v12;
}
v16 = t_58;
uint8_t t_59 = v15;
if (t_59) {
uint8_t t_60 = v9.f7;
t_59 = (!t_60);
}
uint8_t t_61 = t_59;
if (t_61) {
uint8_t t_62 = v10.f1;
uint8_t t_63 = t_62;
if (!t_63) {
uint8_t t_64 = v12;
if (t_64) {
uint8_t t_65 = v9.f3;
t_64 = (!t_65);
}
t_63 = t_64;
}
t_61 = t_63;
}
v17 = t_61;
uint8_t t_66 = v15;
if (t_66) {
uint8_t t_67 = v9.f7;
t_66 = (!t_67);
}
uint8_t t_68 = t_66;
if (t_68) {
uint8_t t_69 = v10.f2;
uint8_t t_70 = t_69;
if (!t_70) {
uint8_t t_71 = (!v12);
if (t_71) {
uint8_t t_72 = v9.f3;
t_71 = t_72;
}
t_70 = t_71;
}
t_68 = t_70;
}
v18 = t_68;
v19 = 0;
uint8_t t_73 = v15;
if (t_73) {
uint8_t t_74 = v9.f7;
t_73 = (!t_74);
}
if (t_73) {
int32_t t_75 = v7.f5;
int32_t t_76 = v7.f6;
uint8_t t_77 = v17;
if (t_77) {
t_77 = v18;
}
S_input_flow__Fired t_78 = f__fires(v0, t_75, t_76, v9, v16, v17, v18, t_77, v2);
v20 = t_78;
S_input_flow_InputRun t_79 = v20.f0;
v9 = t_79;
uint8_t t_80 = v20.f1;
v19 = t_80;
uint8_t t_81;
int32_t t_82 = v7.f6;
uint8_t t_83 = (t_82 == 0);
switch (t_83) {
case INT64_C(1):
{
uint8_t t_84 = v16;
if (!t_84) {
t_84 = v17;
}
uint8_t t_85 = t_84;
if (!t_85) {
t_85 = v18;
}
t_81 = t_85;
break;
}
default: {
t_81 = v19;
break;
}
}
if (t_81) {
v8.f5 = 1;
}
} else {
if (v15) {
uint8_t t_86 = v16;
if (t_86) {
int32_t t_87 = v7.f5;
int32_t t_88 = v7.f6;
uint8_t t_89 = f__steady_input_flow(v0, t_87, t_88);
t_86 = t_89;
}
v19 = t_86;
} else {
if (v12) {
v8.f4 = 1;
}
}
S_input_flow_InputRun t_90 = f__reset_input_flow(v9);
v9 = t_90;
v9.f3 = v12;
}
if ((!v12)) {
v9.f7 = 0;
}
if (v16) {
v8.f1 = 1;
float t_91 = v8.f0.f0;
float t_92 = v11.f0;
float t_93 = v8.f0.f1;
float t_94 = v11.f1;
float t_95 = v8.f0.f2;
float t_96 = v11.f2;
v8.f0 = ((S_input_flow_InputAmount){ .f0 = (t_91 + t_92), .f1 = (t_93 + t_94), .f2 = (t_95 + t_96) });
}
if (v17) {
v8.f3 = 1;
}
if (v19) {
v8.f2 = 1;
}
uint8_t t_97 = v7.f7;
uint8_t t_98 = t_97;
if (t_98) {
t_98 = v15;
}
uint8_t t_99 = t_98;
if (t_99) {
uint8_t t_100 = v16;
if (!t_100) {
t_100 = v17;
}
uint8_t t_101 = t_100;
if (!t_101) {
t_101 = v18;
}
t_99 = t_101;
}
if (t_99) {
tn_arr * t_102 = v0->f14;
int32_t t_103 = v7.f2;
int64_t t_104 = (int64_t)t_103;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_102->len, 0)) tn_panic(1, 12448694766, t_104, t_102->len);
((tn_u8 *)t_102->p)[t_104] = 1;
}
int32_t t_105 = v7.f1;
int64_t t_106 = (int64_t)t_105;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_15, 0)) tn_panic(1, 12448694767, t_106, l_15);
((S_input_flow__Sum *)d_15)[t_106] = v8;
tn_arr * t_107 = v0->f6;
int64_t t_108 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)t_107->len, 0)) tn_panic(1, 12448694768, t_108, t_107->len);
((S_input_flow_InputRun *)t_107->p)[t_108] = v9;
}

}

return v3;
}
static inline int32_t f__action_input_flow(S_input_flow__Frame * v0, int32_t v1, S_input_flow__Sum v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, float v7) {
S_input_flow_InputAction v8;
S_input_flow_InputRun v9;
S_input_flow_InputAmount v10;
uint8_t v11;
uint8_t v12;
uint8_t v13;
uint8_t v14;
uint8_t v15;
uint8_t v16;
S_input_flow__Fired v17;
S_input_flow_InputState v18;
uint8_t v19;
uint8_t v20;
int32_t v21;
uint8_t v22;
uint8_t v23;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12448694775, t_2, t_1->len);
S_input_flow_InputAction t_3 = ((S_input_flow_InputAction *)t_1->p)[t_2];
v8 = t_3;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 12448694776, t_4, v3->len);
S_input_flow_InputRun t_5 = ((S_input_flow_InputRun *)v3->p)[t_4];
v9 = t_5;
S_input_flow_InputAmount t_6 = v2.f0;
tn_arr * t_7 = v0->f3;
int32_t t_8 = v8.f1;
int32_t t_9 = v8.f2;
S_input_flow_InputAmount t_10 = f_modify(t_6, t_7, t_8, t_9);
int32_t t_11 = v8.f0;
S_input_flow_InputAmount t_12 = f__shaped_input_flow(t_10, t_11);
v10 = t_12;
uint8_t t_13 = f__moved_input_flow(v10);
v11 = t_13;
int32_t t_14 = v8.f3;
int32_t t_15 = v8.f4;
tn_arr * t_16 = v0->f8;
uint8_t t_17 = f__open_input_flow(v0, t_14, t_15, t_16);
v12 = t_17;
uint8_t t_18 = v11;
if (t_18) {
t_18 = v12;
}
v13 = t_18;
uint8_t t_19 = v12;
if (t_19) {
uint8_t t_20 = v9.f7;
t_19 = (!t_20);
}
uint8_t t_21 = t_19;
if (t_21) {
uint8_t t_22 = v11;
if (t_22) {
uint8_t t_23 = v9.f3;
t_22 = (!t_23);
}
uint8_t t_24 = t_22;
if (!t_24) {
uint8_t t_25 = v2.f3;
uint8_t t_26 = t_25;
if (t_26) {
uint8_t t_27 = v2.f1;
uint8_t t_28 = (!t_27);
if (!t_28) {
t_28 = v11;
}
t_26 = t_28;
}
t_24 = t_26;
}
t_21 = t_24;
}
v14 = t_21;
uint8_t t_29 = v12;
if (t_29) {
uint8_t t_30 = v9.f7;
t_29 = (!t_30);
}
uint8_t t_31 = t_29;
if (t_31) {
t_31 = (!v11);
}
uint8_t t_32 = t_31;
if (t_32) {
uint8_t t_33 = v9.f3;
t_32 = t_33;
}
v15 = t_32;
uint8_t t_34 = v2.f2;
uint8_t t_35 = t_34;
if (t_35) {
uint8_t t_36 = v2.f1;
uint8_t t_37 = (!t_36);
if (!t_37) {
t_37 = v11;
}
t_35 = t_37;
}
v16 = t_35;
uint8_t t_38 = (!v12);
if (!t_38) {
uint8_t t_39 = v9.f7;
t_38 = t_39;
}
if (t_38) {
uint8_t t_40 = v12;
if (t_40) {
t_40 = v16;
}
uint8_t t_41 = t_40;
if (t_41) {
t_41 = v11;
}
uint8_t t_42 = t_41;
if (t_42) {
int32_t t_43 = v8.f3;
int32_t t_44 = v8.f4;
uint8_t t_45 = f__steady_input_flow(v0, t_43, t_44);
t_42 = t_45;
}
v16 = t_42;
S_input_flow_InputRun t_46 = f__reset_input_flow(v9);
v9 = t_46;
v9.f3 = v11;
} else {
int32_t t_47 = v8.f4;
if ((t_47 > 0)) {
int32_t t_48 = v8.f3;
int32_t t_49 = v8.f4;
uint8_t t_50 = v14;
if (t_50) {
t_50 = v15;
}
S_input_flow__Fired t_51 = f__fires(v0, t_48, t_49, v9, v11, v14, v15, t_50, v7);
v17 = t_51;
S_input_flow_InputRun t_52 = v17.f0;
v9 = t_52;
uint8_t t_53 = v2.f5;
uint8_t t_54 = t_53;
if (t_54) {
uint8_t t_55 = v17.f1;
t_54 = t_55;
}
v16 = t_54;
} else {
v9.f3 = v11;
if ((!v11)) {
v9.f0 = (0.0f);
v9.f4 = 0;
}
}
}
if ((!v11)) {
v9.f7 = 0;
}
int64_t t_56 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v4->len, 0)) tn_panic(1, 12448694802, t_56, v4->len);
S_input_flow_InputState t_57 = ((S_input_flow_InputState *)v4->p)[t_56];
v18 = t_57;
uint8_t t_58 = v9.f9;
uint8_t t_59 = t_58;
if (t_59) {
uint8_t t_60 = v18.f3;
t_59 = t_60;
}
v19 = t_59;
uint8_t t_61 = (!v13);
if (t_61) {
uint8_t t_62 = v2.f3;
t_61 = t_62;
}
uint8_t t_63 = t_61;
if (t_63) {
t_63 = v16;
}
v20 = t_63;
if ((!v12)) {
S_input_flow_InputAmount t_64 = f__none_input_flow();
v10 = t_64;
}
v21 = v6;
uint8_t t_65 = v13;
if (t_65) {
t_65 = (!v19);
}
uint8_t t_66 = t_65;
if (!t_66) {
t_66 = v20;
}
if (t_66) {
int64_t t_67 = (int64_t)v21;
float t_68 = v10.f0;
float t_69 = v10.f1;
float t_70 = v10.f2;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v5->len, 0)) tn_panic(1, 12448694808, t_67, v5->len);
((S_input_flow_InputEvent *)v5->p)[t_67] = ((S_input_flow_InputEvent){ .f0 = t_68, .f1 = t_69, .f2 = t_70, .f3 = v1, .f4 = 0 });
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v21, 1, &t_71), 0)) tn_panic(217, 12448694809, 0, 0);
v21 = t_71;
}
uint8_t t_72 = v16;
if (!t_72) {
t_72 = v13;
}
if (t_72) {
int64_t t_73 = (int64_t)v21;
float t_74 = v10.f0;
float t_75 = v10.f1;
float t_76 = v10.f2;
int32_t t_77;
uint8_t t_78 = v16;
switch (t_78) {
case INT64_C(1):
{
t_77 = 2;
break;
}
default: {
t_77 = 1;
break;
}
}
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v5->len, 0)) tn_panic(1, 12448694812, t_73, v5->len);
((S_input_flow_InputEvent *)v5->p)[t_73] = ((S_input_flow_InputEvent){ .f0 = t_74, .f1 = t_75, .f2 = t_76, .f3 = v1, .f4 = t_77 });
int32_t t_79; if (__builtin_expect(__builtin_add_overflow(v21, 1, &t_79), 0)) tn_panic(217, 12448694813, 0, 0);
v21 = t_79;
}
uint8_t t_80 = v9.f9;
uint8_t t_81 = t_80;
if (t_81) {
uint8_t t_82 = v18.f4;
t_81 = t_82;
}
v22 = t_81;
uint8_t t_83 = (!v13);
if (t_83) {
t_83 = v19;
}
uint8_t t_84 = t_83;
if (!t_84) {
t_84 = v20;
}
if (t_84) {
uint8_t t_85 = (!v12);
if (!t_85) {
uint8_t t_86 = v2.f4;
t_85 = t_86;
}
uint8_t t_87 = t_85;
if (!t_87) {
uint8_t t_88 = v9.f8;
t_87 = t_88;
}
uint8_t t_89 = t_87;
if (!t_89) {
uint8_t t_90 = v2.f6;
t_89 = (!t_90);
}
v23 = t_89;
int64_t t_91 = (int64_t)v21;
int32_t t_92;
uint8_t t_93 = (!v23);
if (t_93) {
uint8_t t_94 = v22;
if (!t_94) {
t_94 = v16;
}
t_93 = t_94;
}
uint8_t t_95 = t_93;
switch (t_95) {
case INT64_C(1):
{
t_92 = 3;
break;
}
default: {
t_92 = 4;
break;
}
}
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v5->len, 0)) tn_panic(1, 12448694818, t_91, v5->len);
((S_input_flow_InputEvent *)v5->p)[t_91] = ((S_input_flow_InputEvent){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = v1, .f4 = t_92 });
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(v21, 1, &t_96), 0)) tn_panic(217, 12448694819, 0, 0);
v21 = t_96;
}
int64_t t_97 = (int64_t)v1;
float t_98 = v10.f0;
float t_99 = v10.f1;
float t_100 = v10.f2;
uint8_t t_101 = v16;
if (!t_101) {
uint8_t t_102 = v13;
if (t_102) {
t_102 = v22;
}
t_101 = t_102;
}
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v4->len, 0)) tn_panic(1, 12448694821, t_97, v4->len);
((S_input_flow_InputState *)v4->p)[t_97] = ((S_input_flow_InputState){ .f0 = t_98, .f1 = t_99, .f2 = t_100, .f3 = v13, .f4 = t_101 });
v9.f8 = 0;
v9.f9 = 1;
int64_t t_103 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v3->len, 0)) tn_panic(1, 12448694824, t_103, v3->len);
((S_input_flow_InputRun *)v3->p)[t_103] = v9;
return v21;
}
static inline void f_set_input_flow(tn_arr * v0, int32_t v1, float v2) {
float v3;
S_input_flow_InputControl v4;
uint8_t v5;
uint8_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1;
uint8_t t_2 = ((v2 - v2) == (0.0f));
switch (t_2) {
case INT64_C(1):
{
t_1 = v2;
break;
}
default: {
t_1 = (0.0f);
break;
}
}
v3 = t_1;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 12448694833, t_3, v0->len);
S_input_flow_InputControl t_4 = ((S_input_flow_InputControl *)v0->p)[t_3];
v4 = t_4;
float t_5 = v4.f0;
float t_6 = fabsf(t_5);
v5 = (t_6 > (1e-5f));
float t_7 = fabsf(v3);
v6 = (t_7 > (1e-5f));
int64_t t_8 = (int64_t)v1;
uint8_t t_9 = v4.f1;
uint8_t t_10 = t_9;
if (!t_10) {
uint8_t t_11 = (!v5);
if (t_11) {
t_11 = v6;
}
t_10 = t_11;
}
uint8_t t_12 = v4.f2;
uint8_t t_13 = t_12;
if (!t_13) {
uint8_t t_14 = v5;
if (t_14) {
t_14 = (!v6);
}
t_13 = t_14;
}
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 12448694836, t_8, v0->len);
((S_input_flow_InputControl *)v0->p)[t_8] = ((S_input_flow_InputControl){ .f0 = v3, .f1 = t_10, .f2 = t_13, .f3 = 0 });
}
static inline void f_move_input_flow(tn_arr * v0, int32_t v1, float v2) {
S_input_flow_InputControl v3;
float v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if (((v2 - v2) != (0.0f))) {
return;
}
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 12448694847, t_1, v0->len);
S_input_flow_InputControl t_2 = ((S_input_flow_InputControl *)v0->p)[t_1];
v3 = t_2;
float t_3 = v3.f0;
v4 = (t_3 + v2);
int64_t t_4 = (int64_t)v1;
uint8_t t_5 = v3.f1;
uint8_t t_6 = t_5;
if (!t_6) {
float t_7 = v3.f0;
float t_8 = fabsf(t_7);
uint8_t t_9 = (!(t_8 > (1e-5f)));
if (t_9) {
float t_10 = fabsf(v4);
t_9 = (t_10 > (1e-5f));
}
t_6 = t_9;
}
uint8_t t_11 = v3.f2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 12448694849, t_4, v0->len);
((S_input_flow_InputControl *)v0->p)[t_4] = ((S_input_flow_InputControl){ .f0 = v4, .f1 = t_6, .f2 = t_11, .f3 = 1 });
}
static inline uint8_t f__russian_in(tn_str * v0) {
static const struct { int32_t len; char d[3]; } s_1 = { 2, { 114,117,0 } };
uint8_t t_2 = tn_starts(v0, ((tn_str *)&s_1));
return t_2;
}
static tn_str * f_role_word(tn_str * v0, tn_str * v1) {
int32_t v2;
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f215;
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
tn_arr * t_9 = t_8->f217;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 15955132435, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
t_5 = t_11;
break;
}
default: {
S_0globals * t_12 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_13 = t_12->f216;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 15955132435, t_14, t_13->len);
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
tn_arr * t_18 = tn_arr_new(2, 8, 15955132441);
#else
tn_arr * t_18 = tn_arr_new(2, 4, 15955132441);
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
tn_arr *t_47 = tn_arr_new(n_47, 8, 15955132450);
#else
tn_arr *t_47 = tn_arr_new(n_47, 4, 15955132450);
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
tn_str * t_3 = tn_replace(v0, ((tn_str *)&s_1), ((tn_str *)&s_2), 15955132454);
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 9,0 } };
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 32,0 } };
tn_str * t_6 = tn_replace(t_3, ((tn_str *)&s_4), ((tn_str *)&s_5), 15955132454);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 13,0 } };
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 32,0 } };
tn_str * t_9 = tn_replace(t_6, ((tn_str *)&s_7), ((tn_str *)&s_8), 15955132454);
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 32,0 } };
tn_arr * t_11 = tn_split(t_9, ((tn_str *)&s_10), 15955132454);
tn_arr *x_12 = t_11;
int64_t n_12 = x_12->len;
tn_str * *p_12 = x_12->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_12 = tn_arr_new(n_12, 8, 15955132454);
#else
tn_arr *t_12 = tn_arr_new(n_12, 4, 15955132454);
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
tn_arr * t_1 = tn_arr_new(0, 8, 15955132483);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15955132483);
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
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 15955132513, t_39, v3->len);
int32_t t_40 = (uint8_t)v3->d[t_39];
t_38 = (t_40 == 104);
}
uint8_t t_41 = t_38;
if (t_41) {
int64_t t_42 = (int64_t)1;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 15955132513, t_42, v3->len);
int32_t t_43 = (uint8_t)v3->d[t_42];
t_41 = (t_43 >= 49);
}
uint8_t t_44 = t_41;
if (t_44) {
int64_t t_45 = (int64_t)1;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v3->len, 0)) tn_panic(1, 15955132513, t_45, v3->len);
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 15955132520, t_5, l_4);
int32_t t_6 = (uint8_t)((char *)d_4)[t_5];
uint8_t t_7 = (t_6 < 48);
if (!t_7) {
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 15955132520, t_8, l_4);
int32_t t_9 = (uint8_t)((char *)d_4)[t_8];
t_7 = (t_9 > 57);
}
if (t_7) {
break;
}
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(10, v1, &t_10), 0)) tn_panic(217, 15955132521, 0, 0);
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 15955132521, t_11, l_4);
int32_t t_12 = (uint8_t)((char *)d_4)[t_11];
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_10, t_12, &t_13), 0)) tn_panic(217, 15955132521, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(t_13, 48, &t_14), 0)) tn_panic(217, 15955132521, 0, 0);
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
tn_arr * t_7 = tn_arr_new(5, 8, 15955132534);
#else
tn_arr * t_7 = tn_arr_new(5, 4, 15955132534);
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
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v6->len, 0)) tn_panic(1, 15955132548, t_37, v6->len);
int32_t t_38 = (uint8_t)v6->d[t_37];
uint8_t t_39 = (t_38 == 58);
if (!t_39) {
int64_t t_40 = ((int64_t)v8 - (int64_t)1);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v6->len, 0)) tn_panic(1, 15955132548, t_40, v6->len);
int32_t t_41 = (uint8_t)v6->d[t_40];
t_39 = (t_41 == 32);
}
t_36 = t_39;
}
if (!t_36) break;
v8 = (v8 - 1);
}


tn_str * t_42 = tn_slice(v6, 0, (int64_t)v8, 15955132549);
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
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v9->len, 0)) tn_panic(1, 15955132552, t_50, v9->len);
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
tn_arr * t_1 = tn_del_arr_fill(256, &(uint8_t){ 0 }, 1, 5176, 15955132589);
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5185, 15955132589);
tn_arr * t_3 = tn_del_arr_new(0, 0, 8, 5185, 15955132589);
tn_arr * t_4 = tn_del_arr_new(0, 0, 8, 5185, 15955132589);
tn_arr * t_5 = tn_del_arr_new(0, 0, 8, 5185, 15955132589);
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
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 15955132595, t_4, l_3);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_8), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_6; v2++) {
int64_t t_9 = (int64_t)v2;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 15955132604, t_10, l_7);
int32_t t_11 = (uint8_t)((char *)d_7)[t_10];
((tn_u8 *)d_8)[t_9] = t_11;
}
} else {
for (v2 = 0; v2 < t_6; v2++) {
tn_arr * t_12 = v0->f8;
int64_t t_13 = (int64_t)v2;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 15955132604, t_14, l_7);
int32_t t_15 = (uint8_t)((char *)d_7)[t_14];
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 15955132604, t_13, t_12->len);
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
tn_arr * t_8 = tn_del_arr_new(0, 0, 8, 5185, 15955132651);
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
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, t_7, &t_8), 0)) tn_panic(217, 15955132656, 0, 0);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 15955132661, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if ((t_9 == v1)) {
tn_arr * t_10 = v0->f12;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 15955132661, t_11, t_10->len);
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
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 15955132670, t_11, v4->len);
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
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 15955132676, t_30, t_29->len);
((int64_t *)t_29->p)[t_30] = v6;
tn_arr * t_31 = v0->f14;
int64_t t_32 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 15955132677, t_32, t_31->len);
((int64_t *)t_31->p)[t_32] = v9;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_33), 0)) tn_panic(217, 15955132678, 0, 0);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_34, l_35) && tn_fits(INT64_C(0), 0, t_34, l_36) && tn_fits(INT64_C(0), 0, t_34, l_37) && tn_fits(INT64_C(0), 0, t_34, l_38), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 15955132682, t_46, t_45->len);
int64_t t_47 = ((int64_t *)t_45->p)[t_46];
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 15955132682, t_44, t_43->len);
((int64_t *)t_43->p)[t_44] = t_47;
tn_arr * t_48 = v0->f12;
int64_t t_49 = (int64_t)v10;
tn_arr * t_50 = v0->f14;
int64_t t_51 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 15955132683, t_51, t_50->len);
int64_t t_52 = ((int64_t *)t_50->p)[t_51];
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 15955132683, t_49, t_48->len);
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
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_7), 0)) tn_panic(217, 15955132695, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, v3, &t_8), 0)) tn_panic(217, 15955132695, 0, 0);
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
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_9, (t_10 / 2), &t_11), 0)) tn_panic(217, 15955132716, 0, 0);
tn_arr * t_12 = tn_del_arr_fill(t_11, &(uint8_t){ 0 }, 1, 5176, 15955132716);
static const int32_t D_13[] = { 0, 2, 1, 0, 5176 };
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
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(2, v6, &t_19), 0)) tn_panic(217, 15955132725, 0, 0);
tn_arr * t_20 = tn_del_arr_fill(t_19, &(int64_t){ INT64_C(0) }, 8, 5185, 15955132725);
static const int32_t D_21[] = { 0, 2, 8, 0, 5185 };
tn_arr * t_22 = tn_keep_made(t_20, ks, D_21);
v8 = t_22;
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(2, v6, &t_23), 0)) tn_panic(217, 15955132726, 0, 0);
tn_arr * t_24 = tn_del_arr_fill(t_23, &(int64_t){ INT64_C(0) }, 8, 5185, 15955132726);
static const int32_t D_25[] = { 0, 2, 8, 0, 5185 };
tn_arr * t_26 = tn_keep_made(t_24, ks, D_25);
v9 = t_26;
int32_t t_27 = v0->f15;
int32_t t_28 = t_27;
int64_t l_29 = v8->len; void *d_29 = (void *)v8->p;
int64_t l_30 = v9->len; void *d_30 = (void *)v9->p;
tn_arr *r_31 = v0->f11; int64_t l_31 = r_31 ? r_31->len : 0; void *d_31 = r_31 ? r_31->p : 0;
tn_arr *r_32 = v0->f12; int64_t l_32 = r_32 ? r_32->len : 0; void *d_32 = r_32 ? r_32->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_28, l_29) && tn_fits(INT64_C(0), 0, t_28, l_31) && tn_fits(INT64_C(0), 0, t_28, l_30) && tn_fits(INT64_C(0), 0, t_28, l_32), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 15955132728, t_39, t_38->len);
int64_t t_40 = ((int64_t *)t_38->p)[t_39];
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_29, 0)) tn_panic(1, 15955132728, t_37, l_29);
((int64_t *)d_29)[t_37] = t_40;
int64_t t_41 = (int64_t)v10;
tn_arr * t_42 = v0->f12;
int64_t t_43 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 15955132729, t_43, t_42->len);
int64_t t_44 = ((int64_t *)t_42->p)[t_43];
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_30, 0)) tn_panic(1, 15955132729, t_41, l_30);
((int64_t *)d_30)[t_41] = t_44;
}

}

v0->f11 = v8;
v0->f12 = v9;
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(2, v6, &t_45), 0)) tn_panic(217, 15955132733, 0, 0);
tn_arr * t_46 = tn_del_arr_fill(t_45, &(int64_t){ INT64_C(0) }, 8, 5185, 15955132733);
static const int32_t D_47[] = { 0, 2, 8, 0, 5185 };
tn_arr * t_48 = tn_keep_made(t_46, ks, D_47);
v0->f13 = t_48;
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(2, v6, &t_49), 0)) tn_panic(217, 15955132734, 0, 0);
tn_arr * t_50 = tn_del_arr_fill(t_49, &(int64_t){ INT64_C(0) }, 8, 5185, 15955132734);
static const int32_t D_51[] = { 0, 2, 8, 0, 5185 };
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
tn_arr * t_17 = tn_arr_slice(t_15, 0, (int64_t)t_16, 1, 5176, 15955132756);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_23, l_24) && tn_fits(INT64_C(0), 0, t_23, l_25), 1), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 15955132761, t_29, t_28->len);
int64_t t_30 = ((int64_t *)t_28->p)[t_29];
if ((t_30 == v3)) {
tn_arr * t_31 = v0->f11;
int64_t t_32 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 15955132761, t_32, t_31->len);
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
struct c_mesh_reduce_931 c_mesh_reduce_931 = { p_5, o_5 };
if (tn_par(w_mesh_reduce_837, &c_mesh_reduce_931, sizeof c_mesh_reduce_931, n_5, 24, 0)) {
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
struct c_mesh_reduce_932 c_mesh_reduce_932 = { p_14, o_14 };
if (tn_par(w_mesh_reduce_838, &c_mesh_reduce_932, sizeof c_mesh_reduce_932, n_14, 84, 0)) {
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
struct c_mesh_reduce_933 c_mesh_reduce_933 = { p_12, o_12 };
if (tn_par(w_mesh_reduce_839, &c_mesh_reduce_933, sizeof c_mesh_reduce_933, n_12, 24, 0)) {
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
tn_arr * t_21 = tn_del_arr_fill(12, &(float){ (0.0f) }, 4, 5184, 16173236284);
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
tn_arr * t_3 = tn_del_arr_fill(12, &(float){ (0.0f) }, 4, 5184, 16173236302);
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
tn_arr * t_2 = tn_del_arr_new(0, 2, 4, 5184, 16173236325);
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
tn_arr * t_10 = tn_del_arr_new(0, 0, 8, 5185, 16173236330);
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
static tn_arr * f_places_ui_files(tn_str * v0) {
tn_str * v1;
tn_str * t_1;
static const struct { int32_t len; char d[11]; } s_2 = { 10, { 101,110,103,105,110,101,47,117,105,47,0 } };
uint8_t t_3 = tn_starts(v0, ((tn_str *)&s_2));
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[11]; } s_5 = { 10, { 101,110,103,105,110,101,47,117,105,47,0 } };
int32_t t_6 = ((tn_str *)&s_5)->len;
tn_str * t_7 = tn_slice(v0, t_6, INT64_MAX, 16190013445);
t_1 = t_7;
break;
}
default: {
tn_str * t_8;
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 117,105,47,0 } };
uint8_t t_10 = tn_starts(v0, ((tn_str *)&s_9));
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_12 = { 3, { 117,105,47,0 } };
int32_t t_13 = ((tn_str *)&s_12)->len;
tn_str * t_14 = tn_slice(v0, t_13, INT64_MAX, 16190013445);
t_8 = t_14;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
t_8 = ((tn_str *)&s_15);
break;
}
}
t_1 = t_8;
break;
}
}
v1 = t_1;
tn_arr * t_16;
static const struct { int32_t len; char d[1]; } s_17 = { 0, { 0 } };
uint8_t t_18 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_17)));
if (t_18) {
static const struct { int32_t len; char d[11]; } s_19 = { 10, { 101,110,103,105,110,101,47,117,105,47,0 } };
t_18 = ((uint8_t)!tn_streq(v0, ((tn_str *)&s_19)));
}
uint8_t t_20 = t_18;
if (t_20) {
static const struct { int32_t len; char d[4]; } s_21 = { 3, { 117,105,47,0 } };
t_20 = ((uint8_t)!tn_streq(v0, ((tn_str *)&s_21)));
}
uint8_t t_22 = t_20;
switch (t_22) {
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_23 = tn_arr_new(1, 8, 16190013446);
#else
tn_arr * t_23 = tn_arr_new(1, 4, 16190013446);
#endif
((tn_str * *)t_23->p)[0] = v0;
t_16 = t_23;
break;
}
default: {
static const struct { int32_t len; char d[4]; } s_24 = { 3, { 117,105,47,0 } };
tn_str * t_25 = tn_concat(((tn_str *)&s_24), v1);
static const struct { int32_t len; char d[11]; } s_26 = { 10, { 101,110,103,105,110,101,47,117,105,47,0 } };
tn_str * t_27 = tn_concat(((tn_str *)&s_26), v1);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_28 = tn_arr_new(2, 8, 16190013446);
#else
tn_arr * t_28 = tn_arr_new(2, 4, 16190013446);
#endif
((tn_str * *)t_28->p)[0] = t_25;
((tn_str * *)t_28->p)[1] = t_27;
t_16 = t_28;
break;
}
}
return t_16;
}
static inline uint8_t f__is_blank(int32_t v0) {
uint8_t t_1 = (v0 == 32);
if (!t_1) {
t_1 = (v0 == 9);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 == 13);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v0 == 10);
}
return t_3;
}
static tn_str * f_key_of_ui_files(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
v1 = 0;
int32_t t_1 = v0->len;
v2 = t_1;
for (;;) {
uint8_t t_2 = (v1 < v2);
if (t_2) {
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16190013458, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
uint8_t t_5 = f__is_blank(t_4);
t_2 = t_5;
}
if (!t_2) break;
v1 = (v1 + 1);
}


for (;;) {
uint8_t t_6 = (v2 > v1);
if (t_6) {
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_7), 0)) tn_panic(217, 16190013459, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 16190013459, t_8, v0->len);
int32_t t_9 = (uint8_t)v0->d[t_8];
uint8_t t_10 = f__is_blank(t_9);
t_6 = t_10;
}
if (!t_6) break;
v2 = (v2 - 1);
}


int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_11), 0)) tn_panic(217, 16190013460, 0, 0);
uint8_t t_12 = (t_11 < 2);
if (!t_12) {
int64_t t_13 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16190013460, t_13, v0->len);
int32_t t_14 = (uint8_t)v0->d[t_13];
t_12 = (t_14 != 64);
}
if (t_12) {
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
return ((tn_str *)&s_15);
}
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_16), 0)) tn_panic(217, 16190013461, 0, 0);
int32_t t_17 = v2;
int64_t l_18 = v0->len; void *d_18 = (void *)v0->d;
{
for (v3 = t_16; v3 < t_17; v3++) {
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_18, 0)) tn_panic(1, 16190013462, t_19, l_18);
int32_t t_20 = (uint8_t)((char *)d_18)[t_19];
v4 = t_20;
uint8_t t_21 = (v4 >= 97);
if (t_21) {
t_21 = (v4 <= 122);
}
uint8_t t_22 = t_21;
if (!t_22) {
uint8_t t_23 = (v4 >= 65);
if (t_23) {
t_23 = (v4 <= 90);
}
t_22 = t_23;
}
uint8_t t_24 = t_22;
if (!t_24) {
uint8_t t_25 = (v4 >= 48);
if (t_25) {
t_25 = (v4 <= 57);
}
t_24 = t_25;
}
uint8_t t_26 = t_24;
if (!t_26) {
t_26 = (v4 == 46);
}
uint8_t t_27 = t_26;
if (!t_27) {
t_27 = (v4 == 95);
}
uint8_t t_28 = t_27;
if (!t_28) {
t_28 = (v4 == 45);
}
if ((!t_28)) {
static const struct { int32_t len; char d[1]; } s_29 = { 0, { 0 } };
return ((tn_str *)&s_29);
}
}

}

int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_30), 0)) tn_panic(217, 16190013465, 0, 0);
tn_str * t_31 = tn_slice(v0, t_30, (int64_t)v2, 16190013465);
return t_31;
}
static inline S_input_flow_InputBinding f__binding_ui_layer(uint64_t v0, int32_t v1, int32_t v2, int32_t v3) {
return ((S_input_flow_InputBinding){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = 0, .f4 = v3, .f5 = 0, .f6 = 0, .f7 = 0 });
}
static inline S_input_flow_InputAction f__action_ui_layer(int32_t v0) {
return ((S_input_flow_InputAction){ .f0 = v0, .f1 = 0, .f2 = 0, .f3 = 0, .f4 = 0 });
}
static S_ui_layer__Swipe * f__swipe(void) {
S_input_flow_InputModifier v0;
S_input_flow_InputControl v1;
v0 = ((S_input_flow_InputModifier){ .f0 = (1.0f), .f1 = (1.0f), .f2 = (1.0f), .f3 = (0.0f), .f4 = 3, .f5 = 1, .f6 = 0, .f7 = 2 });
v1 = ((S_input_flow_InputControl){ .f0 = (0.0f), .f1 = 0, .f2 = 0, .f3 = 0 });
S_input_flow_InputAction t_1 = f__action_ui_layer(0);
S_input_flow_InputAction t_2 = f__action_ui_layer(2);
tn_arr * t_3 = tn_arr_new(2, sizeof(S_input_flow_InputAction), 16206790692);
((S_input_flow_InputAction *)t_3->p)[0] = t_1;
((S_input_flow_InputAction *)t_3->p)[1] = t_2;
tn_arr * t_4 = tn_arr_new(1, sizeof(S_input_flow_InputContext), 16206790693);
((S_input_flow_InputContext *)t_4->p)[0] = ((S_input_flow_InputContext){ .f0 = 0, .f1 = 3, .f2 = 0, .f3 = 1 });
S_input_flow_InputBinding t_5 = f__binding_ui_layer(UINT64_C(1), 0, 0, 0);
S_input_flow_InputBinding t_6 = f__binding_ui_layer(UINT64_C(2), 1, 1, 0);
S_input_flow_InputBinding t_7 = f__binding_ui_layer(UINT64_C(3), 1, 2, 1);
tn_arr * t_8 = tn_arr_new(3, sizeof(S_input_flow_InputBinding), 16206790694);
((S_input_flow_InputBinding *)t_8->p)[0] = t_5;
((S_input_flow_InputBinding *)t_8->p)[1] = t_6;
((S_input_flow_InputBinding *)t_8->p)[2] = t_7;
tn_arr * t_9 = tn_arr_new(1, sizeof(S_input_flow_InputModifier), 16206790695);
((S_input_flow_InputModifier *)t_9->p)[0] = v0;
tn_arr * t_10 = tn_arr_new(3, sizeof(S_input_flow_InputControl), 16206790696);
((S_input_flow_InputControl *)t_10->p)[0] = v1;
((S_input_flow_InputControl *)t_10->p)[1] = v1;
((S_input_flow_InputControl *)t_10->p)[2] = v1;
S_input_flow_InputRun t_11 = f__fresh_input_flow();
S_input_flow_InputRun t_12 = f__fresh_input_flow();
S_input_flow_InputRun t_13 = f__fresh_input_flow();
tn_arr * t_14 = tn_arr_new(3, sizeof(S_input_flow_InputRun), 16206790697);
((S_input_flow_InputRun *)t_14->p)[0] = t_11;
((S_input_flow_InputRun *)t_14->p)[1] = t_12;
((S_input_flow_InputRun *)t_14->p)[2] = t_13;
S_input_flow_InputRun t_15 = f__fresh_input_flow();
S_input_flow_InputRun t_16 = f__fresh_input_flow();
tn_arr * t_17 = tn_arr_new(2, sizeof(S_input_flow_InputRun), 16206790698);
((S_input_flow_InputRun *)t_17->p)[0] = t_15;
((S_input_flow_InputRun *)t_17->p)[1] = t_16;
tn_arr * t_18 = tn_arr_fill(2, (S_input_flow_InputState[]){ ((S_input_flow_InputState){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = 0, .f4 = 0 }) }, sizeof(S_input_flow_InputState), 16206790699);
tn_arr * t_19 = tn_arr_fill(8, (S_input_flow_InputEvent[]){ ((S_input_flow_InputEvent){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = 0, .f4 = 0 }) }, sizeof(S_input_flow_InputEvent), 16206790700);
S_ui_layer__Swipe * t_20 = tn_alloc(sizeof(S_ui_layer__Swipe));
t_20->f0 = t_3;
t_20->f1 = t_4;
t_20->f2 = t_8;
t_20->f3 = t_9;
t_20->f4 = t_10;
t_20->f5 = t_14;
t_20->f6 = t_17;
t_20->f7 = t_18;
t_20->f8 = t_19;
t_20->f9 = (0.0f);
t_20->f10 = (0.0f);
return t_20;
}
static void f__step_ui_layer(S_ui_layer__Swipe * v0, float v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
tn_arr * t_2 = v0->f1;
tn_arr * t_3 = v0->f2;
tn_arr * t_4 = v0->f3;
tn_arr * t_5 = tn_arr_new(0, sizeof(S_input_flow_InputTrigger), 16206790706);
tn_arr * t_6 = v0->f4;
tn_arr * t_7 = v0->f5;
tn_arr * t_8 = v0->f6;
tn_arr * t_9 = v0->f7;
tn_arr * t_10 = v0->f8;
tn_ks = ks; tn_ksd = 0;
int32_t t_11 = f_frame_input_flow(t_1, t_2, t_3, t_4, t_5, t_6, t_7, t_8, t_9, t_10, v1);
}
static void f__down_ui_layer(S_ui_layer__Swipe * v0, float v1, float v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v0->f9 = v1;
v0->f10 = v2;
tn_arr * t_1 = v0->f4;
tn_ks = ks; tn_ksd = 0;
f_set_input_flow(t_1, 0, (1.0f));
tn_ks = ks; tn_ksd = 0;
f__step_ui_layer(v0, (0.0f));
}
static void f__follow_ui_layer(S_ui_layer__Swipe * v0, float v1, float v2, int32_t v3, float v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v3 != 10)) {
tn_arr * t_1 = v0->f4;
float t_2 = v0->f9;
tn_ks = ks; tn_ksd = 0;
f_move_input_flow(t_1, 1, (v1 - t_2));
tn_arr * t_3 = v0->f4;
float t_4 = v0->f10;
tn_ks = ks; tn_ksd = 0;
f_move_input_flow(t_3, 2, (v2 - t_4));
}
v0->f9 = v1;
v0->f10 = v2;
if ((v3 != 8)) {
tn_arr * t_5 = v0->f4;
tn_ks = ks; tn_ksd = 0;
f_set_input_flow(t_5, 0, (0.0f));
}
tn_ks = ks; tn_ksd = 0;
f__step_ui_layer(v0, v4);
}
static S_ui_layer_Layer * f_layer_ui_layer(void * v0) {
S_ui_keyboard_Keyboard * v1;
S_ui_layer_Layer * v2;
S_ui_keyboard_Keyboard * t_1 = f__layouts(v0);
v1 = t_1;
S_ui_layer__Swipe * t_2 = f__swipe();
tn_arr * t_3 = f_fresh_ui_touch();
int32_t t_4 = f_first_ui_keyboard(v1);
S_ui_layer_Layer * t_5 = tn_alloc(sizeof(S_ui_layer_Layer));
t_5->f0 = v0;
t_5->f1 = t_2;
t_5->f2 = t_3;
t_5->f3 = INT64_C(-1);
t_5->f4 = 0;
t_5->f5 = (0.0f);
t_5->f6 = (0.0f);
t_5->f7 = (0.0);
t_5->f8 = (-1.0);
t_5->f9 = 0;
t_5->f10 = INT64_C(0);
t_5->f11 = v1;
t_5->f12 = ((S_ui_keyboard_KeyboardState){ .f0 = (-1.0), .f1 = t_4, .f2 = 0, .f3 = 0, .f4 = 0 });
t_5->f13 = INT64_C(0);
t_5->f14 = 0;
t_5->f15 = 0;
t_5->f16 = 0;
t_5->f17 = 0;
t_5->f18 = (0.0f);
v2 = t_5;
f__show_keys(v2);
return v2;
}
static S_ui_keyboard_Keyboard * f__layouts(void * v0) {
tn_arr * v1;
tn_enum * v2;
S_game_rows_Doc * v3;
static const struct { int32_t len; char d[24]; } s_1 = { 23, { 101,110,103,105,110,101,47,117,105,47,107,101,121,98,111,97,114,100,46,106,115,111,110,0 } };
tn_str * t_2 = f_file_ui_tree(v0, ((tn_str *)&s_1));
tn_arr * t_3 = f_bytes_of_game_data(t_2);
v1 = t_3;
tn_enum * t_4 = f_open_game_rows(v1);
v2 = t_4;
tn_enum * t_5 = v2;
switch (t_5->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_afaa0ee1 *)t_5)->f0;
#else
v3 = ((V_a6654ce4 *)t_5)->f0;
#endif
S_ui_keyboard_Keyboard * t_6 = f_open_ui_keyboard(v3);
return t_6;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
int32_t t_7 = v1->len;
if ((t_7 > 0)) {
static const struct { int32_t len; char d[16]; } s_8 = { 15, { 107,101,121,98,111,97,114,100,46,106,115,111,110,58,32,0 } };
tn_str * t_9 = f_fault_game_data(v1);
tn_str * t_10 = tn_concat(((tn_str *)&s_8), t_9);
f_log_ui_tree(v0, t_10);
}
tn_arr * t_11 = tn_del_arr_new(0, 0, 1, 5176, 16206790758);
tn_arr * t_12 = tn_arr_new(1, sizeof(S_game_data_TextSpot), 16206790758);
((S_game_data_TextSpot *)t_12->p)[0] = ((S_game_data_TextSpot){ .f0 = 0, .f1 = 0, .f2 = 0, .f3 = 0 });
S_game_rows_Doc * t_13 = tn_alloc(sizeof(S_game_rows_Doc));
t_13->f0 = v1;
t_13->f1 = t_11;
t_13->f2 = t_12;
S_ui_keyboard_Keyboard * t_14 = f_open_ui_keyboard(t_13);
return t_14;
}
static inline int64_t f__sum_ui_layer(int64_t v0, tn_str * v1) {
int64_t v2;
int32_t v3;
int32_t t_1 = v1->len;
v2 = ((v0 ^ ((int64_t)((int64_t)t_1))) * INT64_C(1099511628211));
int32_t t_2 = v1->len;
int32_t t_3 = t_2;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->d;
{
for (v3 = 0; v3 < t_3; v3++) {
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 16206790765, t_5, l_4);
int32_t t_6 = (uint8_t)((char *)d_4)[t_5];
v2 = ((v2 ^ ((int64_t)((int64_t)t_6))) * INT64_C(1099511628211));
}

}

return v2;
}
static void f__show_keys(S_ui_layer_Layer * v0) {
tn_arr * v1;
int64_t v2;
S_ui_keyboard_KeyboardKey * v3;
S_ui_keyboard_KeyboardKey * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_ui_keyboard_Keyboard * t_2 = v0->f11;
S_ui_keyboard_KeyboardState t_3 = v0->f12;
tn_arr * t_4 = f_keys(t_2, t_3);
v1 = t_4;
v2 = INT64_C(1);
tn_arr * t_5 = v1;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v3 = ((S_ui_keyboard_KeyboardKey * *)t_5->p)[it_5];
int32_t t_7 = v3->f0;
tn_str * t_8 = v3->f1;
int64_t t_9 = f__sum_ui_layer(((v2 * INT64_C(31)) + ((int64_t)((int64_t)t_7))), t_8);
tn_str * t_10 = v3->f2;
int64_t t_11 = f__sum_ui_layer(t_9, t_10);
tn_str * t_12 = v3->f3;
int64_t t_13 = f__sum_ui_layer(t_11, t_12);
v2 = t_13;
}


int64_t t_14 = v0->f13;
if ((v2 == t_14)) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
v0->f13 = v2;
void * t_15 = v0->f0;
f_begin_keys(t_15);
tn_arr * t_16 = v1;
int32_t t_17 = t_16->len;
for (int64_t it_16 = 0; it_16 < t_17; it_16++) {
v4 = ((S_ui_keyboard_KeyboardKey * *)t_16->p)[it_16];
void * t_18 = v0->f0;
int32_t t_19 = v4->f0;
tn_str * t_20 = v4->f1;
tn_str * t_21 = v4->f2;
f_add_key(t_18, t_19, t_20, t_21);
}


void * t_22 = v0->f0;
f_end_keys(t_22);
tn_release(mark); tn_del_out(dr_1);
}
static void f__tap(S_ui_layer_Layer * v0, int32_t v1) {
void * t_1 = v0->f0;
uint8_t t_2 = f_key_ui_tree(t_1, v1, 0, 1);
void * t_3 = v0->f0;
uint8_t t_4 = f_key_ui_tree(t_3, v1, 0, 0);
}
static void f__press_key(S_ui_layer_Layer * v0, int32_t v1) {
tn_str * v2;
uint8_t v3;
S_ui_keyboard_KeyboardKey * v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v2 = ((tn_str *)&s_1);
v3 = 0;
S_ui_keyboard_Keyboard * t_2 = v0->f11;
S_ui_keyboard_KeyboardState t_3 = v0->f12;
tn_arr * t_4 = f_keys(t_2, t_3);
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v4 = ((S_ui_keyboard_KeyboardKey * *)t_5->p)[it_5];
int32_t t_7 = v4->f0;
uint8_t t_8 = (t_7 == v1);
if (t_8) {
t_8 = (v1 >= 0);
}
uint8_t t_9 = t_8;
if (t_9) {
t_9 = (!v3);
}
if (t_9) {
tn_str * t_10 = v4->f3;
v2 = t_10;
v3 = 1;
}
}


if ((!v3)) {
return;
}
tn_str * t_11 = v2;
static const struct { int32_t len; char d[7]; } s_12 = { 6, { 123,98,97,99,107,125,0 } };
static const struct { int32_t len; char d[8]; } s_13 = { 7, { 123,101,110,116,101,114,125,0 } };
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 123,108,101,102,116,125,0 } };
static const struct { int32_t len; char d[8]; } s_15 = { 7, { 123,114,105,103,104,116,125,0 } };
static const struct { int32_t len; char d[8]; } s_16 = { 7, { 123,115,112,97,99,101,125,0 } };
static const struct { int32_t len; char d[7]; } s_17 = { 6, { 123,104,105,100,101,125,0 } };
if (tn_streq(t_11, ((tn_str *)&s_12))) {
f__tap(v0, 69);
} else
if (tn_streq(t_11, ((tn_str *)&s_13))) {
f__tap(v0, 72);
} else
if (tn_streq(t_11, ((tn_str *)&s_14))) {
f__tap(v0, 90);
} else
if (tn_streq(t_11, ((tn_str *)&s_15))) {
f__tap(v0, 92);
} else
if (tn_streq(t_11, ((tn_str *)&s_16))) {
void * t_18 = v0->f0;
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 32,0 } };
f_write_ui_tree(t_18, ((tn_str *)&s_19));
} else
if (tn_streq(t_11, ((tn_str *)&s_17))) {
void * t_20 = v0->f0;
int64_t t_21 = f_focus_ui_tree(t_20);
v5 = t_21;
if ((v5 != INT64_C(0))) {
void * t_22 = v0->f0;
f_blur_ui_tree(t_22, v5);
}
v0->f15 = 0;
} else
if (1) {
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
uint8_t t_24 = ((uint8_t)!tn_streq(v2, ((tn_str *)&s_23)));
if (t_24) {
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 16206790806, t_25, v2->len);
int32_t t_26 = (uint8_t)v2->d[t_25];
t_24 = (t_26 != 123);
}
if (t_24) {
void * t_27 = v0->f0;
f_write_ui_tree(t_27, v2);
}
} else
__builtin_unreachable();
S_ui_keyboard_Keyboard * t_28 = v0->f11;
S_ui_keyboard_KeyboardState t_29 = v0->f12;
void * t_30 = v0->f0;
double t_31 = f_time_ui_tree(t_30);
S_ui_keyboard_KeyboardState t_32 = f_press_ui_keyboard(t_28, t_29, v2, t_31);
v0->f12 = t_32;
f__show_keys(v0);
}
static inline uint8_t f__is_field(void * v0, int64_t v1, uint8_t v2) {
tn_str * v3;
tn_str * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
if ((v1 == INT64_C(0))) {
uint8_t t_2 = 0;
tn_release(mark); tn_del_out(dr_1); return t_2;
}
tn_str * t_3 = f_tag(v0, v1);
v3 = t_3;
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 116,101,120,116,97,114,101,97,0 } };
if (((uint8_t)tn_streq(v3, ((tn_str *)&s_4)))) {
uint8_t t_5 = 1;
tn_release(mark); tn_del_out(dr_1); return t_5;
}
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 105,110,112,117,116,0 } };
if (((uint8_t)!tn_streq(v3, ((tn_str *)&s_6)))) {
uint8_t t_7 = 0;
tn_release(mark); tn_del_out(dr_1); return t_7;
}
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 116,121,112,101,0 } };
tn_str * t_9 = f_attribute_ui_tree(v0, v1, ((tn_str *)&s_8));
v4 = t_9;
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
uint8_t t_11 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_10)));
if (!t_11) {
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 116,101,120,116,0 } };
t_11 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_12)));
}
uint8_t t_13 = t_11;
if (!t_13) {
static const struct { int32_t len; char d[9]; } s_14 = { 8, { 112,97,115,115,119,111,114,100,0 } };
t_13 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_14)));
}
uint8_t t_15 = t_13;
if (!t_15) {
uint8_t t_16 = v2;
if (t_16) {
static const struct { int32_t len; char d[7]; } s_17 = { 6, { 115,101,97,114,99,104,0 } };
uint8_t t_18 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_17)));
if (!t_18) {
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 101,109,97,105,108,0 } };
t_18 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_19)));
}
uint8_t t_20 = t_18;
if (!t_20) {
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 110,117,109,98,101,114,0 } };
t_20 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_21)));
}
t_16 = t_20;
}
t_15 = t_16;
}
uint8_t t_22 = t_15;
tn_release(mark); tn_del_out(dr_1); return t_22;
}
static void f__move_board(S_ui_layer_Layer * v0, int64_t v1) {
tn_arr * v2;
uint8_t v3;
uint8_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_new(0, 2, 4, 5184, 16206790823);
((float *)t_2->p)[0] = (0.0f);
((float *)t_2->p)[1] = (0.0f);
v2 = t_2;
void * t_3 = v0->f0;
f_screen_ui_tree(t_3, v2);
uint8_t t_4 = v0->f15;
uint8_t t_5 = t_4;
if (t_5) {
void * t_6 = v0->f0;
void * t_7 = v0->f0;
int64_t t_8 = f_focus_ui_tree(t_7);
uint8_t t_9 = f__is_field(t_6, t_8, 0);
t_5 = (!t_9);
}
if (t_5) {
v0->f15 = 0;
}
float t_10 = v0->f18;
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16206790827, t_11, v2->len);
float t_12 = ((float *)v2->p)[t_11];
v3 = ((uint8_t)tn_lt_f32((t_12 * (0.55f)), t_10));
uint8_t t_13 = v0->f15;
uint8_t t_14 = v0->f16;
v4 = (t_13 != t_14);
uint8_t t_15 = v0->f17;
uint8_t t_16 = (v3 == t_15);
if (t_16) {
t_16 = (!v4);
}
if (t_16) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
v0->f17 = v3;
uint8_t t_17 = v0->f15;
v0->f16 = t_17;
uint8_t t_18 = v4;
if (t_18) {
uint8_t t_19 = v0->f16;
t_18 = t_19;
}
if (t_18) {
v0->f12.f3 = 0;
v0->f12.f4 = 0;
f__show_keys(v0);
}
void * t_20 = v0->f0;
uint8_t t_21 = v0->f16;
f_show_board(t_20, t_21, v3);
uint8_t t_22 = v4;
if (t_22) {
uint8_t t_23 = v0->f16;
t_22 = t_23;
}
uint8_t t_24 = t_22;
if (t_24) {
t_24 = (v1 != INT64_C(0));
}
if (t_24) {
void * t_25 = v0->f0;
f_to_front_ui_tree(t_25, v1);
}
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f__can_scroll(void * v0, int64_t v1, uint8_t v2) {
int32_t v3;
tn_arr * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f_flows_ui_tree(v0, v1);
v3 = t_2;
int32_t t_3;
uint8_t t_4 = v2;
switch (t_4) {
case INT64_C(1):
{
t_3 = (v3 / 4);
break;
}
default: {
t_3 = (v3 % 4);
break;
}
}
uint8_t t_5 = f_scrolls(t_3);
if ((!t_5)) {
uint8_t t_6 = 0;
tn_release(mark); tn_del_out(dr_1); return t_6;
}
tn_arr * t_7 = tn_del_arr_fill(12, &(float){ (0.0f) }, 4, 5184, 16206790846);
v4 = t_7;
f_places_ui_tree(v0, v1, v4);
uint8_t t_8;
uint8_t t_9 = v2;
switch (t_9) {
case INT64_C(1):
{
int64_t t_10 = (int64_t)11;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v4->len, 0)) tn_panic(1, 16206790848, t_10, v4->len);
float t_11 = ((float *)v4->p)[t_10];
int64_t t_12 = (int64_t)9;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v4->len, 0)) tn_panic(1, 16206790848, t_12, v4->len);
float t_13 = ((float *)v4->p)[t_12];
t_8 = ((uint8_t)tn_lt_f32((t_13 + (0.5f)), t_11));
break;
}
default: {
int64_t t_14 = (int64_t)10;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v4->len, 0)) tn_panic(1, 16206790848, t_14, v4->len);
float t_15 = ((float *)v4->p)[t_14];
int64_t t_16 = (int64_t)8;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v4->len, 0)) tn_panic(1, 16206790848, t_16, v4->len);
float t_17 = ((float *)v4->p)[t_16];
t_8 = ((uint8_t)tn_lt_f32((t_17 + (0.5f)), t_15));
break;
}
}
uint8_t t_18 = t_8;
tn_release(mark); tn_del_out(dr_1); return t_18;
}
static inline int64_t f__box_around(void * v0, int64_t v1, uint8_t v2) {
int64_t v3;
v3 = v1;
for (;;) {
uint8_t t_1 = (v3 != INT64_C(0));
if (t_1) {
uint8_t t_2 = f__can_scroll(v0, v3, v2);
t_1 = (!t_2);
}
if (!t_1) break;
int64_t t_3 = f_parent_ui_tree(v0, v3);
v3 = t_3;
}


return v3;
}
static inline uint8_t f__owns_drag(void * v0, int64_t v1) {
int64_t v2;
tn_str * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v2 = v1;
char *m_2 = tn_mark();
int64_t dr_3 = tn_del_in();
for (;;) { tn_release(m_2); tn_del_round(dr_3);
if (!(v2 != INT64_C(0))) break;
tn_str * t_4 = f_tag(v0, v2);
v3 = t_4;
static const struct { int32_t len; char d[18]; } s_5 = { 17, { 115,99,114,111,108,108,98,97,114,118,101,114,116,105,99,97,108,0 } };
uint8_t t_6 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_5)));
if (!t_6) {
static const struct { int32_t len; char d[20]; } s_7 = { 19, { 115,99,114,111,108,108,98,97,114,104,111,114,105,122,111,110,116,97,108,0 } };
t_6 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_7)));
}
uint8_t t_8 = t_6;
if (!t_8) {
static const struct { int32_t len; char d[9]; } s_9 = { 8, { 116,101,120,116,97,114,101,97,0 } };
t_8 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_9)));
}
uint8_t t_10 = t_8;
if (!t_10) {
static const struct { int32_t len; char d[7]; } s_11 = { 6, { 115,101,108,101,99,116,0 } };
t_10 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_11)));
}
uint8_t t_12 = t_10;
if (!t_12) {
uint8_t t_13 = f_drags_ui_tree(v0, v2);
t_12 = t_13;
}
if (t_12) {
uint8_t t_14 = 1;
tn_release(mark); tn_del_out(dr_1); return t_14;
}
static const struct { int32_t len; char d[6]; } s_15 = { 5, { 105,110,112,117,116,0 } };
uint8_t t_16 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_15)));
if (t_16) {
static const struct { int32_t len; char d[7]; } s_17 = { 6, { 98,117,116,116,111,110,0 } };
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 115,117,98,109,105,116,0 } };
static const struct { int32_t len; char d[9]; } s_19 = { 8, { 99,104,101,99,107,98,111,120,0 } };
static const struct { int32_t len; char d[6]; } s_20 = { 5, { 114,97,100,105,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_21 = tn_arr_new(4, 8, 16206790863);
#else
tn_arr * t_21 = tn_arr_new(4, 4, 16206790863);
#endif
((tn_str * *)t_21->p)[0] = ((tn_str *)&s_17);
((tn_str * *)t_21->p)[1] = ((tn_str *)&s_18);
((tn_str * *)t_21->p)[2] = ((tn_str *)&s_19);
((tn_str * *)t_21->p)[3] = ((tn_str *)&s_20);
static const struct { int32_t len; char d[5]; } s_22 = { 4, { 116,121,112,101,0 } };
tn_str * t_23 = f_attribute_ui_tree(v0, v2, ((tn_str *)&s_22));
int32_t t_24 = (int32_t)tn_index_str(t_21, (int64_t)t_23);
t_16 = (t_24 < 0);
}
if (t_16) {
uint8_t t_25 = 1;
tn_release(mark); tn_del_out(dr_1); return t_25;
}
int64_t t_26 = f_parent_ui_tree(v0, v2);
v2 = t_26;
}
tn_release(m_2); tn_del_round(dr_3);
 tn_del_out(dr_3);
uint8_t t_27 = 0;
tn_release(mark); tn_del_out(dr_1); return t_27;
}
static inline uint8_t f__within_ui_layer(void * v0, int64_t v1, int64_t v2) {
int64_t v3;
v3 = v1;
for (;;) {
uint8_t t_1 = (v3 != INT64_C(0));
if (t_1) {
t_1 = (v3 != v2);
}
if (!t_1) break;
int64_t t_2 = f_parent_ui_tree(v0, v3);
v3 = t_2;
}


return (v3 != INT64_C(0));
}
static inline int32_t f__phase_ui_layer(S_ui_layer_Layer * v0) {
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16206790875, t_2, t_1->len);
double t_3 = ((double *)t_1->p)[t_2];
int32_t t_4 = tn_f2i32(t_3);
return t_4;
}
static void f__rest_ui_layer(S_ui_layer_Layer * v0) {
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16206790878, t_2, t_1->len);
((double *)t_1->p)[t_2] = ((double)0);
f__stop_ui_layer(v0);
}
static void f__stop_ui_layer(S_ui_layer_Layer * v0) {
int32_t t_1 = f__phase_ui_layer(v0);
if ((t_1 == 3)) {
tn_arr * t_2 = v0->f2;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16206790883, t_3, t_2->len);
((double *)t_2->p)[t_3] = ((double)0);
}
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16206790884, t_5, t_4->len);
((double *)t_4->p)[t_5] = (0.0);
tn_arr * t_6 = v0->f2;
int64_t t_7 = ((int64_t)6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16206790885, t_7, t_6->len);
((double *)t_6->p)[t_7] = (0.0);
}
static inline uint8_t f__scroll(S_ui_layer_Layer * v0) {
int64_t v1;
float v2;
tn_arr * v3;
float v4;
float v5;
uint8_t v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_watched(t_2, 1);
v1 = t_3;
if ((v1 == INT64_C(0))) {
uint8_t t_4 = 0;
tn_release(mark); tn_del_out(dr_1); return t_4;
}
void * t_5 = v0->f0;
float t_6 = f_scale_ui_tree(t_5);
v2 = t_6;
tn_arr * t_7 = tn_del_arr_fill(12, &(float){ (0.0f) }, 4, 5184, 16206790893);
v3 = t_7;
void * t_8 = v0->f0;
f_places_ui_tree(t_8, v1, v3);
float t_9 = v0->f5;
tn_arr * t_10 = v0->f2;
int64_t t_11 = (int64_t)8;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16206790895, t_11, t_10->len);
double t_12 = ((double *)t_10->p)[t_11];
float t_13 = tn_max_f32((t_9 - (((float)t_12) * v2)), (0.0f));
int64_t t_14 = (int64_t)10;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 16206790895, t_14, v3->len);
float t_15 = ((float *)v3->p)[t_14];
int64_t t_16 = (int64_t)8;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 16206790895, t_16, v3->len);
float t_17 = ((float *)v3->p)[t_16];
float t_18 = tn_max_f32((t_15 - t_17), (0.0f));
float t_19 = tn_min_f32(t_13, t_18);
v4 = t_19;
float t_20 = v0->f6;
tn_arr * t_21 = v0->f2;
int64_t t_22 = ((int64_t)8 + (int64_t)1);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16206790896, t_22, t_21->len);
double t_23 = ((double *)t_21->p)[t_22];
float t_24 = tn_max_f32((t_20 - (((float)t_23) * v2)), (0.0f));
int64_t t_25 = (int64_t)11;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16206790896, t_25, v3->len);
float t_26 = ((float *)v3->p)[t_25];
int64_t t_27 = (int64_t)9;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16206790896, t_27, v3->len);
float t_28 = ((float *)v3->p)[t_27];
float t_29 = tn_max_f32((t_26 - t_28), (0.0f));
float t_30 = tn_min_f32(t_24, t_29);
v5 = t_30;
float t_31 = v0->f5;
float t_32 = (v4 - t_31);
float t_33 = fabsf(t_32);
uint8_t t_34 = (t_33 > (0.01f));
if (!t_34) {
float t_35 = v0->f6;
float t_36 = (v5 - t_35);
float t_37 = fabsf(t_36);
t_34 = (t_37 > (0.01f));
}
v6 = t_34;
v0->f5 = v4;
v0->f6 = v5;
void * t_38 = v0->f0;
f_scroll_ui_tree(t_38, v1, v4, v5);
uint8_t t_39 = v6;
tn_release(mark); tn_del_out(dr_1); return t_39;
}
static void f__glide_ui_layer(S_ui_layer_Layer * v0) {
double v1;
float v2;
void * t_1 = v0->f0;
double t_2 = f_time_ui_tree(t_1);
v1 = t_2;
float t_3;
double t_4 = v0->f8;
uint8_t t_5 = ((uint8_t)tn_lt_f64(t_4, (0.0)));
switch (t_5) {
case INT64_C(1):
{
t_3 = (0.0f);
break;
}
default: {
double t_6 = v0->f8;
double t_7 = tn_min_f64((0.1), (v1 - t_6));
t_3 = ((float)t_7);
break;
}
}
v2 = t_3;
v0->f8 = v1;
int32_t t_8 = f__phase_ui_layer(v0);
if ((t_8 != 3)) {
return;
}
void * t_9 = v0->f0;
int64_t t_10 = f_watched(t_9, 1);
if ((t_10 == INT64_C(0))) {
f__stop_ui_layer(v0);
return;
}
tn_arr * t_11 = v0->f2;
f_step_ui_touch(t_11, v2);
uint8_t t_12 = f__scroll(v0);
uint8_t t_13 = (!t_12);
if (t_13) {
t_13 = ((uint8_t)tn_lt_f32((0.0f), v2));
}
if (t_13) {
f__stop_ui_layer(v0);
}
}
static inline uint8_t f__touch_begins(S_ui_layer_Layer * v0, int64_t v1, float v2, float v3, int32_t v4, int32_t v5) {
void * v6;
double v7;
int64_t v8;
int64_t v9;
int64_t v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
void * t_1 = v0->f0;
v6 = t_1;
int64_t t_2 = v0->f3;
if ((t_2 != INT64_C(-1))) {
return 0;
}
double t_3 = f_time_ui_tree(v6);
v7 = t_3;
uint8_t t_4 = f_move_ui_tree(v6, v4, v5, 0);
int64_t t_5 = f_hover(v6);
v8 = t_5;
int64_t t_6 = f_watched(v6, 1);
v9 = t_6;
int32_t t_7 = f__phase_ui_layer(v0);
uint8_t t_8 = (t_7 == 3);
if (t_8) {
t_8 = (v9 != INT64_C(0));
}
uint8_t t_9 = t_8;
if (t_9) {
uint8_t t_10 = f__within_ui_layer(v6, v8, v9);
t_9 = t_10;
}
if (t_9) {
tn_arr * t_11 = v0->f2;
uint8_t t_12 = f_begin_ui_touch(t_11, v7);
v0->f4 = t_12;
uint8_t t_13 = v0->f4;
if (t_13) {
f_leave_ui_tree(v6);
v0->f3 = v1;
f_watch_ui_tree(v6, 0, v8);
S_ui_layer__Swipe * t_14 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f__down_ui_layer(t_14, v2, v3);
v0->f7 = v7;
return 1;
}
}
f__rest_ui_layer(v0);
v0->f4 = 0;
uint8_t t_15 = f_press_ui_tree(v6, 0, 0);
if (t_15) {
f_leave_ui_tree(v6);
int64_t t_16 = f_focus_ui_tree(v6);
v10 = t_16;
uint8_t t_17 = f__is_field(v6, v10, 1);
if (t_17) {
f_blur_ui_tree(v6, v10);
}
return 0;
}
v0->f3 = v1;
int64_t t_18;
uint8_t t_19 = (v8 != INT64_C(0));
if (t_19) {
uint8_t t_20 = f__owns_drag(v6, v8);
t_19 = (!t_20);
}
uint8_t t_21 = t_19;
switch (t_21) {
case INT64_C(1):
{
t_18 = v8;
break;
}
default: {
t_18 = ((int64_t)INT64_C(0));
break;
}
}
f_watch_ui_tree(v6, 0, t_18);
f_watch_ui_tree(v6, 1, INT64_C(0));
tn_arr * t_22 = v0->f2;
uint8_t t_23 = f_begin_ui_touch(t_22, v7);
S_ui_layer__Swipe * t_24 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f__down_ui_layer(t_24, v2, v3);
v0->f7 = v7;
return 1;
}
static inline uint8_t f__take_box(S_ui_layer_Layer * v0, uint8_t v1) {
void * v2;
uint8_t v3;
int64_t v4;
int64_t v5;
tn_arr * v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
v2 = t_2;
tn_arr * t_3 = v0->f2;
int64_t t_4 = ((int64_t)4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16206790956, t_4, t_3->len);
double t_5 = ((double *)t_3->p)[t_4];
float t_6 = ((float)t_5);
float t_7 = fabsf(t_6);
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16206790956, t_9, t_8->len);
double t_10 = ((double *)t_8->p)[t_9];
float t_11 = ((float)t_10);
float t_12 = fabsf(t_11);
v3 = (t_7 >= t_12);
int64_t t_13 = f_watched(v2, 0);
v4 = t_13;
int64_t t_14 = f__box_around(v2, v4, v3);
v5 = t_14;
if ((v5 == INT64_C(0))) {
int64_t t_15 = f__box_around(v2, v4, (!v3));
v5 = t_15;
}
if ((v5 == INT64_C(0))) {
uint8_t t_16 = 0;
tn_release(mark); tn_del_out(dr_1); return t_16;
}
f_watch_ui_tree(v2, 1, v5);
tn_arr * t_17 = tn_del_arr_new(0, 2, 4, 5184, 16206790962);
((float *)t_17->p)[0] = (0.0f);
((float *)t_17->p)[1] = (0.0f);
v6 = t_17;
f_scrolled(v2, v5, v6);
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v6->len, 0)) tn_panic(1, 16206790964, t_18, v6->len);
float t_19 = ((float *)v6->p)[t_18];
v0->f5 = t_19;
int64_t t_20 = (int64_t)1;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v6->len, 0)) tn_panic(1, 16206790965, t_20, v6->len);
float t_21 = ((float *)v6->p)[t_20];
v0->f6 = t_21;
if (v1) {
f_leave_ui_tree(v2);
uint8_t t_22 = f_release_ui_tree(v2, 0, 0);
}
uint8_t t_23 = f__scroll(v0);
uint8_t t_24 = 1;
tn_release(mark); tn_del_out(dr_1); return t_24;
}
static inline uint8_t f__touch_goes_on(S_ui_layer_Layer * v0, int32_t v1, int64_t v2, float v3, float v4, int32_t v5, int32_t v6) {
void * v7;
double v8;
S_input_flow_InputState v9;
int32_t v10;
uint8_t v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
void * t_1 = v0->f0;
v7 = t_1;
int64_t t_2 = v0->f3;
uint8_t t_3 = (t_2 == INT64_C(-1));
if (!t_3) {
int64_t t_4 = v0->f3;
t_3 = (v2 != t_4);
}
if (t_3) {
return 0;
}
double t_5 = f_time_ui_tree(v7);
v8 = t_5;
S_ui_layer__Swipe * t_6 = v0->f1;
double t_7 = v0->f7;
double t_8 = tn_max_f64((v8 - t_7), (0.0));
tn_ks = ks; tn_ksd = 0;
f__follow_ui_layer(t_6, v3, v4, v1, ((float)t_8));
v0->f7 = v8;
S_ui_layer__Swipe * t_9 = v0->f1;
tn_arr * t_10 = t_9->f7;
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16206790980, t_11, t_10->len);
S_input_flow_InputState t_12 = ((S_input_flow_InputState *)t_10->p)[t_11];
v9 = t_12;
int32_t t_13 = f__phase_ui_layer(v0);
v10 = t_13;
uint8_t t_14 = v0->f4;
uint8_t t_15 = (!t_14);
if (t_15) {
t_15 = (v10 != 2);
}
v11 = t_15;
uint8_t t_16 = (v10 == 1);
if (!t_16) {
t_16 = (v10 == 2);
}
if (t_16) {
tn_arr * t_17 = v0->f2;
float t_18 = v9.f0;
float t_19 = v9.f1;
f_move_ui_touch(t_17, t_18, t_19, v8);
if ((v10 == 2)) {
uint8_t t_20 = f__scroll(v0);
} else {
int32_t t_21 = f__phase_ui_layer(v0);
if ((t_21 == 2)) {
uint8_t t_22 = f__take_box(v0, v11);
if (t_22) {
v11 = 0;
} else {
f__rest_ui_layer(v0);
}
}
}
}
if ((v1 == 8)) {
if (v11) {
uint8_t t_23 = f_move_ui_tree(v7, v5, v6, 0);
}
return 1;
}
v0->f3 = INT64_C(-1);
int32_t t_24 = f__phase_ui_layer(v0);
uint8_t t_25 = (t_24 == 2);
if (t_25) {
t_25 = (v1 == 9);
}
if (t_25) {
tn_arr * t_26 = v0->f2;
uint8_t t_27 = f_end_ui_touch(t_26, v8);
} else {
int32_t t_28 = f__phase_ui_layer(v0);
if ((t_28 != 3)) {
f__rest_ui_layer(v0);
}
}
if (v11) {
uint8_t t_29 = f_move_ui_tree(v7, v5, v6, 0);
uint8_t t_30 = f_release_ui_tree(v7, 0, 0);
}
f_leave_ui_tree(v7);
v0->f4 = 0;
return 1;
}
static inline int32_t f_key_of_ui_layer(int32_t v0) {
uint8_t t_1 = (v0 >= 1);
if (t_1) {
t_1 = (v0 < 27);
}
if (t_1) {
return (11 + v0);
}
uint8_t t_2 = (v0 >= 27);
if (t_2) {
t_2 = (v0 < 37);
}
if (t_2) {
return (v0 - 25);
}
uint8_t t_3 = (v0 >= 37);
if (t_3) {
t_3 = (v0 < 60);
}
if (t_3) {
S_0globals * t_4 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_5 = t_4->f221;
int64_t t_6 = ((int64_t)v0 - (int64_t)37);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16206791027, t_6, t_5->len);
int32_t t_7 = ((int32_t *)t_5->p)[t_6];
return t_7;
}
uint8_t t_8 = (v0 >= 60);
if (t_8) {
t_8 = (v0 < 72);
}
if (t_8) {
return (v0 + 47);
}
int32_t t_9;
uint8_t t_10 = (v0 >= 72);
if (t_10) {
t_10 = (v0 < 83);
}
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
S_0globals * t_12 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_13 = t_12->f222;
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(v0, 72, &t_14), 0)) tn_panic(217, 16206791029, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16206791029, t_15, t_13->len);
int32_t t_16 = ((int32_t *)t_13->p)[t_15];
t_9 = t_16;
break;
}
default: {
t_9 = 0;
break;
}
}
return t_9;
}
static inline int32_t f__mods(int32_t v0) {
return (((v0 & 12) | ((v0 >> (1 & 31)) & 1)) | (((int32_t)((uint32_t)v0 << (1 & 31))) & 2));
}
static inline uint8_t f_has_field_ui_layer(void * v0) {
int64_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f_focus_ui_tree(v0);
v1 = t_2;
uint8_t t_3 = (v1 != INT64_C(0));
if (t_3) {
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 105,110,112,117,116,0 } };
static const struct { int32_t len; char d[9]; } s_5 = { 8, { 116,101,120,116,97,114,101,97,0 } };
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 115,101,108,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(3, 8, 16206791037);
#else
tn_arr * t_7 = tn_arr_new(3, 4, 16206791037);
#endif
((tn_str * *)t_7->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_7->p)[1] = ((tn_str *)&s_5);
((tn_str * *)t_7->p)[2] = ((tn_str *)&s_6);
tn_str * t_8 = f_tag(v0, v1);
int32_t t_9 = (int32_t)tn_index_str(t_7, (int64_t)t_8);
t_3 = (t_9 >= 0);
}
uint8_t t_10 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_10;
}
static inline uint8_t f__hear_ui_layer(S_ui_layer_Layer * v0, S_ui_layer_Happened v1) {
void * v2;
float v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
void * t_1 = v0->f0;
v2 = t_1;
float t_2 = f_scale_ui_tree(v2);
v3 = t_2;
float t_3 = v1.f3;
int32_t t_4 = tn_f2i32((t_3 * v3));
v4 = t_4;
float t_5 = v1.f4;
int32_t t_6 = tn_f2i32((t_5 * v3));
v5 = t_6;
int32_t t_7 = v1.f1;
int32_t t_8 = f__mods(t_7);
v6 = t_8;
int32_t t_9 = v1.f0;
int32_t t_10 = t_9;
switch (t_10) {
case INT64_C(2):
{
uint8_t t_11 = f_move_ui_tree(v2, v4, v5, v6);
return (!t_11);
break;
}
case INT64_C(0):
{
uint8_t t_12 = f_move_ui_tree(v2, v4, v5, v6);
int64_t t_13 = v1.f2;
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16206791056, t_13, 4);
uint8_t t_14 = f_press_ui_tree(v2, ((int32_t)t_13), v6);
return (!t_14);
break;
}
case INT64_C(1):
{
uint8_t t_15 = f_move_ui_tree(v2, v4, v5, v6);
int64_t t_16 = v1.f2;
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 16206791060, t_16, 4);
uint8_t t_17 = f_release_ui_tree(v2, ((int32_t)t_16), v6);
return (!t_17);
break;
}
case INT64_C(3):
{
f__stop_ui_layer(v0);
float t_18 = v1.f3;
float t_19 = v1.f4;
uint8_t t_20 = f_wheel(v2, (- t_18), (- t_19), v6);
return (!t_20);
break;
}
case INT64_C(7):
{
int64_t t_21 = v1.f2;
float t_22 = v1.f3;
float t_23 = v1.f4;
tn_ks = ks; tn_ksd = 0;
uint8_t t_24 = f__touch_begins(v0, t_21, t_22, t_23, v4, v5);
return t_24;
break;
}
case INT64_C(8):
{
int32_t t_25 = v1.f0;
int64_t t_26 = v1.f2;
float t_27 = v1.f3;
float t_28 = v1.f4;
tn_ks = ks; tn_ksd = 0;
uint8_t t_29 = f__touch_goes_on(v0, t_25, t_26, t_27, t_28, v4, v5);
return t_29;
break;
}
case INT64_C(9):
{
int32_t t_30 = v1.f0;
int64_t t_31 = v1.f2;
float t_32 = v1.f3;
float t_33 = v1.f4;
tn_ks = ks; tn_ksd = 0;
uint8_t t_34 = f__touch_goes_on(v0, t_30, t_31, t_32, t_33, v4, v5);
return t_34;
break;
}
case INT64_C(10):
{
int32_t t_35 = v1.f0;
int64_t t_36 = v1.f2;
float t_37 = v1.f3;
float t_38 = v1.f4;
tn_ks = ks; tn_ksd = 0;
uint8_t t_39 = f__touch_goes_on(v0, t_35, t_36, t_37, t_38, v4, v5);
return t_39;
break;
}
case INT64_C(4):
{
int64_t t_40 = v1.f2;
uint8_t t_41 = (t_40 != INT64_C(0));
if (t_41) {
int64_t t_42 = v1.f2;
if (__builtin_expect((int32_t)t_42 != t_42, 0)) tn_panic(17, 16206791070, t_42, 4);
int32_t t_43 = f_key_of_ui_layer(((int32_t)t_42));
uint8_t t_44 = f_key_ui_tree(v2, t_43, v6, 1);
uint8_t t_45 = (!t_44);
if (!t_45) {
uint8_t t_46 = f_has_field_ui_layer(v2);
t_45 = t_46;
}
t_41 = t_45;
}
return t_41;
break;
}
case INT64_C(5):
{
int64_t t_47 = v1.f2;
uint8_t t_48 = (t_47 != INT64_C(0));
if (t_48) {
int64_t t_49 = v1.f2;
if (__builtin_expect((int32_t)t_49 != t_49, 0)) tn_panic(17, 16206791071, t_49, 4);
int32_t t_50 = f_key_of_ui_layer(((int32_t)t_49));
uint8_t t_51 = f_key_ui_tree(v2, t_50, v6, 0);
uint8_t t_52 = (!t_51);
if (!t_52) {
uint8_t t_53 = f_has_field_ui_layer(v2);
t_52 = t_53;
}
t_48 = t_52;
}
return t_48;
break;
}
case INT64_C(6):
{
int64_t t_54 = v1.f2;
uint8_t t_55 = (t_54 >= INT64_C(32));
if (t_55) {
int64_t t_56 = v1.f2;
t_55 = (t_56 != INT64_C(127));
}
uint8_t t_57 = t_55;
if (t_57) {
int64_t t_58 = v1.f2;
uint8_t t_59 = f_letter(v2, t_58);
t_57 = (!t_59);
}
uint8_t t_60 = t_57;
if (!t_60) {
uint8_t t_61 = f_has_field_ui_layer(v2);
t_60 = t_61;
}
return t_60;
break;
}
case INT64_C(13):
{
S_ui_layer__Swipe * t_62 = v0->f1;
tn_arr * t_63 = t_62->f4;
tn_ks = ks; tn_ksd = 0;
f_set_input_flow(t_63, 0, (0.0f));
S_ui_layer__Swipe * t_64 = v0->f1;
tn_ks = ks; tn_ksd = 0;
f__step_ui_layer(t_64, (0.0f));
f__rest_ui_layer(v0);
v0->f3 = INT64_C(-1);
v0->f4 = 0;
f_leave_ui_tree(v2);
break;
}
default: {
break;
}
}
return 0;
}
static void f__follow_field(S_ui_layer_Layer * v0) {
void * v1;
int64_t v2;
float v3;
tn_arr * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
v1 = t_2;
int64_t t_3 = f_focus_ui_tree(v1);
v2 = t_3;
uint8_t t_4 = f__is_field(v1, v2, 1);
if ((!t_4)) {
v2 = INT64_C(0);
}
uint8_t t_5 = (v2 != INT64_C(0));
if (t_5) {
int64_t t_6 = v0->f10;
uint8_t t_7 = (v2 != t_6);
if (!t_7) {
uint8_t t_8 = f_is_typing(v1);
t_7 = (!t_8);
}
t_5 = t_7;
}
if (t_5) {
float t_9 = f_scale_ui_tree(v1);
v3 = t_9;
tn_arr * t_10 = tn_del_arr_fill(12, &(float){ (0.0f) }, 4, 5184, 16206791093);
v4 = t_10;
f_places_ui_tree(v1, v2, v4);
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v4->len, 0)) tn_panic(1, 16206791095, t_11, v4->len);
float t_12 = ((float *)v4->p)[t_11];
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v4->len, 0)) tn_panic(1, 16206791095, t_13, v4->len);
float t_14 = ((float *)v4->p)[t_13];
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16206791095, t_15, v4->len);
float t_16 = ((float *)v4->p)[t_15];
int64_t t_17 = (int64_t)3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v4->len, 0)) tn_panic(1, 16206791095, t_17, v4->len);
float t_18 = ((float *)v4->p)[t_17];
f_start_typing(v1, (t_12 / v3), (t_14 / v3), (t_16 / v3), (t_18 / v3));
} else {
uint8_t t_19 = (v2 == INT64_C(0));
if (t_19) {
int64_t t_20 = v0->f10;
t_19 = (t_20 != INT64_C(0));
}
if (t_19) {
f_stop_typing(v1);
}
}
v0->f10 = v2;
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f_hear_ui_layer(S_ui_layer_Layer * v0, S_ui_layer_Happened v1) {
int64_t v2;
uint8_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1.f0;
if ((t_1 == 15)) {
void * t_2 = v0->f0;
int64_t t_3 = f_focus_ui_tree(t_2);
v2 = t_3;
uint8_t t_4 = (v2 != INT64_C(0));
if (t_4) {
int64_t t_5 = v0->f10;
t_4 = (v2 == t_5);
}
if (t_4) {
void * t_6 = v0->f0;
f_blur_ui_tree(t_6, v2);
}
v0->f10 = INT64_C(0);
return 0;
}
tn_ks = ks; tn_ksd = 0;
uint8_t t_7 = f__hear_ui_layer(v0, v1);
v3 = t_7;
f__follow_field(v0);
return v3;
}
static void f_frame_ui_layer(S_ui_layer_Layer * v0, int32_t v1, int32_t v2, float v3, int64_t v4) {
int32_t v5;
int64_t v6;
void * t_1 = v0->f0;
f_resize_ui_tree(t_1, v1, v2, v3);
f__move_board(v0, v4);
f__glide_ui_layer(v0);
void * t_2 = v0->f0;
int32_t t_3 = f_documents_ui_tree(t_2);
int32_t t_4 = t_3;
{
for (v5 = 0; v5 < t_4; v5++) {
void * t_5 = v0->f0;
int64_t t_6 = f_document_ui_tree(t_5, v5);
v6 = t_6;
if ((v6 != INT64_C(0))) {
void * t_7 = v0->f0;
static const struct { int32_t len; char d[4]; } s_8 = { 3, { 114,116,108,0 } };
uint8_t t_9 = v0->f9;
f_set_class(t_7, v6, ((tn_str *)&s_8), t_9);
}
}

}

void * t_10 = v0->f0;
f_update_ui_tree(t_10);
f__follow_field(v0);
}
static inline int64_t f_call_ui_layer(S_ui_layer_Layer * v0, uint8_t v1, int64_t v2, int64_t v3, float v4, float v5, void * v6, int32_t v7) {
int64_t v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v8 = INT64_C(0);
tn_side sv0; tn_side_enter(&sv0);
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
{
for (v9 = 0; v9 < 1; v9++) { tn_release(m_1); tn_del_round(dr_2);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int64_t t_3 = f__call_ui_layer(v0, v1, v2, v3, v4, v5, v6, v7);
v8 = t_3;
}
tn_release(m_1); tn_del_round(dr_2);
}
tn_side_exit(&sv0); tn_del_out(dr_2);
return v8;
}
static inline int64_t f__call_ui_layer(S_ui_layer_Layer * v0, uint8_t v1, int64_t v2, int64_t v3, float v4, float v5, void * v6, int32_t v7) {
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
int64_t t_2 = (v2 >> (8 & 63));
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 16206791137, t_2, 4);
tn_ks = ks; tn_ksd = 0;
uint8_t t_3 = f_hear_ui_layer(v0, ((S_ui_layer_Happened){ .f0 = ((int32_t)(v2 & INT64_C(255))), .f1 = ((int32_t)t_2), .f2 = v3, .f3 = v4, .f4 = v5 }));
int64_t t_4 = f_yes_gpu(t_3);
return t_4;
break;
}
case INT64_C(1):
{
int64_t t_5 = (v2 & INT64_C(4294967295));
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 16206791138, t_5, 4);
int64_t t_6 = (v2 >> (32 & 63));
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16206791138, t_6, 4);
f_frame_ui_layer(v0, ((int32_t)t_5), ((int32_t)t_6), v4, v3);
break;
}
case INT64_C(2):
{
v0->f14 = (v2 != INT64_C(0));
uint8_t t_7 = v0->f14;
if ((!t_7)) {
v0->f15 = 0;
}
break;
}
case INT64_C(3):
{
S_ui_keyboard_Keyboard * t_8 = v0->f11;
tn_arr * t_9 = f_bytes_at(v6, v7);
tn_str * t_10 = tn_str_bytes(t_9);
int32_t t_11 = f_of_language(t_8, t_10);
v8 = t_11;
if ((v8 >= 0)) {
v0->f12.f1 = v8;
f__show_keys(v0);
}
break;
}
case INT64_C(4):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16206791150, v2, 4);
tn_ks = ks; tn_ksd = 0;
f__press_key(v0, ((int32_t)v2));
break;
}
case INT64_C(5):
{
uint8_t t_12 = v0->f14;
v0->f15 = t_12;
v0->f18 = v5;
break;
}
case INT64_C(6):
{
v0->f15 = 0;
break;
}
case INT64_C(7):
{
v0->f9 = (v2 != INT64_C(0));
break;
}
case INT64_C(8):
{
int32_t t_13 = f__phase_ui_layer(v0);
int64_t t_14 = f_yes_gpu((t_13 >= 2));
return t_14;
break;
}
case INT64_C(9):
{
uint8_t t_15 = v0->f16;
int64_t t_16 = f_yes_gpu(t_15);
return t_16;
break;
}
default: __builtin_unreachable();
}
return INT64_C(0);
}
static inline tn_str * f__name_ui_tree(void * v0, int32_t v1, int64_t v2, int64_t v3) { return tn_from_cstr(x_nemi_gpu_name(v0, v1, v2, v3)); }
static inline tn_str * f__word_ui_tree(void * v0, int32_t v1, int64_t v2, tn_str * v3) { char b3[64]; char *s3 = tn_cstr_at(v3, b3, 3); return tn_from_cstr(x_nemi_gpu_word(v0, v1, v2, s3)); }
static inline int64_t f__tell_ui_tree(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_str * v4) { char b4[64]; char *s4 = tn_cstr_at(v4, b4, 4); return x_nemi_gpu_tell(v0, v1, v2, v3, s4); }
static inline int32_t f_documents_ui_tree(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 0, INT64_C(0), INT64_C(0));
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21374173242, t_1, 4);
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
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21374173252, t_1, 4);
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
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21374173286, t_1, 4);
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
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21374173309, t_1, 4);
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
if (__builtin_expect((int32_t)t_1 != t_1, 0)) tn_panic(17, 21374173322, t_1, 4);
v3 = ((int32_t)t_1);
tn_arr * t_2 = tn_del_arr_fill(v3, &(int64_t){ INT64_C(0) }, 8, 5185, 21374173323);
v4 = t_2;
int32_t t_3 = v3;
int64_t l_4 = v4->len; void *d_4 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_3; v5++) {
int64_t t_5 = (int64_t)v5;
int64_t t_6 = f_ask_gpu(v0, 25, INT64_C(0), ((int64_t)((int64_t)v5)));
((int64_t *)d_4)[t_5] = t_6;
}
} else {
for (v5 = 0; v5 < t_3; v5++) {
int64_t t_7 = (int64_t)v5;
int64_t t_8 = f_ask_gpu(v0, 25, INT64_C(0), ((int64_t)((int64_t)v5)));
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_4, 0)) tn_panic(1, 21374173324, t_7, l_4);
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
static inline uint8_t f_move_ui_tree(void * v0, int32_t v1, int32_t v2, int32_t v3) {
int64_t t_1 = f_ask_gpu(v0, 28, ((int64_t)((int64_t)v1)), ((((int64_t)((int64_t)v2)) * INT64_C(256)) + ((int64_t)((int64_t)v3))));
return (t_1 != INT64_C(0));
}
static inline uint8_t f_press_ui_tree(void * v0, int32_t v1, int32_t v2) {
int64_t t_1 = f_ask_gpu(v0, 29, ((int64_t)((int64_t)v1)), ((int64_t)((int64_t)v2)));
return (t_1 != INT64_C(0));
}
static inline uint8_t f_release_ui_tree(void * v0, int32_t v1, int32_t v2) {
int64_t t_1 = f_ask_gpu(v0, 30, ((int64_t)((int64_t)v1)), ((int64_t)((int64_t)v2)));
return (t_1 != INT64_C(0));
}
static inline uint8_t f_wheel(void * v0, float v1, float v2, int32_t v3) {
int64_t t_1 = f__two_ui_tree(v1, v2);
int64_t t_2 = f_ask_gpu(v0, 31, t_1, ((int64_t)((int64_t)v3)));
return (t_2 != INT64_C(0));
}
static void f_leave_ui_tree(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 32, INT64_C(0), INT64_C(0));
}
static inline uint8_t f_key_ui_tree(void * v0, int32_t v1, int32_t v2, uint8_t v3) {
int64_t t_1 = f_yes_gpu(v3);
int64_t t_2 = f_ask_gpu(v0, 33, ((int64_t)((int64_t)v1)), ((((int64_t)((int64_t)v2)) * INT64_C(2)) + t_1));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_letter(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 34, v1, INT64_C(0));
return (t_1 != INT64_C(0));
}
static void f_write_ui_tree(void * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f__tell_ui_tree(v0, 35, INT64_C(0), INT64_C(0), v1);
tn_release(mark); tn_del_out(dr_1);
}
static void f_blur_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 36, v1, INT64_C(0));
}
static inline int64_t f__two_ui_tree(float v0, float v1) {
int64_t t_1 = f_bits_gpu(v0);
int64_t t_2 = f_bits_gpu(v1);
return (t_1 | ((int64_t)((uint64_t)t_2 << (32 & 63))));
}
static void f_scroll_ui_tree(void * v0, int64_t v1, float v2, float v3) {
int64_t t_1 = f__two_ui_tree(v2, v3);
int64_t t_2 = f_ask_gpu(v0, 37, v1, t_1);
}
static void f_scrolled(void * v0, int64_t v1, tn_arr * v2) {
void * t_1 = f_inside_floats(v2, INT64_C(0));
int64_t t_2 = f_data_at(v0, 47, v1, INT64_C(0), t_1, INT64_C(8));
}
static inline uint8_t f_drags_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 38, v1, INT64_C(0));
return (t_1 != INT64_C(0));
}
static void f_watch_ui_tree(void * v0, int32_t v1, int64_t v2) {
int64_t t_1 = f_ask_gpu(v0, 39, ((int64_t)((int64_t)v1)), v2);
}
static inline int64_t f_watched(void * v0, int32_t v1) {
int64_t t_1 = f_ask_gpu(v0, 40, ((int64_t)((int64_t)v1)), INT64_C(0));
return t_1;
}
static void f_to_front_ui_tree(void * v0, int64_t v1) {
int64_t t_1 = f_ask_gpu(v0, 41, v1, INT64_C(0));
}
static void f_set_class(void * v0, int64_t v1, tn_str * v2, uint8_t v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f_yes_gpu(v3);
int64_t t_3 = f__tell_ui_tree(v0, 42, v1, t_2, v2);
tn_release(mark); tn_del_out(dr_1);
}
static void f_resize_ui_tree(void * v0, int32_t v1, int32_t v2, float v3) {
int64_t t_1 = f_bits_gpu(v3);
int64_t t_2 = f_ask_gpu(v0, 43, (((int64_t)((int64_t)v1)) | ((int64_t)((uint64_t)((int64_t)((int64_t)v2)) << (32 & 63)))), t_1);
}
static void f_update_ui_tree(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 44, INT64_C(0), INT64_C(0));
}
static tn_str * f_file_ui_tree(void * v0, tn_str * v1) {
tn_str * t_1 = f__word_ui_tree(v0, 45, INT64_C(0), v1);
return t_1;
}
static void f_log_ui_tree(void * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f__tell_ui_tree(v0, 46, INT64_C(0), INT64_C(0), v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline double f_time_ui_tree(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 60, INT64_C(0), INT64_C(0));
return (((double)t_1) / (1000000.0));
}
static inline float f_scale_ui_tree(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 61, INT64_C(0), INT64_C(0));
float t_2 = f_number_gpu(t_1);
return t_2;
}
static void f_start_typing(void * v0, float v1, float v2, float v3, float v4) {
int64_t t_1 = f__two_ui_tree(v1, v2);
int64_t t_2 = f__two_ui_tree(v3, v4);
int64_t t_3 = f_ask_gpu(v0, 62, t_1, t_2);
}
static void f_stop_typing(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 62, INT64_C(-1), INT64_C(-1));
}
static inline uint8_t f_is_typing(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 63, INT64_C(0), INT64_C(0));
return (t_1 != INT64_C(0));
}
static void f_begin_keys(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 64, INT64_C(0), INT64_C(0));
}
static void f_add_key(void * v0, int32_t v1, tn_str * v2, tn_str * v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f__tell_ui_tree(v0, 65, ((int64_t)((int64_t)v1)), INT64_C(0), v2);
int64_t t_3 = f__tell_ui_tree(v0, 66, INT64_C(0), INT64_C(0), v3);
tn_release(mark); tn_del_out(dr_1);
}
static void f_end_keys(void * v0) {
int64_t t_1 = f_ask_gpu(v0, 64, INT64_C(1), INT64_C(0));
}
static void f_show_board(void * v0, uint8_t v1, uint8_t v2) {
int64_t t_1 = f_yes_gpu(v1);
int64_t t_2 = f_yes_gpu(v2);
int64_t t_3 = f_ask_gpu(v0, 67, t_1, t_2);
}
static S_ui_keyboard_Keyboard * f_open_ui_keyboard(S_game_rows_Doc * v0) {
S_game_rows_Object * v1;
S_game_rows_Object * v2;
S_game_rows_Object * v3;
tn_arr * v4;
int32_t v5;
tn_str * v6;
S_game_rows_At v7;
uint8_t v8;
tn_arr * v9;
tn_str * v10;
S_game_rows_At v11;
tn_arr * v12;
S_game_rows_Object * t_1 = f_object_of(v0, ((S_game_rows_At){ .f0 = 0 }));
v1 = t_1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 110,97,109,101,115,0 } };
S_game_rows_Object * t_3 = f_below_game_rows(v1, ((tn_str *)&s_2));
v2 = t_3;
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 108,97,121,111,117,116,115,0 } };
S_game_rows_Object * t_5 = f_below_game_rows(v1, ((tn_str *)&s_4));
v3 = t_5;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(0, 8, 21424504866);
#else
tn_arr * t_6 = tn_arr_new(0, 4, 21424504866);
#endif
v4 = t_6;
tn_arr * t_7 = v3->f1;
int32_t t_8 = t_7->len;
int32_t t_9 = t_8;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v5 = 0; v5 < t_9; v5++) { tn_release(m_10); tn_del_round(dr_11);
tn_arr * t_12 = v3->f1;
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 21424504868, t_13, t_12->len);
int32_t t_14 = ((int32_t *)t_12->p)[t_13];
tn_str * t_15 = f_text_of_game_rows(v0, t_14);
v6 = t_15;
tn_arr * t_16 = v3->f2;
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 21424504869, t_17, t_16->len);
S_game_rows_At t_18 = ((S_game_rows_At *)t_16->p)[t_17];
v7 = t_18;
int32_t t_19 = f_kind_of_game_rows(v0, v7);
v8 = (t_19 == 5);
S_game_rows_At t_20 = f_get_game_rows(v2, v6);
tn_str * t_21 = f_word_game_rows(v0, t_20, v6);
S_game_rows_At t_22;
uint8_t t_23 = v8;
switch (t_23) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 107,101,121,115,0 } };
S_game_rows_At t_25 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_24));
t_22 = t_25;
break;
}
default: {
t_22 = v7;
break;
}
}
tn_arr * t_26 = f__lines_ui_keyboard(v0, t_22);
tn_arr * t_27;
uint8_t t_28 = v8;
switch (t_28) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 115,104,105,102,116,0 } };
S_game_rows_At t_30 = f_value_of_game_rows(v0, v7, ((tn_str *)&s_29));
tn_arr * t_31 = f__lines_ui_keyboard(v0, t_30);
t_27 = t_31;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(0, 8, 21424504873);
#else
tn_arr * t_32 = tn_arr_new(0, 4, 21424504873);
#endif
t_27 = t_32;
break;
}
}
S_ui_keyboard__Layout * t_33 = tn_alloc(sizeof(S_ui_keyboard__Layout));
t_33->f0 = v6;
t_33->f1 = t_21;
t_33->f2 = t_26;
t_33->f3 = t_27;
#if __SIZEOF_POINTER__ == 8
static const int32_t D_34[] = { 0, 3, 32, 4, 0, 13, 8, 13, 16, 14, 24, 14, -1, 1, 2, 8, 18, -1, 2, 8, 13, -1 };
#else
static const int32_t D_34[] = { 0, 3, 16, 4, 0, 13, 4, 13, 8, 14, 12, 14, -1, 1, 2, 4, 18, -1, 2, 4, 13, -1 };
#endif
S_ui_keyboard__Layout * t_35 = tn_keep_made(t_33, &sv0, D_34);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, &sv0);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
#endif
((S_ui_keyboard__Layout * *)v4->p)[v4->len++] = t_35;
}
tn_release(m_10); tn_del_round(dr_11);
}
tn_side_exit(&sv0); tn_del_out(dr_11);
int32_t t_36 = v4->len;
if ((t_36 == 0)) {
static const struct { int32_t len; char d[20]; } s_37 = { 19, { 49,32,50,32,51,32,52,32,53,32,54,32,55,32,56,32,57,32,48,0 } };
static const struct { int32_t len; char d[20]; } s_38 = { 19, { 113,32,119,32,101,32,114,32,116,32,121,32,117,32,105,32,111,32,112,0 } };
static const struct { int32_t len; char d[18]; } s_39 = { 17, { 97,32,115,32,100,32,102,32,103,32,104,32,106,32,107,32,108,0 } };
static const struct { int32_t len; char d[29]; } s_40 = { 28, { 123,115,104,105,102,116,125,32,122,32,120,32,99,32,118,32,98,32,110,32,109,32,123,98,97,99,107,125,0 } };
static const struct { int32_t len; char d[23]; } s_41 = { 22, { 123,115,112,97,99,101,125,32,123,101,110,116,101,114,125,32,123,104,105,100,101,125,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_42 = tn_arr_new(5, 8, 21424504877);
#else
tn_arr * t_42 = tn_arr_new(5, 4, 21424504877);
#endif
((tn_str * *)t_42->p)[0] = ((tn_str *)&s_37);
((tn_str * *)t_42->p)[1] = ((tn_str *)&s_38);
((tn_str * *)t_42->p)[2] = ((tn_str *)&s_39);
((tn_str * *)t_42->p)[3] = ((tn_str *)&s_40);
((tn_str * *)t_42->p)[4] = ((tn_str *)&s_41);
v9 = t_42;
static const struct { int32_t len; char d[3]; } s_43 = { 2, { 101,110,0 } };
static const struct { int32_t len; char d[3]; } s_44 = { 2, { 101,110,0 } };
tn_arr *x_45 = v9;
int64_t n_45 = x_45->len;
tn_str * *p_45 = x_45->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_45 = tn_arr_new(n_45, 8, 21424504878);
#else
tn_arr *t_45 = tn_arr_new(n_45, 4, 21424504878);
#endif
tn_arr * *o_45 = t_45->p;
struct c_mesh_reduce_1316 c_mesh_reduce_1316 = { p_45, o_45 };
if (tn_par(w_mesh_reduce_1189, &c_mesh_reduce_1316, sizeof c_mesh_reduce_1316, n_45, 0, 0)) {
} else {
for (int64_t i_45 = 0; i_45 < n_45; i_45++) {
v10 = p_45[i_45];
tn_arr * t_46 = f__words_ui_keyboard(v10);
o_45[i_45] = t_46;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_47 = tn_arr_new(0, 8, 21424504878);
#else
tn_arr * t_47 = tn_arr_new(0, 4, 21424504878);
#endif
S_ui_keyboard__Layout * t_48 = tn_alloc(sizeof(S_ui_keyboard__Layout));
t_48->f0 = ((tn_str *)&s_43);
t_48->f1 = ((tn_str *)&s_44);
t_48->f2 = t_45;
t_48->f3 = t_47;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((S_ui_keyboard__Layout * *)v4->p)[v4->len++] = t_48;
}
static const struct { int32_t len; char d[6]; } s_49 = { 5, { 111,114,100,101,114,0 } };
S_game_rows_At t_50 = f_get_game_rows(v1, ((tn_str *)&s_49));
tn_arr * t_51 = f_list_of_game_rows(v0, t_50);
tn_arr *x_52 = t_51;
int64_t n_52 = x_52->len;
S_game_rows_At *p_52 = x_52->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_52 = tn_arr_new(n_52, 8, 21424504880);
#else
tn_arr *t_52 = tn_arr_new(n_52, 4, 21424504880);
#endif
tn_str * *o_52 = t_52->p;
struct c_mesh_reduce_1317 c_mesh_reduce_1317 = { p_52, o_52, v0 };
if (tn_par(w_mesh_reduce_1190, &c_mesh_reduce_1317, sizeof c_mesh_reduce_1317, n_52, 183, 0)) {
} else {
for (int64_t i_52 = 0; i_52 < n_52; i_52++) {
v11 = p_52[i_52];
static const struct { int32_t len; char d[1]; } s_53 = { 0, { 0 } };
tn_str * t_54 = f_word_game_rows(v0, v11, ((tn_str *)&s_53));
o_52[i_52] = t_54;
}
}
v12 = t_52;
int32_t t_55 = v12->len;
if ((t_55 == 0)) {
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v4->len, 0)) tn_panic(1, 21424504881, t_56, v4->len);
S_ui_keyboard__Layout * t_57 = ((S_ui_keyboard__Layout * *)v4->p)[t_56];
tn_str * t_58 = t_57->f0;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 8);
#else
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
#endif
((tn_str * *)v12->p)[v12->len++] = t_58;
}
static const struct { int32_t len; char d[8]; } s_59 = { 7, { 115,121,109,98,111,108,115,0 } };
S_game_rows_At t_60 = f_get_game_rows(v1, ((tn_str *)&s_59));
static const struct { int32_t len; char d[4]; } s_61 = { 3, { 115,121,109,0 } };
tn_str * t_62 = f_word_game_rows(v0, t_60, ((tn_str *)&s_61));
static const struct { int32_t len; char d[7]; } s_63 = { 6, { 108,97,98,101,108,115,0 } };
S_game_rows_Object * t_64 = f_below_game_rows(v1, ((tn_str *)&s_63));
S_ui_keyboard_Keyboard * t_65 = tn_alloc(sizeof(S_ui_keyboard_Keyboard));
t_65->f0 = v4;
t_65->f1 = v12;
t_65->f2 = t_62;
t_65->f3 = v0;
t_65->f4 = t_64;
return t_65;
}
static tn_arr * f__lines_ui_keyboard(S_game_rows_Doc * v0, S_game_rows_At v1) {
S_game_rows_At v2;
S_game_rows_At v3;
tn_arr * t_1 = f_list_of_game_rows(v0, v1);
tn_arr *x_2 = t_1;
int64_t n_2 = x_2->len;
S_game_rows_At *p_2 = x_2->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_2 = tn_arr_new(n_2, 8, 21424504887);
#else
tn_arr *t_2 = tn_arr_new(n_2, 4, 21424504887);
#endif
tn_arr * *o_2 = t_2->p;
struct c_mesh_reduce_1318 c_mesh_reduce_1318 = { p_2, o_2, v0 };
if (tn_par(w_mesh_reduce_1191, &c_mesh_reduce_1318, sizeof c_mesh_reduce_1318, n_2, 0, 2)) {
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v2 = p_2[i_2];
tn_arr * t_3;
int32_t t_4 = f_kind_of_game_rows(v0, v2);
uint8_t t_5 = (t_4 == 4);
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = f_list_of_game_rows(v0, v2);
tn_arr *x_7 = t_6;
int64_t n_7 = x_7->len;
S_game_rows_At *p_7 = x_7->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_7 = tn_arr_new(n_7, 8, 21424504887);
#else
tn_arr *t_7 = tn_arr_new(n_7, 4, 21424504887);
#endif
tn_str * *o_7 = t_7->p;
struct c_mesh_reduce_1319 c_mesh_reduce_1319 = { p_7, o_7, v0 };
if (tn_par(w_mesh_reduce_1192, &c_mesh_reduce_1319, sizeof c_mesh_reduce_1319, n_7, 183, 0)) {
} else {
for (int64_t i_7 = 0; i_7 < n_7; i_7++) {
v3 = p_7[i_7];
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
tn_str * t_9 = f_word_game_rows(v0, v3, ((tn_str *)&s_8));
o_7[i_7] = t_9;
}
}
t_3 = t_7;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
tn_str * t_11 = f_word_game_rows(v0, v2, ((tn_str *)&s_10));
tn_arr * t_12 = f__words_ui_keyboard(t_11);
t_3 = t_12;
break;
}
}
o_2[i_2] = t_3;
}
}
return t_2;
}
static tn_arr * f__words_ui_keyboard(tn_str * v0) {
tn_str * v1;
static const struct { int32_t len; char d[2]; } s_1 = { 1, { 32,0 } };
tn_arr * t_2 = tn_split(v0, ((tn_str *)&s_1), 21424504890);
tn_arr *x_3 = t_2;
int64_t n_3 = x_3->len;
tn_str * *p_3 = x_3->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_3 = tn_arr_new(n_3, 8, 21424504890);
#else
tn_arr *t_3 = tn_arr_new(n_3, 4, 21424504890);
#endif
tn_str * *o_3 = t_3->p;
struct c_mesh_reduce_1320 c_mesh_reduce_1320 = { p_3, o_3 };
if (tn_par(w_mesh_reduce_1193, &c_mesh_reduce_1320, sizeof c_mesh_reduce_1320, n_3, 24, 0)) {
#if __SIZEOF_POINTER__ == 8
t_3->len = tn_par_pack(o_3, 8);
#else
t_3->len = tn_par_pack(o_3, 4);
#endif
} else {
int64_t k_3 = 0;
for (int64_t i_3 = 0; i_3 < n_3; i_3++) {
v1 = p_3[i_3];
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
o_3[k_3] = v1; k_3 += ((uint8_t)!tn_streq(v1, ((tn_str *)&s_4)));
}
t_3->len = k_3;
}
return t_3;
}
static inline int32_t f__number_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) {
tn_arr * t_4 = v0->f0;
tn_arr * t_5 = v0->f0;
int32_t t_6 = t_5->len;
int64_t t_7 = (((int64_t)t_6 - (int64_t)1) - (int64_t)v2);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 21424504893, t_7, t_4->len);
S_ui_keyboard__Layout * t_8 = ((S_ui_keyboard__Layout * *)t_4->p)[t_7];
tn_str * t_9 = t_8->f0;
if (((uint8_t)tn_streq(t_9, v1))) {
tn_arr * t_10 = v0->f0;
int32_t t_11 = t_10->len;
return ((t_11 - 1) - v2);
}
}

}

return (-1);
}
static inline int32_t f_first_ui_keyboard(S_ui_keyboard_Keyboard * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 21424504897, t_2, t_1->len);
tn_str * t_3 = ((tn_str * *)t_1->p)[t_2];
int32_t t_4 = f__number_ui_keyboard(v0, t_3);
int32_t t_5 = 0 > t_4 ? 0 : t_4;
return t_5;
}
static inline int32_t f_of_language(S_ui_keyboard_Keyboard * v0, tn_str * v1) {
int32_t v2;
tn_str * v3;
int32_t v4;
tn_str * v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v2 = 0;
for (;;) {
int32_t t_2 = v1->len;
uint8_t t_3 = (v2 < t_2);
if (t_3) {
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 21424504902, t_4, v1->len);
int32_t t_5 = (uint8_t)v1->d[t_4];
t_3 = (t_5 != 45);
}
uint8_t t_6 = t_3;
if (t_6) {
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 21424504902, t_7, v1->len);
int32_t t_8 = (uint8_t)v1->d[t_7];
t_6 = (t_8 != 95);
}
if (!t_6) break;
v2 = (v2 + 1);
}


tn_str * t_9 = tn_slice(v1, 0, (int64_t)v2, 21424504903);
v3 = t_9;
tn_arr * t_10 = v0->f0;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
tn_arr *r_13 = v0->f0; int64_t l_13 = r_13 ? r_13->len : 0; void *d_13 = r_13 ? r_13->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_12, l_13), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_12; v4++) {
S_ui_keyboard__Layout * t_14 = ((S_ui_keyboard__Layout * *)d_13)[(int64_t)v4];
tn_str * t_15 = t_14->f0;
v5 = t_15;
uint8_t t_16 = ((uint8_t)tn_streq(v5, v1));
if (!t_16) {
t_16 = ((uint8_t)tn_streq(v5, v3));
}
uint8_t t_17 = t_16;
if (t_17) {
tn_arr * t_18 = v0->f1;
uint8_t t_19 = tn_index_str(t_18, (int64_t)v5) >= 0;
t_17 = t_19;
}
if (t_17) {
int32_t t_20 = v4;
tn_release(mark); tn_del_out(dr_1); return t_20;
}
}
} else {
for (v4 = 0; v4 < t_12; v4++) {
tn_arr * t_21 = v0->f0;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 21424504905, t_22, t_21->len);
S_ui_keyboard__Layout * t_23 = ((S_ui_keyboard__Layout * *)t_21->p)[t_22];
tn_str * t_24 = t_23->f0;
v5 = t_24;
uint8_t t_25 = ((uint8_t)tn_streq(v5, v1));
if (!t_25) {
t_25 = ((uint8_t)tn_streq(v5, v3));
}
uint8_t t_26 = t_25;
if (t_26) {
tn_arr * t_27 = v0->f1;
uint8_t t_28 = tn_index_str(t_27, (int64_t)v5) >= 0;
t_26 = t_28;
}
if (t_26) {
int32_t t_29 = v4;
tn_release(mark); tn_del_out(dr_1); return t_29;
}
}

}

int32_t t_30 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_30;
}
static inline tn_str * f__after_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f1;
int32_t t_2 = (int32_t)tn_index_str(t_1, (int64_t)v1);
v2 = t_2;
tn_str * t_3;
uint8_t t_4 = (v2 < 0);
if (!t_4) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_5), 0)) tn_panic(217, 21424504913, 0, 0);
tn_arr * t_6 = v0->f1;
int32_t t_7 = t_6->len;
t_4 = (t_5 >= t_7);
}
uint8_t t_8 = t_4;
switch (t_8) {
case INT64_C(1):
{
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 21424504913, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
t_3 = t_11;
break;
}
default: {
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_13), 0)) tn_panic(217, 21424504913, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 21424504913, t_14, t_12->len);
tn_str * t_15 = ((tn_str * *)t_12->p)[t_14];
t_3 = t_15;
break;
}
}
return t_3;
}
static tn_str * f__label_ui_keyboard(S_ui_keyboard_Keyboard * v0, tn_str * v1) {
S_game_rows_At v2;
S_game_rows_Object * t_1 = v0->f4;
S_game_rows_At t_2 = f_get_game_rows(t_1, v1);
v2 = t_2;
tn_str * t_3;
int32_t t_4 = v2.f0;
uint8_t t_5 = (t_4 < 0);
switch (t_5) {
case INT64_C(1):
{
t_3 = v1;
break;
}
default: {
S_game_rows_Doc * t_6 = v0->f3;
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
tn_str * t_8 = f_word_game_rows(t_6, v2, ((tn_str *)&s_7));
t_3 = t_8;
break;
}
}
return t_3;
}
static inline S_ui_keyboard_KeyboardState f_press_ui_keyboard(S_ui_keyboard_Keyboard * v0, S_ui_keyboard_KeyboardState v1, tn_str * v2, double v3) {
S_ui_keyboard_KeyboardState v4;
tn_str * v5;
int32_t v6;
int32_t v7;
v4 = v1;
tn_arr * t_1 = v0->f0;
int32_t t_2 = v4.f1;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 21424504924, t_3, t_1->len);
S_ui_keyboard__Layout * t_4 = ((S_ui_keyboard__Layout * *)t_1->p)[t_3];
tn_str * t_5 = t_4->f0;
v5 = t_5;
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 123,115,104,105,102,116,125,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_6)))) {
int32_t t_7 = v4.f4;
if ((t_7 != 0)) {
v4.f4 = 0;
v4.f3 = 0;
} else {
int32_t t_8 = v4.f3;
uint8_t t_9 = (t_8 != 0);
if (t_9) {
double t_10 = v4.f0;
t_9 = ((v3 - t_10) < (0.4));
}
if (t_9) {
v4.f4 = 1;
} else {
int32_t t_11 = v4.f3;
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(1, t_11, &t_12), 0)) tn_panic(217, 21424504929, 0, 0);
v4.f3 = t_12;
}
}
v4.f0 = v3;
} else {
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 123,108,97,110,103,125,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_13)))) {
tn_str * t_14 = f__after_ui_keyboard(v0, v5);
int32_t t_15 = f__number_ui_keyboard(v0, t_14);
v6 = t_15;
if ((v6 >= 0)) {
v4.f1 = v6;
}
} else {
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 123,115,121,109,125,0 } };
if (((uint8_t)tn_streq(v2, ((tn_str *)&s_16)))) {
tn_str * t_17 = v0->f2;
int32_t t_18 = f__number_ui_keyboard(v0, t_17);
v7 = t_18;
tn_str * t_19 = v0->f2;
if (((uint8_t)tn_streq(v5, t_19))) {
int32_t t_20 = v4.f2;
v4.f1 = t_20;
} else {
if ((v7 >= 0)) {
int32_t t_21 = v4.f1;
v4.f2 = t_21;
v4.f1 = v7;
}
}
} else {
static const struct { int32_t len; char d[1]; } s_22 = { 0, { 0 } };
uint8_t t_23 = ((uint8_t)!tn_streq(v2, ((tn_str *)&s_22)));
if (t_23) {
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 21424504940, t_24, v2->len);
int32_t t_25 = (uint8_t)v2->d[t_24];
t_23 = (t_25 != 123);
}
uint8_t t_26 = t_23;
if (t_26) {
int32_t t_27 = v4.f4;
t_26 = (t_27 == 0);
}
if (t_26) {
v4.f3 = 0;
}
}
}
}
return v4;
}
static tn_arr * f_keys(S_ui_keyboard_Keyboard * v0, S_ui_keyboard_KeyboardState v1) {
S_ui_keyboard__Layout * v2;
uint8_t v3;
uint8_t v4;
tn_arr * v5;
int32_t v6;
tn_arr * v7;
int32_t v8;
tn_str * v9;
int32_t v10;
tn_str * v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
uint8_t v15;
int32_t v16;
int own13 = 0;
tn_arr * t_1 = v0->f0;
int32_t t_2 = v1.f1;
int32_t t_3 = 0 > t_2 ? 0 : t_2;
tn_arr * t_4 = v0->f0;
int32_t t_5 = t_4->len;
int32_t t_6 = (t_5 - 1);
int32_t t_7 = t_6 < t_3 ? t_6 : t_3;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_1->len, 0)) tn_panic(1, 21424504945, t_8, t_1->len);
S_ui_keyboard__Layout * t_9 = ((S_ui_keyboard__Layout * *)t_1->p)[t_8];
v2 = t_9;
int32_t t_10 = v1.f3;
uint8_t t_11 = (t_10 != 0);
if (!t_11) {
int32_t t_12 = v1.f4;
t_11 = (t_12 != 0);
}
v3 = t_11;
tn_arr * t_13 = v2->f3;
int32_t t_14 = t_13->len;
v4 = (t_14 > 0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 21424504948);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 21424504948);
#endif
v5 = t_15;
v6 = 0;
tn_arr * t_16;
uint8_t t_17 = v3;
if (t_17) {
t_17 = v4;
}
uint8_t t_18 = t_17;
switch (t_18) {
case INT64_C(1):
{
tn_arr * t_19 = v2->f3;
t_16 = t_19;
break;
}
default: {
tn_arr * t_20 = v2->f2;
t_16 = t_20;
break;
}
}
v7 = t_16;
int32_t t_21 = v7->len;
int32_t t_22 = t_21;
tn_side sv0; tn_side_enter(&sv0);
char *m_23 = tn_mark();
int64_t dr_24 = tn_del_in();
{
for (v8 = 0; v8 < t_22; v8++) { tn_release(m_23); tn_del_round(dr_24);
if ((v8 > 0)) {
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
tn_str * t_26 = tn_keep_str(((tn_str *)&s_25), &sv0);
static const struct { int32_t len; char d[3]; } s_27 = { 2, { 98,114,0 } };
tn_str * t_28 = tn_keep_str(((tn_str *)&s_27), &sv0);
static const struct { int32_t len; char d[1]; } s_29 = { 0, { 0 } };
tn_str * t_30 = tn_keep_str(((tn_str *)&s_29), &sv0);
S_ui_keyboard_KeyboardKey * t_31 = tn_alloc_in(&sv0, sizeof(S_ui_keyboard_KeyboardKey));
t_31->f0 = (-1);
t_31->f1 = t_26;
t_31->f2 = t_28;
t_31->f3 = t_30;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((S_ui_keyboard_KeyboardKey * *)v5->p)[v5->len++] = t_31;
}
int64_t t_32 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v7->len, 0)) tn_panic(1, 21424504953, t_32, v7->len);
tn_arr * t_33 = ((tn_arr * *)v7->p)[t_32];
tn_arr * t_34 = t_33;
tn_side sv1; tn_side_enter(&sv1);
char *m_35 = tn_mark();
int64_t dr_36 = tn_del_in();
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) { tn_release(m_35); tn_del_round(dr_36);
v9 = ((tn_str * *)t_34->p)[it_34];
int32_t t_37 = v9->len;
v10 = t_37;
uint8_t t_38 = (v10 < 3);
if (!t_38) {
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v9->len, 0)) tn_panic(1, 21424504955, t_39, v9->len);
int32_t t_40 = (uint8_t)v9->d[t_39];
t_38 = (t_40 != 123);
}
uint8_t t_41 = t_38;
if (!t_41) {
int64_t t_42 = ((int64_t)v10 - (int64_t)1);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v9->len, 0)) tn_panic(1, 21424504955, t_42, v9->len);
int32_t t_43 = (uint8_t)v9->d[t_42];
t_41 = (t_43 != 125);
}
if (t_41) {
tn_str * t_44;
uint8_t t_45 = v3;
if (t_45) {
t_45 = (!v4);
}
uint8_t t_46 = t_45;
switch (t_46) {
case INT64_C(1):
{
tn_str * t_47 = f_upper_of(v9);
t_44 = t_47;
break;
}
default: {
t_44 = v9;
break;
}
}
v11 = t_44;
tn_str * t_48 = tn_keep_str(v11, &sv0);
static const struct { int32_t len; char d[4]; } s_49 = { 3, { 107,101,121,0 } };
tn_str * t_50 = tn_keep_str(((tn_str *)&s_49), &sv0);
tn_str * t_51 = tn_keep_str(v11, &sv0);
S_ui_keyboard_KeyboardKey * t_52 = tn_alloc_in(&sv0, sizeof(S_ui_keyboard_KeyboardKey));
t_52->f0 = v6;
t_52->f1 = t_48;
t_52->f2 = t_50;
t_52->f3 = t_51;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((S_ui_keyboard_KeyboardKey * *)v5->p)[v5->len++] = t_52;
} else {
tn_str * t_53 = tn_slice(v9, 1, (int64_t)(v10 - 1), 21424504959);
v12 = t_53;
tn_str * t_54;
static const struct { int32_t len; char d[6]; } s_55 = { 5, { 115,112,97,99,101,0 } };
uint8_t t_56 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_55)));
switch (t_56) {
case INT64_C(1):
{
static const struct { int32_t len; char d[10]; } s_57 = { 9, { 107,101,121,32,115,112,97,99,101,0 } };
t_54 = ((tn_str *)&s_57);
break;
}
default: {
tn_str * t_58;
static const struct { int32_t len; char d[6]; } s_59 = { 5, { 115,104,105,102,116,0 } };
uint8_t t_60 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_59)));
if (!t_60) {
static const struct { int32_t len; char d[5]; } s_61 = { 4, { 98,97,99,107,0 } };
t_60 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_61)));
}
uint8_t t_62 = t_60;
if (!t_62) {
static const struct { int32_t len; char d[6]; } s_63 = { 5, { 101,110,116,101,114,0 } };
t_62 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_63)));
}
uint8_t t_64 = t_62;
switch (t_64) {
case INT64_C(1):
{
static const struct { int32_t len; char d[12]; } s_65 = { 11, { 107,101,121,32,102,110,32,119,105,100,101,0 } };
t_58 = ((tn_str *)&s_65);
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_66 = { 6, { 107,101,121,32,102,110,0 } };
t_58 = ((tn_str *)&s_66);
break;
}
}
t_54 = t_58;
break;
}
}
v13 = t_54;
own13 = 0;
static const struct { int32_t len; char d[6]; } s_67 = { 5, { 115,104,105,102,116,0 } };
uint8_t t_68 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_67)));
if (t_68) {
t_68 = v3;
}
if (t_68) {
static const struct { int32_t len; char d[4]; } s_69 = { 3, { 32,111,110,0 } };
v13 = tn_append(v13, own13, ((tn_str *)&s_69)); own13 = 1;
}
tn_str * t_70 = f__label_ui_keyboard(v0, v12);
v14 = t_70;
v15 = 1;
static const struct { int32_t len; char d[5]; } s_71 = { 4, { 108,97,110,103,0 } };
if (((uint8_t)tn_streq(v12, ((tn_str *)&s_71)))) {
tn_str * t_72 = v2->f0;
tn_str * t_73 = f__after_ui_keyboard(v0, t_72);
int32_t t_74 = f__number_ui_keyboard(v0, t_73);
v16 = t_74;
static const struct { int32_t len; char d[7]; } s_75 = { 6, { 123,110,101,120,116,125,0 } };
uint8_t t_76 = ((uint8_t)tn_streq(v14, ((tn_str *)&s_75)));
if (t_76) {
t_76 = (v16 >= 0);
}
if (t_76) {
tn_arr * t_77 = v0->f0;
int64_t t_78 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 21424504966, t_78, t_77->len);
S_ui_keyboard__Layout * t_79 = ((S_ui_keyboard__Layout * *)t_77->p)[t_78];
tn_str * t_80 = t_79->f1;
v14 = t_80;
}
tn_arr * t_81 = v0->f1;
int32_t t_82 = t_81->len;
v15 = (t_82 > 1);
} else {
static const struct { int32_t len; char d[4]; } s_83 = { 3, { 115,121,109,0 } };
if (((uint8_t)tn_streq(v12, ((tn_str *)&s_83)))) {
tn_str * t_84 = v2->f0;
tn_str * t_85 = v0->f2;
if (((uint8_t)tn_streq(t_84, t_85))) {
static const struct { int32_t len; char d[4]; } s_86 = { 3, { 97,98,99,0 } };
tn_str * t_87 = f__label_ui_keyboard(v0, ((tn_str *)&s_86));
v14 = t_87;
}
tn_str * t_88 = v0->f2;
int32_t t_89 = f__number_ui_keyboard(v0, t_88);
v15 = (t_89 >= 0);
}
}
if (v15) {
tn_str * t_90 = tn_keep_str(v14, &sv0);
own13 = 0;
tn_str * t_91 = tn_keep_str(v13, &sv0);
tn_str * t_92 = tn_keep_str(v9, &sv0);
S_ui_keyboard_KeyboardKey * t_93 = tn_alloc_in(&sv0, sizeof(S_ui_keyboard_KeyboardKey));
t_93->f0 = v6;
t_93->f1 = t_90;
t_93->f2 = t_91;
t_93->f3 = t_92;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 8, &sv0);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow_in(v5, 4, &sv0);
#endif
((S_ui_keyboard_KeyboardKey * *)v5->p)[v5->len++] = t_93;
}
}
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_94), 0)) tn_panic(217, 21424504974, 0, 0);
v6 = t_94;
}
tn_release(m_35); tn_del_round(dr_36);
tn_side_exit(&sv1); tn_del_out(dr_36);
}
tn_release(m_23); tn_del_round(dr_24);
}
tn_side_exit(&sv0); tn_del_out(dr_24);
return v5;
}
static tn_str * f_upper_of(tn_str * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
v2 = 0;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->d;
for (;;) {
int32_t t_3 = v0->len;
if (!(v2 < t_3)) break;
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_2, 0)) tn_panic(1, 21424504985, t_4, l_2);
int32_t t_5 = (uint8_t)((char *)d_2)[t_4];
v3 = t_5;
int32_t t_6;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_7), 0)) tn_panic(217, 21424504986, 0, 0);
int32_t t_8 = v0->len;
uint8_t t_9 = (t_7 < t_8);
switch (t_9) {
case INT64_C(1):
{
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_10), 0)) tn_panic(217, 21424504986, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_2, 0)) tn_panic(1, 21424504986, t_11, l_2);
int32_t t_12 = (uint8_t)((char *)d_2)[t_11];
t_6 = t_12;
break;
}
default: {
t_6 = 0;
break;
}
}
v4 = t_6;
uint8_t t_13 = (v3 == 195);
if (t_13) {
t_13 = (v4 >= 160);
}
uint8_t t_14 = t_13;
if (t_14) {
t_14 = (v4 <= 190);
}
uint8_t t_15 = t_14;
if (t_15) {
t_15 = (v4 != 183);
}
if (t_15) {
tn_str * t_16 = tn_chr(v3, 21424504987);
tn_str * t_17 = tn_chr((v4 - 32), 21424504987);
v1 = tn_append(v1, own1, t_16); own1 = 1;
v1 = tn_append(v1, own1, t_17); own1 = 1;
} else {
uint8_t t_18 = (v3 == 208);
if (t_18) {
t_18 = (v4 >= 176);
}
if (t_18) {
tn_str * t_19 = tn_chr(v3, 21424504988);
tn_str * t_20 = tn_chr((v4 - 32), 21424504988);
v1 = tn_append(v1, own1, t_19); own1 = 1;
v1 = tn_append(v1, own1, t_20); own1 = 1;
} else {
uint8_t t_21 = (v3 == 209);
if (t_21) {
t_21 = (v4 >= 128);
}
uint8_t t_22 = t_21;
if (t_22) {
t_22 = (v4 < 160);
}
if (t_22) {
tn_str * t_23 = tn_chr(208, 21424504989);
int32_t t_24;
uint8_t t_25 = (v4 < 144);
switch (t_25) {
case INT64_C(1):
{
t_24 = (v4 + 32);
break;
}
default: {
t_24 = (v4 - 16);
break;
}
}
tn_str * t_26 = tn_chr(t_24, 21424504989);
v1 = tn_append(v1, own1, t_23); own1 = 1;
v1 = tn_append(v1, own1, t_26); own1 = 1;
} else {
int32_t t_27;
uint8_t t_28 = (v3 >= 97);
if (t_28) {
t_28 = (v3 <= 122);
}
uint8_t t_29 = t_28;
switch (t_29) {
case INT64_C(1):
{
t_27 = (v3 - 32);
break;
}
default: {
t_27 = v3;
break;
}
}
tn_str * t_30 = tn_chr(t_27, 21424504990);
v1 = tn_append(v1, own1, t_30); own1 = 1;
v2 = (v2 + 1);
continue;
}
}
}
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_31), 0)) tn_panic(217, 21424504994, 0, 0);
v2 = t_31;
}


own1 = 0;
return v1;
}
static inline tn_arr * f_fresh_ui_touch(void) {
tn_arr * v0;
tn_arr * t_1 = tn_del_arr_fill(67, &(double){ (0.0) }, 8, 5186, 21441282084);
v0 = t_1;
int64_t t_2 = (int64_t)11;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282085, t_2, v0->len);
((double *)v0->p)[t_2] = (8.0);
int64_t t_3 = (int64_t)12;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282086, t_3, v0->len);
((double *)v0->p)[t_3] = ((double)(2.6f));
int64_t t_4 = (int64_t)13;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282087, t_4, v0->len);
((double *)v0->p)[t_4] = (120.0);
int64_t t_5 = (int64_t)14;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282088, t_5, v0->len);
((double *)v0->p)[t_5] = (7000.0);
int64_t t_6 = (int64_t)15;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282089, t_6, v0->len);
((double *)v0->p)[t_6] = (12.0);
int64_t t_7 = (int64_t)16;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282090, t_7, v0->len);
((double *)v0->p)[t_7] = ((double)(0.1f));
int64_t t_8 = (int64_t)17;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282091, t_8, v0->len);
((double *)v0->p)[t_8] = ((double)(0.08f));
int64_t t_9 = (int64_t)18;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282092, t_9, v0->len);
((double *)v0->p)[t_9] = (220.0);
return v0;
}
static inline float f__speed_ui_touch(tn_arr * v0) {
int64_t t_1 = (int64_t)6;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282096, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
int64_t t_3 = ((int64_t)6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282096, t_3, v0->len);
double t_4 = ((double *)v0->p)[t_3];
return (f_hypotf_math(((float)t_2), ((float)t_4)));
}
static inline void f__pair_ui_touch(tn_arr * v0, int32_t v1, float v2, float v3) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282099, t_1, v0->len);
((double *)v0->p)[t_1] = ((double)v2);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 21441282100, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282100, t_3, v0->len);
((double *)v0->p)[t_3] = ((double)v3);
}
static void f__keep_ui_touch(tn_arr * v0, double v1) {
int32_t v2;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282104, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
int32_t t_3 = tn_f2i32(t_2);
v2 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(19, v2, &t_4), 0)) tn_panic(217, 21441282105, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282105, t_5, v0->len);
((double *)v0->p)[t_5] = v1;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v2, 2, &t_6), 0)) tn_panic(217, 21441282106, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(35, t_6, &t_7), 0)) tn_panic(217, 21441282106, 0, 0);
int64_t t_8 = (int64_t)t_7;
int64_t t_9 = (int64_t)4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282106, t_9, v0->len);
double t_10 = ((double *)v0->p)[t_9];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282106, t_8, v0->len);
((double *)v0->p)[t_8] = t_10;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v2, 2, &t_11), 0)) tn_panic(217, 21441282107, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(35, t_11, &t_12), 0)) tn_panic(217, 21441282107, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 21441282107, 0, 0);
int64_t t_14 = (int64_t)t_13;
int64_t t_15 = ((int64_t)4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282107, t_15, v0->len);
double t_16 = ((double *)v0->p)[t_15];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282107, t_14, v0->len);
((double *)v0->p)[t_14] = t_16;
int64_t t_17 = (int64_t)2;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_18), 0)) tn_panic(217, 21441282108, 0, 0);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282108, t_17, v0->len);
((double *)v0->p)[t_17] = ((double)(t_18 & (16 - 1)));
int64_t t_19 = (int64_t)1;
int64_t t_20 = (int64_t)1;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282109, t_20, v0->len);
double t_21 = ((double *)v0->p)[t_20];
double t_22 = tn_min_f64(((double)16), (t_21 + (1.0)));
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282109, t_19, v0->len);
((double *)v0->p)[t_19] = t_22;
}
static inline uint8_t f_begin_ui_touch(tn_arr * v0, double v1) {
uint8_t v2;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282113, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
int32_t t_3 = tn_f2i32(t_2);
uint8_t t_4 = (t_3 == 3);
if (t_4) {
float t_5 = f__speed_ui_touch(v0);
int64_t t_6 = (int64_t)18;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282113, t_6, v0->len);
double t_7 = ((double *)v0->p)[t_6];
t_4 = ((uint8_t)tn_lt_f32(((float)t_7), t_5));
}
v2 = t_4;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282114, t_8, v0->len);
((double *)v0->p)[t_8] = ((double)1);
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282115, t_9, v0->len);
((double *)v0->p)[t_9] = (0.0);
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282116, t_10, v0->len);
((double *)v0->p)[t_10] = (0.0);
int64_t t_11 = (int64_t)3;
double t_12;
uint8_t t_13 = v2;
switch (t_13) {
case INT64_C(1):
{
t_12 = (1.0);
break;
}
default: {
t_12 = (0.0);
break;
}
}
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282117, t_11, v0->len);
((double *)v0->p)[t_11] = t_12;
f__pair_ui_touch(v0, 4, (0.0f), (0.0f));
f__pair_ui_touch(v0, 6, (0.0f), (0.0f));
int64_t t_14 = (int64_t)10;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282120, t_14, v0->len);
((double *)v0->p)[t_14] = v1;
f__keep_ui_touch(v0, v1);
return v2;
}
static void f_move_ui_touch(tn_arr * v0, float v1, float v2, double v3) {
int32_t v4;
float v5;
float v6;
f__pair_ui_touch(v0, 8, (0.0f), (0.0f));
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282128, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
int32_t t_3 = tn_f2i32(t_2);
v4 = t_3;
uint8_t t_4 = (v4 != 1);
if (t_4) {
t_4 = (v4 != 2);
}
if (t_4) {
return;
}
int64_t t_5 = (int64_t)4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282130, t_5, v0->len);
double t_6 = ((double *)v0->p)[t_5];
v5 = (((float)t_6) + v1);
int64_t t_7 = ((int64_t)4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282131, t_7, v0->len);
double t_8 = ((double *)v0->p)[t_7];
v6 = (((float)t_8) + v2);
f__pair_ui_touch(v0, 4, v5, v6);
uint8_t t_9 = (v1 != (0.0f));
if (!t_9) {
t_9 = (v2 != (0.0f));
}
if (t_9) {
int64_t t_10 = (int64_t)10;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282133, t_10, v0->len);
((double *)v0->p)[t_10] = v3;
}
f__keep_ui_touch(v0, v3);
if ((v4 == 2)) {
f__pair_ui_touch(v0, 8, v1, v2);
} else {
int64_t t_11 = (int64_t)11;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282137, t_11, v0->len);
double t_12 = ((double *)v0->p)[t_11];
if ((!((uint8_t)tn_lt_f32((f_hypotf_math(v5, v6)), ((float)t_12))))) {
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282138, t_13, v0->len);
((double *)v0->p)[t_13] = ((double)2);
f__pair_ui_touch(v0, 8, v5, v6);
}
}
}
static void f__measure_ui_touch(tn_arr * v0, double v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
double v7;
float v8;
float v9;
int64_t t_1 = (int64_t)1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282144, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
int32_t t_3 = tn_f2i32(t_2);
v2 = t_3;
if ((v2 < 2)) {
return;
}
int64_t t_4 = (int64_t)2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282146, t_4, v0->len);
double t_5 = ((double *)v0->p)[t_4];
int32_t t_6 = tn_f2i32(t_5);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 16, &t_7), 0)) tn_panic(217, 21441282146, 0, 0);
int32_t t_8 = (t_7 - 1);
v3 = (t_8 % 16);
v4 = v3;
int32_t t_9 = v2;
int64_t l_10 = v0->len; void *d_10 = (void *)v0->p;
{
for (v5 = 1; v5 < t_9; v5++) {
int32_t t_11 = ((v3 + 16) - v5);
v6 = (t_11 % 16);
int64_t t_12 = ((int64_t)19 + (int64_t)v6);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_10, 0)) tn_panic(1, 21441282150, t_12, l_10);
double t_13 = ((double *)d_10)[t_12];
int64_t t_14 = (int64_t)16;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_10, 0)) tn_panic(1, 21441282150, t_14, l_10);
double t_15 = ((double *)d_10)[t_14];
if (((uint8_t)tn_lt_f64(t_15, (v1 - t_13)))) {
break;
}
v4 = v6;
}

}

int64_t t_16 = ((int64_t)19 + (int64_t)v3);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282153, t_16, v0->len);
double t_17 = ((double *)v0->p)[t_16];
int64_t t_18 = ((int64_t)19 + (int64_t)v4);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282153, t_18, v0->len);
double t_19 = ((double *)v0->p)[t_18];
v7 = (t_17 - t_19);
uint8_t t_20 = (v4 == v3);
if (!t_20) {
t_20 = (v7 <= (0.0001));
}
if (t_20) {
return;
}
int64_t t_21 = ((int64_t)35 + ((int64_t)v3 * (int64_t)2));
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282155, t_21, v0->len);
double t_22 = ((double *)v0->p)[t_21];
int64_t t_23 = ((int64_t)35 + ((int64_t)v4 * (int64_t)2));
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282155, t_23, v0->len);
double t_24 = ((double *)v0->p)[t_23];
v8 = (((float)t_22) - ((float)t_24));
int64_t t_25 = (((int64_t)35 + ((int64_t)v3 * (int64_t)2)) + (int64_t)1);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282156, t_25, v0->len);
double t_26 = ((double *)v0->p)[t_25];
int64_t t_27 = (((int64_t)35 + ((int64_t)v4 * (int64_t)2)) + (int64_t)1);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282156, t_27, v0->len);
double t_28 = ((double *)v0->p)[t_27];
v9 = (((float)t_26) - ((float)t_28));
f__pair_ui_touch(v0, 6, ((float)(((double)v8) / v7)), ((float)(((double)v9) / v7)));
}
static inline uint8_t f_end_ui_touch(tn_arr * v0, double v1) {
uint8_t v2;
float v3;
float v4;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282162, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
int32_t t_3 = tn_f2i32(t_2);
v2 = (t_3 == 2);
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282163, t_4, v0->len);
((double *)v0->p)[t_4] = ((double)0);
if ((!v2)) {
return 0;
}
f__pair_ui_touch(v0, 6, (0.0f), (0.0f));
int64_t t_5 = (int64_t)10;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282166, t_5, v0->len);
double t_6 = ((double *)v0->p)[t_5];
int64_t t_7 = (int64_t)17;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282166, t_7, v0->len);
double t_8 = ((double *)v0->p)[t_7];
if (((v1 - t_6) <= t_8)) {
f__measure_ui_touch(v0, v1);
}
float t_9 = f__speed_ui_touch(v0);
v3 = t_9;
int64_t t_10 = (int64_t)13;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282168, t_10, v0->len);
double t_11 = ((double *)v0->p)[t_10];
if (((uint8_t)tn_lt_f32(v3, ((float)t_11)))) {
f__pair_ui_touch(v0, 6, (0.0f), (0.0f));
return 0;
}
int64_t t_12 = (int64_t)14;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282172, t_12, v0->len);
double t_13 = ((double *)v0->p)[t_12];
v4 = ((float)t_13);
if (((uint8_t)tn_lt_f32(v4, v3))) {
int64_t t_14 = (int64_t)6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282173, t_14, v0->len);
double t_15 = ((double *)v0->p)[t_14];
int64_t t_16 = ((int64_t)6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282173, t_16, v0->len);
double t_17 = ((double *)v0->p)[t_16];
f__pair_ui_touch(v0, 6, (((float)t_15) * (v4 / v3)), (((float)t_17) * (v4 / v3)));
}
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282174, t_18, v0->len);
((double *)v0->p)[t_18] = ((double)3);
return 1;
}
static void f_step_ui_touch(tn_arr * v0, float v1) {
float v2;
float v3;
float v4;
float v5;
float v6;
f__pair_ui_touch(v0, 8, (0.0f), (0.0f));
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282181, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
int32_t t_3 = tn_f2i32(t_2);
uint8_t t_4 = (t_3 != 3);
if (!t_4) {
t_4 = (v1 <= (0.0f));
}
if (t_4) {
return;
}
int64_t t_5 = (int64_t)12;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282182, t_5, v0->len);
double t_6 = ((double *)v0->p)[t_5];
v2 = ((float)t_6);
v3 = (f_expf_math(((- v2) * v1)));
v4 = (((1.0f) - v3) / v2);
int64_t t_7 = (int64_t)6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282185, t_7, v0->len);
double t_8 = ((double *)v0->p)[t_7];
v5 = ((float)t_8);
int64_t t_9 = ((int64_t)6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282186, t_9, v0->len);
double t_10 = ((double *)v0->p)[t_9];
v6 = ((float)t_10);
f__pair_ui_touch(v0, 8, (v5 * v4), (v6 * v4));
f__pair_ui_touch(v0, 6, (v5 * v3), (v6 * v3));
float t_11 = f__speed_ui_touch(v0);
int64_t t_12 = (int64_t)15;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282189, t_12, v0->len);
double t_13 = ((double *)v0->p)[t_12];
if (((uint8_t)tn_lt_f32(t_11, ((float)t_13)))) {
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 21441282190, t_14, v0->len);
((double *)v0->p)[t_14] = ((double)0);
f__pair_ui_touch(v0, 6, (0.0f), (0.0f));
}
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
static inline int64_t f_layer_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, float v4, float v5, void * v6, int32_t v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_ui_layer_Layer * t_1 = *(S_ui_layer_Layer * *)((char *)v0 + 8);
tn_ks = ks; tn_ksd = 0;
int64_t t_2 = f_call_ui_layer(t_1, v1, v2, v3, v4, v5, v6, v7);
return t_2;
}
typedef uint8_t ReaderDo;
enum { ReaderDo_SET = 0, ReaderDo_UPDATE = 1, ReaderDo_AGAIN = 2, ReaderDo_SCREEN = 3, ReaderDo_FORGET = 4, ReaderDo_RESET = 5 };
typedef uint8_t LayerDo;
enum { LayerDo_EVENT = 0, LayerDo_FRAME = 1, LayerDo_KEYBOARD = 2, LayerDo_LANGUAGE = 3, LayerDo_PRESS_KEY = 4, LayerDo_CARET = 5, LayerDo_NO_CARET = 6, LayerDo_RIGHT_TO_LEFT = 7, LayerDo_IS_SCROLLING = 8, LayerDo_IS_OPEN = 9 };
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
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
#ifndef FL_TYPE_fl_fn_LayerDo_long_long_f32_f32_ptr_int__long
#define FL_TYPE_fl_fn_LayerDo_long_long_f32_f32_ptr_int__long
typedef struct { int64_t (*fn)(void *ctx, LayerDo, int64_t, int64_t, float, float, void *, int32_t); void *ctx; } fl_fn_LayerDo_long_long_f32_f32_ptr_int__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_LayerDo_long_long_f32_f32_ptr_int__long) == FL_ALIGNOF(void *));
#endif
fl_fn_ReaderDo_long__void nemi_fdg_ui_reader(void *tree);
void nemi_fdg_ui_tight(void *tree, fl_fn_str_str_str_f32_f32_bool__void tell);
fl_fn_LayerDo_long_long_f32_f32_ptr_int__long nemi_fdg_ui_layer(void *tree);
fl_arr_str nemi_fdg_ui_places(fl_str path);
fl_str nemi_fdg_ui_text_key(fl_str text);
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
static int64_t fl_shim_12df6efe(void *ctx, LayerDo a0, int64_t a1, int64_t a2, float a3, float a4, void * a5, int32_t a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t x = ((int64_t (*)(void *, uint8_t, int64_t, int64_t, float, float, void *, int32_t))*(void **)ctx)(ctx, (uint8_t)(a0), (int64_t)(a1), (int64_t)(a2), (float)(a3), (float)(a4), (void *)(a5), (int32_t)(a6));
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
__attribute__((visibility("default"))) fl_fn_LayerDo_long_long_f32_f32_ptr_int__long nemi_fdg_ui_layer(void *fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * x = f_layer_of_view_tree(q0);
		tn_lib_ok();
		fl_fn_LayerDo_long_long_f32_f32_ptr_int__long r = (fl_fn_LayerDo_long_long_f32_f32_ptr_int__long){ fl_shim_12df6efe, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_LayerDo_long_long_f32_f32_ptr_int__long r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_ui_places(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * x = f_ui_places(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_ui_text_key(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * x = f_ui_text_key(q0);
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
