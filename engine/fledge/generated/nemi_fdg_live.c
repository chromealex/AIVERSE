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
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_game_rows_At S_game_rows_At;
typedef struct S_game_rows_Object S_game_rows_Object;
typedef struct S_building_steps_Rooms S_building_steps_Rooms;
typedef struct S_building_steps_Way S_building_steps_Way;
typedef struct S_building_stream__Seen S_building_stream__Seen;
typedef struct S_object_patch__Edit S_object_patch__Edit;
typedef struct S_scene_cells_ScenePortal S_scene_cells_ScenePortal;
typedef struct S_scene_cells_SceneReach S_scene_cells_SceneReach;
typedef struct S_scene_cells_SceneStay S_scene_cells_SceneStay;
typedef struct S_scene_manifest__Need S_scene_manifest__Need;
typedef struct S_scene_manifest__Thing S_scene_manifest__Thing;
typedef struct S_json_Reader S_json_Reader;
typedef struct S_json_tree_Tree S_json_tree_Tree;
typedef struct S_vec3 S_vec3;
typedef struct { int32_t tag; } tn_enum;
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
struct S_game_rows_At { int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_At) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_At, f0) == 0, "layout");
_Static_assert(sizeof(struct S_game_rows_At) == 4, "layout");
#endif
struct S_building_stream__Seen { double f0; uint64_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_building_stream__Seen) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_building_stream__Seen, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_building_stream__Seen, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_building_stream__Seen, f2) == 16, "layout");
_Static_assert(sizeof(struct S_building_stream__Seen) == 24, "layout");
#endif
struct S_scene_cells_ScenePortal { S_vec3 f0; S_vec3 f1; float f2; float f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_cells_ScenePortal) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_ScenePortal, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_ScenePortal, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_ScenePortal, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_ScenePortal, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_ScenePortal, f4) == 32, "layout");
_Static_assert(sizeof(struct S_scene_cells_ScenePortal) == 36, "layout");
#endif
struct S_scene_cells_SceneReach { float f0; float f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_cells_SceneReach) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_SceneReach, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_SceneReach, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_SceneReach, f2) == 8, "layout");
_Static_assert(sizeof(struct S_scene_cells_SceneReach) == 12, "layout");
#endif
struct S_scene_cells_SceneStay { double f0; double f1; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_cells_SceneStay) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_SceneStay, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_SceneStay, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_SceneStay, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_cells_SceneStay, f3) == 17, "layout");
_Static_assert(sizeof(struct S_scene_cells_SceneStay) == 24, "layout");
#endif
struct S_scene_manifest__Thing { int64_t f0; int64_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_manifest__Thing) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_manifest__Thing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_manifest__Thing, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_manifest__Thing, f2) == 16, "layout");
_Static_assert(sizeof(struct S_scene_manifest__Thing) == 24, "layout");
#endif
typedef struct { int32_t tag; int64_t v0_0; } E_d5df102a;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_d5df102a) == 16, "layout");
_Static_assert(__builtin_offsetof(E_d5df102a, v0_0) == 8, "layout");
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
struct S_building_steps_Rooms { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_building_steps_Rooms) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Rooms, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Rooms, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Rooms, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Rooms, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Rooms, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Rooms, f5) == 40, "layout");
#endif
struct S_building_steps_Way { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_building_steps_Way) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Way, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Way, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Way, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_building_steps_Way, f3) == 24, "layout");
struct S_object_patch__Edit { tn_str * f1; tn_str * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; int32_t f0; };
_Static_assert((sizeof(struct S_object_patch__Edit) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_object_patch__Edit, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_object_patch__Edit, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_object_patch__Edit, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_object_patch__Edit, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_object_patch__Edit, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_object_patch__Edit, f0) == 40, "layout");
#else
struct S_object_patch__Edit { int32_t f0; tn_str * f1; tn_str * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; };
#endif
struct S_scene_manifest__Need { tn_str * f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_scene_manifest__Need) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_manifest__Need, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_scene_manifest__Need, f1) == 8, "layout");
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
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_11;
_Static_assert((sizeof(V_caa9cd69_11) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_11, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_12;
_Static_assert((sizeof(V_93a359bc_12) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_12, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_12;
_Static_assert((sizeof(V_caa9cd69_12) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_12, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_16;
_Static_assert((sizeof(V_93a359bc_16) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_16, f0) == 8, "layout");
#else
struct S_json_Reader { tn_str * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; uint8_t f5; };
struct S_json_tree_Tree { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_11;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_12;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_12;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_16;
#endif
typedef struct { int32_t tag; int64_t f0; } V_ccf3b86e;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_ccf3b86e) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_ccf3b86e, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_38;
_Static_assert((sizeof(V_93a359bc_38) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_38, f0) == 8, "layout");
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_d67427f5;
_Static_assert((sizeof(V_d67427f5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_d67427f5, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_50;
_Static_assert((sizeof(V_93a359bc_50) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_50, f0) == 8, "layout");
typedef struct { int32_t tag; S_object_patch__Edit * f0; } V_3bb9c9a0;
_Static_assert((sizeof(V_3bb9c9a0) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_3bb9c9a0, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_99;
_Static_assert((sizeof(V_93a359bc_99) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_99, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_38;
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_929f09d7;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_50;
typedef struct { int32_t tag; S_object_patch__Edit * f0; } V_b7fb12c9;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_99;
#endif
#define x_fdg_json_plain fdg_json_plain
#define x_fdg_json_same fdg_json_same
#define x_fdg_json_slot fdg_json_slot
#define x_fdg_json_closing fdg_json_closing
#define x_fdg_json_unescape fdg_json_unescape
static tn_enum * f_object_edits(int32_t v0, tn_str * v1, void * v2, void * v3, void * v4);
static tn_arr * f_component_slots(tn_arr * v0, tn_arr * v1);
static tn_arr * f_component_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_bytes_hex(tn_arr * v0);
static inline uint8_t f_scene_key(tn_str * v0);
static tn_enum * f_scene_manifest_read(tn_arr * v0, tn_arr * v1);
static inline int64_t f_scene_whole(tn_str * v0);
static tn_str * f_scene_cell_fault(S_vec3 v0, S_vec3 v1, float v2, float v3, float v4, float v5, float v6);
static inline S_scene_cells_ScenePortal f_scene_portal(S_scene_cells_ScenePortal v0);
static inline float f_scene_away(S_vec3 v0, S_vec3 v1, S_vec3 v2);
static inline S_scene_cells_SceneReach f_scene_reach(S_vec3 v0, S_vec3 v1, S_scene_cells_ScenePortal v2, uint8_t v3, tn_arr * v4);
static inline S_scene_cells_SceneStay f_scene_hold(S_scene_cells_SceneStay v0, float v1, float v2, float v3, float v4, double v5);
static tn_str * f_building_way_fault(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_str * v10);
static inline int32_t f_building_way_lift(tn_str * v0, tn_arr * v1);
static inline int32_t f_building_way_first(int32_t v0);
static inline int32_t f_building_way_pump(int32_t v0, int32_t v1, int32_t v2, void * v3, void * v4, void * v5);
static inline uint8_t f_building_stream_sound(double v0, double v1, uint64_t v2, uint64_t v3, uint64_t v4);
static inline double f_building_stream_away(tn_arr * v0, int32_t v1);
static tn_enum * f_building_stream_plan(double v0, double v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, void * v10);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says_game_rows(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_game_rows_At f_get_game_rows(S_game_rows_Object * v0, tn_str * v1);
static inline int32_t f_size_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int32_t f__at_building_steps(tn_arr * v0, tn_str * v1);
static inline int32_t f_lift_building_steps(tn_str * v0, tn_arr * v1);
static inline int32_t f_first_building_steps(int32_t v0);
static tn_str * f_fault_building_steps(S_building_steps_Rooms * v0, S_building_steps_Way * v1, tn_str * v2);
static inline int32_t f_pump_building_steps(int32_t v0, int32_t v1, int32_t v2, void * v3, void * v4, void * v5);
static inline uint8_t f_sound_building_stream(double v0, double v1, uint64_t v2, uint64_t v3, uint64_t v4);
static inline double f__gap_building_stream(double v0, double v1, double v2);
static inline double f_away_building_stream(tn_arr * v0, int32_t v1, int32_t v2);
static tn_enum * f_plan_building_stream(double v0, double v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, void * v10);
static inline uint8_t f_is_name_object_patch(tn_str * v0);
static E_d5df102a f_sixteenths_object_patch(tn_str * v0);
static E_d5df102a f_slot_number(S_json_tree_Tree * v0);
static tn_arr * f_slots_object_patch(tn_arr * v0, tn_arr * v1);
static inline uint8_t f__fits_object_patch(int64_t v0, int32_t v1);
static inline uint8_t f_pack_object_patch(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_hex_object_patch(tn_arr * v0);
static inline int32_t f__digit_object_patch(int32_t v0);
static inline uint8_t f_from_hex_object_patch(tn_str * v0, tn_arr * v1);
static tn_enum * f__decimal(S_json_tree_Tree * v0);
static tn_enum * f__three_object_patch(S_json_tree_Tree * v0, tn_str * v1);
static tn_enum * f__whole_object_patch(S_json_tree_Tree * v0, tn_str * v1);
static S_object_patch__Edit * f__new_object_patch(int32_t v0, tn_str * v1, tn_str * v2);
static tn_enum * f__set_object_patch(S_json_tree_Tree * v0, int32_t v1, void * v2);
static tn_enum * f__spawn_object_patch(S_json_tree_Tree * v0, int32_t v1, void * v2);
static inline int32_t f__key_object_patch(tn_str * v0, int32_t v1);
static tn_enum * f__component_object_patch(S_json_tree_Tree * v0, tn_str * v1, int32_t v2, void * v3, void * v4);
static tn_enum * f_load_object_patch(int32_t v0, tn_str * v1, void * v2, void * v3, tn_arr * v4);
static inline uint8_t f__finite_scene_cells(float v0);
static inline uint8_t f__all_finite_scene_cells(S_vec3 v0);
static tn_str * f_fault_scene_cells(S_vec3 v0, S_vec3 v1, float v2, float v3, float v4, float v5, float v6);
static inline S_scene_cells_ScenePortal f_portal_scene_cells(S_scene_cells_ScenePortal v0);
static inline float f__gap_scene_cells(float v0, float v1, float v2);
static inline float f_away_scene_cells(S_vec3 v0, S_vec3 v1, S_vec3 v2);
static inline float f__side_scene_cells(S_vec3 v0, S_scene_cells_ScenePortal v1);
static inline S_scene_cells_SceneReach f_reach_scene_cells(S_vec3 v0, S_vec3 v1, S_scene_cells_ScenePortal v2, uint8_t v3, tn_arr * v4);
static inline S_scene_cells_SceneStay f_hold_scene_cells(S_scene_cells_SceneStay v0, float v1, float v2, float v3, float v4, double v5);
static inline uint8_t f__dots_scene_manifest(tn_str * v0, int32_t v1, int32_t v2);
static inline uint8_t f_is_key(tn_str * v0);
static inline int64_t f_whole_scene_manifest(tn_str * v0);
static tn_str * f__written_scene_manifest(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f__key_at(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline int32_t f__find_scene_manifest(tn_arr * v0, int64_t v1);
static inline uint8_t f__loops_scene_manifest(tn_arr * v0, tn_arr * v1);
static tn_enum * f_read_scene_manifest(S_game_rows_Doc * v0);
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
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
struct c_mesh_reduce_236 { S_building_stream__Seen * p_39; uint64_t *o_39; };
static void w_mesh_reduce_223(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_236 *c = c_;
S_building_stream__Seen * p_39 = c->p_39; uint64_t *o_39 = c->o_39;
S_building_stream__Seen v18;
for (int64_t i_39 = lo; i_39 < hi; i_39++) {
v18 = p_39[i_39];
uint64_t t_40 = v18.f1;
o_39[i_39] = t_40;
}
}
struct c_mesh_reduce_237 { S_building_stream__Seen * p_41; double *o_41; };
static void w_mesh_reduce_224(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_237 *c = c_;
S_building_stream__Seen * p_41 = c->p_41; double *o_41 = c->o_41;
S_building_stream__Seen v19;
for (int64_t i_41 = lo; i_41 < hi; i_41++) {
v19 = p_41[i_41];
double t_42 = v19.f0;
o_41[i_41] = t_42;
}
}
struct c_mesh_reduce_238 { S_scene_manifest__Need * * p_43; tn_str * *o_43; };
static void w_mesh_reduce_225(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_238 *c = c_;
S_scene_manifest__Need * * p_43 = c->p_43; tn_str * *o_43 = c->o_43;
S_scene_manifest__Need * v6;
for (int64_t i_43 = lo; i_43 < hi; i_43++) {
v6 = p_43[i_43];
tn_str * t_44 = v6->f0;
o_43[i_43] = t_44;
}
}
struct c_mesh_reduce_239 { S_scene_manifest__Thing * p_45; int64_t *o_45; };
static void w_mesh_reduce_226(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_239 *c = c_;
S_scene_manifest__Thing * p_45 = c->p_45; int64_t *o_45 = c->o_45;
S_scene_manifest__Thing v15;
for (int64_t i_45 = lo; i_45 < hi; i_45++) {
v15 = p_45[i_45];
int64_t t_46 = v15.f0;
o_45[i_45] = t_46;
}
}
static tn_enum * f_object_edits(int32_t v0, tn_str * v1, void * v2, void * v3, void * v4) {
tn_arr * v5;
tn_str * v6;
tn_arr * v7;
tn_arr * v8;
tn_str * v9;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 18924699660);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 18924699660);
#endif
v5 = t_1;
tn_arr * t_2;
tn_enum * t_3 = f_load_object_patch(v0, v1, v2, v3, v5);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_caa9cd69_12 *)t_4)->f0;
#else
v7 = ((V_9cbc26ad_12 *)t_4)->f0;
#endif
t_2 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_16 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_16));
#else
v6 = ((V_ea9277c9_16 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_5)->f0 = v6;
#else
((V_ea9277c9_16 *)t_5)->f0 = v6;
#endif
return t_5;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_2;
tn_arr * t_6 = v5;
for (int64_t it_6 = 0; it_6 < t_6->len; it_6++) { 
v9 = ((tn_str * *)t_6->p)[it_6];
((void (*)(void *, tn_str *))*(void **)v4)(v4, v9);
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_caa9cd69_12));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_9cbc26ad_12));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_12 *)t_7)->f0 = v8;
#else
((V_9cbc26ad_12 *)t_7)->f0 = v8;
#endif
return t_7;
}
static tn_arr * f_component_slots(tn_arr * v0, tn_arr * v1) {
tn_arr * t_1 = f_slots_object_patch(v0, v1);
return t_1;
}
static tn_arr * f_component_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * v3;
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 4827, 18924699669);
v3 = t_1;
int64_t t_2 = (int64_t)0;
uint8_t t_3 = f_pack_object_patch(v0, v1, v3);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 18924699670, t_2, v2->len);
((tn_u8 *)v2->p)[t_2] = t_3;
return v3;
}
static tn_str * f_bytes_hex(tn_arr * v0) {
tn_str * t_1 = f_hex_object_patch(v0);
return t_1;
}
static inline uint8_t f_scene_key(tn_str * v0) {
uint8_t t_1 = f_is_key(v0);
return t_1;
}
static tn_enum * f_scene_manifest_read(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
tn_enum * t_2 = f_read_scene_manifest(t_1);
return t_2;
}
static inline int64_t f_scene_whole(tn_str * v0) {
int64_t t_1 = f_whole_scene_manifest(v0);
return t_1;
}
static tn_str * f_scene_cell_fault(S_vec3 v0, S_vec3 v1, float v2, float v3, float v4, float v5, float v6) {
tn_str * t_1 = f_fault_scene_cells(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline S_scene_cells_ScenePortal f_scene_portal(S_scene_cells_ScenePortal v0) {
S_scene_cells_ScenePortal t_1 = f_portal_scene_cells(v0);
return t_1;
}
static inline float f_scene_away(S_vec3 v0, S_vec3 v1, S_vec3 v2) {
float t_1 = f_away_scene_cells(v0, v1, v2);
return t_1;
}
static inline S_scene_cells_SceneReach f_scene_reach(S_vec3 v0, S_vec3 v1, S_scene_cells_ScenePortal v2, uint8_t v3, tn_arr * v4) {
S_scene_cells_SceneReach t_1 = f_reach_scene_cells(v0, v1, v2, v3, v4);
return t_1;
}
static inline S_scene_cells_SceneStay f_scene_hold(S_scene_cells_SceneStay v0, float v1, float v2, float v3, float v4, double v5) {
S_scene_cells_SceneStay t_1 = f_hold_scene_cells(v0, v1, v2, v3, v4, v5);
return t_1;
}
static tn_str * f_building_way_fault(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_str * v10) {
S_building_steps_Rooms * t_1 = tn_alloc(sizeof(S_building_steps_Rooms));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
t_1->f4 = v4;
t_1->f5 = v5;
S_building_steps_Way * t_2 = tn_alloc(sizeof(S_building_steps_Way));
t_2->f0 = v6;
t_2->f1 = v7;
t_2->f2 = v8;
t_2->f3 = v9;
tn_str * t_3 = f_fault_building_steps(t_1, t_2, v10);
return t_3;
}
static inline int32_t f_building_way_lift(tn_str * v0, tn_arr * v1) {
int32_t t_1 = f_lift_building_steps(v0, v1);
return t_1;
}
static inline int32_t f_building_way_first(int32_t v0) {
int32_t t_1 = f_first_building_steps(v0);
return t_1;
}
static inline int32_t f_building_way_pump(int32_t v0, int32_t v1, int32_t v2, void * v3, void * v4, void * v5) {
int32_t t_1 = f_pump_building_steps(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline uint8_t f_building_stream_sound(double v0, double v1, uint64_t v2, uint64_t v3, uint64_t v4) {
uint8_t t_1 = f_sound_building_stream(v0, v1, v2, v3, v4);
return t_1;
}
static inline double f_building_stream_away(tn_arr * v0, int32_t v1) {
double t_1 = f_away_building_stream(v0, 0, v1);
return t_1;
}
static tn_enum * f_building_stream_plan(double v0, double v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, void * v10) {
tn_enum * t_1 = f_plan_building_stream(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10);
return t_1;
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824209, t_6, t_4->len);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824212, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f2;
int32_t t_5 = v3.f1;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 81570824213, 0, 0);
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
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v5, &t_18), 0)) tn_panic(217, 81570824215, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824215, t_19, l_15);
int32_t t_20 = ((tn_u8 *)d_15)[t_19];
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_16, 0)) tn_panic(1, 81570824215, t_21, l_16);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824220, t_2, t_1->len);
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
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 81570824221);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824227, t_2, v2->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)v2->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f0;
if ((t_4 < 4)) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 81570824228, 0, 0);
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
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824233, t_9, l_8);
S_game_data_TextSpot t_10 = ((S_game_data_TextSpot *)d_8)[t_9];
v6 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 81570824234, 0, 0);
v4 = t_11;
int32_t t_12 = v6.f0;
if ((t_12 == 6)) {
continue;
}
v5 = (v5 - 1);
int32_t t_13 = v6.f0;
if ((t_13 >= 4)) {
int32_t t_14 = v6.f3;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, t_14, &t_15), 0)) tn_panic(217, 81570824237, 0, 0);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824242, t_6, t_4->len);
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
tn_arr * t_2 = tn_arr_fill(t_1, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824245);
v2 = t_2;
int32_t t_3 = v1.f0;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 81570824246, 0, 0);
v3 = t_4;
int32_t t_5 = v2->len;
int32_t t_6 = t_5;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_7), 1, 1.0)) {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_8 = (int64_t)v4;
((S_game_rows_At *)d_7)[t_8] = ((S_game_rows_At){ .f0 = v3 });
int32_t t_9 = f_after_game_rows(v0, v3);
v3 = t_9;
}
} else {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824248, t_10, l_7);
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
tn_arr * t_2 = tn_arr_fill(v2, &(int32_t){ 0 }, 4, 81570824259);
v3 = t_2;
tn_arr * t_3 = tn_arr_fill(v2, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824260);
v4 = t_3;
int32_t t_4 = v1.f0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 81570824261, 0, 0);
v5 = t_5;
int32_t t_6 = v2;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
int64_t l_8 = v4->len; void *d_8 = (void *)v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_7) && tn_fits(INT64_C(0), 0, t_6, l_8), 1, 1.0)) {
for (v6 = 0; v6 < t_6; v6++) { 
int64_t t_9 = (int64_t)v6;
((int32_t *)d_7)[t_9] = v5;
int64_t t_10 = (int64_t)v6;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_11), 0)) tn_panic(217, 81570824264, 0, 0);
((S_game_rows_At *)d_8)[t_10] = ((S_game_rows_At){ .f0 = t_11 });
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_12), 0)) tn_panic(217, 81570824265, 0, 0);
int32_t t_13 = f_after_game_rows(v0, t_12);
v5 = t_13;
}
} else {
for (v6 = 0; v6 < t_6; v6++) { 
int64_t t_14 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824263, t_14, l_7);
((int32_t *)d_7)[t_14] = v5;
int64_t t_15 = (int64_t)v6;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_16), 0)) tn_panic(217, 81570824264, 0, 0);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824264, t_15, l_8);
((S_game_rows_At *)d_8)[t_15] = ((S_game_rows_At){ .f0 = t_16 });
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_17), 0)) tn_panic(217, 81570824265, 0, 0);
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_9) && tn_fits(INT64_C(0), 0, t_6, l_10) && tn_fits(INT64_C(0), 0, t_6, l_11), 1, 1.0)) {
for (v4 = 0; v4 < t_6; v4++) { 
int32_t t_12 = ((int32_t *)d_9)[(int64_t)v4];
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824274, t_13, l_7);
S_game_data_TextSpot t_14 = ((S_game_data_TextSpot *)d_7)[t_13];
v5 = t_14;
int32_t t_15 = v5.f2;
int32_t t_16 = v5.f1;
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(t_15, t_16, &t_17), 0)) tn_panic(217, 81570824275, 0, 0);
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
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_20->len, 0)) tn_panic(1, 81570824275, t_28, t_20->len);
int32_t t_29 = ((tn_u8 *)t_20->p)[t_28];
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824275, t_30, l_8);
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
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 81570824274, t_38, t_37->len);
int32_t t_39 = ((int32_t *)t_37->p)[t_38];
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824274, t_40, l_7);
S_game_data_TextSpot t_41 = ((S_game_data_TextSpot *)d_7)[t_40];
v5 = t_41;
int32_t t_42 = v5.f2;
int32_t t_43 = v5.f1;
int32_t t_44; if (__builtin_expect(__builtin_sub_overflow(t_42, t_43, &t_44), 0)) tn_panic(217, 81570824275, 0, 0);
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
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_47->len, 0)) tn_panic(1, 81570824275, t_55, t_47->len);
int32_t t_56 = ((tn_u8 *)t_47->p)[t_55];
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824275, t_57, l_8);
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
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 81570824275, t_62, t_61->len);
int32_t t_63 = ((int32_t *)t_61->p)[t_62];
uint8_t t_64 = f_says_game_rows(t_60, t_63, v1);
t_59 = t_64;
}
if (t_59) {
tn_arr * t_65 = v0->f2;
int64_t t_66 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_65->len, 0)) tn_panic(1, 81570824275, t_66, t_65->len);
S_game_rows_At t_67 = ((S_game_rows_At *)t_65->p)[t_66];
return t_67;
}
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824338, t_6, t_4->len);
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
static inline int32_t f__at_building_steps(tn_arr * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
tn_str * t_4 = ((tn_str * *)d_3)[(int64_t)v2];
if (((uint8_t)tn_streq(t_4, v1))) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 61622714404, t_5, l_3);
tn_str * t_6 = ((tn_str * *)d_3)[t_5];
if (((uint8_t)tn_streq(t_6, v1))) {
return v2;
}
}

}

return (-1);
}
static inline int32_t f_lift_building_steps(tn_str * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[10]; } s_2 = { 9, { 118,101,114,116,105,99,97,108,47,0 } };
uint8_t t_3 = tn_starts(v0, ((tn_str *)&s_2));
if ((!t_3)) {
int32_t t_4 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_4;
}
v2 = 9;
v3 = 0;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->d;
for (;;) { 
int32_t t_6 = v0->len;
uint8_t t_7 = (v2 < t_6);
if (t_7) {
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_5, 0)) tn_panic(1, 61622714414, t_8, l_5);
int32_t t_9 = (uint8_t)((char *)d_5)[t_8];
t_7 = (t_9 != 47);
}
if (!t_7) break;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 61622714415, t_10, l_5);
int32_t t_11 = (uint8_t)((char *)d_5)[t_10];
uint8_t t_12 = (t_11 < 48);
if (!t_12) {
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_5, 0)) tn_panic(1, 61622714415, t_13, l_5);
int32_t t_14 = (uint8_t)((char *)d_5)[t_13];
t_12 = (t_14 > 57);
}
uint8_t t_15 = t_12;
if (!t_15) {
t_15 = (v2 >= 16);
}
if (t_15) {
int32_t t_16 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_16;
}
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_17), 0)) tn_panic(217, 61622714416, 0, 0);
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_5, 0)) tn_panic(1, 61622714416, t_18, l_5);
int32_t t_19 = (uint8_t)((char *)d_5)[t_18];
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_17, (t_19 - 48), &t_20), 0)) tn_panic(217, 61622714416, 0, 0);
v3 = t_20;
v2 = (v2 + 1);
}


int32_t t_21;
uint8_t t_22 = (v2 == 9);
if (!t_22) {
int32_t t_23 = v0->len;
t_22 = (v2 >= t_23);
}
uint8_t t_24 = t_22;
if (!t_24) {
static const struct { int32_t len; char d[6]; } s_25 = { 5, { 108,105,102,116,47,0 } };
int32_t t_26 = v0->len;
tn_str * t_27 = tn_slice(v0, 9, (int64_t)t_26, 61622714419);
tn_str * t_28 = tn_concat(((tn_str *)&s_25), t_27);
int32_t t_29 = f__at_building_steps(v1, t_28);
t_24 = (t_29 < 0);
}
uint8_t t_30 = t_24;
switch (t_30) {
case INT64_C(1):
{
t_21 = (-1);
break;
}
default: {
t_21 = v3;
break;
}
}
int32_t t_31 = t_21;
tn_release(mark); tn_del_out(dr_1); return t_31;
}
static inline int32_t f_first_building_steps(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 == 1);
switch (t_2) {
case INT64_C(1):
{
t_1 = 2;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v0 == 2);
switch (t_4) {
case INT64_C(1):
{
t_3 = 3;
break;
}
default: {
t_3 = 1;
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static tn_str * f_fault_building_steps(S_building_steps_Rooms * v0, S_building_steps_Way * v1, tn_str * v2) {
tn_str * v3;
int32_t v4;
int32_t v5;
tn_str * v6;
uint8_t v7;
int own3 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_1)));
if (!t_2) {
tn_arr * t_3 = v0->f0;
int32_t t_4 = f__at_building_steps(t_3, v2);
t_2 = (t_4 < 0);
}
if (t_2) {
static const struct { int32_t len; char d[52]; } s_5 = { 51, { 82,111,117,116,101,32,105,115,32,110,111,116,32,114,101,97,99,104,97,98,108,101,32,111,114,32,98,117,105,108,100,105,110,103,32,103,114,97,112,104,32,105,115,32,105,110,118,97,108,105,100,0 } };
return ((tn_str *)&s_5);
}
v3 = v2;
own3 = 0;
tn_arr * t_6 = v1->f0;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
tn_arr *r_11 = v1->f1; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
tn_arr *r_12 = v1->f0; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
tn_arr *r_13 = v1->f0; int64_t l_13 = r_13 ? r_13->len : 0; void *d_13 = r_13 ? r_13->p : 0;
tn_arr *r_14 = v1->f2; int64_t l_14 = r_14 ? r_14->len : 0; void *d_14 = r_14 ? r_14->p : 0;
tn_arr *r_15 = v1->f3; int64_t l_15 = r_15 ? r_15->len : 0; void *d_15 = r_15 ? r_15->p : 0;
tn_arr *r_16 = v1->f3; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
tn_arr *r_17 = v1->f0; int64_t l_17 = r_17 ? r_17->len : 0; void *d_17 = r_17 ? r_17->p : 0;
tn_arr *r_18 = v1->f3; int64_t l_18 = r_18 ? r_18->len : 0; void *d_18 = r_18 ? r_18->p : 0;
tn_arr *r_19 = v1->f3; int64_t l_19 = r_19 ? r_19->len : 0; void *d_19 = r_19 ? r_19->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_8, l_11) && tn_fits(INT64_C(0), 0, t_8, l_12) && tn_fits(INT64_C(0), 0, t_8, l_13) && tn_fits(INT64_C(0), 0, t_8, l_14) && tn_fits(INT64_C(0), 0, t_8, l_15) && tn_fits(INT64_C(0), 0, t_8, l_16) && tn_fits(INT64_C(0), 0, t_8, l_17) && tn_fits(INT64_C(0), 0, t_8, l_18) && tn_fits(INT64_C(0), 0, t_8, l_19), 1, 1.0)) {
for (v4 = 0; v4 < t_8; v4++) { tn_release(m_9); tn_del_round(dr_10);
tn_str * t_20 = ((tn_str * *)d_11)[(int64_t)v4];
if (((uint8_t)!tn_streq(t_20, v3))) {
static const struct { int32_t len; char d[31]; } s_21 = { 30, { 82,111,117,116,101,32,101,100,103,101,32,105,115,32,110,111,116,32,99,111,110,116,105,110,117,111,117,115,58,32,0 } };
tn_str * t_22 = ((tn_str * *)d_12)[(int64_t)v4];
tn_str * t_23 = tn_concat(((tn_str *)&s_21), t_22);
tn_str * t_24 = tn_keep_str(t_23, &sv0);
tn_side_exit(&sv0);
tn_str * t_25 = t_24;
tn_del_out(dr_10);
return t_25;
}
tn_arr * t_26 = v0->f1;
tn_str * t_27 = ((tn_str * *)d_13)[(int64_t)v4];
int32_t t_28 = f__at_building_steps(t_26, t_27);
v5 = t_28;
tn_str * t_29 = ((tn_str * *)d_14)[(int64_t)v4];
v6 = t_29;
uint8_t t_30 = (v5 < 0);
if (!t_30) {
tn_arr * t_31 = v0->f0;
int32_t t_32 = f__at_building_steps(t_31, v6);
t_30 = (t_32 < 0);
}
uint8_t t_33 = t_30;
if (!t_33) {
tn_arr * t_34 = v0->f2;
int64_t t_35 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 61622714432, t_35, t_34->len);
tn_str * t_36 = ((tn_str * *)t_34->p)[t_35];
uint8_t t_37 = ((uint8_t)tn_streq(t_36, v3));
if (t_37) {
tn_arr * t_38 = v0->f3;
int64_t t_39 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 61622714432, t_39, t_38->len);
tn_str * t_40 = ((tn_str * *)t_38->p)[t_39];
t_37 = ((uint8_t)tn_streq(t_40, v6));
}
uint8_t t_41 = t_37;
if (!t_41) {
tn_arr * t_42 = v0->f3;
int64_t t_43 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 61622714432, t_43, t_42->len);
tn_str * t_44 = ((tn_str * *)t_42->p)[t_43];
uint8_t t_45 = ((uint8_t)tn_streq(t_44, v3));
if (t_45) {
tn_arr * t_46 = v0->f2;
int64_t t_47 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 61622714432, t_47, t_46->len);
tn_str * t_48 = ((tn_str * *)t_46->p)[t_47];
t_45 = ((uint8_t)tn_streq(t_48, v6));
}
t_41 = t_45;
}
t_33 = (!t_41);
}
if (t_33) {
static const struct { int32_t len; char d[51]; } s_49 = { 50, { 82,111,117,116,101,32,99,111,110,110,101,99,116,105,111,110,32,100,111,101,115,32,110,111,116,32,106,111,105,110,32,116,104,101,32,114,101,113,117,101,115,116,101,100,32,114,111,111,109,115,0 } };
tn_str * t_50 = tn_keep_str(((tn_str *)&s_49), &sv0);
tn_side_exit(&sv0);
tn_str * t_51 = t_50;
tn_del_out(dr_10);
return t_51;
}
tn_arr * t_52 = v0->f4;
int64_t t_53 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 61622714435, t_53, t_52->len);
int32_t t_54 = ((int32_t *)t_52->p)[t_53];
int32_t t_55 = ((int32_t *)d_15)[(int64_t)v4];
v7 = (t_54 == t_55);
int32_t t_56 = ((int32_t *)d_16)[(int64_t)v4];
if ((t_56 == 2)) {
uint8_t t_57 = (!v7);
if (!t_57) {
tn_str * t_58 = ((tn_str * *)d_17)[(int64_t)v4];
tn_arr * t_59 = v0->f5;
int32_t t_60 = f_lift_building_steps(t_58, t_59);
t_57 = (t_60 < 0);
}
if (t_57) {
static const struct { int32_t len; char d[44]; } s_61 = { 43, { 82,111,117,116,101,32,114,101,102,101,114,101,110,99,101,115,32,97,110,32,105,110,118,97,108,105,100,32,108,105,102,116,32,99,111,110,110,101,99,116,105,111,110,0 } };
tn_str * t_62 = tn_keep_str(((tn_str *)&s_61), &sv0);
tn_side_exit(&sv0);
tn_str * t_63 = t_62;
tn_del_out(dr_10);
return t_63;
}
} else {
int32_t t_64 = ((int32_t *)d_18)[(int64_t)v4];
if ((t_64 == 1)) {
if ((!v7)) {
static const struct { int32_t len; char d[35]; } s_65 = { 34, { 82,111,117,116,101,32,104,97,115,32,97,32,110,111,110,45,115,116,97,105,114,32,115,116,97,105,114,32,97,99,116,105,111,110,0 } };
tn_str * t_66 = tn_keep_str(((tn_str *)&s_65), &sv0);
tn_side_exit(&sv0);
tn_str * t_67 = t_66;
tn_del_out(dr_10);
return t_67;
}
} else {
uint8_t t_68 = (!v7);
if (!t_68) {
int32_t t_69 = ((int32_t *)d_19)[(int64_t)v4];
t_68 = (t_69 != 0);
}
if (t_68) {
static const struct { int32_t len; char d[41]; } s_70 = { 40, { 82,111,117,116,101,32,104,97,115,32,97,110,32,117,110,115,117,112,112,111,114,116,101,100,32,109,111,118,101,109,101,110,116,32,97,99,116,105,111,110,0 } };
tn_str * t_71 = tn_keep_str(((tn_str *)&s_70), &sv0);
tn_side_exit(&sv0);
tn_str * t_72 = t_71;
tn_del_out(dr_10);
return t_72;
}
}
}
v3 = tn_set_in(v3, own3, v6, &sv0); own3 = 1;
}
} else {
for (v4 = 0; v4 < t_8; v4++) { tn_release(m_9); tn_del_round(dr_10);
tn_arr * t_73 = v1->f1;
int64_t t_74 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)t_73->len, 0)) tn_panic(1, 61622714429, t_74, t_73->len);
tn_str * t_75 = ((tn_str * *)t_73->p)[t_74];
if (((uint8_t)!tn_streq(t_75, v3))) {
static const struct { int32_t len; char d[31]; } s_76 = { 30, { 82,111,117,116,101,32,101,100,103,101,32,105,115,32,110,111,116,32,99,111,110,116,105,110,117,111,117,115,58,32,0 } };
tn_arr * t_77 = v1->f0;
int64_t t_78 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 61622714429, t_78, t_77->len);
tn_str * t_79 = ((tn_str * *)t_77->p)[t_78];
tn_str * t_80 = tn_concat(((tn_str *)&s_76), t_79);
tn_str * t_81 = tn_keep_str(t_80, &sv0);
tn_side_exit(&sv0);
tn_str * t_82 = t_81;
tn_del_out(dr_10);
return t_82;
}
tn_arr * t_83 = v0->f1;
tn_arr * t_84 = v1->f0;
int64_t t_85 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)t_84->len, 0)) tn_panic(1, 61622714430, t_85, t_84->len);
tn_str * t_86 = ((tn_str * *)t_84->p)[t_85];
int32_t t_87 = f__at_building_steps(t_83, t_86);
v5 = t_87;
tn_arr * t_88 = v1->f2;
int64_t t_89 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)t_88->len, 0)) tn_panic(1, 61622714431, t_89, t_88->len);
tn_str * t_90 = ((tn_str * *)t_88->p)[t_89];
v6 = t_90;
uint8_t t_91 = (v5 < 0);
if (!t_91) {
tn_arr * t_92 = v0->f0;
int32_t t_93 = f__at_building_steps(t_92, v6);
t_91 = (t_93 < 0);
}
uint8_t t_94 = t_91;
if (!t_94) {
tn_arr * t_95 = v0->f2;
int64_t t_96 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)t_95->len, 0)) tn_panic(1, 61622714432, t_96, t_95->len);
tn_str * t_97 = ((tn_str * *)t_95->p)[t_96];
uint8_t t_98 = ((uint8_t)tn_streq(t_97, v3));
if (t_98) {
tn_arr * t_99 = v0->f3;
int64_t t_100 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)t_99->len, 0)) tn_panic(1, 61622714432, t_100, t_99->len);
tn_str * t_101 = ((tn_str * *)t_99->p)[t_100];
t_98 = ((uint8_t)tn_streq(t_101, v6));
}
uint8_t t_102 = t_98;
if (!t_102) {
tn_arr * t_103 = v0->f3;
int64_t t_104 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 61622714432, t_104, t_103->len);
tn_str * t_105 = ((tn_str * *)t_103->p)[t_104];
uint8_t t_106 = ((uint8_t)tn_streq(t_105, v3));
if (t_106) {
tn_arr * t_107 = v0->f2;
int64_t t_108 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)t_107->len, 0)) tn_panic(1, 61622714432, t_108, t_107->len);
tn_str * t_109 = ((tn_str * *)t_107->p)[t_108];
t_106 = ((uint8_t)tn_streq(t_109, v6));
}
t_102 = t_106;
}
t_94 = (!t_102);
}
if (t_94) {
static const struct { int32_t len; char d[51]; } s_110 = { 50, { 82,111,117,116,101,32,99,111,110,110,101,99,116,105,111,110,32,100,111,101,115,32,110,111,116,32,106,111,105,110,32,116,104,101,32,114,101,113,117,101,115,116,101,100,32,114,111,111,109,115,0 } };
tn_str * t_111 = tn_keep_str(((tn_str *)&s_110), &sv0);
tn_side_exit(&sv0);
tn_str * t_112 = t_111;
tn_del_out(dr_10);
return t_112;
}
tn_arr * t_113 = v0->f4;
int64_t t_114 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)t_113->len, 0)) tn_panic(1, 61622714435, t_114, t_113->len);
int32_t t_115 = ((int32_t *)t_113->p)[t_114];
tn_arr * t_116 = v1->f3;
int64_t t_117 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)t_116->len, 0)) tn_panic(1, 61622714435, t_117, t_116->len);
int32_t t_118 = ((int32_t *)t_116->p)[t_117];
v7 = (t_115 == t_118);
tn_arr * t_119 = v1->f3;
int64_t t_120 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)t_119->len, 0)) tn_panic(1, 61622714436, t_120, t_119->len);
int32_t t_121 = ((int32_t *)t_119->p)[t_120];
if ((t_121 == 2)) {
uint8_t t_122 = (!v7);
if (!t_122) {
tn_arr * t_123 = v1->f0;
int64_t t_124 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)t_123->len, 0)) tn_panic(1, 61622714437, t_124, t_123->len);
tn_str * t_125 = ((tn_str * *)t_123->p)[t_124];
tn_arr * t_126 = v0->f5;
int32_t t_127 = f_lift_building_steps(t_125, t_126);
t_122 = (t_127 < 0);
}
if (t_122) {
static const struct { int32_t len; char d[44]; } s_128 = { 43, { 82,111,117,116,101,32,114,101,102,101,114,101,110,99,101,115,32,97,110,32,105,110,118,97,108,105,100,32,108,105,102,116,32,99,111,110,110,101,99,116,105,111,110,0 } };
tn_str * t_129 = tn_keep_str(((tn_str *)&s_128), &sv0);
tn_side_exit(&sv0);
tn_str * t_130 = t_129;
tn_del_out(dr_10);
return t_130;
}
} else {
tn_arr * t_131 = v1->f3;
int64_t t_132 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)t_131->len, 0)) tn_panic(1, 61622714438, t_132, t_131->len);
int32_t t_133 = ((int32_t *)t_131->p)[t_132];
if ((t_133 == 1)) {
if ((!v7)) {
static const struct { int32_t len; char d[35]; } s_134 = { 34, { 82,111,117,116,101,32,104,97,115,32,97,32,110,111,110,45,115,116,97,105,114,32,115,116,97,105,114,32,97,99,116,105,111,110,0 } };
tn_str * t_135 = tn_keep_str(((tn_str *)&s_134), &sv0);
tn_side_exit(&sv0);
tn_str * t_136 = t_135;
tn_del_out(dr_10);
return t_136;
}
} else {
uint8_t t_137 = (!v7);
if (!t_137) {
tn_arr * t_138 = v1->f3;
int64_t t_139 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)t_138->len, 0)) tn_panic(1, 61622714440, t_139, t_138->len);
int32_t t_140 = ((int32_t *)t_138->p)[t_139];
t_137 = (t_140 != 0);
}
if (t_137) {
static const struct { int32_t len; char d[41]; } s_141 = { 40, { 82,111,117,116,101,32,104,97,115,32,97,110,32,117,110,115,117,112,112,111,114,116,101,100,32,109,111,118,101,109,101,110,116,32,97,99,116,105,111,110,0 } };
tn_str * t_142 = tn_keep_str(((tn_str *)&s_141), &sv0);
tn_side_exit(&sv0);
tn_str * t_143 = t_142;
tn_del_out(dr_10);
return t_143;
}
}
}
v3 = tn_set_in(v3, own3, v6, &sv0); own3 = 1;
}
tn_release(m_9); tn_del_round(dr_10);
}
tn_side_exit(&sv0); tn_del_out(dr_10);
static const struct { int32_t len; char d[1]; } s_144 = { 0, { 0 } };
return ((tn_str *)&s_144);
}
static inline int32_t f_pump_building_steps(int32_t v0, int32_t v1, int32_t v2, void * v3, void * v4, void * v5) {
if ((v0 == 3)) {
int32_t t_1;
uint8_t t_2 = ((uint8_t (*)(void *, int32_t))*(void **)v3)(v3, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 5;
break;
}
default: {
int32_t t_4;
uint8_t t_5 = ((uint8_t (*)(void *, int32_t))*(void **)v4)(v4, v1);
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = 4;
break;
}
default: {
t_4 = 3;
break;
}
}
t_1 = t_4;
break;
}
}
return t_1;
}
uint8_t t_7 = (v0 == 4);
if (t_7) {
uint8_t t_8 = ((uint8_t (*)(void *, int32_t))*(void **)v3)(v3, v1);
t_7 = t_8;
}
if (t_7) {
return 5;
}
uint8_t t_9 = (v0 == 6);
if (t_9) {
uint8_t t_10 = ((uint8_t (*)(void *, int32_t))*(void **)v5)(v5, v2);
t_9 = t_10;
}
if (t_9) {
return 7;
}
uint8_t t_11 = (v0 == 7);
if (t_11) {
uint8_t t_12 = ((uint8_t (*)(void *, int32_t))*(void **)v3)(v3, v2);
t_11 = t_12;
}
if (t_11) {
return 8;
}
return v0;
}
static inline uint8_t f_sound_building_stream(double v0, double v1, uint64_t v2, uint64_t v3, uint64_t v4) {
uint8_t t_1 = ((v0 - v0) == (0.0));
if (t_1) {
t_1 = ((v1 - v1) == (0.0));
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v0 >= (0.0));
}
uint8_t t_3 = t_2;
if (t_3) {
t_3 = (v1 >= v0);
}
uint8_t t_4 = t_3;
if (t_4) {
t_4 = (v1 <= (4000000.0));
}
uint8_t t_5 = t_4;
if (t_5) {
t_5 = (v2 <= ((uint64_t)UINT64_C(65536)));
}
uint8_t t_6 = t_5;
if (t_6) {
t_6 = (v3 <= ((uint64_t)UINT64_C(4096)));
}
uint8_t t_7 = t_6;
if (t_7) {
t_7 = (v4 <= ((uint64_t)UINT64_C(4096)));
}
return t_7;
}
static inline double f__gap_building_stream(double v0, double v1, double v2) {
double v3;
v3 = (v0 - v2);
if (((uint8_t)tn_lt_f64(v3, (v2 - v1)))) {
v3 = (v2 - v1);
}
double t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f64(v3, (0.0)));
switch (t_2) {
case INT64_C(1):
{
t_1 = (0.0);
break;
}
default: {
t_1 = v3;
break;
}
}
return t_1;
}
static inline double f_away_building_stream(tn_arr * v0, int32_t v1, int32_t v2) {
double v3;
double v4;
int32_t v5;
double v6;
double v7;
uint8_t v8;
double v9;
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
double v20;
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454036, t_1, v0->len);
double t_2 = ((double *)v0->p)[t_1];
v3 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 122490454037, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454037, t_4, v0->len);
double t_5 = ((double *)v0->p)[t_4];
v4 = t_5;
uint8_t t_6 = ((v3 - v3) == (0.0));
if (t_6) {
t_6 = ((v4 - v4) == (0.0));
}
uint8_t t_7 = t_6;
if (t_7) {
t_7 = ((uint8_t)tn_lt_f64((0.0), v3));
}
uint8_t t_8 = t_7;
if (t_8) {
t_8 = ((uint8_t)tn_lt_f64((0.0), v4));
}
if ((!t_8)) {
return (-1.0);
}
int64_t l_9 = v0->len; void *d_9 = (void *)v0->p;
int64_t t_10 = v1;
int64_t t_11 = 2;
int64_t t_12 = t_10 + t_11;
int64_t t_13 = INT64_C(0) + t_12;
int64_t t_14 = v1;
int64_t t_15 = 5;
int64_t t_16 = t_14 + t_15;
int64_t t_17 = INT64_C(0) + t_16;
if (__builtin_expect_with_probability(t_12 == (int32_t)t_12 && tn_fits_int(t_13, 0, 3) && tn_fits(t_13, 0, 3, l_9) && t_16 == (int32_t)t_16 && tn_fits_int(t_17, 0, 3) && tn_fits(t_17, 0, 3, l_9), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) { 
double t_18 = ((double *)d_9)[(((int64_t)v1 + (int64_t)2) + (int64_t)v5)];
v6 = t_18;
double t_19 = ((double *)d_9)[(((int64_t)v1 + (int64_t)5) + (int64_t)v5)];
v7 = t_19;
uint8_t t_20 = ((v6 - v6) == (0.0));
if (t_20) {
t_20 = ((v7 - v7) == (0.0));
}
uint8_t t_21 = t_20;
if (t_21) {
t_21 = (v6 <= v7);
}
if ((!t_21)) {
return (-1.0);
}
}
} else {
for (v5 = 0; v5 < 3; v5++) { 
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_22), 0)) tn_panic(217, 122490454040, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v5, &t_23), 0)) tn_panic(217, 122490454040, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_9, 0)) tn_panic(1, 122490454040, t_24, l_9);
double t_25 = ((double *)d_9)[t_24];
v6 = t_25;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v1, 5, &t_26), 0)) tn_panic(217, 122490454041, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, v5, &t_27), 0)) tn_panic(217, 122490454041, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_9, 0)) tn_panic(1, 122490454041, t_28, l_9);
double t_29 = ((double *)d_9)[t_28];
v7 = t_29;
uint8_t t_30 = ((v6 - v6) == (0.0));
if (t_30) {
t_30 = ((v7 - v7) == (0.0));
}
uint8_t t_31 = t_30;
if (t_31) {
t_31 = (v6 <= v7);
}
if ((!t_31)) {
return (-1.0);
}
}

}

uint8_t t_32 = (v2 == 1);
if (!t_32) {
t_32 = (v2 == 3);
}
v8 = t_32;
int32_t t_33;
uint8_t t_34 = v8;
switch (t_34) {
case INT64_C(1):
{
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_35), 0)) tn_panic(217, 122490454045, 0, 0);
t_33 = t_35;
break;
}
default: {
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_36), 0)) tn_panic(217, 122490454045, 0, 0);
t_33 = t_36;
break;
}
}
int64_t t_37 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454045, t_37, v0->len);
double t_38 = ((double *)v0->p)[t_37];
v9 = t_38;
int32_t t_39;
uint8_t t_40 = v8;
switch (t_40) {
case INT64_C(1):
{
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_41), 0)) tn_panic(217, 122490454046, 0, 0);
t_39 = t_41;
break;
}
default: {
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v1, 5, &t_42), 0)) tn_panic(217, 122490454046, 0, 0);
t_39 = t_42;
break;
}
}
int64_t t_43 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454046, t_43, v0->len);
double t_44 = ((double *)v0->p)[t_43];
v10 = t_44;
int32_t t_45;
uint8_t t_46 = v8;
switch (t_46) {
case INT64_C(1):
{
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_47), 0)) tn_panic(217, 122490454047, 0, 0);
t_45 = t_47;
break;
}
default: {
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_48), 0)) tn_panic(217, 122490454047, 0, 0);
t_45 = t_48;
break;
}
}
int64_t t_49 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454047, t_49, v0->len);
double t_50 = ((double *)v0->p)[t_49];
v11 = t_50;
int32_t t_51;
uint8_t t_52 = v8;
switch (t_52) {
case INT64_C(1):
{
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v1, 5, &t_53), 0)) tn_panic(217, 122490454048, 0, 0);
t_51 = t_53;
break;
}
default: {
int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_54), 0)) tn_panic(217, 122490454048, 0, 0);
t_51 = t_54;
break;
}
}
int64_t t_55 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454048, t_55, v0->len);
double t_56 = ((double *)v0->p)[t_55];
v12 = t_56;
uint8_t t_57 = (v2 == 1);
if (!t_57) {
t_57 = (v2 == 2);
}
if (t_57) {
double t_58;
uint8_t t_59 = v8;
switch (t_59) {
case INT64_C(1):
{
t_58 = v4;
break;
}
default: {
t_58 = v3;
break;
}
}
v13 = t_58;
v14 = v9;
v9 = (v13 - v10);
v10 = (v13 - v14);
}
uint8_t t_60 = (v2 == 2);
if (!t_60) {
t_60 = (v2 == 3);
}
if (t_60) {
double t_61;
uint8_t t_62 = v8;
switch (t_62) {
case INT64_C(1):
{
t_61 = v3;
break;
}
default: {
t_61 = v4;
break;
}
}
v15 = t_61;
v16 = v11;
v11 = (v15 - v12);
v12 = (v15 - v16);
}
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v1, 8, &t_63), 0)) tn_panic(217, 122490454061, 0, 0);
int64_t t_64 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454061, t_64, v0->len);
double t_65 = ((double *)v0->p)[t_64];
double t_66 = f__gap_building_stream(v9, v10, t_65);
v17 = t_66;
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_67), 0)) tn_panic(217, 122490454062, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454062, t_68, v0->len);
double t_69 = ((double *)v0->p)[t_68];
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v1, 6, &t_70), 0)) tn_panic(217, 122490454062, 0, 0);
int64_t t_71 = (int64_t)t_70;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454062, t_71, v0->len);
double t_72 = ((double *)v0->p)[t_71];
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(v1, 9, &t_73), 0)) tn_panic(217, 122490454062, 0, 0);
int64_t t_74 = (int64_t)t_73;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454062, t_74, v0->len);
double t_75 = ((double *)v0->p)[t_74];
double t_76 = f__gap_building_stream(t_69, t_72, t_75);
v18 = t_76;
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(v1, 10, &t_77), 0)) tn_panic(217, 122490454063, 0, 0);
int64_t t_78 = (int64_t)t_77;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v0->len, 0)) tn_panic(1, 122490454063, t_78, v0->len);
double t_79 = ((double *)v0->p)[t_78];
double t_80 = f__gap_building_stream(v11, v12, t_79);
v19 = t_80;
v20 = (((v17 * v17) + (v18 * v18)) + (v19 * v19));
double t_81;
uint8_t t_82 = ((v20 - v20) == (0.0));
switch (t_82) {
case INT64_C(1):
{
t_81 = v20;
break;
}
default: {
t_81 = (-1.0);
break;
}
}
return t_81;
}
static tn_enum * f_plan_building_stream(double v0, double v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, void * v10) {
tn_map * v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
int32_t v15;
double v16;
double v17;
S_building_stream__Seen v18;
S_building_stream__Seen v19;
tn_arr * v20;
tn_arr * v21;
int32_t v22;
S_building_stream__Seen v23;
int32_t v24;
tn_map * t_1 = tn_map_new(0);
v11 = t_1;
tn_arr * t_2 = tn_arr_new(0, sizeof(S_building_stream__Seen), 122490454072);
v12 = t_2;
v13 = 0;
v14 = 0;
int32_t t_3 = v5->len;
int32_t t_4 = t_3;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
{
for (v15 = 0; v15 < t_4; v15++) { tn_release(m_5); tn_del_round(dr_6);
double t_7;
int64_t t_8 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v6->len, 0)) tn_panic(1, 122490454076, t_8, v6->len);
int32_t t_9 = ((int32_t *)v6->p)[t_8];
uint8_t t_10 = (t_9 < 0);
if (!t_10) {
int64_t t_11 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v5->len, 0)) tn_panic(1, 122490454076, t_11, v5->len);
uint64_t t_12 = ((uint64_t *)v5->p)[t_11];
uint8_t t_13 = tn_map_find(v11, (int64_t)t_12, 2) != 0;
t_10 = t_13;
}
uint8_t t_14 = t_10;
switch (t_14) {
case INT64_C(1):
{
t_7 = (-1.0);
break;
}
default: {
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(11, v15, &t_15), 0)) tn_panic(217, 122490454076, 0, 0);
int64_t t_16 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v6->len, 0)) tn_panic(1, 122490454076, t_16, v6->len);
int32_t t_17 = ((int32_t *)v6->p)[t_16];
double t_18 = f_away_building_stream(v7, t_15, t_17);
t_7 = t_18;
break;
}
}
v16 = t_7;
if (((uint8_t)tn_lt_f64(v16, (0.0)))) {
static const struct { int32_t len; char d[47]; } s_19 = { 46, { 73,110,118,97,108,105,100,32,111,114,32,100,117,112,108,105,99,97,116,101,32,98,117,105,108,100,105,110,103,32,115,116,114,101,97,109,32,99,97,110,100,105,100,97,116,101,0 } };
tn_str * t_20 = tn_keep_str(((tn_str *)&s_19), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_21 = tn_alloc_in(&sv0, sizeof(V_93a359bc_12));
#else
tn_enum * t_21 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_12));
#endif
t_21->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_21)->f0 = t_20;
#else
((V_ea9277c9_12 *)t_21)->f0 = t_20;
#endif
tn_enum * t_22 = t_21;
tn_side_exit(&sv0);
tn_enum * t_23 = t_22;
tn_del_out(dr_6);
return t_23;
}
int64_t t_24 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v5->len, 0)) tn_panic(1, 122490454078, t_24, v5->len);
uint64_t t_25 = ((uint64_t *)v5->p)[t_24];
*(uint8_t *)tn_map_put_in(v11, (int64_t)t_25, 2, &sv0) = 1;
double t_26;
int64_t t_27 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v8->len, 0)) tn_panic(1, 122490454079, t_27, v8->len);
uint8_t t_28 = ((tn_u8 *)v8->p)[t_27];
uint8_t t_29 = t_28;
switch (t_29) {
case INT64_C(1):
{
t_26 = v1;
break;
}
default: {
t_26 = v0;
break;
}
}
v17 = t_26;
if (((uint8_t)tn_lt_f64((v17 * v17), v16))) {
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v13, 1, &t_30), 0)) tn_panic(217, 122490454080, 0, 0);
v13 = t_30;
} else {
int64_t t_31 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v5->len, 0)) tn_panic(1, 122490454080, t_31, v5->len);
uint64_t t_32 = ((uint64_t *)v5->p)[t_31];
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow_in(v12, sizeof(S_building_stream__Seen), &sv0);
((S_building_stream__Seen *)v12->p)[v12->len++] = ((S_building_stream__Seen){ .f0 = v16, .f1 = t_32, .f2 = v15 });
}
int64_t t_33 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v9->len, 0)) tn_panic(1, 122490454081, t_33, v9->len);
int32_t t_34 = ((int32_t *)v9->p)[t_33];
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, 1, &t_35), 0)) tn_panic(217, 122490454081, 0, 0);
int32_t t_36 = t_35 > v14 ? t_35 : v14;
v14 = t_36;
}
tn_release(m_5); tn_del_round(dr_6);
}
tn_side_exit(&sv0); tn_del_out(dr_6);
tn_arr *x_37 = v12;
int64_t n_37 = x_37->len;
S_building_stream__Seen *p_37 = x_37->p;
tn_arr *t_37 = tn_arr_new(n_37, 8, 122490454083);
uint64_t *o_37 = t_37->p;
struct c_mesh_reduce_236 c_mesh_reduce_236 = { p_37, o_37 };
if (tn_par(w_mesh_reduce_223, &c_mesh_reduce_236, sizeof c_mesh_reduce_236, n_37, 6, 0)) {
} else {
for (int64_t i_37 = 0; i_37 < n_37; i_37++) {
v18 = p_37[i_37];
uint64_t t_38 = v18.f1;
o_37[i_37] = t_38;
}
}
tn_sort_keys(x_37, sizeof(S_building_stream__Seen), t_37, 7);
tn_arr *x_39 = v12;
int64_t n_39 = x_39->len;
S_building_stream__Seen *p_39 = x_39->p;
tn_arr *t_39 = tn_arr_new(n_39, 8, 122490454084);
double *o_39 = t_39->p;
struct c_mesh_reduce_237 c_mesh_reduce_237 = { p_39, o_39 };
if (tn_par(w_mesh_reduce_224, &c_mesh_reduce_237, sizeof c_mesh_reduce_237, n_39, 6, 0)) {
} else {
for (int64_t i_39 = 0; i_39 < n_39; i_39++) {
v19 = p_39[i_39];
double t_40 = v19.f0;
o_39[i_39] = t_40;
}
}
tn_sort_keys(x_39, sizeof(S_building_stream__Seen), t_39, 9);
tn_arr * t_41 = tn_arr_fill(v14, &(int32_t){ 0 }, 4, 122490454085);
v20 = t_41;
tn_arr * t_42 = tn_del_arr_new(0, 3, 4, 4832, 122490454086);
((int32_t *)t_42->p)[0] = v13;
((int32_t *)t_42->p)[1] = 0;
((int32_t *)t_42->p)[2] = 0;
v21 = t_42;
v22 = 0;
tn_arr * t_43 = v12;
for (int64_t it_43 = 0; it_43 < t_43->len; it_43++) { 
v23 = ((S_building_stream__Seen *)t_43->p)[it_43];
int32_t t_44 = v23.f2;
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v9->len, 0)) tn_panic(1, 122490454089, t_45, v9->len);
int32_t t_46 = ((int32_t *)v9->p)[t_45];
v24 = t_46;
int32_t t_47 = v21->len;
if (((t_47 - 3) >= v2)) {
int64_t t_48 = (int64_t)1;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v21->len, 0)) tn_panic(1, 122490454091, t_48, v21->len);
int32_t t_49 = ((int32_t *)v21->p)[t_48];
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, 1, &t_50), 0)) tn_panic(217, 122490454091, 0, 0);
((int32_t *)v21->p)[t_48] = t_50;
continue;
}
int64_t t_51 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v20->len, 0)) tn_panic(1, 122490454094, t_51, v20->len);
int32_t t_52 = ((int32_t *)v20->p)[t_51];
if ((t_52 != 1)) {
if ((v22 >= v4)) {
int64_t t_53 = (int64_t)1;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v21->len, 0)) tn_panic(1, 122490454096, t_53, v21->len);
int32_t t_54 = ((int32_t *)v21->p)[t_53];
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, 1, &t_55), 0)) tn_panic(217, 122490454096, 0, 0);
((int32_t *)v21->p)[t_53] = t_55;
continue;
}
int64_t t_56 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v20->len, 0)) tn_panic(1, 122490454099, t_56, v20->len);
int32_t t_57 = ((int32_t *)v20->p)[t_56];
if ((t_57 == 0)) {
int64_t t_58 = (int64_t)v24;
int32_t t_59;
uint8_t t_60 = ((uint8_t (*)(void *, int32_t))*(void **)v10)(v10, v24);
uint8_t t_61 = t_60;
switch (t_61) {
case INT64_C(1):
{
t_59 = 3;
break;
}
default: {
t_59 = 2;
break;
}
}
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v20->len, 0)) tn_panic(1, 122490454099, t_58, v20->len);
((int32_t *)v20->p)[t_58] = t_59;
}
int64_t t_62 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v20->len, 0)) tn_panic(1, 122490454100, t_62, v20->len);
int32_t t_63 = ((int32_t *)v20->p)[t_62];
if ((t_63 == 2)) {
int64_t t_64 = (int64_t)2;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v21->len, 0)) tn_panic(1, 122490454101, t_64, v21->len);
int32_t t_65 = ((int32_t *)v21->p)[t_64];
if ((t_65 >= v3)) {
int64_t t_66 = (int64_t)1;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v21->len, 0)) tn_panic(1, 122490454102, t_66, v21->len);
int32_t t_67 = ((int32_t *)v21->p)[t_66];
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(t_67, 1, &t_68), 0)) tn_panic(217, 122490454102, 0, 0);
((int32_t *)v21->p)[t_66] = t_68;
continue;
}
int64_t t_69 = (int64_t)2;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v21->len, 0)) tn_panic(1, 122490454105, t_69, v21->len);
int32_t t_70 = ((int32_t *)v21->p)[t_69];
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(t_70, 1, &t_71), 0)) tn_panic(217, 122490454105, 0, 0);
((int32_t *)v21->p)[t_69] = t_71;
}
int64_t t_72 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v20->len, 0)) tn_panic(1, 122490454107, t_72, v20->len);
((int32_t *)v20->p)[t_72] = 1;
v22 = (v22 + 1);
}
int32_t t_73 = v23.f2;
tn_del_alive(v21, 0, 122490454110);
if (__builtin_expect(v21->len == v21->cap, 0)) tn_grow(v21, 4);
((int32_t *)v21->p)[v21->len++] = t_73;
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_74 = tn_alloc(sizeof(V_caa9cd69_11));
#else
tn_enum * t_74 = tn_alloc(sizeof(V_9cbc26ad_11));
#endif
t_74->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_11 *)t_74)->f0 = v21;
#else
((V_9cbc26ad_11 *)t_74)->f0 = v21;
#endif
return t_74;
}
static inline uint8_t f_is_name_object_patch(tn_str * v0) {
int32_t v1;
int32_t v2;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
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
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_6, 0)) tn_panic(1, 40282095658, t_7, l_6);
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
static E_d5df102a f_sixteenths_object_patch(tn_str * v0) {
int32_t v1;
uint8_t v2;
uint8_t v3;
int64_t v4;
int64_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
v1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)!tn_streq(v0, ((tn_str *)&s_1)));
if (t_2) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 40282095667, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
t_2 = (t_4 == 45);
}
v2 = t_2;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
uint8_t t_6 = ((uint8_t)!tn_streq(v0, ((tn_str *)&s_5)));
if (t_6) {
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 40282095668, t_7, v0->len);
int32_t t_8 = (uint8_t)v0->d[t_7];
uint8_t t_9 = (t_8 == 45);
if (!t_9) {
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 40282095668, t_10, v0->len);
int32_t t_11 = (uint8_t)v0->d[t_10];
t_9 = (t_11 == 43);
}
t_6 = t_9;
}
if (t_6) {
v1 = 1;
}
v3 = 0;
v4 = ((int64_t)INT64_C(0));
int64_t l_12 = v0->len; void *d_12 = (void *)v0->d;
for (;;) { 
int32_t t_13 = v0->len;
uint8_t t_14 = (v1 < t_13);
if (t_14) {
int64_t t_15 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_12, 0)) tn_panic(1, 40282095671, t_15, l_12);
int32_t t_16 = (uint8_t)((char *)d_12)[t_15];
t_14 = (t_16 >= 48);
}
uint8_t t_17 = t_14;
if (t_17) {
int64_t t_18 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_12, 0)) tn_panic(1, 40282095671, t_18, l_12);
int32_t t_19 = (uint8_t)((char *)d_12)[t_18];
t_17 = (t_19 <= 57);
}
if (!t_17) break;
if ((v4 <= INT64_C(140737488355327))) {
int64_t t_20 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_12, 0)) tn_panic(1, 40282095672, t_20, l_12);
int32_t t_21 = (uint8_t)((char *)d_12)[t_20];
v4 = ((v4 * INT64_C(10)) + ((int64_t)(((int64_t)t_21) - INT64_C(48))));
}
v1 = (v1 + 1);
v3 = 1;
}


v5 = ((int64_t)INT64_C(0));
v6 = ((int64_t)INT64_C(1));
int32_t t_22 = v0->len;
uint8_t t_23 = (v1 < t_22);
if (t_23) {
int64_t t_24 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 40282095678, t_24, v0->len);
int32_t t_25 = (uint8_t)v0->d[t_24];
t_23 = (t_25 == 46);
}
if (t_23) {
v1 = (v1 + 1);
int64_t l_26 = v0->len; void *d_26 = (void *)v0->d;
for (;;) { 
int32_t t_27 = v0->len;
uint8_t t_28 = (v1 < t_27);
if (t_28) {
int64_t t_29 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_26, 0)) tn_panic(1, 40282095680, t_29, l_26);
int32_t t_30 = (uint8_t)((char *)d_26)[t_29];
t_28 = (t_30 >= 48);
}
uint8_t t_31 = t_28;
if (t_31) {
int64_t t_32 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_26, 0)) tn_panic(1, 40282095680, t_32, l_26);
int32_t t_33 = (uint8_t)((char *)d_26)[t_32];
t_31 = (t_33 <= 57);
}
if (!t_31) break;
if ((v6 < INT64_C(1000000000))) {
int64_t t_34 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_26, 0)) tn_panic(1, 40282095682, t_34, l_26);
int32_t t_35 = (uint8_t)((char *)d_26)[t_34];
v5 = ((v5 * INT64_C(10)) + ((int64_t)(((int64_t)t_35) - INT64_C(48))));
v6 = (v6 * INT64_C(10));
}
v1 = (v1 + 1);
v3 = 1;
}


}
uint8_t t_36 = (!v3);
if (!t_36) {
int32_t t_37 = v0->len;
t_36 = (v1 < t_37);
}
if (t_36) {
return ((E_d5df102a){ .tag = 1 });
}
int64_t t_38 = INT64_C(2);
int64_t t_39 = ((v5 * INT64_C(65536)) + (v6 / t_38));
if (__builtin_expect(v6 == 0, 0)) tn_panic(2, 40282095690, 0, 0);
if (__builtin_expect(v6 == -1 && t_39 == INT64_MIN, 0)) tn_panic(3, 40282095690, 0, 0);
v7 = (t_39 / v6);
int64_t t_40 = (INT64_C(9223372036854775807) - v7);
int64_t t_41 = INT64_C(65536);
if ((v4 > (t_40 / t_41))) {
return ((E_d5df102a){ .tag = 1 });
}
v8 = ((v4 * INT64_C(65536)) + v7);
E_d5df102a t_42;
uint8_t t_43 = v2;
switch (t_43) {
case INT64_C(1):
{
t_42 = ((E_d5df102a){ .tag = 0, .v0_0 = (- v8) });
break;
}
default: {
t_42 = ((E_d5df102a){ .tag = 0, .v0_0 = v8 });
break;
}
}
return t_42;
}
static E_d5df102a f_slot_number(S_json_tree_Tree * v0) {
uint8_t v1;
int32_t v2;
uint64_t v3;
uint64_t v4;
int32_t v5;
int32_t v6;
uint64_t v7;
int32_t t_1 = v0->f0;
if ((t_1 != 2)) {
return ((E_d5df102a){ .tag = 1 });
}
tn_str * t_2 = v0->f1;
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
uint8_t t_4 = ((uint8_t)!tn_streq(t_2, ((tn_str *)&s_3)));
if (t_4) {
tn_str * t_5 = v0->f1;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 40282095699, t_6, t_5->len);
int32_t t_7 = (uint8_t)t_5->d[t_6];
t_4 = (t_7 == 45);
}
v1 = t_4;
int32_t t_8;
uint8_t t_9 = v1;
switch (t_9) {
case INT64_C(1):
{
t_8 = 1;
break;
}
default: {
t_8 = 0;
break;
}
}
v2 = t_8;
tn_str * t_10 = v0->f1;
int32_t t_11 = t_10->len;
if ((t_11 == v2)) {
return ((E_d5df102a){ .tag = 1 });
}
uint64_t t_12;
uint8_t t_13 = v1;
switch (t_13) {
case INT64_C(1):
{
t_12 = ((uint64_t)((uint64_t)((uint64_t)UINT64_C(1)) << (((uint64_t)UINT64_C(63)) & 63)));
break;
}
default: {
t_12 = (~((uint64_t)UINT64_C(0)));
break;
}
}
v3 = t_12;
v4 = ((uint64_t)UINT64_C(0));
tn_str * t_14 = v0->f1;
int32_t t_15 = t_14->len;
int32_t t_16 = t_15;
{
for (v5 = v2; v5 < t_16; v5++) { 
tn_str * t_17 = v0->f1;
int64_t t_18 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 40282095705, t_18, t_17->len);
int32_t t_19 = (uint8_t)t_17->d[t_18];
v6 = t_19;
uint8_t t_20 = (v6 < 48);
if (!t_20) {
t_20 = (v6 > 57);
}
if (t_20) {
return ((E_d5df102a){ .tag = 1 });
}
v7 = ((uint64_t)(((int64_t)v6) - INT64_C(48)));
uint64_t t_21 = (v3 - v7);
uint64_t t_22 = ((uint64_t)UINT64_C(10));
if (__builtin_expect(t_22 == 0, 0)) tn_panic(2, 40282095708, 0, 0);
if ((v4 > (t_21 / t_22))) {
return ((E_d5df102a){ .tag = 1 });
}
v4 = ((v4 * ((uint64_t)UINT64_C(10))) + v7);
}

}

E_d5df102a t_23;
uint8_t t_24 = v1;
switch (t_24) {
case INT64_C(1):
{
t_23 = ((E_d5df102a){ .tag = 0, .v0_0 = ((int64_t)(((uint64_t)UINT64_C(0)) - v4)) });
break;
}
default: {
t_23 = ((E_d5df102a){ .tag = 0, .v0_0 = ((int64_t)v4) });
break;
}
}
return t_23;
}
static tn_arr * f_slots_object_patch(tn_arr * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
uint64_t v5;
int32_t v6;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 4836, 40282095716);
v2 = t_1;
v3 = 0;
tn_arr * t_2 = v1;
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { 
v4 = ((tn_u8 *)t_2->p)[it_2];
v5 = ((uint64_t)UINT64_C(0));
int32_t t_3 = v4;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t t_5 = v3;
int64_t t_6 = INT64_C(0) + t_5;
if (__builtin_expect_with_probability(tn_fits_int(t_6, 0, t_3) && tn_fits(t_6, 0, t_3, l_4), 1, 1.0)) {
for (v6 = 0; v6 < t_3; v6++) { 
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v3, v6, &t_7), 0)) tn_panic(217, 40282095721, 0, 0);
int32_t t_8 = v0->len;
uint8_t t_9 = (t_7 < t_8);
if (t_9) {
t_9 = (v6 < 8);
}
if (t_9) {
int32_t t_10 = ((tn_u8 *)d_4)[((int64_t)v3 + (int64_t)v6)];
v5 = (v5 | ((uint64_t)((uint64_t)((uint64_t)((int64_t)t_10)) << (((uint64_t)(INT64_C(8) * ((int64_t)v6))) & 63))));
}
}
} else {
for (v6 = 0; v6 < t_3; v6++) { 
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, v6, &t_11), 0)) tn_panic(217, 40282095721, 0, 0);
int32_t t_12 = v0->len;
uint8_t t_13 = (t_11 < t_12);
if (t_13) {
t_13 = (v6 < 8);
}
if (t_13) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v3, v6, &t_14), 0)) tn_panic(217, 40282095721, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_4, 0)) tn_panic(1, 40282095721, t_15, l_4);
int32_t t_16 = ((tn_u8 *)d_4)[t_15];
v5 = (v5 | ((uint64_t)((uint64_t)((uint64_t)((int64_t)t_16)) << (((uint64_t)(INT64_C(8) * ((int64_t)v6))) & 63))));
}
}

}

int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t_17), 0)) tn_panic(217, 40282095723, 0, 0);
v3 = t_17;
tn_del_alive(v2, 0, 40282095724);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((int64_t *)v2->p)[v2->len++] = ((int64_t)v5);
}


return v2;
}
static inline uint8_t f__fits_object_patch(int64_t v0, int32_t v1) {
uint8_t t_1 = (v1 < 1);
if (!t_1) {
t_1 = (v1 > 8);
}
if (t_1) {
return 0;
}
uint8_t t_2 = (v1 == 8);
if (!t_2) {
uint8_t t_3 = (v0 >= (- ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (((int64_t)((INT64_C(8) * ((int64_t)v1)) - INT64_C(1))) & 63)))));
if (t_3) {
t_3 = (v0 < ((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (((int64_t)(INT64_C(8) * ((int64_t)v1))) & 63))));
}
t_2 = t_3;
}
return t_2;
}
static inline uint8_t f_pack_object_patch(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
uint64_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = v1->len;
if ((t_1 != t_2)) {
return 0;
}
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
{
for (v3 = 0; v3 < t_4; v3++) { 
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 40282095738, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 40282095738, t_7, v0->len);
int32_t t_8 = ((tn_u8 *)v0->p)[t_7];
uint8_t t_9 = f__fits_object_patch(t_6, t_8);
if ((!t_9)) {
return 0;
}
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 40282095739, t_10, v1->len);
int64_t t_11 = ((int64_t *)v1->p)[t_10];
v4 = ((uint64_t)t_11);
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 40282095740, t_12, v0->len);
int32_t t_13 = ((tn_u8 *)v0->p)[t_12];
int32_t t_14 = t_13;
{
for (v5 = 0; v5 < t_14; v5++) { 
uint64_t t_15 = ((v4 >> (((uint64_t)(INT64_C(8) * ((int64_t)v5))) & 63)) & ((uint64_t)UINT64_C(255)));
if (__builtin_expect(t_15 > INT32_MAX, 0)) tn_panic(117, 40282095740, t_15, 4);
int32_t t_16 = ((int32_t)t_15);
if (__builtin_expect((uint8_t)t_16 != t_16, 0)) tn_panic(17, 40282095740, t_16, 1);
tn_del_alive(v2, 0, 40282095740);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 1, ks);
((tn_u8 *)v2->p)[v2->len++] = t_16;
}

}

}

}

return 1;
}
static tn_str * f_hex_object_patch(tn_arr * v0) {
tn_str * v1;
tn_str * v2;
int32_t v3;
int own2 = 0;
static const struct { int32_t len; char d[17]; } s_1 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
v1 = ((tn_str *)&s_1);
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
v2 = ((tn_str *)&s_2);
own2 = 0;
tn_arr * t_3 = v0;
int32_t t_4 = t_3->len;
tn_side sv0; tn_side_enter(&sv0);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { tn_release(m_5); tn_del_round(dr_6);
v3 = ((tn_u8 *)t_3->p)[it_3];
if (1) {
tn_str * t_7 = tn_slice(v1, (v3 / 16), (int64_t)((v3 / 16) + 1), 40282095748);
tn_str * t_8 = tn_slice(v1, (v3 % 16), (int64_t)((v3 % 16) + 1), 40282095748);
v2 = tn_append_in(v2, own2, t_7, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t_8, &sv0); own2 = 1;
}
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv0); tn_del_out(dr_6);
own2 = 0;
return v2;
}
static inline int32_t f__digit_object_patch(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 >= 48);
if (t_2) {
t_2 = (v0 <= 57);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v0, 48, &t_4), 0)) tn_panic(217, 40282095752, 0, 0);
t_1 = t_4;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = (v0 >= 97);
if (t_6) {
t_6 = (v0 <= 102);
}
uint8_t t_7 = t_6;
switch (t_7) {
case INT64_C(1):
{
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v0, 97, &t_8), 0)) tn_panic(217, 40282095752, 0, 0);
t_5 = (t_8 + 10);
break;
}
default: {
t_5 = (-1);
break;
}
}
t_1 = t_5;
break;
}
}
return t_1;
}
static inline uint8_t f_from_hex_object_patch(tn_str * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
uint8_t t_2 = ((t_1 % 2) != 0);
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = ((t_3 / 2) > 4096);
}
if (t_2) {
return 0;
}
int32_t t_4 = v0->len;
int32_t t_5 = (t_4 / 2);
{
for (v2 = 0; v2 < t_5; v2++) { 
int64_t t_6 = ((int64_t)2 * (int64_t)v2);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 40282095757, t_6, v0->len);
int32_t t_7 = (uint8_t)v0->d[t_6];
int32_t t_8 = f__digit_object_patch(t_7);
v3 = t_8;
int64_t t_9 = (((int64_t)2 * (int64_t)v2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 40282095758, t_9, v0->len);
int32_t t_10 = (uint8_t)v0->d[t_9];
int32_t t_11 = f__digit_object_patch(t_10);
v4 = t_11;
uint8_t t_12 = (v3 < 0);
if (!t_12) {
t_12 = (v4 < 0);
}
if (t_12) {
return 0;
}
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v3, 16, &t_13), 0)) tn_panic(217, 40282095760, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, v4, &t_14), 0)) tn_panic(217, 40282095760, 0, 0);
if (__builtin_expect((uint8_t)t_14 != t_14, 0)) tn_panic(17, 40282095760, t_14, 1);
tn_del_alive(v1, 0, 40282095760);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 1, ks);
((tn_u8 *)v1->p)[v1->len++] = t_14;
}

}

return 1;
}
static tn_enum * f__decimal(S_json_tree_Tree * v0) {
int64_t v1;
tn_str * t_1 = v0->f1;
E_d5df102a t_2 = f_sixteenths_object_patch(t_1);
E_d5df102a t_3 = t_2;
switch (t_3.tag) {
case INT64_C(0):
{
v1 = t_3.v0_0;
tn_enum * t_4 = tn_alloc(sizeof(V_ccf3b86e));
t_4->tag = 0;
((V_ccf3b86e *)t_4)->f0 = v1;
return t_4;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 106,115,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_38));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_38));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_38 *)t_6)->f0 = ((tn_str *)&s_5);
#else
((V_ea9277c9_38 *)t_6)->f0 = ((tn_str *)&s_5);
#endif
return t_6;
}
static tn_enum * f__three_object_patch(S_json_tree_Tree * v0, tn_str * v1) {
tn_arr * v2;
S_json_tree_Tree * v3;
tn_str * v4;
int64_t v5;
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 != 4);
if (!t_2) {
tn_arr * t_3 = v0->f3;
int32_t t_4 = t_3->len;
t_2 = (t_4 != 3);
}
if (t_2) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_5)->f0 = v1;
#else
((V_ea9277c9_16 *)t_5)->f0 = v1;
#endif
return t_5;
}
tn_arr * t_6 = tn_del_arr_new(0, 0, 8, 4836, 40282095772);
v2 = t_6;
tn_arr * t_7 = v0->f3;
tn_arr * t_8 = t_7;
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
for (int64_t it_8 = 0; it_8 < t_8->len; it_8++) { tn_release(m_9); tn_del_round(dr_10);
v3 = ((S_json_tree_Tree * *)t_8->p)[it_8];
int32_t t_11 = v3->f0;
if ((t_11 != 2)) {
tn_str * t_12 = tn_keep_str(v1, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc_in(&sv0, sizeof(V_93a359bc_16));
#else
tn_enum * t_13 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_16));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_13)->f0 = t_12;
#else
((V_ea9277c9_16 *)t_13)->f0 = t_12;
#endif
tn_enum * t_14 = t_13;
tn_side_exit(&sv0);
tn_enum * t_15 = t_14;
tn_del_out(dr_10);
return t_15;
}
int64_t t_16;
tn_enum * t_17 = f__decimal(v3);
tn_enum * t_18 = t_17;
switch (t_18->tag) {
case INT64_C(0):
{
v5 = ((V_ccf3b86e *)t_18)->f0;
t_16 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_38 *)t_18)->f0;
tn_enum * t_19 = tn_alloc(sizeof(V_93a359bc_16));
#else
v4 = ((V_ea9277c9_38 *)t_18)->f0;
tn_enum * t_19 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_19->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_19)->f0 = v4;
#else
((V_ea9277c9_16 *)t_19)->f0 = v4;
#endif
tn_enum * t_20 = t_19;
tn_side_drop(&sv0);
tn_enum * t_21 = t_20;
tn_del_out(dr_10);
return t_21;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_del_alive(v2, 0, 40282095775);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
((int64_t *)v2->p)[v2->len++] = t_16;
}
tn_release(m_9); tn_del_round(dr_10);
tn_side_exit(&sv0); tn_del_out(dr_10);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_caa9cd69_12));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_9cbc26ad_12));
#endif
t_22->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_12 *)t_22)->f0 = v2;
#else
((V_9cbc26ad_12 *)t_22)->f0 = v2;
#endif
return t_22;
}
static tn_enum * f__whole_object_patch(S_json_tree_Tree * v0, tn_str * v1) {
tn_str * v2;
int64_t v3;
int64_t v4;
int32_t t_1 = v0->f0;
if ((t_1 != 2)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_38));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_38));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_38 *)t_2)->f0 = v1;
#else
((V_ea9277c9_38 *)t_2)->f0 = v1;
#endif
return t_2;
}
int64_t t_3;
tn_enum * t_4 = f__decimal(v0);
tn_enum * t_5 = t_4;
switch (t_5->tag) {
case INT64_C(0):
{
v3 = ((V_ccf3b86e *)t_5)->f0;
t_3 = v3;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_93a359bc_38 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_38));
#else
v2 = ((V_ea9277c9_38 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_38));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_38 *)t_6)->f0 = v2;
#else
((V_ea9277c9_38 *)t_6)->f0 = v2;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v4 = t_3;
int64_t t_7 = INT64_C(65536);
if (((v4 % t_7) != INT64_C(0))) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_38));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_38));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_38 *)t_8)->f0 = v1;
#else
((V_ea9277c9_38 *)t_8)->f0 = v1;
#endif
return t_8;
}
int64_t t_9 = INT64_C(65536);
tn_enum * t_10 = tn_alloc(sizeof(V_ccf3b86e));
t_10->tag = 0;
((V_ccf3b86e *)t_10)->f0 = (v4 / t_9);
return t_10;
}
static inline S_object_patch__Edit * f__new_object_patch(int32_t v0, tn_str * v1, tn_str * v2) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 4836, 40282095795);
tn_arr * t_2 = tn_del_arr_new(0, 3, 8, 4836, 40282095795);
((int64_t *)t_2->p)[0] = INT64_C(0);
((int64_t *)t_2->p)[1] = INT64_C(0);
((int64_t *)t_2->p)[2] = INT64_C(0);
tn_arr * t_3 = tn_del_arr_new(0, 0, 1, 4827, 40282095795);
S_object_patch__Edit * t_4 = tn_alloc(sizeof(S_object_patch__Edit));
t_4->f0 = v0;
t_4->f1 = v1;
t_4->f2 = v2;
t_4->f3 = t_1;
t_4->f4 = t_2;
t_4->f5 = t_3;
return t_4;
}
static tn_enum * f__set_object_patch(S_json_tree_Tree * v0, int32_t v1, void * v2) {
S_object_patch__Edit * v3;
int64_t v4;
S_json_tree_Tree * v5;
tn_str * v6;
int64_t v7;
tn_str * v8;
int64_t v9;
tn_str * v10;
tn_arr * v11;
uint8_t t_1 = (v1 != 1);
if (!t_1) {
tn_arr * t_2 = v0->f3;
int32_t t_3 = t_2->len;
t_1 = (t_3 != 4);
}
if (t_1) {
static const struct { int32_t len; char d[55]; } s_4 = { 54, { 115,101,116,32,110,101,101,100,115,32,97,110,32,101,110,116,105,116,121,32,116,97,114,103,101,116,32,97,110,100,32,99,111,109,112,111,110,101,110,116,44,32,102,105,101,108,100,44,32,118,97,108,117,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_5)->f0 = ((tn_str *)&s_4);
#else
((V_ea9277c9_99 *)t_5)->f0 = ((tn_str *)&s_4);
#endif
return t_5;
}
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 99,111,109,112,111,110,101,110,116,0 } };
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
tn_str * t_8 = f_text_of_json_tree(v0, ((tn_str *)&s_6), ((tn_str *)&s_7));
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 102,105,101,108,100,0 } };
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
tn_str * t_11 = f_text_of_json_tree(v0, ((tn_str *)&s_9), ((tn_str *)&s_10));
S_object_patch__Edit * t_12 = f__new_object_patch(1, t_8, t_11);
v3 = t_12;
tn_str * t_13 = v3->f1;
tn_str * t_14 = v3->f2;
int64_t t_15 = ((int64_t (*)(void *, int32_t, tn_str *, tn_str *))*(void **)v2)(v2, 0, t_13, t_14);
v4 = t_15;
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 118,97,108,117,101,0 } };
S_json_tree_Tree * t_17 = f_part_json_tree(v0, ((tn_str *)&s_16));
v5 = t_17;
if ((v4 == INT64_C(0))) {
static const struct { int32_t len; char d[14]; } s_18 = { 13, { 117,110,107,110,111,119,110,32,102,105,101,108,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_19 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_19 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_19->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_19)->f0 = ((tn_str *)&s_18);
#else
((V_ea9277c9_99 *)t_19)->f0 = ((tn_str *)&s_18);
#endif
return t_19;
}
if ((v4 == INT64_C(1))) {
tn_arr * t_20 = v3->f3;
int64_t t_21;
static const struct { int32_t len; char d[14]; } s_22 = { 13, { 105,110,116,101,103,101,114,32,118,97,108,117,101,0 } };
tn_enum * t_23 = f__whole_object_patch(v5, ((tn_str *)&s_22));
tn_enum * t_24 = t_23;
switch (t_24->tag) {
case INT64_C(0):
{
v7 = ((V_ccf3b86e *)t_24)->f0;
t_21 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_38 *)t_24)->f0;
tn_enum * t_25 = tn_alloc(sizeof(V_93a359bc_99));
#else
v6 = ((V_ea9277c9_38 *)t_24)->f0;
tn_enum * t_25 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_25->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_25)->f0 = v6;
#else
((V_ea9277c9_99 *)t_25)->f0 = v6;
#endif
return t_25;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_del_alive(t_20, 0, 40282095803);
if (__builtin_expect(t_20->len == t_20->cap, 0)) tn_grow(t_20, 8);
((int64_t *)t_20->p)[t_20->len++] = t_21;
}
if ((v4 == INT64_C(2))) {
int32_t t_26 = v5->f0;
if ((t_26 != 2)) {
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 118,97,108,117,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_28 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_28 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_28->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_28)->f0 = ((tn_str *)&s_27);
#else
((V_ea9277c9_99 *)t_28)->f0 = ((tn_str *)&s_27);
#endif
return t_28;
}
tn_arr * t_29 = v3->f3;
int64_t t_30;
tn_enum * t_31 = f__decimal(v5);
tn_enum * t_32 = t_31;
switch (t_32->tag) {
case INT64_C(0):
{
v9 = ((V_ccf3b86e *)t_32)->f0;
t_30 = v9;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_38 *)t_32)->f0;
tn_enum * t_33 = tn_alloc(sizeof(V_93a359bc_99));
#else
v8 = ((V_ea9277c9_38 *)t_32)->f0;
tn_enum * t_33 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_33->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_33)->f0 = v8;
#else
((V_ea9277c9_99 *)t_33)->f0 = v8;
#endif
return t_33;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_del_alive(t_29, 0, 40282095806);
if (__builtin_expect(t_29->len == t_29->cap, 0)) tn_grow(t_29, 8);
((int64_t *)t_29->p)[t_29->len++] = t_30;
}
if ((v4 == INT64_C(3))) {
tn_arr * t_34;
static const struct { int32_t len; char d[6]; } s_35 = { 5, { 118,97,108,117,101,0 } };
tn_enum * t_36 = f__three_object_patch(v5, ((tn_str *)&s_35));
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_caa9cd69_12 *)t_37)->f0;
#else
v11 = ((V_9cbc26ad_12 *)t_37)->f0;
#endif
t_34 = v11;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_16 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_99));
#else
v10 = ((V_ea9277c9_16 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_38)->f0 = v10;
#else
((V_ea9277c9_99 *)t_38)->f0 = v10;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v3->f3 = t_34;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_39 = tn_alloc(sizeof(V_3bb9c9a0));
#else
tn_enum * t_39 = tn_alloc(sizeof(V_b7fb12c9));
#endif
t_39->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_3bb9c9a0 *)t_39)->f0 = v3;
#else
((V_b7fb12c9 *)t_39)->f0 = v3;
#endif
return t_39;
}
static tn_enum * f__spawn_object_patch(S_json_tree_Tree * v0, int32_t v1, void * v2) {
S_object_patch__Edit * v3;
tn_str * v4;
int64_t v5;
int64_t v6;
tn_str * v7;
tn_arr * v8;
uint8_t t_1 = (v1 != 0);
if (!t_1) {
tn_arr * t_2 = v0->f3;
int32_t t_3 = t_2->len;
t_1 = (t_3 != 4);
}
uint8_t t_4 = t_1;
if (!t_4) {
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
int64_t t_7 = ((int64_t (*)(void *, int32_t, tn_str *, tn_str *))*(void **)v2)(v2, 2, ((tn_str *)&s_5), ((tn_str *)&s_6));
t_4 = (t_7 == INT64_C(0));
}
if (t_4) {
static const struct { int32_t len; char d[29]; } s_8 = { 28, { 115,112,97,119,110,32,110,101,101,100,115,32,116,104,101,32,119,111,114,108,100,32,116,97,114,103,101,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_9)->f0 = ((tn_str *)&s_8);
#else
((V_ea9277c9_99 *)t_9)->f0 = ((tn_str *)&s_8);
#endif
return t_9;
}
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
tn_str * t_12 = f_text_of_json_tree(v0, ((tn_str *)&s_10), ((tn_str *)&s_11));
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
S_object_patch__Edit * t_14 = f__new_object_patch(2, t_12, ((tn_str *)&s_13));
v3 = t_14;
int64_t t_15;
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 111,119,110,101,114,0 } };
S_json_tree_Tree * t_17 = f_part_json_tree(v0, ((tn_str *)&s_16));
static const struct { int32_t len; char d[6]; } s_18 = { 5, { 111,119,110,101,114,0 } };
tn_enum * t_19 = f__whole_object_patch(t_17, ((tn_str *)&s_18));
tn_enum * t_20 = t_19;
switch (t_20->tag) {
case INT64_C(0):
{
v5 = ((V_ccf3b86e *)t_20)->f0;
t_15 = v5;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_38 *)t_20)->f0;
tn_enum * t_21 = tn_alloc(sizeof(V_93a359bc_99));
#else
v4 = ((V_ea9277c9_38 *)t_20)->f0;
tn_enum * t_21 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_21->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_21)->f0 = v4;
#else
((V_ea9277c9_99 *)t_21)->f0 = v4;
#endif
return t_21;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v6 = t_15;
uint8_t t_22 = (v6 < INT64_C(0));
if (!t_22) {
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
int64_t t_25 = ((int64_t (*)(void *, int32_t, tn_str *, tn_str *))*(void **)v2)(v2, 3, ((tn_str *)&s_23), ((tn_str *)&s_24));
t_22 = (v6 > t_25);
}
if (t_22) {
static const struct { int32_t len; char d[6]; } s_26 = { 5, { 111,119,110,101,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_27->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_27)->f0 = ((tn_str *)&s_26);
#else
((V_ea9277c9_99 *)t_27)->f0 = ((tn_str *)&s_26);
#endif
return t_27;
}
tn_arr * t_28 = v3->f3;
tn_del_alive(t_28, 0, 40282095817);
if (__builtin_expect(t_28->len == t_28->cap, 0)) tn_grow(t_28, 8);
((int64_t *)t_28->p)[t_28->len++] = v6;
tn_arr * t_29;
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 112,111,105,110,116,0 } };
S_json_tree_Tree * t_31 = f_part_json_tree(v0, ((tn_str *)&s_30));
static const struct { int32_t len; char d[6]; } s_32 = { 5, { 112,111,105,110,116,0 } };
tn_enum * t_33 = f__three_object_patch(t_31, ((tn_str *)&s_32));
tn_enum * t_34 = t_33;
switch (t_34->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_caa9cd69_12 *)t_34)->f0;
#else
v8 = ((V_9cbc26ad_12 *)t_34)->f0;
#endif
t_29 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_16 *)t_34)->f0;
tn_enum * t_35 = tn_alloc(sizeof(V_93a359bc_99));
#else
v7 = ((V_ea9277c9_16 *)t_34)->f0;
tn_enum * t_35 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_35->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_35)->f0 = v7;
#else
((V_ea9277c9_99 *)t_35)->f0 = v7;
#endif
return t_35;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v3->f4 = t_29;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_36 = tn_alloc(sizeof(V_3bb9c9a0));
#else
tn_enum * t_36 = tn_alloc(sizeof(V_b7fb12c9));
#endif
t_36->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_3bb9c9a0 *)t_36)->f0 = v3;
#else
((V_b7fb12c9 *)t_36)->f0 = v3;
#endif
return t_36;
}
static inline int32_t f__key_object_patch(tn_str * v0, int32_t v1) {
int32_t v2;
int32_t v3;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_1)))) {
return (-1);
}
v2 = 0;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
{
for (v3 = 0; v3 < t_3; v3++) { 
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 40282095826, t_5, l_4);
int32_t t_6 = (uint8_t)((char *)d_4)[t_5];
uint8_t t_7 = (t_6 < 48);
if (!t_7) {
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_4, 0)) tn_panic(1, 40282095826, t_8, l_4);
int32_t t_9 = (uint8_t)((char *)d_4)[t_8];
t_7 = (t_9 > 57);
}
if (t_7) {
return (-1);
}
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v2, 10, &t_10), 0)) tn_panic(217, 40282095827, 0, 0);
int64_t t_11 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 40282095827, t_11, l_4);
int32_t t_12 = (uint8_t)((char *)d_4)[t_11];
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_10, (t_12 - 48), &t_13), 0)) tn_panic(217, 40282095827, 0, 0);
v2 = t_13;
if ((v2 >= v1)) {
return (-1);
}
}

}

return v2;
}
static tn_enum * f__component_object_patch(S_json_tree_Tree * v0, tn_str * v1, int32_t v2, void * v3, void * v4) {
tn_str * v5;
int64_t v6;
uint8_t v7;
S_object_patch__Edit * v8;
uint8_t v9;
uint8_t v10;
uint8_t v11;
int32_t v12;
tn_arr * v13;
int32_t v14;
tn_arr * v15;
int32_t v16;
tn_arr * v17;
S_json_tree_Tree * v18;
int32_t v19;
int64_t v20;
S_json_tree_Tree * v21;
int32_t v22;
int32_t v23;
int64_t v24;
if ((v2 != 1)) {
static const struct { int32_t len; char d[36]; } s_1 = { 35, { 99,111,109,112,111,110,101,110,116,32,111,112,115,32,110,101,101,100,32,97,110,32,101,110,116,105,116,121,32,116,97,114,103,101,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_2)->f0 = ((tn_str *)&s_1);
#else
((V_ea9277c9_99 *)t_2)->f0 = ((tn_str *)&s_1);
#endif
return t_2;
}
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 99,111,109,112,111,110,101,110,116,0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_str * t_5 = f_text_of_json_tree(v0, ((tn_str *)&s_3), ((tn_str *)&s_4));
v5 = t_5;
uint8_t t_6 = f_is_name_object_patch(v5);
if ((!t_6)) {
static const struct { int32_t len; char d[13]; } s_7 = { 12, { 99,111,109,112,111,110,101,110,116,32,105,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_8)->f0 = ((tn_str *)&s_7);
#else
((V_ea9277c9_99 *)t_8)->f0 = ((tn_str *)&s_7);
#endif
return t_8;
}
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
int64_t t_10 = ((int64_t (*)(void *, int32_t, tn_str *, tn_str *))*(void **)v3)(v3, 4, v5, ((tn_str *)&s_9));
v6 = t_10;
if ((v6 < INT64_C(0))) {
static const struct { int32_t len; char d[29]; } s_11 = { 28, { 117,110,107,110,111,119,110,32,112,101,114,115,105,115,116,101,110,116,32,99,111,109,112,111,110,101,110,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_12->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_12)->f0 = ((tn_str *)&s_11);
#else
((V_ea9277c9_99 *)t_12)->f0 = ((tn_str *)&s_11);
#endif
return t_12;
}
static const struct { int32_t len; char d[17]; } s_13 = { 16, { 114,101,109,111,118,101,45,99,111,109,112,111,110,101,110,116,0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_13)))) {
tn_arr * t_14 = v0->f3;
int32_t t_15 = t_14->len;
if ((t_15 != 2)) {
static const struct { int32_t len; char d[38]; } s_16 = { 37, { 114,101,109,111,118,101,45,99,111,109,112,111,110,101,110,116,32,116,97,107,101,115,32,111,110,108,121,32,99,111,109,112,111,110,101,110,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_17 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_17 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_17->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_17)->f0 = ((tn_str *)&s_16);
#else
((V_ea9277c9_99 *)t_17)->f0 = ((tn_str *)&s_16);
#endif
return t_17;
}
if ((v6 == INT64_C(0))) {
static const struct { int32_t len; char d[17]; } s_18 = { 16, { 99,111,109,112,111,110,101,110,116,32,97,98,115,101,110,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_19 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_19 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_19->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_19)->f0 = ((tn_str *)&s_18);
#else
((V_ea9277c9_99 *)t_19)->f0 = ((tn_str *)&s_18);
#endif
return t_19;
}
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
S_object_patch__Edit * t_21 = f__new_object_patch(6, v5, ((tn_str *)&s_20));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_3bb9c9a0));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_b7fb12c9));
#endif
t_22->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_3bb9c9a0 *)t_22)->f0 = t_21;
#else
((V_b7fb12c9 *)t_22)->f0 = t_21;
#endif
return t_22;
}
static const struct { int32_t len; char d[14]; } s_23 = { 13, { 97,100,100,45,99,111,109,112,111,110,101,110,116,0 } };
v7 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_23)));
if ((v7 == (v6 == INT64_C(1)))) {
tn_str * t_24;
uint8_t t_25 = v7;
switch (t_25) {
case INT64_C(1):
{
static const struct { int32_t len; char d[26]; } s_26 = { 25, { 99,111,109,112,111,110,101,110,116,32,97,108,114,101,97,100,121,32,112,114,101,115,101,110,116,0 } };
t_24 = ((tn_str *)&s_26);
break;
}
default: {
static const struct { int32_t len; char d[17]; } s_27 = { 16, { 99,111,109,112,111,110,101,110,116,32,97,98,115,101,110,116,0 } };
t_24 = ((tn_str *)&s_27);
break;
}
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_28 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_28 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_28->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_28)->f0 = t_24;
#else
((V_ea9277c9_99 *)t_28)->f0 = t_24;
#endif
return t_28;
}
int32_t t_29;
uint8_t t_30 = v7;
switch (t_30) {
case INT64_C(1):
{
t_29 = 5;
break;
}
default: {
t_29 = 7;
break;
}
}
static const struct { int32_t len; char d[1]; } s_31 = { 0, { 0 } };
S_object_patch__Edit * t_32 = f__new_object_patch(t_29, v5, ((tn_str *)&s_31));
v8 = t_32;
static const struct { int32_t len; char d[6]; } s_33 = { 5, { 118,97,108,117,101,0 } };
uint8_t t_34 = f_has_name_json_tree(v0, ((tn_str *)&s_33));
v9 = t_34;
static const struct { int32_t len; char d[6]; } s_35 = { 5, { 115,108,111,116,115,0 } };
uint8_t t_36 = f_has_name_json_tree(v0, ((tn_str *)&s_35));
v10 = t_36;
static const struct { int32_t len; char d[4]; } s_37 = { 3, { 104,101,120,0 } };
uint8_t t_38 = f_has_name_json_tree(v0, ((tn_str *)&s_37));
v11 = t_38;
int32_t t_39;
uint8_t t_40 = v9;
switch (t_40) {
case INT64_C(1):
{
t_39 = 1;
break;
}
default: {
t_39 = 0;
break;
}
}
int32_t t_41;
uint8_t t_42 = v10;
switch (t_42) {
case INT64_C(1):
{
t_41 = 1;
break;
}
default: {
t_41 = 0;
break;
}
}
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_39, t_41, &t_43), 0)) tn_panic(217, 40282095850, 0, 0);
int32_t t_44;
uint8_t t_45 = v11;
switch (t_45) {
case INT64_C(1):
{
t_44 = 1;
break;
}
default: {
t_44 = 0;
break;
}
}
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(t_43, t_44, &t_46), 0)) tn_panic(217, 40282095850, 0, 0);
v12 = t_46;
uint8_t t_47 = (v12 > 1);
if (!t_47) {
tn_arr * t_48 = v0->f3;
int32_t t_49 = t_48->len;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(2, v12, &t_50), 0)) tn_panic(217, 40282095851, 0, 0);
t_47 = (t_49 != t_50);
}
if (t_47) {
static const struct { int32_t len; char d[27]; } s_51 = { 26, { 111,110,101,32,111,102,32,118,97,108,117,101,44,32,115,108,111,116,115,32,111,114,32,104,101,120,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_52 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_52 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_52->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_52)->f0 = ((tn_str *)&s_51);
#else
((V_ea9277c9_99 *)t_52)->f0 = ((tn_str *)&s_51);
#endif
return t_52;
}
uint8_t t_53 = (!v7);
if (t_53) {
t_53 = (v12 == 0);
}
if (t_53) {
static const struct { int32_t len; char d[40]; } s_54 = { 39, { 115,101,116,45,99,111,109,112,111,110,101,110,116,32,110,101,101,100,115,32,118,97,108,117,101,44,32,115,108,111,116,115,32,111,114,32,104,101,120,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_55 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_55 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_55->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_55)->f0 = ((tn_str *)&s_54);
#else
((V_ea9277c9_99 *)t_55)->f0 = ((tn_str *)&s_54);
#endif
return t_55;
}
uint8_t t_56 = v7;
if (t_56) {
t_56 = v10;
}
if (t_56) {
static const struct { int32_t len; char d[33]; } s_57 = { 32, { 97,100,100,45,99,111,109,112,111,110,101,110,116,32,116,97,107,101,115,32,118,97,108,117,101,32,111,114,32,104,101,120,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_58 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_58 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_58->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_58)->f0 = ((tn_str *)&s_57);
#else
((V_ea9277c9_99 *)t_58)->f0 = ((tn_str *)&s_57);
#endif
return t_58;
}
uint8_t t_59 = v7;
if (t_59) {
t_59 = v9;
}
uint8_t t_60 = t_59;
if (t_60) {
static const struct { int32_t len; char d[1]; } s_61 = { 0, { 0 } };
int64_t t_62 = ((int64_t (*)(void *, int32_t, tn_str *, tn_str *))*(void **)v3)(v3, 5, v5, ((tn_str *)&s_61));
t_60 = (t_62 == INT64_C(0));
}
if (t_60) {
static const struct { int32_t len; char d[37]; } s_63 = { 36, { 99,111,109,112,111,110,101,110,116,32,104,97,115,32,110,111,32,100,101,102,97,117,108,116,32,118,97,108,117,101,32,115,104,97,112,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_64 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_64 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_64->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_64)->f0 = ((tn_str *)&s_63);
#else
((V_ea9277c9_99 *)t_64)->f0 = ((tn_str *)&s_63);
#endif
return t_64;
}
if (v11) {
static const struct { int32_t len; char d[4]; } s_65 = { 3, { 104,101,120,0 } };
uint8_t t_66 = f_is_text_json_tree(v0, ((tn_str *)&s_65));
uint8_t t_67 = (!t_66);
if (!t_67) {
static const struct { int32_t len; char d[4]; } s_68 = { 3, { 104,101,120,0 } };
static const struct { int32_t len; char d[1]; } s_69 = { 0, { 0 } };
tn_str * t_70 = f_text_of_json_tree(v0, ((tn_str *)&s_68), ((tn_str *)&s_69));
tn_arr * t_71 = v8->f5;
uint8_t t_72 = f_from_hex_object_patch(t_70, t_71);
t_67 = (!t_72);
}
if (t_67) {
static const struct { int32_t len; char d[4]; } s_73 = { 3, { 104,101,120,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_74 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_74 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_74->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_74)->f0 = ((tn_str *)&s_73);
#else
((V_ea9277c9_99 *)t_74)->f0 = ((tn_str *)&s_73);
#endif
return t_74;
}
}
uint8_t t_75 = v9;
if (!t_75) {
t_75 = v10;
}
if (t_75) {
int64_t t_76 = ((int64_t (*)(void *, int32_t, int32_t))*(void **)v4)(v4, 0, 0);
if ((t_76 == INT64_C(0))) {
static const struct { int32_t len; char d[32]; } s_77 = { 31, { 111,112,97,113,117,101,32,99,111,109,112,111,110,101,110,116,32,99,111,100,101,99,58,32,117,115,101,32,104,101,120,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_78 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_78 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_78->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_78)->f0 = ((tn_str *)&s_77);
#else
((V_ea9277c9_99 *)t_78)->f0 = ((tn_str *)&s_77);
#endif
return t_78;
}
tn_arr * t_79 = tn_del_arr_new(0, 0, 1, 4827, 40282095860);
v13 = t_79;
int64_t t_80 = ((int64_t (*)(void *, int32_t, int32_t))*(void **)v4)(v4, 1, 0);
if (__builtin_expect((int32_t)t_80 != t_80, 0)) tn_panic(17, 40282095861, t_80, 4);
int32_t t_81 = ((int32_t)t_80);
{
for (v14 = 0; v14 < t_81; v14++) { 
int64_t t_82 = ((int64_t (*)(void *, int32_t, int32_t))*(void **)v4)(v4, 2, v14);
if (__builtin_expect((int32_t)t_82 != t_82, 0)) tn_panic(17, 40282095861, t_82, 4);
int32_t t_83 = ((int32_t)t_82);
if (__builtin_expect((uint8_t)t_83 != t_83, 0)) tn_panic(17, 40282095861, t_83, 1);
tn_del_alive(v13, 0, 40282095861);
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, 1);
((tn_u8 *)v13->p)[v13->len++] = t_83;
}

}

tn_arr * t_84 = tn_del_arr_new(0, 0, 1, 4827, 40282095862);
v15 = t_84;
int64_t t_85 = ((int64_t (*)(void *, int32_t, int32_t))*(void **)v4)(v4, 3, 0);
if (__builtin_expect((int32_t)t_85 != t_85, 0)) tn_panic(17, 40282095863, t_85, 4);
int32_t t_86 = ((int32_t)t_85);
{
for (v16 = 0; v16 < t_86; v16++) { 
int64_t t_87 = ((int64_t (*)(void *, int32_t, int32_t))*(void **)v4)(v4, 4, v16);
if (__builtin_expect((int32_t)t_87 != t_87, 0)) tn_panic(17, 40282095863, t_87, 4);
int32_t t_88 = ((int32_t)t_87);
if (__builtin_expect((uint8_t)t_88 != t_88, 0)) tn_panic(17, 40282095863, t_88, 1);
tn_del_alive(v15, 0, 40282095863);
if (__builtin_expect(v15->len == v15->cap, 0)) tn_grow(v15, 1);
((tn_u8 *)v15->p)[v15->len++] = t_88;
}

}

tn_arr * t_89 = f_slots_object_patch(v13, v15);
v17 = t_89;
if (v9) {
static const struct { int32_t len; char d[6]; } s_90 = { 5, { 118,97,108,117,101,0 } };
S_json_tree_Tree * t_91 = f_part_json_tree(v0, ((tn_str *)&s_90));
v18 = t_91;
int32_t t_92 = v18->f0;
uint8_t t_93 = (t_92 != 4);
if (!t_93) {
tn_arr * t_94 = v18->f3;
int32_t t_95 = t_94->len;
int32_t t_96 = v17->len;
t_93 = (t_95 != t_96);
}
if (t_93) {
static const struct { int32_t len; char d[17]; } s_97 = { 16, { 118,97,108,117,101,32,115,108,111,116,32,99,111,117,110,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_98 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_98 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_98->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_98)->f0 = ((tn_str *)&s_97);
#else
((V_ea9277c9_99 *)t_98)->f0 = ((tn_str *)&s_97);
#endif
return t_98;
}
int32_t t_99 = v17->len;
int32_t t_100 = t_99;
int64_t l_101 = v17->len; void *d_101 = (void *)v17->p;
char *m_102 = tn_mark();
int64_t dr_103 = tn_del_in();
tn_arr *r_104 = v18->f3; int64_t l_104 = r_104 ? r_104->len : 0; void *d_104 = r_104 ? r_104->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_100, l_104) && tn_fits(INT64_C(0), 0, t_100, l_101), 1, 1.0)) {
for (v19 = 0; v19 < t_100; v19++) { tn_release(m_102); tn_del_round(dr_103);
S_json_tree_Tree * t_105 = ((S_json_tree_Tree * *)d_104)[(int64_t)v19];
E_d5df102a t_106 = f_slot_number(t_105);
E_d5df102a t_107 = t_106;
switch (t_107.tag) {
case INT64_C(0):
{
v20 = t_107.v0_0;
int64_t t_108 = (int64_t)v19;
((int64_t *)d_101)[t_108] = v20;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[11]; } s_109 = { 10, { 115,108,111,116,32,118,97,108,117,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_110 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_110 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_110->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_110)->f0 = ((tn_str *)&s_109);
#else
((V_ea9277c9_99 *)t_110)->f0 = ((tn_str *)&s_109);
#endif
tn_enum * t_111 = t_110;
tn_del_out(dr_103);
return t_111;
break;
}
default: __builtin_unreachable();
}
}
} else {
for (v19 = 0; v19 < t_100; v19++) { tn_release(m_102); tn_del_round(dr_103);
tn_arr * t_112 = v18->f3;
int64_t t_113 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)t_112->len, 0)) tn_panic(1, 40282095869, t_113, t_112->len);
S_json_tree_Tree * t_114 = ((S_json_tree_Tree * *)t_112->p)[t_113];
E_d5df102a t_115 = f_slot_number(t_114);
E_d5df102a t_116 = t_115;
switch (t_116.tag) {
case INT64_C(0):
{
v20 = t_116.v0_0;
int64_t t_117 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)l_101, 0)) tn_panic(1, 40282095869, t_117, l_101);
((int64_t *)d_101)[t_117] = v20;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[11]; } s_118 = { 10, { 115,108,111,116,32,118,97,108,117,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_119 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_119 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_119->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_119)->f0 = ((tn_str *)&s_118);
#else
((V_ea9277c9_99 *)t_119)->f0 = ((tn_str *)&s_118);
#endif
tn_enum * t_120 = t_119;
tn_del_out(dr_103);
return t_120;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_102); tn_del_round(dr_103);
}
 tn_del_out(dr_103);
} else {
static const struct { int32_t len; char d[6]; } s_121 = { 5, { 115,108,111,116,115,0 } };
S_json_tree_Tree * t_122 = f_part_json_tree(v0, ((tn_str *)&s_121));
v21 = t_122;
int32_t t_123 = v21->f0;
uint8_t t_124 = (t_123 != 5);
if (!t_124) {
tn_arr * t_125 = v21->f3;
int32_t t_126 = t_125->len;
t_124 = (t_126 == 0);
}
if (t_124) {
static const struct { int32_t len; char d[6]; } s_127 = { 5, { 115,108,111,116,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_128 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_128 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_128->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_128)->f0 = ((tn_str *)&s_127);
#else
((V_ea9277c9_99 *)t_128)->f0 = ((tn_str *)&s_127);
#endif
return t_128;
}
tn_arr * t_129 = v21->f3;
int32_t t_130 = t_129->len;
int32_t t_131 = t_130;
int64_t l_132 = v17->len; void *d_132 = (void *)v17->p;
char *m_133 = tn_mark();
int64_t dr_134 = tn_del_in();
tn_arr *r_135 = v21->f2; int64_t l_135 = r_135 ? r_135->len : 0; void *d_135 = r_135 ? r_135->p : 0;
tn_arr *r_136 = v21->f3; int64_t l_136 = r_136 ? r_136->len : 0; void *d_136 = r_136 ? r_136->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_131, l_135) && tn_fits(INT64_C(0), 0, t_131, l_136), 1, 1.0)) {
for (v22 = 0; v22 < t_131; v22++) { tn_release(m_133); tn_del_round(dr_134);
tn_str * t_137 = ((tn_str * *)d_135)[(int64_t)v22];
int32_t t_138 = v17->len;
int32_t t_139 = f__key_object_patch(t_137, t_138);
v23 = t_139;
if ((v23 < 0)) {
static const struct { int32_t len; char d[20]; } s_140 = { 19, { 115,108,111,116,32,105,110,100,101,120,32,111,114,32,118,97,108,117,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_141 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_141 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_141->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_141)->f0 = ((tn_str *)&s_140);
#else
((V_ea9277c9_99 *)t_141)->f0 = ((tn_str *)&s_140);
#endif
tn_enum * t_142 = t_141;
tn_del_out(dr_134);
return t_142;
}
S_json_tree_Tree * t_143 = ((S_json_tree_Tree * *)d_136)[(int64_t)v22];
E_d5df102a t_144 = f_slot_number(t_143);
E_d5df102a t_145 = t_144;
switch (t_145.tag) {
case INT64_C(0):
{
v24 = t_145.v0_0;
int64_t t_146 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_146 >= (uint64_t)l_132, 0)) tn_panic(1, 40282095877, t_146, l_132);
((int64_t *)d_132)[t_146] = v24;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[20]; } s_147 = { 19, { 115,108,111,116,32,105,110,100,101,120,32,111,114,32,118,97,108,117,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_148 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_148 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_148->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_148)->f0 = ((tn_str *)&s_147);
#else
((V_ea9277c9_99 *)t_148)->f0 = ((tn_str *)&s_147);
#endif
tn_enum * t_149 = t_148;
tn_del_out(dr_134);
return t_149;
break;
}
default: __builtin_unreachable();
}
}
} else {
for (v22 = 0; v22 < t_131; v22++) { tn_release(m_133); tn_del_round(dr_134);
tn_arr * t_150 = v21->f2;
int64_t t_151 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_151 >= (uint64_t)t_150->len, 0)) tn_panic(1, 40282095875, t_151, t_150->len);
tn_str * t_152 = ((tn_str * *)t_150->p)[t_151];
int32_t t_153 = v17->len;
int32_t t_154 = f__key_object_patch(t_152, t_153);
v23 = t_154;
if ((v23 < 0)) {
static const struct { int32_t len; char d[20]; } s_155 = { 19, { 115,108,111,116,32,105,110,100,101,120,32,111,114,32,118,97,108,117,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_156 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_156 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_156->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_156)->f0 = ((tn_str *)&s_155);
#else
((V_ea9277c9_99 *)t_156)->f0 = ((tn_str *)&s_155);
#endif
tn_enum * t_157 = t_156;
tn_del_out(dr_134);
return t_157;
}
tn_arr * t_158 = v21->f3;
int64_t t_159 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_159 >= (uint64_t)t_158->len, 0)) tn_panic(1, 40282095877, t_159, t_158->len);
S_json_tree_Tree * t_160 = ((S_json_tree_Tree * *)t_158->p)[t_159];
E_d5df102a t_161 = f_slot_number(t_160);
E_d5df102a t_162 = t_161;
switch (t_162.tag) {
case INT64_C(0):
{
v24 = t_162.v0_0;
int64_t t_163 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)l_132, 0)) tn_panic(1, 40282095877, t_163, l_132);
((int64_t *)d_132)[t_163] = v24;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[20]; } s_164 = { 19, { 115,108,111,116,32,105,110,100,101,120,32,111,114,32,118,97,108,117,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_165 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_165 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_165->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_165)->f0 = ((tn_str *)&s_164);
#else
((V_ea9277c9_99 *)t_165)->f0 = ((tn_str *)&s_164);
#endif
tn_enum * t_166 = t_165;
tn_del_out(dr_134);
return t_166;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_133); tn_del_round(dr_134);
}
 tn_del_out(dr_134);
}
tn_arr * t_167 = v8->f5;
uint8_t t_168 = f_pack_object_patch(v15, v17, t_167);
if ((!t_168)) {
static const struct { int32_t len; char d[11]; } s_169 = { 10, { 115,108,111,116,32,114,97,110,103,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_170 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_170 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_170->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_170)->f0 = ((tn_str *)&s_169);
#else
((V_ea9277c9_99 *)t_170)->f0 = ((tn_str *)&s_169);
#endif
return t_170;
}
}
tn_arr * t_171 = v8->f5;
int32_t t_172 = t_171->len;
if ((t_172 > 4096)) {
static const struct { int32_t len; char d[16]; } s_173 = { 15, { 118,97,108,117,101,32,116,111,111,32,108,97,114,103,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_174 = tn_alloc(sizeof(V_93a359bc_99));
#else
tn_enum * t_174 = tn_alloc(sizeof(V_ea9277c9_99));
#endif
t_174->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_99 *)t_174)->f0 = ((tn_str *)&s_173);
#else
((V_ea9277c9_99 *)t_174)->f0 = ((tn_str *)&s_173);
#endif
return t_174;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_175 = tn_alloc(sizeof(V_3bb9c9a0));
#else
tn_enum * t_175 = tn_alloc(sizeof(V_b7fb12c9));
#endif
t_175->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_3bb9c9a0 *)t_175)->f0 = v8;
#else
((V_b7fb12c9 *)t_175)->f0 = v8;
#endif
return t_175;
}
static tn_enum * f_load_object_patch(int32_t v0, tn_str * v1, void * v2, void * v3, tn_arr * v4) {
S_json_tree_Tree * v5;
S_json_tree_Tree * v6;
tn_str * v7;
S_json_tree_Tree * v8;
tn_arr * v9;
uint8_t v10;
S_json_tree_Tree * v11;
tn_str * v12;
S_object_patch__Edit * v13;
tn_str * v14;
S_object_patch__Edit * v15;
tn_str * v16;
S_object_patch__Edit * v17;
tn_str * v18;
S_object_patch__Edit * v19;
int64_t v20;
int64_t v21;
int32_t v22;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_1)));
if (!t_2) {
int32_t t_3 = v1->len;
t_2 = (t_3 > 16384);
}
if (t_2) {
static const struct { int32_t len; char d[13]; } s_4 = { 12, { 112,97,121,108,111,97,100,32,115,105,122,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_5)->f0 = ((tn_str *)&s_4);
#else
((V_ea9277c9_16 *)t_5)->f0 = ((tn_str *)&s_4);
#endif
return t_5;
}
if ((v0 == 2)) {
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 116,97,114,103,101,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_7)->f0 = ((tn_str *)&s_6);
#else
((V_ea9277c9_16 *)t_7)->f0 = ((tn_str *)&s_6);
#endif
return t_7;
}
if ((v0 == 3)) {
static const struct { int32_t len; char d[13]; } s_8 = { 12, { 115,116,97,108,101,32,101,110,116,105,116,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_9)->f0 = ((tn_str *)&s_8);
#else
((V_ea9277c9_16 *)t_9)->f0 = ((tn_str *)&s_8);
#endif
return t_9;
}
S_json_tree_Tree * t_10 = f_nothing_json_tree();
v5 = t_10;
tn_enum * t_11 = f_read_json_tree(v1);
tn_enum * t_12 = t_11;
switch (t_12->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_d67427f5 *)t_12)->f0;
#else
v6 = ((V_929f09d7 *)t_12)->f0;
#endif
v5 = v6;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_50 *)t_12)->f0;
#else
v7 = ((V_ea9277c9_50 *)t_12)->f0;
#endif
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 106,115,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_14)->f0 = ((tn_str *)&s_13);
#else
((V_ea9277c9_16 *)t_14)->f0 = ((tn_str *)&s_13);
#endif
return t_14;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 111,112,115,0 } };
S_json_tree_Tree * t_16 = f_part_json_tree(v5, ((tn_str *)&s_15));
v8 = t_16;
int32_t t_17 = v5->f0;
uint8_t t_18 = (t_17 != 5);
if (!t_18) {
tn_arr * t_19 = v5->f3;
int32_t t_20 = t_19->len;
t_18 = (t_20 != 1);
}
uint8_t t_21 = t_18;
if (!t_21) {
int32_t t_22 = v8->f0;
t_21 = (t_22 != 4);
}
if (t_21) {
static const struct { int32_t len; char d[14]; } s_23 = { 13, { 112,97,121,108,111,97,100,32,115,104,97,112,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_24 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_24 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_24->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_24)->f0 = ((tn_str *)&s_23);
#else
((V_ea9277c9_16 *)t_24)->f0 = ((tn_str *)&s_23);
#endif
return t_24;
}
tn_arr * t_25 = v8->f3;
int32_t t_26 = t_25->len;
uint8_t t_27 = (t_26 == 0);
if (!t_27) {
tn_arr * t_28 = v8->f3;
int32_t t_29 = t_28->len;
t_27 = (t_29 > 16);
}
if (t_27) {
static const struct { int32_t len; char d[9]; } s_30 = { 8, { 111,112,32,99,111,117,110,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_31)->f0 = ((tn_str *)&s_30);
#else
((V_ea9277c9_16 *)t_31)->f0 = ((tn_str *)&s_30);
#endif
return t_31;
}
tn_arr * t_32 = tn_del_arr_new(0, 0, 8, 4836, 40282095900);
v9 = t_32;
v10 = 0;
tn_arr * t_33 = v8->f3;
tn_arr * t_34 = t_33;
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) { 
v11 = ((S_json_tree_Tree * *)t_34->p)[it_34];
if (v10) {
static const struct { int32_t len; char d[16]; } s_35 = { 15, { 111,112,32,97,102,116,101,114,32,114,101,109,111,118,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_36 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_36 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_36->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_36)->f0 = ((tn_str *)&s_35);
#else
((V_ea9277c9_16 *)t_36)->f0 = ((tn_str *)&s_35);
#endif
return t_36;
}
int32_t t_37 = v11->f0;
if ((t_37 != 5)) {
static const struct { int32_t len; char d[9]; } s_38 = { 8, { 111,112,32,115,104,97,112,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_39 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_39 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_39->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_39)->f0 = ((tn_str *)&s_38);
#else
((V_ea9277c9_16 *)t_39)->f0 = ((tn_str *)&s_38);
#endif
return t_39;
}
static const struct { int32_t len; char d[3]; } s_40 = { 2, { 111,112,0 } };
static const struct { int32_t len; char d[1]; } s_41 = { 0, { 0 } };
tn_str * t_42 = f_text_of_json_tree(v11, ((tn_str *)&s_40), ((tn_str *)&s_41));
v12 = t_42;
static const struct { int32_t len; char d[1]; } s_43 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_44 = { 0, { 0 } };
S_object_patch__Edit * t_45 = f__new_object_patch(3, ((tn_str *)&s_43), ((tn_str *)&s_44));
v13 = t_45;
tn_str * t_46 = v12;
static const struct { int32_t len; char d[4]; } s_47 = { 3, { 115,101,116,0 } };
static const struct { int32_t len; char d[6]; } s_48 = { 5, { 115,112,97,119,110,0 } };
static const struct { int32_t len; char d[14]; } s_49 = { 13, { 97,100,100,45,99,111,109,112,111,110,101,110,116,0 } };
static const struct { int32_t len; char d[14]; } s_50 = { 13, { 115,101,116,45,99,111,109,112,111,110,101,110,116,0 } };
static const struct { int32_t len; char d[17]; } s_51 = { 16, { 114,101,109,111,118,101,45,99,111,109,112,111,110,101,110,116,0 } };
static const struct { int32_t len; char d[7]; } s_52 = { 6, { 114,101,109,111,118,101,0 } };
if (tn_streq(t_46, ((tn_str *)&s_47))) {
S_object_patch__Edit * t_53;
tn_enum * t_54 = f__set_object_patch(v11, v0, v2);
tn_enum * t_55 = t_54;
switch (t_55->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_3bb9c9a0 *)t_55)->f0;
#else
v15 = ((V_b7fb12c9 *)t_55)->f0;
#endif
t_53 = v15;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_93a359bc_99 *)t_55)->f0;
tn_enum * t_56 = tn_alloc(sizeof(V_93a359bc_16));
#else
v14 = ((V_ea9277c9_99 *)t_55)->f0;
tn_enum * t_56 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_56->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_56)->f0 = v14;
#else
((V_ea9277c9_16 *)t_56)->f0 = v14;
#endif
return t_56;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v13 = t_53;
} else
if (tn_streq(t_46, ((tn_str *)&s_48))) {
S_object_patch__Edit * t_57;
tn_enum * t_58 = f__spawn_object_patch(v11, v0, v2);
tn_enum * t_59 = t_58;
switch (t_59->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v17 = ((V_3bb9c9a0 *)t_59)->f0;
#else
v17 = ((V_b7fb12c9 *)t_59)->f0;
#endif
t_57 = v17;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v16 = ((V_93a359bc_99 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_93a359bc_16));
#else
v16 = ((V_ea9277c9_99 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_60->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_60)->f0 = v16;
#else
((V_ea9277c9_16 *)t_60)->f0 = v16;
#endif
return t_60;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v13 = t_57;
} else
if (tn_streq(t_46, ((tn_str *)&s_49)) || tn_streq(t_46, ((tn_str *)&s_50)) || tn_streq(t_46, ((tn_str *)&s_51))) {
S_object_patch__Edit * t_61;
tn_enum * t_62 = f__component_object_patch(v11, v12, v0, v2, v3);
tn_enum * t_63 = t_62;
switch (t_63->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v19 = ((V_3bb9c9a0 *)t_63)->f0;
#else
v19 = ((V_b7fb12c9 *)t_63)->f0;
#endif
t_61 = v19;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v18 = ((V_93a359bc_99 *)t_63)->f0;
tn_enum * t_64 = tn_alloc(sizeof(V_93a359bc_16));
#else
v18 = ((V_ea9277c9_99 *)t_63)->f0;
tn_enum * t_64 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_64->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_64)->f0 = v18;
#else
((V_ea9277c9_16 *)t_64)->f0 = v18;
#endif
return t_64;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v13 = t_61;
} else
if (tn_streq(t_46, ((tn_str *)&s_52))) {
uint8_t t_65 = (v0 != 1);
if (!t_65) {
tn_arr * t_66 = v11->f3;
int32_t t_67 = t_66->len;
t_65 = (t_67 != 1);
}
uint8_t t_68 = t_65;
if (!t_68) {
static const struct { int32_t len; char d[1]; } s_69 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_70 = { 0, { 0 } };
int64_t t_71 = ((int64_t (*)(void *, int32_t, tn_str *, tn_str *))*(void **)v2)(v2, 1, ((tn_str *)&s_69), ((tn_str *)&s_70));
t_68 = (t_71 == INT64_C(0));
}
if (t_68) {
static const struct { int32_t len; char d[7]; } s_72 = { 6, { 114,101,109,111,118,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_73 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_73 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_73->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_73)->f0 = ((tn_str *)&s_72);
#else
((V_ea9277c9_16 *)t_73)->f0 = ((tn_str *)&s_72);
#endif
return t_73;
}
v10 = 1;
} else
if (1) {
static const struct { int32_t len; char d[11]; } s_74 = { 10, { 117,110,107,110,111,119,110,32,111,112,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_75 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_75 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_75->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_75)->f0 = ((tn_str *)&s_74);
#else
((V_ea9277c9_16 *)t_75)->f0 = ((tn_str *)&s_74);
#endif
return t_75;
} else
__builtin_unreachable();
int32_t t_76 = v13->f0;
uint8_t t_77 = (t_76 != 3);
if (t_77) {
tn_str * t_78 = v13->f1;
uint8_t t_79 = f_is_name_object_patch(t_78);
t_77 = (!t_79);
}
uint8_t t_80 = t_77;
if (!t_80) {
int32_t t_81 = v13->f0;
uint8_t t_82 = (t_81 == 1);
if (t_82) {
tn_str * t_83 = v13->f2;
uint8_t t_84 = f_is_name_object_patch(t_83);
t_82 = (!t_84);
}
t_80 = t_82;
}
if (t_80) {
static const struct { int32_t len; char d[6]; } s_85 = { 5, { 110,97,109,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_86 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_86 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_86->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_86)->f0 = ((tn_str *)&s_85);
#else
((V_ea9277c9_16 *)t_86)->f0 = ((tn_str *)&s_85);
#endif
return t_86;
}
tn_str * t_87 = v13->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_87;
tn_str * t_88 = v13->f2;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_88;
int32_t t_89 = v13->f0;
tn_del_alive(v9, 0, 40282095920);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
((int64_t *)v9->p)[v9->len++] = ((int64_t)((int64_t)t_89));
tn_arr * t_90 = v13->f3;
int32_t t_91 = t_90->len;
tn_del_alive(v9, 0, 40282095921);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
((int64_t *)v9->p)[v9->len++] = ((int64_t)((int64_t)t_91));
tn_arr * t_92 = v13->f3;
tn_arr * t_93 = t_92;
for (int64_t it_93 = 0; it_93 < t_93->len; it_93++) { 
v20 = ((int64_t *)t_93->p)[it_93];
tn_del_alive(v9, 0, 40282095922);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
((int64_t *)v9->p)[v9->len++] = v20;
}


tn_arr * t_94 = v13->f4;
tn_arr * t_95 = t_94;
for (int64_t it_95 = 0; it_95 < t_95->len; it_95++) { 
v21 = ((int64_t *)t_95->p)[it_95];
tn_del_alive(v9, 0, 40282095923);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
((int64_t *)v9->p)[v9->len++] = v21;
}


tn_arr * t_96 = v13->f5;
int32_t t_97 = t_96->len;
tn_del_alive(v9, 0, 40282095924);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
((int64_t *)v9->p)[v9->len++] = ((int64_t)((int64_t)t_97));
tn_arr * t_98 = v13->f5;
tn_arr * t_99 = t_98;
for (int64_t it_99 = 0; it_99 < t_99->len; it_99++) { 
v22 = ((tn_u8 *)t_99->p)[it_99];
tn_del_alive(v9, 0, 40282095925);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
((int64_t *)v9->p)[v9->len++] = ((int64_t)((int64_t)v22));
}


}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_100 = tn_alloc(sizeof(V_caa9cd69_12));
#else
tn_enum * t_100 = tn_alloc(sizeof(V_9cbc26ad_12));
#endif
t_100->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_12 *)t_100)->f0 = v9;
#else
((V_9cbc26ad_12 *)t_100)->f0 = v9;
#endif
return t_100;
}
static inline uint8_t f__finite_scene_cells(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f__all_finite_scene_cells(S_vec3 v0) {
float t_1 = v0.f0;
uint8_t t_2 = f__finite_scene_cells(t_1);
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = v0.f1;
uint8_t t_5 = f__finite_scene_cells(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
uint8_t t_8 = f__finite_scene_cells(t_7);
t_6 = t_8;
}
return t_6;
}
static tn_str * f_fault_scene_cells(S_vec3 v0, S_vec3 v1, float v2, float v3, float v4, float v5, float v6) {
uint8_t t_1 = f__all_finite_scene_cells(v0);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__all_finite_scene_cells(v1);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f__finite_scene_cells(v2);
t_4 = (!t_5);
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = f__finite_scene_cells(v3);
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = f__finite_scene_cells(v4);
t_8 = (!t_9);
}
uint8_t t_10 = t_8;
if (!t_10) {
uint8_t t_11 = f__finite_scene_cells(v5);
t_10 = (!t_11);
}
uint8_t t_12 = t_10;
if (!t_12) {
uint8_t t_13 = f__finite_scene_cells(v6);
t_12 = (!t_13);
}
if (t_12) {
static const struct { int32_t len; char d[16]; } s_14 = { 15, { 110,111,110,102,105,110,105,116,101,32,118,97,108,117,101,0 } };
return ((tn_str *)&s_14);
}
float t_15 = v0.f0;
float t_16 = v1.f0;
uint8_t t_17 = ((uint8_t)tn_lt_f32(t_16, t_15));
if (!t_17) {
float t_18 = v0.f1;
float t_19 = v1.f1;
t_17 = ((uint8_t)tn_lt_f32(t_19, t_18));
}
uint8_t t_20 = t_17;
if (!t_20) {
float t_21 = v0.f2;
float t_22 = v1.f2;
t_20 = ((uint8_t)tn_lt_f32(t_22, t_21));
}
if (t_20) {
static const struct { int32_t len; char d[17]; } s_23 = { 16, { 98,111,117,110,100,115,32,109,105,110,32,62,32,109,97,120,0 } };
return ((tn_str *)&s_23);
}
uint8_t t_24 = ((uint8_t)tn_lt_f32(v2, (0.0f)));
if (!t_24) {
t_24 = (v3 <= v2);
}
if (t_24) {
static const struct { int32_t len; char d[44]; } s_25 = { 43, { 110,101,101,100,32,48,32,60,61,32,112,114,101,102,101,116,99,104,68,105,115,116,97,110,99,101,32,60,32,117,110,108,111,97,100,68,105,115,116,97,110,99,101,0 } };
return ((tn_str *)&s_25);
}
tn_str * t_26;
uint8_t t_27 = ((uint8_t)tn_lt_f32(v4, (0.0f)));
if (!t_27) {
t_27 = ((uint8_t)tn_lt_f32(v5, (0.0f)));
}
uint8_t t_28 = t_27;
if (!t_28) {
t_28 = ((uint8_t)tn_lt_f32(v6, (0.0f)));
}
uint8_t t_29 = t_28;
switch (t_29) {
case INT64_C(1):
{
static const struct { int32_t len; char d[14]; } s_30 = { 13, { 110,101,103,97,116,105,118,101,32,116,105,109,101,0 } };
t_26 = ((tn_str *)&s_30);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_31 = { 0, { 0 } };
t_26 = ((tn_str *)&s_31);
break;
}
}
return t_26;
}
static inline S_scene_cells_ScenePortal f_portal_scene_cells(S_scene_cells_ScenePortal v0) {
S_vec3 v1;
float v2;
S_scene_cells_ScenePortal v3;
S_vec3 t_1 = v0.f1;
v1 = t_1;
float t_2 = v1.f0;
float t_3 = v1.f0;
float t_4 = v1.f1;
float t_5 = v1.f1;
float t_6 = v1.f2;
float t_7 = v1.f2;
float t_8 = sqrtf((((t_2 * t_3) + (t_4 * t_5)) + (t_6 * t_7)));
v2 = t_8;
v3 = v0;
uint8_t t_9 = f__finite_scene_cells(v2);
uint8_t t_10 = t_9;
if (t_10) {
t_10 = (v2 >= (1e-6f));
}
uint8_t t_11 = t_10;
if (t_11) {
S_vec3 t_12 = v0.f0;
uint8_t t_13 = f__all_finite_scene_cells(t_12);
t_11 = t_13;
}
uint8_t t_14 = t_11;
if (t_14) {
float t_15 = v0.f2;
t_14 = (t_15 >= (0.0f));
}
uint8_t t_16 = t_14;
if (t_16) {
float t_17 = v0.f3;
float t_18 = v0.f2;
t_16 = (t_17 >= t_18);
}
v3.f4 = t_16;
uint8_t t_19 = v3.f4;
if (t_19) {
float t_20 = v1.f0;
float t_21 = v1.f1;
float t_22 = v1.f2;
S_vec3 t_23 = f_shader_new_vec3_float_float_float((t_20 / v2), (t_21 / v2), (t_22 / v2));
v3.f1 = t_23;
}
return v3;
}
static inline float f__gap_scene_cells(float v0, float v1, float v2) {
float v3;
v3 = (v1 - v0);
if (((uint8_t)tn_lt_f32(v3, (0.0f)))) {
v3 = (0.0f);
}
float t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32(v3, (v0 - v2)));
switch (t_2) {
case INT64_C(1):
{
t_1 = (v0 - v2);
break;
}
default: {
t_1 = v3;
break;
}
}
return t_1;
}
static inline float f_away_scene_cells(S_vec3 v0, S_vec3 v1, S_vec3 v2) {
float v3;
float v4;
float v5;
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v2.f0;
float t_4 = f__gap_scene_cells(t_1, t_2, t_3);
v3 = t_4;
float t_5 = v0.f1;
float t_6 = v1.f1;
float t_7 = v2.f1;
float t_8 = f__gap_scene_cells(t_5, t_6, t_7);
v4 = t_8;
float t_9 = v0.f2;
float t_10 = v1.f2;
float t_11 = v2.f2;
float t_12 = f__gap_scene_cells(t_9, t_10, t_11);
v5 = t_12;
float t_13 = sqrtf((((v3 * v3) + (v4 * v4)) + (v5 * v5)));
return t_13;
}
static inline float f__side_scene_cells(S_vec3 v0, S_scene_cells_ScenePortal v1) {
S_vec3 v2;
S_vec3 v3;
S_vec3 t_1 = v1.f0;
v2 = t_1;
S_vec3 t_2 = v1.f1;
v3 = t_2;
float t_3 = v0.f0;
float t_4 = v2.f0;
float t_5 = v3.f0;
float t_6 = v0.f1;
float t_7 = v2.f1;
float t_8 = v3.f1;
float t_9 = v0.f2;
float t_10 = v2.f2;
float t_11 = v3.f2;
return ((((t_3 - t_4) * t_5) + ((t_6 - t_7) * t_8)) + ((t_9 - t_10) * t_11));
}
static inline S_scene_cells_SceneReach f_reach_scene_cells(S_vec3 v0, S_vec3 v1, S_scene_cells_ScenePortal v2, uint8_t v3, tn_arr * v4) {
float v5;
float v6;
uint8_t v7;
int32_t v8;
float v9;
S_vec3 v10;
int32_t v11;
S_vec3 v12;
float v13;
float v14;
uint8_t v15;
v5 = ((float)INFINITY);
v6 = (- ((float)INFINITY));
v7 = 0;
v8 = 0;
int64_t l_1 = v4->len; void *d_1 = (void *)v4->p;
for (;;) { 
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v8, 6, &t_2), 0)) tn_panic(217, 41322283079, 0, 0);
int32_t t_3 = v4->len;
if (!(t_2 < t_3)) break;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v8, 6, &t_4), 0)) tn_panic(217, 41322283080, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283080, t_5, l_1);
float t_6 = ((float *)d_1)[t_5];
v9 = t_6;
int64_t t_7 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283081, t_7, l_1);
float t_8 = ((float *)d_1)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v8, 3, &t_9), 0)) tn_panic(217, 41322283081, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283081, t_10, l_1);
float t_11 = ((float *)d_1)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_12), 0)) tn_panic(217, 41322283081, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283081, t_13, l_1);
float t_14 = ((float *)d_1)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v8, 4, &t_15), 0)) tn_panic(217, 41322283081, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283081, t_16, l_1);
float t_17 = ((float *)d_1)[t_16];
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t_18), 0)) tn_panic(217, 41322283081, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283081, t_19, l_1);
float t_20 = ((float *)d_1)[t_19];
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v8, 5, &t_21), 0)) tn_panic(217, 41322283081, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283081, t_22, l_1);
float t_23 = ((float *)d_1)[t_22];
S_vec3 t_24 = f_shader_new_vec3_float_float_float((t_8 + (t_11 * v9)), (t_14 + (t_17 * v9)), (t_20 + (t_23 * v9)));
v10 = t_24;
int32_t t_25;
uint8_t t_26 = ((uint8_t)tn_lt_f32((0.0f), v9));
if (t_26) {
uint8_t t_27 = f__all_finite_scene_cells(v10);
t_26 = t_27;
}
uint8_t t_28 = t_26;
switch (t_28) {
case INT64_C(1):
{
t_25 = 2;
break;
}
default: {
t_25 = 1;
break;
}
}
int32_t t_29 = t_25;
{
for (v11 = 0; v11 < t_29; v11++) { 
S_vec3 t_30;
uint8_t t_31 = (v11 == 0);
switch (t_31) {
case INT64_C(1):
{
int64_t t_32 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283083, t_32, l_1);
float t_33 = ((float *)d_1)[t_32];
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_34), 0)) tn_panic(217, 41322283083, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283083, t_35, l_1);
float t_36 = ((float *)d_1)[t_35];
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t_37), 0)) tn_panic(217, 41322283083, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_1, 0)) tn_panic(1, 41322283083, t_38, l_1);
float t_39 = ((float *)d_1)[t_38];
S_vec3 t_40 = f_shader_new_vec3_float_float_float(t_33, t_36, t_39);
t_30 = t_40;
break;
}
default: {
t_30 = v10;
break;
}
}
v12 = t_30;
float t_41 = f_away_scene_cells(v12, v0, v1);
v13 = t_41;
uint8_t t_42 = f__finite_scene_cells(v13);
if ((!t_42)) {
continue;
}
if ((v13 == (0.0f))) {
v7 = 1;
}
if (((uint8_t)tn_lt_f32(v13, v5))) {
v5 = v13;
}
uint8_t t_43 = v2.f4;
if (t_43) {
float t_44 = f__side_scene_cells(v12, v2);
v14 = t_44;
if (((uint8_t)tn_lt_f32(v6, v14))) {
v6 = v14;
}
}
}

}

int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v8, 7, &t_45), 0)) tn_panic(217, 41322283093, 0, 0);
v8 = t_45;
}


if (v7) {
return ((S_scene_cells_SceneReach){ .f0 = (0.0f), .f1 = (0.0f), .f2 = 0 });
}
uint8_t t_46 = v2.f4;
if ((!t_46)) {
return ((S_scene_cells_SceneReach){ .f0 = v5, .f1 = v5, .f2 = v3 });
}
uint8_t t_47;
uint8_t t_48 = v3;
switch (t_48) {
case INT64_C(1):
{
float t_49 = v2.f2;
t_47 = (!(v6 >= (- t_49)));
break;
}
default: {
float t_50 = v2.f3;
t_47 = ((uint8_t)tn_lt_f32(v6, (- t_50)));
break;
}
}
v15 = t_47;
float t_51;
uint8_t t_52 = v15;
switch (t_52) {
case INT64_C(1):
{
t_51 = ((float)INFINITY);
break;
}
default: {
t_51 = v5;
break;
}
}
return ((S_scene_cells_SceneReach){ .f0 = t_51, .f1 = v5, .f2 = v15 });
}
static inline S_scene_cells_SceneStay f_hold_scene_cells(S_scene_cells_SceneStay v0, float v1, float v2, float v3, float v4, double v5) {
S_scene_cells_SceneStay v6;
v6 = v0;
if (((uint8_t)tn_lt_f32(v2, v1))) {
double t_1 = v6.f1;
if (((uint8_t)tn_lt_f64(t_1, (0.0)))) {
v6.f1 = v5;
}
double t_2 = v0.f0;
uint8_t t_3 = ((v5 - t_2) >= ((double)v3));
if (t_3) {
double t_4 = v6.f1;
t_3 = ((v5 - t_4) >= ((double)v4));
}
if (t_3) {
v6.f1 = (-1.0);
v6.f2 = 1;
}
} else {
double t_5 = v6.f1;
if ((t_5 >= (0.0))) {
v6.f1 = (-1.0);
v6.f3 = 1;
}
}
return v6;
}
static inline uint8_t f__dots_scene_manifest(tn_str * v0, int32_t v1, int32_t v2) {
uint8_t t_1 = (v2 == v1);
if (!t_1) {
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 102240354313, 0, 0);
uint8_t t_3 = (v2 == t_2);
if (t_3) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 102240354313, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
t_3 = (t_5 == 46);
}
t_1 = t_3;
}
uint8_t t_6 = t_1;
if (!t_6) {
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_7), 0)) tn_panic(217, 102240354313, 0, 0);
uint8_t t_8 = (v2 == t_7);
if (t_8) {
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 102240354313, t_9, v0->len);
int32_t t_10 = (uint8_t)v0->d[t_9];
t_8 = (t_10 == 46);
}
uint8_t t_11 = t_8;
if (t_11) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_12), 0)) tn_panic(217, 102240354313, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 102240354313, t_13, v0->len);
int32_t t_14 = (uint8_t)v0->d[t_13];
t_11 = (t_14 == 46);
}
t_6 = t_11;
}
return t_6;
}
static inline uint8_t f_is_key(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 > 512);
}
if (t_2) {
return 0;
}
v1 = 0;
int32_t t_4 = v0->len;
int32_t t_5 = t_4;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
{
for (v2 = 0; v2 < t_5; v2++) { 
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_6, 0)) tn_panic(1, 102240354320, t_7, l_6);
int32_t t_8 = (uint8_t)((char *)d_6)[t_7];
v3 = t_8;
if ((v3 == 47)) {
uint8_t t_9 = f__dots_scene_manifest(v0, v1, v2);
if (t_9) {
return 0;
}
v1 = (v2 + 1);
} else {
uint8_t t_10 = (v3 >= 97);
if (t_10) {
t_10 = (v3 <= 122);
}
uint8_t t_11 = t_10;
if (!t_11) {
uint8_t t_12 = (v3 >= 65);
if (t_12) {
t_12 = (v3 <= 90);
}
t_11 = t_12;
}
uint8_t t_13 = t_11;
if (!t_13) {
uint8_t t_14 = (v3 >= 48);
if (t_14) {
t_14 = (v3 <= 57);
}
t_13 = t_14;
}
uint8_t t_15 = t_13;
if (!t_15) {
t_15 = (v3 == 95);
}
uint8_t t_16 = t_15;
if (!t_16) {
t_16 = (v3 == 45);
}
uint8_t t_17 = t_16;
if (!t_17) {
t_17 = (v3 == 46);
}
if ((!t_17)) {
return 0;
}
}
}

}

int32_t t_18 = v0->len;
uint8_t t_19 = f__dots_scene_manifest(v0, v1, t_18);
return (!t_19);
}
static inline int64_t f_whole_scene_manifest(tn_str * v0) {
int64_t v1;
int32_t v2;
int64_t v3;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
int32_t t_3 = v0->len;
uint8_t t_4 = (t_3 > 1);
if (t_4) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 102240354333, t_5, v0->len);
int32_t t_6 = (uint8_t)v0->d[t_5];
t_4 = (t_6 == 48);
}
t_2 = t_4;
}
if (t_2) {
return INT64_C(-1);
}
v1 = ((int64_t)INT64_C(0));
int32_t t_7 = v0->len;
int32_t t_8 = t_7;
int64_t l_9 = v0->len; void *d_9 = (void *)v0->d;
{
for (v2 = 0; v2 < t_8; v2++) { 
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_9, 0)) tn_panic(1, 102240354336, t_10, l_9);
int32_t t_11 = (uint8_t)((char *)d_9)[t_10];
uint8_t t_12 = (t_11 < 48);
if (!t_12) {
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_9, 0)) tn_panic(1, 102240354336, t_13, l_9);
int32_t t_14 = (uint8_t)((char *)d_9)[t_13];
t_12 = (t_14 > 57);
}
if (t_12) {
return INT64_C(-1);
}
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_9, 0)) tn_panic(1, 102240354337, t_15, l_9);
int32_t t_16 = (uint8_t)((char *)d_9)[t_15];
v3 = ((int64_t)(((int64_t)t_16) - INT64_C(48)));
int64_t t_17 = (INT64_C(9223372036854775807) - v3);
int64_t t_18 = INT64_C(10);
if ((v1 > (t_17 / t_18))) {
return INT64_C(-1);
}
v1 = ((v1 * INT64_C(10)) + v3);
}

}

return v1;
}
static tn_str * f__written_scene_manifest(S_game_rows_Doc * v0, S_game_rows_At v1) {
tn_str * t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == 2);
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = v1.f0;
tn_str * t_5 = f_text_of_game_rows(v0, t_4);
t_1 = t_5;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
t_1 = ((tn_str *)&s_6);
break;
}
}
return t_1;
}
static inline uint8_t f__key_at(S_game_rows_Doc * v0, S_game_rows_At v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == 3);
if (t_3) {
int32_t t_4 = v1.f0;
tn_str * t_5 = f_text_of_game_rows(v0, t_4);
uint8_t t_6 = f_is_key(t_5);
t_3 = t_6;
}
uint8_t t_7 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_7;
}
static inline int32_t f__find_scene_manifest(tn_arr * v0, int64_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
v2 = 0;
int32_t t_1 = v0->len;
v3 = t_1;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
for (;;) { 
if (!(v2 < v3)) break;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_3), 0)) tn_panic(217, 102240354357, 0, 0);
v4 = (t_3 / 2);
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_2, 0)) tn_panic(1, 102240354358, t_4, l_2);
int64_t t_5 = ((S_scene_manifest__Thing *)d_2)[t_4].f0;
if ((t_5 < v1)) {
v2 = (v4 + 1);
} else {
v3 = v4;
}
}


int32_t t_6;
int32_t t_7 = v0->len;
uint8_t t_8 = (v2 < t_7);
if (t_8) {
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 102240354360, t_9, v0->len);
int64_t t_10 = ((S_scene_manifest__Thing *)v0->p)[t_9].f0;
t_8 = (t_10 == v1);
}
uint8_t t_11 = t_8;
switch (t_11) {
case INT64_C(1):
{
t_6 = v2;
break;
}
default: {
t_6 = (-1);
break;
}
}
return t_6;
}
static inline uint8_t f__loops_scene_manifest(tn_arr * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
tn_arr * t_3 = tn_arr_fill(t_2, &(int32_t){ 0 }, 4, 102240354364);
v2 = t_3;
int32_t t_4 = v0->len;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
int64_t l_7 = v1->len; void *d_7 = (void *)v1->p;
{
for (v3 = 0; v3 < t_5; v3++) { 
v4 = v3;
for (;;) { 
uint8_t t_8 = (v4 >= 0);
if (t_8) {
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_6, 0)) tn_panic(1, 102240354367, t_9, l_6);
int32_t t_10 = ((int32_t *)d_6)[t_9];
t_8 = (t_10 == 0);
}
if (!t_8) break;
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_6, 0)) tn_panic(1, 102240354368, t_11, l_6);
((int32_t *)d_6)[t_11] = (v3 + 1);
int64_t t_12 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_7, 0)) tn_panic(1, 102240354369, t_12, l_7);
int32_t t_13 = ((int32_t *)d_7)[t_12];
v4 = t_13;
}


uint8_t t_14 = (v4 >= 0);
if (t_14) {
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_6, 0)) tn_panic(1, 102240354371, t_15, l_6);
int32_t t_16 = ((int32_t *)d_6)[t_15];
t_14 = (t_16 == (v3 + 1));
}
if (t_14) {
uint8_t t_17 = 1;
tn_release(mark); tn_del_out(dr_1); return t_17;
}
}

}

uint8_t t_18 = 0;
tn_release(mark); tn_del_out(dr_1); return t_18;
}
static tn_enum * f_read_scene_manifest(S_game_rows_Doc * v0) {
S_game_rows_Object * v1;
S_game_rows_At v2;
S_game_rows_At v3;
tn_arr * v4;
S_game_rows_At v5;
S_scene_manifest__Need * v6;
int32_t v7;
tn_arr * v8;
tn_map * v9;
S_game_rows_At v10;
S_game_rows_Object * v11;
int64_t v12;
int64_t v13;
S_game_rows_At v14;
S_scene_manifest__Thing v15;
tn_arr * v16;
S_scene_manifest__Thing v17;
int32_t v18;
tn_arr * v19;
S_scene_manifest__Need * v20;
S_scene_manifest__Thing v21;
S_game_rows_Object * t_1 = f_object_of(v0, ((S_game_rows_At){ .f0 = 0 }));
v1 = t_1;
static const struct { int32_t len; char d[13]; } s_2 = { 12, { 100,101,112,101,110,100,101,110,99,105,101,115,0 } };
S_game_rows_At t_3 = f_get_game_rows(v1, ((tn_str *)&s_2));
v2 = t_3;
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 111,98,106,101,99,116,115,0 } };
S_game_rows_At t_5 = f_get_game_rows(v1, ((tn_str *)&s_4));
v3 = t_5;
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 118,101,114,115,105,111,110,0 } };
S_game_rows_At t_7 = f_get_game_rows(v1, ((tn_str *)&s_6));
tn_str * t_8 = f__written_scene_manifest(v0, t_7);
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 49,0 } };
uint8_t t_10 = ((uint8_t)!tn_streq(t_8, ((tn_str *)&s_9)));
if (!t_10) {
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 105,100,0 } };
S_game_rows_At t_12 = f_get_game_rows(v1, ((tn_str *)&s_11));
uint8_t t_13 = f__key_at(v0, t_12);
t_10 = (!t_13);
}
uint8_t t_14 = t_10;
if (!t_14) {
int32_t t_15 = f_kind_of_game_rows(v0, v2);
t_14 = (t_15 != 4);
}
uint8_t t_16 = t_14;
if (!t_16) {
int32_t t_17 = f_kind_of_game_rows(v0, v3);
t_16 = (t_17 != 4);
}
if (t_16) {
static const struct { int32_t len; char d[38]; } s_18 = { 37, { 105,110,118,97,108,105,100,32,115,99,101,110,101,32,118,49,32,104,101,97,100,101,114,32,47,32,105,100,32,47,32,97,114,114,97,121,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_19 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_19 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_19->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_19)->f0 = ((tn_str *)&s_18);
#else
((V_ea9277c9_16 *)t_19)->f0 = ((tn_str *)&s_18);
#endif
return t_19;
}
int32_t t_20 = f_size_of_game_rows(v0, v2);
uint8_t t_21 = (t_20 > 512);
if (!t_21) {
int32_t t_22 = f_size_of_game_rows(v0, v3);
t_21 = (t_22 > 10000);
}
if (t_21) {
static const struct { int32_t len; char d[26]; } s_23 = { 25, { 115,99,101,110,101,32,99,111,117,110,116,32,101,120,99,101,101,100,115,32,108,105,109,105,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_24 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_24 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_24->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_24)->f0 = ((tn_str *)&s_23);
#else
((V_ea9277c9_16 *)t_24)->f0 = ((tn_str *)&s_23);
#endif
return t_24;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_25 = tn_arr_new(0, 8, 102240354385);
#else
tn_arr * t_25 = tn_arr_new(0, 4, 102240354385);
#endif
v4 = t_25;
tn_arr * t_26 = f_list_of_game_rows(v0, v2);
tn_arr * t_27 = t_26;
tn_side sv0; tn_side_enter(&sv0);
char *m_28 = tn_mark();
int64_t dr_29 = tn_del_in();
for (int64_t it_27 = 0; it_27 < t_27->len; it_27++) { tn_release(m_28); tn_del_round(dr_29);
v5 = ((S_game_rows_At *)t_27->p)[it_27];
uint8_t t_30 = f__key_at(v0, v5);
if ((!t_30)) {
static const struct { int32_t len; char d[39]; } s_31 = { 38, { 105,110,118,97,108,105,100,32,111,114,32,100,117,112,108,105,99,97,116,101,100,32,115,99,101,110,101,32,100,101,112,101,110,100,101,110,99,121,0 } };
tn_str * t_32 = tn_keep_str(((tn_str *)&s_31), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_33 = tn_alloc_in(&sv0, sizeof(V_93a359bc_16));
#else
tn_enum * t_33 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_16));
#endif
t_33->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_33)->f0 = t_32;
#else
((V_ea9277c9_16 *)t_33)->f0 = t_32;
#endif
tn_enum * t_34 = t_33;
tn_side_exit(&sv0);
tn_enum * t_35 = t_34;
tn_del_out(dr_29);
return t_35;
}
int32_t t_36 = v5.f0;
tn_str * t_37 = f_text_of_game_rows(v0, t_36);
tn_str * t_38 = tn_keep_str(t_37, &sv0);
int32_t t_39 = v4->len;
S_scene_manifest__Need * t_40 = tn_alloc_in(&sv0, sizeof(S_scene_manifest__Need));
t_40->f0 = t_38;
t_40->f1 = t_39;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, &sv0);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 4, &sv0);
#endif
((S_scene_manifest__Need * *)v4->p)[v4->len++] = t_40;
}
tn_release(m_28); tn_del_round(dr_29);
tn_side_exit(&sv0); tn_del_out(dr_29);
tn_arr *x_41 = v4;
int64_t n_41 = x_41->len;
S_scene_manifest__Need * *p_41 = x_41->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_41 = tn_arr_new(n_41, 8, 102240354390);
#else
tn_arr *t_41 = tn_arr_new(n_41, 4, 102240354390);
#endif
tn_str * *o_41 = t_41->p;
struct c_mesh_reduce_238 c_mesh_reduce_238 = { p_41, o_41 };
if (tn_par(w_mesh_reduce_225, &c_mesh_reduce_238, sizeof c_mesh_reduce_238, n_41, 6, 0)) {
} else {
for (int64_t i_41 = 0; i_41 < n_41; i_41++) {
v6 = p_41[i_41];
tn_str * t_42 = v6->f0;
o_41[i_41] = t_42;
}
}
#if __SIZEOF_POINTER__ == 8
tn_sort_keys(x_41, 8, t_41, 10);
#else
tn_sort_keys(x_41, 4, t_41, 10);
#endif
int32_t t_43 = v4->len;
int32_t t_44 = t_43;
int64_t l_45 = v4->len; void *d_45 = (void *)v4->p;
char *m_46 = tn_mark();
int64_t dr_47 = tn_del_in();
int64_t t_48 = 1;
int64_t t_49 = INT64_C(0) - t_48;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 1, t_44, l_45) && tn_fits(t_49, 1, t_44, l_45), 1, 1.0)) {
for (v7 = 1; v7 < t_44; v7++) { tn_release(m_46); tn_del_round(dr_47);
S_scene_manifest__Need * t_50 = ((S_scene_manifest__Need * *)d_45)[(int64_t)v7];
tn_str * t_51 = t_50->f0;
S_scene_manifest__Need * t_52 = ((S_scene_manifest__Need * *)d_45)[((int64_t)v7 - (int64_t)1)];
tn_str * t_53 = t_52->f0;
if (((uint8_t)tn_streq(t_51, t_53))) {
static const struct { int32_t len; char d[39]; } s_54 = { 38, { 105,110,118,97,108,105,100,32,111,114,32,100,117,112,108,105,99,97,116,101,100,32,115,99,101,110,101,32,100,101,112,101,110,100,101,110,99,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_55 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_55 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_55->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_55)->f0 = ((tn_str *)&s_54);
#else
((V_ea9277c9_16 *)t_55)->f0 = ((tn_str *)&s_54);
#endif
tn_enum * t_56 = t_55;
tn_del_out(dr_47);
return t_56;
}
}
} else {
for (v7 = 1; v7 < t_44; v7++) { tn_release(m_46); tn_del_round(dr_47);
int64_t t_57 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_45, 0)) tn_panic(1, 102240354392, t_57, l_45);
S_scene_manifest__Need * t_58 = ((S_scene_manifest__Need * *)d_45)[t_57];
tn_str * t_59 = t_58->f0;
int64_t t_60 = ((int64_t)v7 - (int64_t)1);
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_45, 0)) tn_panic(1, 102240354392, t_60, l_45);
S_scene_manifest__Need * t_61 = ((S_scene_manifest__Need * *)d_45)[t_60];
tn_str * t_62 = t_61->f0;
if (((uint8_t)tn_streq(t_59, t_62))) {
static const struct { int32_t len; char d[39]; } s_63 = { 38, { 105,110,118,97,108,105,100,32,111,114,32,100,117,112,108,105,99,97,116,101,100,32,115,99,101,110,101,32,100,101,112,101,110,100,101,110,99,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_64 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_64 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_64->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_64)->f0 = ((tn_str *)&s_63);
#else
((V_ea9277c9_16 *)t_64)->f0 = ((tn_str *)&s_63);
#endif
tn_enum * t_65 = t_64;
tn_del_out(dr_47);
return t_65;
}
}
tn_release(m_46); tn_del_round(dr_47);
}
 tn_del_out(dr_47);
tn_arr * t_66 = tn_arr_new(0, sizeof(S_scene_manifest__Thing), 102240354394);
v8 = t_66;
tn_map * t_67 = tn_map_new(0);
v9 = t_67;
tn_arr * t_68 = f_list_of_game_rows(v0, v3);
tn_arr * t_69 = t_68;
tn_side sv1; tn_side_enter(&sv1);
char *m_70 = tn_mark();
int64_t dr_71 = tn_del_in();
for (int64_t it_69 = 0; it_69 < t_69->len; it_69++) { tn_release(m_70); tn_del_round(dr_71);
v10 = ((S_game_rows_At *)t_69->p)[it_69];
S_game_rows_Object * t_72 = f_object_of(v0, v10);
v11 = t_72;
int32_t t_73 = f_kind_of_game_rows(v0, v10);
uint8_t t_74 = (t_73 != 5);
if (!t_74) {
static const struct { int32_t len; char d[3]; } s_75 = { 2, { 105,100,0 } };
S_game_rows_At t_76 = f_get_game_rows(v11, ((tn_str *)&s_75));
int32_t t_77 = f_kind_of_game_rows(v0, t_76);
t_74 = (t_77 != 2);
}
uint8_t t_78 = t_74;
if (!t_78) {
static const struct { int32_t len; char d[7]; } s_79 = { 6, { 112,114,101,102,97,98,0 } };
S_game_rows_At t_80 = f_get_game_rows(v11, ((tn_str *)&s_79));
uint8_t t_81 = f__key_at(v0, t_80);
t_78 = (!t_81);
}
if (t_78) {
static const struct { int32_t len; char d[21]; } s_82 = { 20, { 105,110,118,97,108,105,100,32,115,99,101,110,101,32,111,98,106,101,99,116,0 } };
tn_str * t_83 = tn_keep_str(((tn_str *)&s_82), &sv1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_84 = tn_alloc_in(&sv1, sizeof(V_93a359bc_16));
#else
tn_enum * t_84 = tn_alloc_in(&sv1, sizeof(V_ea9277c9_16));
#endif
t_84->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_84)->f0 = t_83;
#else
((V_ea9277c9_16 *)t_84)->f0 = t_83;
#endif
tn_enum * t_85 = t_84;
tn_side_exit(&sv1);
tn_enum * t_86 = t_85;
tn_del_out(dr_71);
return t_86;
}
static const struct { int32_t len; char d[3]; } s_87 = { 2, { 105,100,0 } };
S_game_rows_At t_88 = f_get_game_rows(v11, ((tn_str *)&s_87));
tn_str * t_89 = f__written_scene_manifest(v0, t_88);
int64_t t_90 = f_whole_scene_manifest(t_89);
v12 = t_90;
uint8_t t_91 = (v12 <= INT64_C(0));
if (!t_91) {
uint8_t t_92 = tn_map_find(v9, (int64_t)v12, 0) != 0;
t_91 = t_92;
}
if (t_91) {
static const struct { int32_t len; char d[37]; } s_93 = { 36, { 105,110,118,97,108,105,100,32,111,114,32,100,117,112,108,105,99,97,116,101,32,115,99,101,110,101,32,111,98,106,101,99,116,32,73,68,0 } };
tn_str * t_94 = tn_keep_str(((tn_str *)&s_93), &sv1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_95 = tn_alloc_in(&sv1, sizeof(V_93a359bc_16));
#else
tn_enum * t_95 = tn_alloc_in(&sv1, sizeof(V_ea9277c9_16));
#endif
t_95->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_95)->f0 = t_94;
#else
((V_ea9277c9_16 *)t_95)->f0 = t_94;
#endif
tn_enum * t_96 = t_95;
tn_side_exit(&sv1);
tn_enum * t_97 = t_96;
tn_del_out(dr_71);
return t_97;
}
*(uint8_t *)tn_map_put_in(v9, (int64_t)v12, 0, &sv1) = 1;
v13 = ((int64_t)INT64_C(0));
static const struct { int32_t len; char d[7]; } s_98 = { 6, { 112,97,114,101,110,116,0 } };
S_game_rows_At t_99 = f_get_game_rows(v11, ((tn_str *)&s_98));
int32_t t_100 = t_99.f0;
if ((t_100 >= 0)) {
static const struct { int32_t len; char d[7]; } s_101 = { 6, { 112,97,114,101,110,116,0 } };
S_game_rows_At t_102 = f_get_game_rows(v11, ((tn_str *)&s_101));
tn_str * t_103 = f__written_scene_manifest(v0, t_102);
int64_t t_104 = f_whole_scene_manifest(t_103);
v13 = t_104;
}
uint8_t t_105 = (v13 < INT64_C(0));
if (!t_105) {
t_105 = (v13 == v12);
}
if (t_105) {
static const struct { int32_t len; char d[24]; } s_106 = { 23, { 105,110,118,97,108,105,100,32,115,99,101,110,101,32,112,97,114,101,110,116,32,73,68,0 } };
tn_str * t_107 = tn_keep_str(((tn_str *)&s_106), &sv1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_108 = tn_alloc_in(&sv1, sizeof(V_93a359bc_16));
#else
tn_enum * t_108 = tn_alloc_in(&sv1, sizeof(V_ea9277c9_16));
#endif
t_108->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_108)->f0 = t_107;
#else
((V_ea9277c9_16 *)t_108)->f0 = t_107;
#endif
tn_enum * t_109 = t_108;
tn_side_exit(&sv1);
tn_enum * t_110 = t_109;
tn_del_out(dr_71);
return t_110;
}
static const struct { int32_t len; char d[11]; } s_111 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_game_rows_At t_112 = f_get_game_rows(v11, ((tn_str *)&s_111));
v14 = t_112;
int32_t t_113 = v14.f0;
uint8_t t_114 = (t_113 >= 0);
if (t_114) {
int32_t t_115 = f_kind_of_game_rows(v0, v14);
t_114 = (t_115 != 5);
}
if (t_114) {
static const struct { int32_t len; char d[26]; } s_116 = { 25, { 105,110,118,97,108,105,100,32,112,114,101,102,97,98,32,112,114,111,112,101,114,116,105,101,115,0 } };
tn_str * t_117 = tn_keep_str(((tn_str *)&s_116), &sv1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_118 = tn_alloc_in(&sv1, sizeof(V_93a359bc_16));
#else
tn_enum * t_118 = tn_alloc_in(&sv1, sizeof(V_ea9277c9_16));
#endif
t_118->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_118)->f0 = t_117;
#else
((V_ea9277c9_16 *)t_118)->f0 = t_117;
#endif
tn_enum * t_119 = t_118;
tn_side_exit(&sv1);
tn_enum * t_120 = t_119;
tn_del_out(dr_71);
return t_120;
}
int32_t t_121 = v8->len;
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow_in(v8, sizeof(S_scene_manifest__Thing), &sv1);
((S_scene_manifest__Thing *)v8->p)[v8->len++] = ((S_scene_manifest__Thing){ .f0 = v12, .f1 = v13, .f2 = t_121 });
}
tn_release(m_70); tn_del_round(dr_71);
tn_side_exit(&sv1); tn_del_out(dr_71);
tn_arr *x_122 = v8;
int64_t n_122 = x_122->len;
S_scene_manifest__Thing *p_122 = x_122->p;
tn_arr *t_122 = tn_arr_new(n_122, 8, 102240354409);
int64_t *o_122 = t_122->p;
struct c_mesh_reduce_239 c_mesh_reduce_239 = { p_122, o_122 };
if (tn_par(w_mesh_reduce_226, &c_mesh_reduce_239, sizeof c_mesh_reduce_239, n_122, 6, 0)) {
} else {
for (int64_t i_122 = 0; i_122 < n_122; i_122++) {
v15 = p_122[i_122];
int64_t t_123 = v15.f0;
o_122[i_122] = t_123;
}
}
tn_sort_keys(x_122, sizeof(S_scene_manifest__Thing), t_122, 6);
tn_arr * t_124 = tn_del_arr_new(0, 0, 4, 4832, 102240354410);
v16 = t_124;
tn_arr * t_125 = v8;
tn_side sv2; tn_side_enter(&sv2);
char *m_126 = tn_mark();
int64_t dr_127 = tn_del_in();
for (int64_t it_125 = 0; it_125 < t_125->len; it_125++) { tn_release(m_126); tn_del_round(dr_127);
v17 = ((S_scene_manifest__Thing *)t_125->p)[it_125];
int32_t t_128;
int64_t t_129 = v17.f1;
uint8_t t_130 = (t_129 == INT64_C(0));
switch (t_130) {
case INT64_C(1):
{
t_128 = (-1);
break;
}
default: {
int64_t t_131 = v17.f1;
int32_t t_132 = f__find_scene_manifest(v8, t_131);
t_128 = t_132;
break;
}
}
v18 = t_128;
int64_t t_133 = v17.f1;
uint8_t t_134 = (t_133 != INT64_C(0));
if (t_134) {
t_134 = (v18 < 0);
}
if (t_134) {
static const struct { int32_t len; char d[45]; } s_135 = { 44, { 115,99,101,110,101,32,112,97,114,101,110,116,32,114,101,102,101,114,101,110,99,101,115,32,117,110,107,110,111,119,110,32,108,111,99,97,108,32,111,98,106,101,99,116,0 } };
tn_str * t_136 = tn_keep_str(((tn_str *)&s_135), &sv2);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_137 = tn_alloc_in(&sv2, sizeof(V_93a359bc_16));
#else
tn_enum * t_137 = tn_alloc_in(&sv2, sizeof(V_ea9277c9_16));
#endif
t_137->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_137)->f0 = t_136;
#else
((V_ea9277c9_16 *)t_137)->f0 = t_136;
#endif
tn_enum * t_138 = t_137;
tn_side_exit(&sv2);
tn_enum * t_139 = t_138;
tn_del_out(dr_127);
return t_139;
}
tn_del_alive(v16, 0, 102240354414);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow_in(v16, 4, &sv2);
((int32_t *)v16->p)[v16->len++] = v18;
}
tn_release(m_126); tn_del_round(dr_127);
tn_side_exit(&sv2); tn_del_out(dr_127);
uint8_t t_140 = f__loops_scene_manifest(v8, v16);
if (t_140) {
static const struct { int32_t len; char d[28]; } s_141 = { 27, { 99,121,99,108,101,32,105,110,32,115,99,101,110,101,32,112,97,114,101,110,116,32,103,114,97,112,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_142 = tn_alloc(sizeof(V_93a359bc_16));
#else
tn_enum * t_142 = tn_alloc(sizeof(V_ea9277c9_16));
#endif
t_142->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_16 *)t_142)->f0 = ((tn_str *)&s_141);
#else
((V_ea9277c9_16 *)t_142)->f0 = ((tn_str *)&s_141);
#endif
return t_142;
}
int32_t t_143 = v4->len;
tn_arr * t_144 = tn_del_arr_new(0, 1, 8, 4836, 102240354417);
((int64_t *)t_144->p)[0] = ((int64_t)((int64_t)t_143));
v19 = t_144;
tn_arr * t_145 = v4;
for (int64_t it_145 = 0; it_145 < t_145->len; it_145++) { 
v20 = ((S_scene_manifest__Need * *)t_145->p)[it_145];
int32_t t_146 = v20->f1;
tn_del_alive(v19, 0, 102240354418);
if (__builtin_expect(v19->len == v19->cap, 0)) tn_grow(v19, 8);
((int64_t *)v19->p)[v19->len++] = ((int64_t)((int64_t)t_146));
}


tn_arr * t_147 = v8;
for (int64_t it_147 = 0; it_147 < t_147->len; it_147++) { 
v21 = ((S_scene_manifest__Thing *)t_147->p)[it_147];
int32_t t_148 = v21.f2;
tn_del_alive(v19, 0, 102240354420);
if (__builtin_expect(v19->len == v19->cap, 0)) tn_grow(v19, 8);
((int64_t *)v19->p)[v19->len++] = ((int64_t)((int64_t)t_148));
int64_t t_149 = v21.f0;
tn_del_alive(v19, 0, 102240354421);
if (__builtin_expect(v19->len == v19->cap, 0)) tn_grow(v19, 8);
((int64_t *)v19->p)[v19->len++] = t_149;
int64_t t_150 = v21.f1;
tn_del_alive(v19, 0, 102240354422);
if (__builtin_expect(v19->len == v19->cap, 0)) tn_grow(v19, 8);
((int64_t *)v19->p)[v19->len++] = t_150;
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_151 = tn_alloc(sizeof(V_caa9cd69_12));
#else
tn_enum * t_151 = tn_alloc(sizeof(V_9cbc26ad_12));
#endif
t_151->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_12 *)t_151)->f0 = v19;
#else
((V_9cbc26ad_12 *)t_151)->f0 = v19;
#endif
return t_151;
}
static inline S_json_Reader * f_reader_json(tn_str * v0) {
int32_t t_1 = v0->len;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_arr * t_5 = tn_del_arr_new(0, 1, 8, 4837, 27581743132);
((double *)t_5->p)[0] = (0.0);
tn_arr * t_6 = tn_del_arr_new(0, 1, 8, 4836, 27581743132);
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
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 18387828770, t_15, t_14->len);
int32_t t_16 = (uint8_t)t_14->d[t_15];
if ((t_16 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_17), 0)) tn_panic(217, 18387828774, 0, 0);
v3 = t_17;
}
}
} else {
for (v4 = 0; v4 < t_13; v4++) { 
tn_str * t_18 = v0->f0;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 18387828770, t_19, t_18->len);
int32_t t_20 = (uint8_t)t_18->d[t_19];
if ((t_20 == 10)) {
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_21), 0)) tn_panic(217, 18387828771, 0, 0);
v2 = t_21;
v3 = 1;
} else {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_22), 0)) tn_panic(217, 18387828774, 0, 0);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 18387828785, t_10, t_8->len);
int32_t t_11 = (uint8_t)t_8->d[t_10];
tn_str * t_12 = tn_chr(t_11, 18387828785);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 96,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), v1, ((tn_str *)&s_7), t_12, ((tn_str *)&s_13) }, 5);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_14);
}
}
static inline uint8_t f_close_core(S_json_Reader * v0) {
int32_t t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 18387828790, 0, 0);
v0->f1 = t_2;
int32_t t_3 = v0->f4;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 18387828791, 0, 0);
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
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 18387828802, t_4, 4);
v6 = ((int32_t)t_4);
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 18387828803, t_5, v3->len);
tn_str * t_6 = ((tn_str * *)v3->p)[t_5];
v7 = t_6;
int32_t t_7 = v7->len;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_8), 0)) tn_panic(217, 18387828804, 0, 0);
uint8_t t_9 = (t_7 == t_8);
if (t_9) {
int32_t t_10 = v7->len;
uint8_t t_11 = f_same_core(v4, v5, ((int64_t)((int64_t)v1)), ((int64_t)(((int64_t)v2) - ((int64_t)v1))), v7, ((int64_t)((int64_t)t_10)));
t_9 = t_11;
}
if (t_9) {
return v7;
}
tn_str * t_12 = tn_slice(v4, v1, (int64_t)v2, 18387828805);
v8 = t_12;
int32_t t_13 = v7->len;
if ((t_13 == 0)) {
int64_t t_14 = (int64_t)v6;
tn_str * t_15 = tn_keep_ks(v8, ks);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 18387828806, t_14, v3->len);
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
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_1), 0)) tn_panic(217, 18387828811, 0, 0);
if ((t_1 > v2)) {
return (-1);
}
v3 = 0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_2), 0)) tn_panic(217, 18387828813, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
{
for (v4 = v1; v4 < t_3; v4++) { 
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 18387828814, t_5, l_4);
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
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v3, 16, &t_10), 0)) tn_panic(217, 18387828824, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v6, &t_11), 0)) tn_panic(217, 18387828824, 0, 0);
v3 = t_11;
}

}

return v3;
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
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
typedef struct ScenePortal { vec3 point; vec3 normal; float enter; float exit; bool shown; } ScenePortal; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScenePortal) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(ScenePortal) == 4);
FL_STATIC_ASSERT(offsetof(ScenePortal, point) == 0);
FL_STATIC_ASSERT(offsetof(ScenePortal, normal) == 12);
FL_STATIC_ASSERT(offsetof(ScenePortal, enter) == 24);
FL_STATIC_ASSERT(offsetof(ScenePortal, exit) == 28);
FL_STATIC_ASSERT(offsetof(ScenePortal, shown) == 32);
typedef struct SceneReach { float seen; float box; bool behind; } SceneReach; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SceneReach) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SceneReach) == 4);
FL_STATIC_ASSERT(offsetof(SceneReach, seen) == 0);
FL_STATIC_ASSERT(offsetof(SceneReach, box) == 4);
FL_STATIC_ASSERT(offsetof(SceneReach, behind) == 8);
typedef struct SceneStay { double since; double away; bool gone; bool stayed; } SceneStay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SceneStay) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SceneStay) == 8);
FL_STATIC_ASSERT(offsetof(SceneStay, since) == 0);
FL_STATIC_ASSERT(offsetof(SceneStay, away) == 8);
FL_STATIC_ASSERT(offsetof(SceneStay, gone) == 16);
FL_STATIC_ASSERT(offsetof(SceneStay, stayed) == 17);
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
#ifndef FL_TYPE_fl_arr_TextSpot
#define FL_TYPE_fl_arr_TextSpot
typedef struct { TextSpot *ptr; int64_t len; } fl_arr_TextSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TextSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u64
#define FL_TYPE_fl_arr_u64
typedef struct { uint64_t *ptr; int64_t len; } fl_arr_u64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int__bool
#define FL_TYPE_fl_fn_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str_str__long
#define FL_TYPE_fl_fn_int_str_str__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, fl_str, fl_str); void *ctx; } fl_fn_int_str_str__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str_str__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int__long
#define FL_TYPE_fl_fn_int_int__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__long) == FL_ALIGNOF(void *));
#endif
fl_arr_long nemi_fdg_component_slots(fl_arr_u8 bytes, fl_arr_u8 widths);
fl_arr_u8 nemi_fdg_component_pack(fl_arr_u8 widths, fl_arr_long slots, fl_arr_bool good);
fl_str nemi_fdg_bytes_hex(fl_arr_u8 bytes);
bool nemi_fdg_scene_key(fl_str s);
fl_str nemi_fdg_scene_cell_fault(vec3 low, vec3 high, float near, float far, float stay, float again, float wait);
ScenePortal nemi_fdg_scene_portal(ScenePortal p);
float nemi_fdg_scene_away(vec3 p, vec3 low, vec3 high);
SceneReach nemi_fdg_scene_reach(vec3 low, vec3 high, ScenePortal door, bool behind, fl_arr_f32 people);
SceneStay nemi_fdg_scene_hold(SceneStay s, float distance, float far, float stay, float wait, double now);
fl_str nemi_fdg_building_way_fault(fl_arr_str names, fl_arr_str ids, fl_arr_str from, fl_arr_str to, fl_arr_int kinds, fl_arr_str lifts, fl_arr_str way_ids, fl_arr_str way_from, fl_arr_str way_to, fl_arr_int actions, fl_str start);
int32_t nemi_fdg_building_way_lift(fl_str id, fl_arr_str lifts);
int32_t nemi_fdg_building_way_first(int32_t action);
int32_t nemi_fdg_building_way_pump(int32_t phase, int32_t from, int32_t to, fl_fn_int__bool ready, fl_fn_int__bool call, fl_fn_int__bool go);
bool nemi_fdg_building_stream_sound(double enter, double exit, uint64_t places, uint64_t models, uint64_t uploads);
double nemi_fdg_building_stream_away(fl_arr_f64 row, int32_t turn);
static inline S_vec3 fl_in_vec3(vec3 v) { S_vec3 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec3) == sizeof(S_vec3));
static inline ScenePortal fl_out_ScenePortal(S_scene_cells_ScenePortal v) { ScenePortal r; memcpy(&r, &v, sizeof r); return r; }
static inline S_scene_cells_ScenePortal fl_in_ScenePortal(ScenePortal v) { S_scene_cells_ScenePortal r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(ScenePortal) == sizeof(S_scene_cells_ScenePortal));
static inline SceneReach fl_out_SceneReach(S_scene_cells_SceneReach v) { SceneReach r; memcpy(&r, &v, sizeof r); return r; }
static inline SceneStay fl_out_SceneStay(S_scene_cells_SceneStay v) { SceneStay r; memcpy(&r, &v, sizeof r); return r; }
static inline S_scene_cells_SceneStay fl_in_SceneStay(SceneStay v) { S_scene_cells_SceneStay r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SceneStay) == sizeof(S_scene_cells_SceneStay));
static uint8_t fl_tramp_5159a156(void *self, int32_t b0) {
	bool r = ((bool (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (uint8_t)((r) != 0);
}
static void fl_tramp_92103f32(void *self, tn_str * b0) {
	((void (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
}
static int64_t fl_tramp_572b50a9(void *self, int32_t b0, tn_str * b1, tn_str * b2) {
	int64_t r = ((int64_t (*)(void *, int32_t, fl_str, fl_str))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (fl_str){ tn_lib_cstr(b1), (b1)->len }, (fl_str){ tn_lib_cstr(b2), (b2)->len });
	return (int64_t)(r);
}
static int64_t fl_tramp_06874eae(void *self, int32_t b0, int32_t b1) {
	int64_t r = ((int64_t (*)(void *, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int32_t)(b1));
	return (int64_t)(r);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_object_edits(int32_t fl_a0, fl_str fl_a1, fl_fn_int_str_str__long fl_a2, fl_fn_int_int__long fl_a3, fl_fn_str__void fl_a4, fl_arr_long *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		void * q2 = tn_lib_closure((void *)fl_tramp_572b50a9, (void *)(fl_a2).fn, (fl_a2).ctx);
		void * q3 = tn_lib_closure((void *)fl_tramp_06874eae, (void *)(fl_a3).fn, (fl_a3).ctx);
		void * q4 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a4).fn, (fl_a4).ctx);
		int32_t r;
		tn_enum * x = f_object_edits(q0, q1, q2, q3, q4);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_long){ (int64_t *)(((V_caa9cd69_12 *)x)->f0)->p, (((V_caa9cd69_12 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_16 *)x)->f0)->d, (((V_93a359bc_16 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_long){ (int64_t *)(((V_9cbc26ad_12 *)x)->f0)->p, (((V_9cbc26ad_12 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_16 *)x)->f0)->d, (((V_ea9277c9_16 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) fl_arr_long nemi_fdg_component_slots(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * x = f_component_slots(q0, q1);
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
__attribute__((visibility("default"))) fl_arr_u8 nemi_fdg_component_pack(fl_arr_u8 fl_a0, fl_arr_long fl_a1, fl_arr_bool fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(bool));
		tn_arr * x = f_component_pack(q0, q1, q2);
		tn_lib_ok();
		fl_arr_u8 r = (fl_arr_u8){ (uint8_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_u8 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_bytes_hex(fl_arr_u8 fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_str * x = f_bytes_hex(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_scene_key(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_scene_key(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_scene_manifest(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_long *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		int32_t r;
		tn_enum * x = f_scene_manifest_read(q0, q1);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_long){ (int64_t *)(((V_caa9cd69_12 *)x)->f0)->p, (((V_caa9cd69_12 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_16 *)x)->f0)->d, (((V_93a359bc_16 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_long){ (int64_t *)(((V_9cbc26ad_12 *)x)->f0)->p, (((V_9cbc26ad_12 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_16 *)x)->f0)->d, (((V_ea9277c9_16 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_fdg_scene_whole(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int64_t x = f_scene_whole(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_scene_cell_fault(vec3 fl_a0, vec3 fl_a1, float fl_a2, float fl_a3, float fl_a4, float fl_a5, float fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec3 q0 = fl_in_vec3(fl_a0);
		S_vec3 q1 = fl_in_vec3(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		tn_str * x = f_scene_cell_fault(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) ScenePortal nemi_fdg_scene_portal(ScenePortal fl_a0) {
	tn_lib_ok();
	S_scene_cells_ScenePortal x = f_scene_portal(fl_in_ScenePortal(fl_a0));
	return fl_out_ScenePortal(x);
}
__attribute__((visibility("default"))) float nemi_fdg_scene_away(vec3 fl_a0, vec3 fl_a1, vec3 fl_a2) {
	tn_lib_ok();
	float x = f_scene_away(fl_in_vec3(fl_a0), fl_in_vec3(fl_a1), fl_in_vec3(fl_a2));
	return (float)(x);
}
__attribute__((visibility("default"))) SceneReach nemi_fdg_scene_reach(vec3 fl_a0, vec3 fl_a1, ScenePortal fl_a2, bool fl_a3, fl_arr_f32 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec3 q0 = fl_in_vec3(fl_a0);
		S_vec3 q1 = fl_in_vec3(fl_a1);
		S_scene_cells_ScenePortal q2 = fl_in_ScenePortal(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(float));
		S_scene_cells_SceneReach x = f_scene_reach(q0, q1, q2, q3, q4);
		tn_lib_ok();
		SceneReach r = fl_out_SceneReach(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	SceneReach r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) SceneStay nemi_fdg_scene_hold(SceneStay fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4, double fl_a5) {
	tn_lib_ok();
	S_scene_cells_SceneStay x = f_scene_hold(fl_in_SceneStay(fl_a0), (float)(fl_a1), (float)(fl_a2), (float)(fl_a3), (float)(fl_a4), (double)(fl_a5));
	return fl_out_SceneStay(x);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_building_way_fault(fl_arr_str fl_a0, fl_arr_str fl_a1, fl_arr_str fl_a2, fl_arr_str fl_a3, fl_arr_int fl_a4, fl_arr_str fl_a5, fl_arr_str fl_a6, fl_arr_str fl_a7, fl_arr_str fl_a8, fl_arr_int fl_a9, fl_str fl_a10) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		tn_arr * q3 = tn_lib_strs((fl_a3).ptr, (fl_a3).len);
		tn_arr * q5 = tn_lib_strs((fl_a5).ptr, (fl_a5).len);
		tn_arr * q6 = tn_lib_strs((fl_a6).ptr, (fl_a6).len);
		tn_arr * q7 = tn_lib_strs((fl_a7).ptr, (fl_a7).len);
		tn_arr * q8 = tn_lib_strs((fl_a8).ptr, (fl_a8).len);
		tn_str * q10 = tn_lib_str((fl_a10).ptr, (fl_a10).len);
		int room = tn_lib_room(2);
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_str * x = f_building_way_fault(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_building_way_lift(fl_str fl_a0, fl_arr_str fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		int32_t x = f_building_way_lift(q0, q1);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_building_way_first(int32_t fl_a0) {
	tn_lib_ok();
	int32_t x = f_building_way_first((int32_t)(fl_a0));
	return (int32_t)(x);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_building_way_pump(int32_t fl_a0, int32_t fl_a1, int32_t fl_a2, fl_fn_int__bool fl_a3, fl_fn_int__bool fl_a4, fl_fn_int__bool fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp_5159a156, (void *)(fl_a3).fn, (fl_a3).ctx);
		void * q4 = tn_lib_closure((void *)fl_tramp_5159a156, (void *)(fl_a4).fn, (fl_a4).ctx);
		void * q5 = tn_lib_closure((void *)fl_tramp_5159a156, (void *)(fl_a5).fn, (fl_a5).ctx);
		int32_t x = f_building_way_pump(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_building_stream_sound(double fl_a0, double fl_a1, uint64_t fl_a2, uint64_t fl_a3, uint64_t fl_a4) {
	tn_lib_ok();
	uint8_t x = f_building_stream_sound((double)(fl_a0), (double)(fl_a1), (uint64_t)(fl_a2), (uint64_t)(fl_a3), (uint64_t)(fl_a4));
	return ((x) != 0);
}
__attribute__((visibility("default"))) double nemi_fdg_building_stream_away(fl_arr_f64 fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(double));
		double x = f_building_stream_away(q0, q1);
		tn_lib_ok();
		double r = (double)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	double r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_building_stream_plan(double fl_a0, double fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, fl_arr_u64 fl_a5, fl_arr_int fl_a6, fl_arr_f64 fl_a7, fl_arr_bool fl_a8, fl_arr_int fl_a9, fl_fn_int__bool fl_a10, fl_arr_int *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		double q1 = (double)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		void * q10 = tn_lib_closure((void *)fl_tramp_5159a156, (void *)(fl_a10).fn, (fl_a10).ctx);
		int room = tn_lib_room(5);
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint64_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(double));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(bool));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		int32_t r;
		tn_enum * x = f_building_stream_plan(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_int){ (int32_t *)(((V_caa9cd69_11 *)x)->f0)->p, (((V_caa9cd69_11 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_12 *)x)->f0)->d, (((V_93a359bc_12 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_int){ (int32_t *)(((V_9cbc26ad_11 *)x)->f0)->p, (((V_9cbc26ad_11 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_12 *)x)->f0)->d, (((V_ea9277c9_12 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
