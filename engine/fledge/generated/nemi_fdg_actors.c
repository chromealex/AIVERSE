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
typedef struct S_people_studio_StudioLamp S_people_studio_StudioLamp;
typedef struct S_people_studio_StudioRig S_people_studio_StudioRig;
typedef struct S_people_studio_HallLamp S_people_studio_HallLamp;
typedef struct S_people_walk_WalkLoan S_people_walk_WalkLoan;
typedef struct S_people_walk__Names S_people_walk__Names;
typedef struct S_people_walk_WalkPart S_people_walk_WalkPart;
typedef struct S_people_walk_WalkBody S_people_walk_WalkBody;
typedef struct S_face_routes_FaceRoute S_face_routes_FaceRoute;
typedef struct S_face_shapes_ShapePoint S_face_shapes_ShapePoint;
typedef struct S_face_shapes_ShapeRow S_face_shapes_ShapeRow;
typedef struct S_face_shapes_ShapeLink S_face_shapes_ShapeLink;
typedef struct S_model_draft_DraftVertex S_model_draft_DraftVertex;
typedef struct S_morph_bounds_BoundPart S_morph_bounds_BoundPart;
typedef struct S_morph_bounds_MorphRow S_morph_bounds_MorphRow;
typedef struct S_pose_Row S_pose_Row;
typedef struct S_pose_Pose S_pose_Pose;
typedef struct S_pose_ClipTrack S_pose_ClipTrack;
typedef struct S_pose_ClipNumbers S_pose_ClipNumbers;
typedef struct S_pose__Moment S_pose__Moment;
typedef struct S_pose__Spot S_pose__Spot;
typedef struct S_sculpt_draw_SculptPart S_sculpt_draw_SculptPart;
typedef struct S_sculpt_draw_SculptCorner S_sculpt_draw_SculptCorner;
typedef struct S_sculpt_draw_SculptHoleCorner S_sculpt_draw_SculptHoleCorner;
typedef struct S_sculpt_draw_SculptSkin S_sculpt_draw_SculptSkin;
typedef struct S_sculpt_draw_SculptIndex S_sculpt_draw_SculptIndex;
typedef struct S_sculpt_draw_SculptHole S_sculpt_draw_SculptHole;
typedef struct S_sculpt_draw_SculptSeen S_sculpt_draw_SculptSeen;
typedef struct S_sculpt_sent_SculptOrder S_sculpt_sent_SculptOrder;
typedef struct S_sculpt_sent_SculptAsk S_sculpt_sent_SculptAsk;
typedef struct S_vectors_Vec S_vectors_Vec;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
typedef struct S_mat4 S_mat4;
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
static inline S_vec3 *B_S_vec3(S_vec3 v) { S_vec3 *p = tn_alloc(sizeof(S_vec3)); *p = v; return p; }
struct S_people_studio_StudioLamp { S_vec3 f0; float f1; S_vec3 f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_people_studio_StudioLamp) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioLamp, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioLamp, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioLamp, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioLamp, f3) == 28, "layout");
_Static_assert(sizeof(struct S_people_studio_StudioLamp) == 32, "layout");
#endif
struct S_people_studio_StudioRig { S_vec3 f0; S_vec3 f1; float f2; S_vec3 f3; S_vec3 f4; S_people_studio_StudioLamp f5; S_people_studio_StudioLamp f6; S_people_studio_StudioLamp f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_people_studio_StudioRig) + 7) / 8 == 19, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioRig, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioRig, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioRig, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioRig, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioRig, f4) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioRig, f5) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioRig, f6) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_StudioRig, f7) == 116, "layout");
_Static_assert(sizeof(struct S_people_studio_StudioRig) == 148, "layout");
#endif
struct S_people_studio_HallLamp { S_vec3 f0; S_vec3 f1; float f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_people_studio_HallLamp) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_HallLamp, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_HallLamp, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_HallLamp, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_HallLamp, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_people_studio_HallLamp, f4) == 32, "layout");
_Static_assert(sizeof(struct S_people_studio_HallLamp) == 36, "layout");
#endif
struct S_people_walk_WalkLoan { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_people_walk_WalkLoan) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkLoan, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkLoan, f1) == 4, "layout");
_Static_assert(sizeof(struct S_people_walk_WalkLoan) == 8, "layout");
#endif
struct S_face_routes_FaceRoute { int32_t f0; int32_t f1; int32_t f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_face_routes_FaceRoute) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_face_routes_FaceRoute, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_face_routes_FaceRoute, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_face_routes_FaceRoute, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_face_routes_FaceRoute, f3) == 12, "layout");
_Static_assert(sizeof(struct S_face_routes_FaceRoute) == 16, "layout");
#endif
struct S_face_shapes_ShapePoint { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_face_shapes_ShapePoint) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapePoint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapePoint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapePoint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapePoint, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapePoint, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapePoint, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapePoint, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapePoint, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapePoint, f8) == 32, "layout");
_Static_assert(sizeof(struct S_face_shapes_ShapePoint) == 36, "layout");
#endif
struct S_face_shapes_ShapeRow { int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; float f12; float f13; float f14; float f15; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_face_shapes_ShapeRow) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f14) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeRow, f15) == 60, "layout");
_Static_assert(sizeof(struct S_face_shapes_ShapeRow) == 64, "layout");
#endif
struct S_face_shapes_ShapeLink { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_face_shapes_ShapeLink) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeLink, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_face_shapes_ShapeLink, f1) == 4, "layout");
_Static_assert(sizeof(struct S_face_shapes_ShapeLink) == 8, "layout");
#endif
struct S_model_draft_DraftVertex { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; int32_t f12; int32_t f13; int32_t f14; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_model_draft_DraftVertex) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_model_draft_DraftVertex, f14) == 56, "layout");
_Static_assert(sizeof(struct S_model_draft_DraftVertex) == 60, "layout");
#endif
struct S_morph_bounds_BoundPart { float f0; float f1; float f2; float f3; float f4; float f5; int32_t f6; int32_t f7; int32_t f8; uint8_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_morph_bounds_BoundPart) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_BoundPart, f9) == 36, "layout");
_Static_assert(sizeof(struct S_morph_bounds_BoundPart) == 40, "layout");
#endif
struct S_morph_bounds_MorphRow { float f0; float f1; float f2; float f3; float f4; float f5; float f6; float f7; float f8; float f9; float f10; float f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_morph_bounds_MorphRow) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_morph_bounds_MorphRow, f11) == 44, "layout");
_Static_assert(sizeof(struct S_morph_bounds_MorphRow) == 48, "layout");
#endif
struct S_pose_Row { S_vec3 f0; S_vec4 f1; S_vec3 f2; S_mat4 f3; S_mat4 f4; S_mat4 f5; S_mat4 f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose_Row) + 7) / 8 == 37, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_Row, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_Row, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_Row, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_Row, f3) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_Row, f4) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_Row, f5) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_Row, f6) == 232, "layout");
_Static_assert(sizeof(struct S_pose_Row) == 296, "layout");
#endif
struct S_pose_ClipTrack { int32_t f0; int32_t f3; int32_t f4; int32_t f5; int32_t f6; uint8_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose_ClipTrack) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipTrack, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipTrack, f3) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipTrack, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipTrack, f5) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipTrack, f6) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipTrack, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipTrack, f2) == 21, "layout");
_Static_assert(sizeof(struct S_pose_ClipTrack) == 24, "layout");
#endif
struct S_pose__Moment { int32_t f0; int32_t f1; int32_t f2; float f3; float f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose__Moment) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Moment, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Moment, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Moment, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Moment, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Moment, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Moment, f5) == 20, "layout");
_Static_assert(sizeof(struct S_pose__Moment) == 24, "layout");
#endif
struct S_pose__Spot { int32_t f0; int32_t f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose__Spot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Spot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Spot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Spot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pose__Spot, f3) == 12, "layout");
_Static_assert(sizeof(struct S_pose__Spot) == 16, "layout");
#endif
struct S_sculpt_draw_SculptPart { int32_t f0; int32_t f1; int32_t f5; int32_t f6; uint8_t f2; uint8_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sculpt_draw_SculptPart) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptPart, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptPart, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptPart, f5) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptPart, f6) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptPart, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptPart, f3) == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptPart, f4) == 18, "layout");
_Static_assert(sizeof(struct S_sculpt_draw_SculptPart) == 20, "layout");
#endif
struct S_sculpt_draw_SculptCorner { float f0; float f1; float f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sculpt_draw_SculptCorner) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptCorner, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptCorner, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptCorner, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptCorner, f3) == 12, "layout");
_Static_assert(sizeof(struct S_sculpt_draw_SculptCorner) == 16, "layout");
#endif
struct S_sculpt_draw_SculptHoleCorner { float f0; float f1; float f2; int32_t f3; float f4; float f5; float f6; float f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sculpt_draw_SculptHoleCorner) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHoleCorner, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHoleCorner, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHoleCorner, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHoleCorner, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHoleCorner, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHoleCorner, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHoleCorner, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHoleCorner, f7) == 28, "layout");
_Static_assert(sizeof(struct S_sculpt_draw_SculptHoleCorner) == 32, "layout");
#endif
struct S_sculpt_draw_SculptSkin { int32_t f0; int32_t f1; int32_t f2; int32_t f3; float f4; float f5; float f6; float f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sculpt_draw_SculptSkin) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSkin, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSkin, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSkin, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSkin, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSkin, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSkin, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSkin, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSkin, f7) == 28, "layout");
_Static_assert(sizeof(struct S_sculpt_draw_SculptSkin) == 32, "layout");
#endif
struct S_sculpt_draw_SculptIndex { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sculpt_draw_SculptIndex) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptIndex, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptIndex, f1) == 4, "layout");
_Static_assert(sizeof(struct S_sculpt_draw_SculptIndex) == 8, "layout");
#endif
struct S_sculpt_draw_SculptHole { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sculpt_draw_SculptHole) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHole, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHole, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHole, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptHole, f3) == 12, "layout");
_Static_assert(sizeof(struct S_sculpt_draw_SculptHole) == 16, "layout");
#endif
struct S_sculpt_draw_SculptSeen { int64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; uint8_t f6; uint8_t f7; uint8_t f8; uint8_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sculpt_draw_SculptSeen) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f7) == 29, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f8) == 30, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_draw_SculptSeen, f9) == 31, "layout");
_Static_assert(sizeof(struct S_sculpt_draw_SculptSeen) == 32, "layout");
#endif
struct S_sculpt_sent_SculptOrder { int64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; float f11; float f12; float f13; float f14; float f15; float f16; float f17; uint8_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sculpt_sent_SculptOrder) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f8) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f9) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f14) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f15) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f16) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f17) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptOrder, f10) == 72, "layout");
_Static_assert(sizeof(struct S_sculpt_sent_SculptOrder) == 80, "layout");
#endif
struct S_sculpt_sent_SculptAsk { int64_t f0; int64_t f1; int64_t f2; int64_t f3; int64_t f4; int64_t f5; int64_t f6; int64_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sculpt_sent_SculptAsk) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptAsk, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptAsk, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptAsk, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptAsk, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptAsk, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptAsk, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptAsk, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_sculpt_sent_SculptAsk, f7) == 56, "layout");
_Static_assert(sizeof(struct S_sculpt_sent_SculptAsk) == 64, "layout");
#endif
struct S_vectors_Vec { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vectors_Vec) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vectors_Vec) == 12, "layout");
#endif
struct S_people_walk__Names { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_people_walk__Names) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk__Names, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk__Names, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk__Names, f2) == 16, "layout");
struct S_people_walk_WalkPart { tn_str * f0; tn_str * f2; tn_str * f4; tn_str * f5; int32_t f1; int32_t f3; int32_t f6; int32_t f7; };
_Static_assert((sizeof(struct S_people_walk_WalkPart) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkPart, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkPart, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkPart, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkPart, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkPart, f1) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkPart, f3) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkPart, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkPart, f7) == 44, "layout");
#else
struct S_people_walk_WalkPart { tn_str * f0; int32_t f1; tn_str * f2; int32_t f3; tn_str * f4; tn_str * f5; int32_t f6; int32_t f7; };
#endif
struct S_people_walk_WalkBody { tn_arr * f0; S_pose_Pose * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_people_walk_WalkBody) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkBody, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkBody, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkBody, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkBody, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_people_walk_WalkBody, f4) == 32, "layout");
#endif
struct S_pose_Pose { tn_arr * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose_Pose) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_Pose, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_Pose, f1) == 8, "layout");
#endif
struct S_pose_ClipNumbers { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pose_ClipNumbers) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipNumbers, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipNumbers, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipNumbers, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_pose_ClipNumbers, f3) == 24, "layout");
#endif
typedef struct { int32_t tag; S_people_studio_StudioRig f0; } V_279d10b6;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_279d10b6) + 7) / 8 == 19, "layout");
_Static_assert(__builtin_offsetof(V_279d10b6, f0) == 4, "layout");
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
extern float x_cosf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cosf") __attribute__((const));
#define x_fmodf fmodf
extern float x_nextafterf(float, float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "nextafterf");
static tn_arr * f_people_walk_roots(tn_arr * v0);
static inline uint8_t f_people_walkers(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static void f_people_captured(tn_arr * v0, tn_arr * v1, int32_t v2, void * v3);
static tn_arr * f_people_walk_partial(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f_people_holds_head(tn_str * v0);
static inline uint8_t f_people_walk_parts(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, void * v4);
static inline uint8_t f_people_walk_twins(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6);
static tn_arr * f_people_walk_beside(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, float v11, tn_arr * v12, tn_arr * v13);
static tn_arr * f_people_walk_arms(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, float v5, float v6, int32_t v7);
static tn_arr * f_people_studio_ids(void);
static tn_arr * f_people_studio_labels(void);
static inline uint8_t f_people_studio_rig(tn_str * v0, tn_arr * v1);
static inline uint8_t f_people_studio_set_up(tn_str * v0, float v1, float v2, S_vec3 v3, float v4, tn_arr * v5);
static inline uint8_t f_people_studio_in_hall(tn_str * v0, float v1, float v2, S_vec3 v3, float v4, float v5, float v6, tn_arr * v7);
static void f_people_studio_wall(S_vec3 v0, float v1, tn_arr * v2, tn_arr * v3);
static inline int32_t f_people_card_picture(tn_arr * v0);
static inline int32_t f_sculpt_triangles(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f_sculpt_corners(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, uint8_t v7, tn_arr * v8, tn_arr * v9);
static inline int32_t f_sculpt_hiding(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_mat4 v3, tn_arr * v4);
static inline uint8_t f_sculpt_skin(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5);
static inline uint8_t f_sculpt_joints(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_sculpt_numbered(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4, tn_arr * v5);
static inline uint8_t f_sculpt_holes(tn_arr * v0, S_sculpt_draw_SculptPart v1, tn_arr * v2);
static inline uint8_t f_sculpt_usable(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5);
static inline uint8_t f_sculpt_sure(tn_arr * v0);
static void f_sculpt_rows(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_sculpt_seen(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5);
static inline uint8_t f_sculpt_was_sent(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5);
static tn_str * f_sculpt_sent_text(uint8_t v0);
static inline int32_t f_sculpt_stream(tn_arr * v0, int32_t v1);
static inline int32_t f_sculpt_blocker(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4);
static inline uint8_t f_sculpt_same_holes(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1);
static inline uint8_t f_sculpt_pickable(tn_arr * v0, tn_arr * v1, int32_t v2);
static tn_str * f_sculpt_pickable_text(uint8_t v0);
static inline int32_t f_sculpt_colour(int32_t v0);
static inline int32_t f_sculpt_triangle(int32_t v0);
static inline int32_t f_sculpt_covers(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline float f_sculpt_depths(float v0, float v1, float v2);
static inline uint8_t f_sculpt_ask_valid(S_sculpt_sent_SculptAsk v0);
static inline int32_t f_sculpt_answer(S_sculpt_sent_SculptAsk v0, S_sculpt_sent_SculptAsk v1, int64_t v2, uint64_t v3, int64_t v4, int64_t v5, int32_t v6, float v7, uint8_t v8);
static inline uint8_t f_sculpt_sources(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f_morph_pack(tn_arr * v0, tn_arr * v1);
static void f_morph_unpack(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_morph_pack_model(tn_arr * v0, tn_arr * v1);
static void f_morph_points(tn_arr * v0, tn_arr * v1);
static void f_morph_moved(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_morph_slots(tn_arr * v0);
static inline uint8_t f_morph_envelope(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5);
static inline float f_morph_reach(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4);
static inline uint8_t f_morph_skinned(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static inline int64_t f_morph_bytes(tn_arr * v0, tn_arr * v1, int64_t v2);
static void f_morph_mark(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_morph_weights(tn_arr * v0);
static inline uint8_t f_face_routes_fault(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f_face_route_usable(int32_t v0, float v1);
static inline uint8_t f_face_bend(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, uint8_t v4);
static inline uint8_t f_face_weigh(tn_arr * v0, tn_arr * v1, float v2, tn_arr * v3);
static inline float f_bust_time(int32_t v0);
static void f_bust_look_around(S_vec4 v0, uint64_t v1, tn_arr * v2);
static void f_bust_breathe(S_vec3 v0, uint8_t v1, float v2, tn_arr * v3);
static inline float f_sinf_math(float v0);
static inline float f_cosf_math(float v0);
static inline float f_cosf_people_studio(float v0);
static inline float f_sinf_people_studio(float v0);
static tn_arr * f_ids(void);
static tn_arr * f_labels(void);
static tn_enum * f_rig_people_studio(tn_str * v0);
static inline S_vec3 f_turned_people_studio(S_vec3 v0, float v1);
static inline float f_angle(float v0);
static inline S_people_studio_StudioRig f_set_up(S_people_studio_StudioRig v0, float v1, float v2, S_vec3 v3, float v4);
static void f_numbers_people_studio(S_people_studio_StudioRig v0, tn_arr * v1);
static inline float f__matched_people_studio(S_vec3 v0, S_vec3 v1, float v2, float v3);
static void f_in_hall(S_people_studio_StudioRig v0, float v1, float v2, S_vec3 v3, float v4, float v5, float v6, tn_arr * v7);
static void f_wall_people_studio(S_vec3 v0, float v1, tn_arr * v2, tn_arr * v3);
static inline int32_t f_card_picture(tn_arr * v0);
static inline float f_fmodf_people_walk(float v0, float v1);
static tn_arr * f__walker_names(void);
static tn_arr * f__captured_names(void);
static tn_arr * f__following_names(void);
static inline uint8_t f__is_root_people_walk(tn_str * v0);
static inline uint8_t f__belongs(tn_arr * v0, int32_t v1, int32_t v2);
static tn_arr * f__members_people_walk(tn_arr * v0, int32_t v1);
static tn_arr * f_roots(tn_arr * v0);
static inline uint8_t f_walkers(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static void f_captured(tn_arr * v0, tn_arr * v1, int32_t v2, void * v3);
static tn_arr * f_partial(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f_holds_head(tn_str * v0);
static S_people_walk__Names * f__of_people_walk(tn_arr * v0, tn_arr * v1, int32_t v2);
static inline int32_t f__find_people_walk(S_people_walk__Names * v0, tn_arr * v1);
static S_people_walk_WalkPart * f__part_people_walk(tn_str * v0, int32_t v1, tn_str * v2, int32_t v3);
static tn_arr * f__limbs_people_walk(void);
static tn_arr * f__limb_sources(void);
static tn_arr * f__limb_aims(void);
static inline uint8_t f_parts_people_walk(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, void * v4);
static inline uint8_t f__same_rest(S_pose_Row v0, S_pose_Row v1);
static inline uint8_t f_twins(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6);
static inline S_mat4 f__placed_people_walk(S_people_walk_WalkBody * v0, tn_arr * v1, tn_arr * v2, int32_t v3);
static tn_arr * f_beside_people_walk(S_people_walk_WalkBody * v0, int32_t v1, int32_t v2, tn_arr * v3, S_pose_ClipNumbers * v4, float v5, tn_arr * v6, tn_arr * v7);
static tn_arr * f_arms(tn_arr * v0, tn_arr * v1, S_pose_ClipNumbers * v2, float v3, float v4, int32_t v5);
static inline uint8_t f__part_face_routes(float v0);
static inline uint8_t f_weights(tn_arr * v0);
static inline uint8_t f__gain_face_routes(float v0);
static inline uint8_t f_fault_face_routes(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f_usable_face_routes(int32_t v0, float v1);
static inline uint8_t f_bend(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, uint8_t v4);
static inline uint8_t f_weigh(tn_arr * v0, tn_arr * v1, float v2, tn_arr * v3);
static inline float f_key_time(int32_t v0);
static void f_look_around(S_vec4 v0, uint64_t v1, tn_arr * v2);
static void f_breathe(S_vec3 v0, uint8_t v1, float v2, tn_arr * v3);
static inline S_vec3 f_unit_model_draft(S_vec3 v0);
static inline S_vec4 f_no_turn(void);
static inline S_vec4 f_unit_turn_model_draft(S_vec4 v0);
static inline S_mat4 f_same_model_draft(void);
static inline S_mat4 f_inverse_model_draft(S_mat4 v0);
static inline float f_nextafterf(float v0, float v1);
static inline float f__below_morph_bounds(double v0);
static inline float f__above_morph_bounds(double v0);
static inline uint8_t f__fits_morph_bounds(float v0);
static inline uint8_t f_sure_morph_bounds(S_face_shapes_ShapePoint v0);
static inline S_morph_bounds_MorphRow f_packed_morph_bounds(S_face_shapes_ShapePoint v0);
static inline uint8_t f_pack_morph_bounds(tn_arr * v0, tn_arr * v1);
static void f_unpack_morph_bounds(tn_arr * v0, tn_arr * v1);
static inline S_face_shapes_ShapePoint f__point_morph_bounds(S_model_draft_DraftVertex v0);
static inline uint8_t f_pack_model(tn_arr * v0, tn_arr * v1);
static void f_points_of_morph_bounds(tn_arr * v0, tn_arr * v1);
static void f_moved_morph_bounds(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_slots(tn_arr * v0);
static inline uint8_t f_envelope(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5);
static inline uint8_t f__box_morph_bounds(float v0, float v1, float v2, float v3, float v4, float v5);
static inline float f_reach_morph_bounds(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4);
static inline uint8_t f__affine(S_mat4 v0);
static inline uint8_t f_skinned(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static inline int64_t f_bytes_morph_bounds(tn_arr * v0, tn_arr * v1, int64_t v2);
static void f_mark_morph_bounds(tn_arr * v0, tn_arr * v1);
static inline S_vec4 f_between_pose(S_vec4 v0, S_vec4 v1, float v2);
static inline S_vec3 f_direction_pose(S_vec3 v0);
static inline S_vec4 f_around_pose(S_vec3 v0, float v1);
static inline int32_t f__key_pose(tn_arr * v0, S_pose_ClipTrack v1, float v2);
static inline S_pose__Moment f__moment(tn_arr * v0, S_pose_ClipTrack v1, float v2);
static inline S_pose__Moment f__again_pose(S_pose__Moment v0, tn_arr * v1, S_pose_ClipTrack v2, float v3);
static inline S_pose__Moment f__never(void);
static inline S_pose__Spot f__spot_pose(S_pose__Moment v0, S_pose_ClipTrack v1);
static inline S_vec4 f__parts_pose(S_pose__Spot v0);
static inline float f__number_pose(tn_arr * v0, S_pose_ClipTrack v1, S_pose__Spot v2, int32_t v3);
static inline S_vec3 f__three_pose(S_pose_ClipNumbers * v0, S_pose_ClipTrack v1, S_pose__Moment v2);
static inline S_vec4 f__turn_pose(S_pose_ClipNumbers * v0, S_pose_ClipTrack v1, S_pose__Moment v2);
static inline uint8_t f__known_pose(S_pose_ClipTrack v0, int32_t v1);
static void f__bend_pose(tn_arr * v0, S_pose_ClipNumbers * v1, S_pose_ClipTrack v2, S_pose__Moment v3, float v4);
static void f_sample_pose(S_pose_Pose * v0, tn_arr * v1, S_pose_ClipNumbers * v2, float v3, float v4, tn_arr * v5);
static void f_rest_pose(tn_arr * v0, tn_arr * v1);
static inline S_mat4 f_local_pose(S_vec3 v0, S_vec4 v1, S_vec3 v2);
static void f__place_node(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3);
static void f_place_pose(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline S_vec4 f_turn_of_pose(S_mat4 v0);
static inline S_vec4 f_turn_of_axes(S_vec3 v0, S_vec3 v1, S_vec3 v2);
static inline uint8_t f_sure_sculpt_draw(float v0);
static inline uint8_t f__sure_vec(S_vectors_Vec v0);
static inline uint8_t f_sure_all(tn_arr * v0);
static inline float f__alpha_sculpt_draw(S_model_draft_DraftVertex v0, S_sculpt_draw_SculptPart v1);
static inline uint8_t f__same_side(tn_arr * v0, int32_t v1, int32_t v2);
static inline int32_t f_triangles_sculpt_draw(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f_corners_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, uint8_t v7, tn_arr * v8, tn_arr * v9);
static inline S_vectors_Vec f__put_sculpt_draw(S_mat4 v0, float v1, float v2, float v3);
static inline int32_t f_hiding(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_mat4 v3, tn_arr * v4);
static inline uint8_t f__palette_same(tn_arr * v0, S_sculpt_draw_SculptPart v1, S_sculpt_draw_SculptPart v2);
static inline uint8_t f_skin_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5);
static inline uint8_t f_joints_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_numbered(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4, tn_arr * v5);
static inline uint8_t f_holes(tn_arr * v0, S_sculpt_draw_SculptPart v1, tn_arr * v2);
static inline uint8_t f_usable_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5);
static void f_rows_sculpt_draw(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_seen_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5);
static tn_str * f_sent_text(uint8_t v0);
static inline uint8_t f__same_place_sculpt_sent(S_mat4 v0, S_mat4 v1);
static inline uint8_t f__same_holes(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1);
static inline uint8_t f__same_sculpt_sent(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1);
static inline uint8_t f__of_sculpt_sent(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1);
static inline uint8_t f_sent(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5);
static inline int32_t f_stream_sculpt_sent(tn_arr * v0, int32_t v1);
static inline int32_t f_blocker_sculpt_sent(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4);
static inline uint8_t f_same_holes(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1);
static inline uint8_t f_pickable(tn_arr * v0, tn_arr * v1, int32_t v2);
static tn_str * f_pickable_text(uint8_t v0);
static inline int32_t f_colour_sculpt_sent(int32_t v0);
static inline int32_t f_triangle_sculpt_sent(int32_t v0);
static inline int32_t f__apart_sculpt_sent(int32_t v0, int32_t v1, int32_t v2);
static inline int32_t f_covers_sculpt_sent(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4);
static inline float f_depths_sculpt_sent(float v0, float v1, float v2);
static inline uint8_t f____sculpt_sent(S_sculpt_sent_SculptAsk v0, S_sculpt_sent_SculptAsk v1);
static inline uint8_t f_valid_sculpt_sent(S_sculpt_sent_SculptAsk v0);
static inline int32_t f_answer_sculpt_sent(S_sculpt_sent_SculptAsk v0, S_sculpt_sent_SculptAsk v1, int64_t v2, uint64_t v3, int64_t v4, int64_t v5, int32_t v6, float v7, uint8_t v8);
static inline uint8_t f_sources_sculpt_sent(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static inline float f_hash_face_idle(uint64_t v0, int64_t v1);
static inline uint8_t f__digit_people_motion(int32_t v0);
static tn_str * f_own_name(tn_str * v0);
static tn_str * f_known_as(tn_str * v0);
static inline S_mat4 f_rotation(S_vec4 v0);
static inline S_vec4 f_quat_mul(S_vec4 v0, S_vec4 v1);
static inline S_vec4 f_shader_sub_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec4 f_shader_new_vec4_vec3_float(S_vec3 v0, float v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_mat4 f_shader_new_mat4_vec4_vec4_vec4_vec4(S_vec4 v0, S_vec4 v1, S_vec4 v2, S_vec4 v3);
static inline S_mat4 f_shader_new_mat4_float(float v0);
static inline S_vec4 f_shader_neg_vec4(S_vec4 v0);
static inline S_vec4 f_shader_mul_vec4_float(S_vec4 v0, float v1);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline S_vec4 f_shader_mul_mat4_vec4(S_mat4 v0, S_vec4 v1);
static inline S_mat4 f_shader_mul_mat4_mat4(S_mat4 v0, S_mat4 v1);
static inline float f_shader_fn_sin_float(float v0);
static inline float f_shader_fn_dot_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline float f_shader_fn_cos_float(float v0);
static inline float f_shader_fn_clamp_float_float_float(float v0, float v1, float v2);
static inline S_vec4 f_shader_div_vec4_float(S_vec4 v0, float v1);
static inline float f_shader_at_vec4(S_vec4 v0, int32_t v1);
static inline S_vec4 f_shader_at_mat4(S_mat4 v0, int32_t v1);
static inline S_vec4 f_shader_add_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline uint8_t f____sculpt_sent_n(S_sculpt_sent_SculptAsk v0, S_sculpt_sent_SculptAsk v1);
static void f_people_walk_parts_lambda(void * v0, S_people_walk_WalkPart * v1);
static inline S_people_studio_StudioLamp f_set_up_lambda(void * v0, S_people_studio_StudioLamp v1);
struct c_mesh_reduce_122 { int64_t a_278; int32_t *o_278; tn_arr * v0; int32_t v1; };
static void w_mesh_reduce_121(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_122 *c = c_;
int64_t a_278 = c->a_278; int32_t *o_278 = c->o_278;
tn_arr * v0 = c->v0;
int32_t v1 = c->v1;
int32_t v2;
int64_t k_278 = base + *acc;
for (int64_t i_278 = lo; i_278 < hi; i_278++) {
v2 = a_278 + i_278;
uint8_t t_279 = f__belongs(v0, v2, v1);
o_278[k_278] = v2; k_278 += t_279;
}
*acc = k_278 - base;
}
struct c_mesh_reduce_123 { int64_t a_280; int32_t *o_280; tn_arr * v0; };
static void w_mesh_reduce_122(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_123 *c = c_;
int64_t a_280 = c->a_280; int32_t *o_280 = c->o_280;
tn_arr * v0 = c->v0;
int32_t v1;
char *m_280 = tn_mark();
int64_t k_280 = base + *acc;
for (int64_t i_280 = lo; i_280 < hi; i_280++) {
tn_release(m_280);
v1 = a_280 + i_280;
int64_t t_281 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_281 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879080, t_281, v0->len);
tn_str * t_282 = ((tn_str * *)v0->p)[t_281];
tn_str * t_283 = f_known_as(t_282);
uint8_t t_284 = f__is_root_people_walk(t_283);
o_280[k_280] = v1; k_280 += t_284;
}
tn_release(m_280);
*acc = k_280 - base;
}
struct c_mesh_reduce_124 { int32_t * p_285; tn_str * *o_285; tn_arr * v0; };
static void w_mesh_reduce_123(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_124 *c = c_;
int32_t * p_285 = c->p_285; tn_str * *o_285 = c->o_285;
tn_arr * v0 = c->v0;
int32_t v5;
for (int64_t i_285 = lo; i_285 < hi; i_285++) {
v5 = p_285[i_285];
int64_t t_286 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_286 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879102, t_286, v0->len);
tn_str * t_287 = ((tn_str * *)v0->p)[t_286];
tn_str * t_288 = f_known_as(t_287);
o_285[i_285] = t_288;
}
}
struct c_mesh_reduce_125 { int32_t * p_289; tn_str * *o_289; tn_arr * v0; };
static void w_mesh_reduce_124(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_125 *c = c_;
int32_t * p_289 = c->p_289; tn_str * *o_289 = c->o_289;
tn_arr * v0 = c->v0;
int32_t v6;
for (int64_t i_289 = lo; i_289 < hi; i_289++) {
v6 = p_289[i_289];
int64_t t_290 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_290 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879123, t_290, v0->len);
tn_str * t_291 = ((tn_str * *)v0->p)[t_290];
tn_str * t_292 = f_known_as(t_291);
o_289[i_289] = t_292;
}
}
struct c_mesh_reduce_126 { int32_t * p_293; tn_str * *o_293; tn_arr * v0; };
static void w_mesh_reduce_125(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_126 *c = c_;
int32_t * p_293 = c->p_293; tn_str * *o_293 = c->o_293;
tn_arr * v0 = c->v0;
int32_t v4;
for (int64_t i_293 = lo; i_293 < hi; i_293++) {
v4 = p_293[i_293];
int64_t t_294 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_294 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879157, t_294, v0->len);
tn_str * t_295 = ((tn_str * *)v0->p)[t_294];
tn_str * t_296 = f_own_name(t_295);
o_293[i_293] = t_296;
}
}
struct c_mesh_reduce_127 { int32_t * p_297; tn_str * *o_297; tn_arr * v0; };
static void w_mesh_reduce_126(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_127 *c = c_;
int32_t * p_297 = c->p_297; tn_str * *o_297 = c->o_297;
tn_arr * v0 = c->v0;
int32_t v5;
for (int64_t i_297 = lo; i_297 < hi; i_297++) {
v5 = p_297[i_297];
int64_t t_298 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_298 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879157, t_298, v0->len);
tn_str * t_299 = ((tn_str * *)v0->p)[t_298];
tn_str * t_300 = f_known_as(t_299);
o_297[i_297] = t_300;
}
}
struct c_mesh_reduce_128 { int32_t * p_301; int32_t *o_301; tn_arr * v13; };
static void w_mesh_reduce_127(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_128 *c = c_;
int32_t * p_301 = c->p_301; int32_t *o_301 = c->o_301;
tn_arr * v13 = c->v13;
int32_t v18;
for (int64_t i_301 = lo; i_301 < hi; i_301++) {
v18 = p_301[i_301];
int64_t t_302 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_302 >= (uint64_t)v13->len, 0)) tn_panic(1, 116433879335, t_302, v13->len);
int32_t t_303 = ((int32_t *)v13->p)[t_302];
o_301[i_301] = t_303;
}
}
struct c_mesh_reduce_129 { S_pose_Row * p_304; S_pose_Row *o_304; };
static void w_mesh_reduce_128(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_129 *c = c_;
S_pose_Row * p_304 = c->p_304; S_pose_Row *o_304 = c->o_304;
S_pose_Row v24;
for (int64_t i_304 = lo; i_304 < hi; i_304++) {
v24 = p_304[i_304];
o_304[i_304] = v24;
}
}
struct c_mesh_reduce_130 { S_mat4 * p_305; S_mat4 *o_305; };
static void w_mesh_reduce_129(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_130 *c = c_;
S_mat4 * p_305 = c->p_305; S_mat4 *o_305 = c->o_305;
S_mat4 v26;
for (int64_t i_305 = lo; i_305 < hi; i_305++) {
v26 = p_305[i_305];
o_305[i_305] = v26;
}
}
struct c_mesh_reduce_131 { S_mat4 * p_306; S_mat4 *o_306; };
static void w_mesh_reduce_130(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_131 *c = c_;
S_mat4 * p_306 = c->p_306; S_mat4 *o_306 = c->o_306;
S_mat4 v28;
for (int64_t i_306 = lo; i_306 < hi; i_306++) {
v28 = p_306[i_306];
o_306[i_306] = v28;
}
}
struct c_mesh_reduce_132 { S_pose_Row * p_307; S_pose_Row *o_307; };
static void w_mesh_reduce_131(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_132 *c = c_;
S_pose_Row * p_307 = c->p_307; S_pose_Row *o_307 = c->o_307;
S_pose_Row v7;
for (int64_t i_307 = lo; i_307 < hi; i_307++) {
v7 = p_307[i_307];
o_307[i_307] = v7;
}
}
struct c_mesh_reduce_133 { float * p_308; tn_u8 *o_308; };
static void w_mesh_reduce_132(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_133 *c = c_;
float * p_308 = c->p_308; tn_u8 *o_308 = c->o_308;
float v1;
for (int64_t i_308 = lo; i_308 < hi; i_308++) {
v1 = p_308[i_308];
uint8_t t_309 = f__part_face_routes(v1);
if (!t_309) { *acc = 1; return; }
}
}
struct c_mesh_reduce_136 { tn_u8 * p_7; tn_u8 *o_7; };
static void w_mesh_reduce_134(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_136 *c = c_;
tn_u8 * p_7 = c->p_7; tn_u8 *o_7 = c->o_7;
uint8_t v10;
for (int64_t i_7 = lo; i_7 < hi; i_7++) {
v10 = p_7[i_7];
if (!v10) { *acc = 1; return; }
}
}
struct c_mesh_reduce_704 { tn_str * * p_9; tn_u8 *o_9; tn_str * v1; };
static void w_mesh_reduce_646(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_704 *c = c_;
tn_str * * p_9 = c->p_9; tn_u8 *o_9 = c->o_9;
tn_str * v1 = c->v1;
tn_str * v2;
for (int64_t i_9 = lo; i_9 < hi; i_9++) {
v2 = p_9[i_9];
if (((uint8_t)tn_streq(v2, v1))) { *acc = 1; return; }
}
}
static tn_arr * f_people_walk_roots(tn_arr * v0) {
tn_arr * t_1 = f_roots(v0);
return t_1;
}
static inline uint8_t f_people_walkers(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
uint8_t t_1 = f_walkers(v0, v1, v2, v3);
return t_1;
}
static void f_people_captured(tn_arr * v0, tn_arr * v1, int32_t v2, void * v3) {
f_captured(v0, v1, v2, v3);
}
static tn_arr * f_people_walk_partial(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
tn_arr * t_1 = f_partial(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_people_holds_head(tn_str * v0) {
uint8_t t_1 = f_holds_head(v0);
return t_1;
}
static inline uint8_t f_people_walk_parts(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, void * v4) {
S_people_walk_WalkPart * v5;
#if __SIZEOF_POINTER__ == 8
void * t_1 = tn_alloc(16);
#else
void * t_1 = tn_alloc(12);
#endif
*(void **)t_1 = (void *)f_people_walk_parts_lambda;
*(void * *)((char *)t_1 + 8) = v4;
uint8_t t_2 = f_parts_people_walk(v0, v1, v2, v3, t_1);
return t_2;
}
static inline uint8_t f_people_walk_twins(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6) {
uint8_t t_1 = f_twins(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static tn_arr * f_people_walk_beside(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10, float v11, tn_arr * v12, tn_arr * v13) {
S_people_walk_WalkBody * v14;
S_pose_ClipNumbers * v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new(0, 4, 118866575399);
S_pose_Pose * t_2 = tn_alloc(sizeof(S_pose_Pose));
t_2->f0 = v1;
t_2->f1 = t_1;
S_people_walk_WalkBody * t_3 = tn_alloc(sizeof(S_people_walk_WalkBody));
t_3->f0 = v0;
t_3->f1 = t_2;
t_3->f2 = v2;
t_3->f3 = v3;
t_3->f4 = v4;
v14 = t_3;
S_pose_ClipNumbers * t_4 = tn_alloc(sizeof(S_pose_ClipNumbers));
t_4->f0 = v8;
t_4->f1 = v8;
t_4->f2 = v9;
t_4->f3 = v10;
v15 = t_4;
tn_ks = ks; tn_ksd = 0;
tn_arr * t_5 = f_beside_people_walk(v14, v5, v6, v7, v15, v11, v12, v13);
return t_5;
}
static tn_arr * f_people_walk_arms(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, float v5, float v6, int32_t v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_pose_ClipNumbers * t_1 = tn_alloc(sizeof(S_pose_ClipNumbers));
t_1->f0 = v2;
t_1->f1 = v2;
t_1->f2 = v3;
t_1->f3 = v4;
tn_ks = ks; tn_ksd = 0;
tn_arr * t_2 = f_arms(v0, v1, t_1, v5, v6, v7);
return t_2;
}
static tn_arr * f_people_studio_ids(void) {
tn_arr * t_1 = f_ids();
return t_1;
}
static tn_arr * f_people_studio_labels(void) {
tn_arr * t_1 = f_labels();
return t_1;
}
static inline uint8_t f_people_studio_rig(tn_str * v0, tn_arr * v1) {
S_people_studio_StudioRig v2;
char *mark = tn_mark();
tn_enum * t_1 = f_rig_people_studio(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
v2 = ((V_279d10b6 *)t_2)->f0;
f_numbers_people_studio(v2, v1);
uint8_t t_3 = 1;
tn_release(mark); return t_3;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
uint8_t t_4 = 0;
tn_release(mark); return t_4;
}
static inline uint8_t f_people_studio_set_up(tn_str * v0, float v1, float v2, S_vec3 v3, float v4, tn_arr * v5) {
S_people_studio_StudioRig v6;
tn_enum * t_1 = f_rig_people_studio(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
v6 = ((V_279d10b6 *)t_2)->f0;
S_people_studio_StudioRig t_3 = f_set_up(v6, v1, v2, v3, v4);
f_numbers_people_studio(t_3, v5);
return 1;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
return 0;
}
static inline uint8_t f_people_studio_in_hall(tn_str * v0, float v1, float v2, S_vec3 v3, float v4, float v5, float v6, tn_arr * v7) {
S_people_studio_StudioRig v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_enum * t_1 = f_rig_people_studio(v0);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
v8 = ((V_279d10b6 *)t_2)->f0;
tn_ks = ks; tn_ksd = 0;
f_in_hall(v8, v1, v2, v3, v4, v5, v6, v7);
return 1;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
return 0;
}
static void f_people_studio_wall(S_vec3 v0, float v1, tn_arr * v2, tn_arr * v3) {
f_wall_people_studio(v0, v1, v2, v3);
}
static inline int32_t f_people_card_picture(tn_arr * v0) {
int32_t t_1 = f_card_picture(v0);
return t_1;
}
static inline int32_t f_sculpt_triangles(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t t_1 = f_triangles_sculpt_draw(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_sculpt_corners(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, uint8_t v7, tn_arr * v8, tn_arr * v9) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_corners_sculpt_draw(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9);
return t_1;
}
static inline int32_t f_sculpt_hiding(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_mat4 v3, tn_arr * v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_hiding(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_sculpt_skin(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_skin_sculpt_draw(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline uint8_t f_sculpt_joints(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
uint8_t t_1 = f_joints_sculpt_draw(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_sculpt_numbered(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4, tn_arr * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_numbered(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline uint8_t f_sculpt_holes(tn_arr * v0, S_sculpt_draw_SculptPart v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_holes(v0, v1, v2);
return t_1;
}
static inline uint8_t f_sculpt_usable(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5) {
uint8_t t_1 = f_usable_sculpt_draw(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline uint8_t f_sculpt_sure(tn_arr * v0) {
uint8_t t_1 = f_sure_all(v0);
return t_1;
}
static void f_sculpt_rows(tn_arr * v0, tn_arr * v1) {
f_rows_sculpt_draw(v0, v1);
}
static inline uint8_t f_sculpt_seen(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5) {
uint8_t t_1 = f_seen_sculpt_draw(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline uint8_t f_sculpt_was_sent(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5) {
uint8_t t_1 = f_sent(v0, v1, v2, v3, v4, v5);
return t_1;
}
static tn_str * f_sculpt_sent_text(uint8_t v0) {
tn_str * t_1 = f_sent_text(v0);
return t_1;
}
static inline int32_t f_sculpt_stream(tn_arr * v0, int32_t v1) {
int32_t t_1 = f_stream_sculpt_sent(v0, v1);
return t_1;
}
static inline int32_t f_sculpt_blocker(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4) {
int32_t t_1 = f_blocker_sculpt_sent(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_sculpt_same_holes(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1) {
uint8_t t_1 = f_same_holes(v0, v1);
return t_1;
}
static inline uint8_t f_sculpt_pickable(tn_arr * v0, tn_arr * v1, int32_t v2) {
uint8_t t_1 = f_pickable(v0, v1, v2);
return t_1;
}
static tn_str * f_sculpt_pickable_text(uint8_t v0) {
tn_str * t_1 = f_pickable_text(v0);
return t_1;
}
static inline int32_t f_sculpt_colour(int32_t v0) {
int32_t t_1 = f_colour_sculpt_sent(v0);
return t_1;
}
static inline int32_t f_sculpt_triangle(int32_t v0) {
int32_t t_1 = f_triangle_sculpt_sent(v0);
return t_1;
}
static inline int32_t f_sculpt_covers(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
int32_t t_1 = f_covers_sculpt_sent(v0, v1, v2, v3, v4);
return t_1;
}
static inline float f_sculpt_depths(float v0, float v1, float v2) {
float t_1 = f_depths_sculpt_sent(v0, v1, v2);
return t_1;
}
static inline uint8_t f_sculpt_ask_valid(S_sculpt_sent_SculptAsk v0) {
uint8_t t_1 = f_valid_sculpt_sent(v0);
return t_1;
}
static inline int32_t f_sculpt_answer(S_sculpt_sent_SculptAsk v0, S_sculpt_sent_SculptAsk v1, int64_t v2, uint64_t v3, int64_t v4, int64_t v5, int32_t v6, float v7, uint8_t v8) {
int32_t t_1 = f_answer_sculpt_sent(v0, v1, v2, v3, v4, v5, v6, v7, v8);
return t_1;
}
static inline uint8_t f_sculpt_sources(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
uint8_t t_1 = f_sources_sculpt_sent(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_morph_pack(tn_arr * v0, tn_arr * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_pack_morph_bounds(v0, v1);
return t_1;
}
static void f_morph_unpack(tn_arr * v0, tn_arr * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_unpack_morph_bounds(v0, v1);
}
static inline uint8_t f_morph_pack_model(tn_arr * v0, tn_arr * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_pack_model(v0, v1);
return t_1;
}
static void f_morph_points(tn_arr * v0, tn_arr * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_points_of_morph_bounds(v0, v1);
}
static void f_morph_moved(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_moved_morph_bounds(v0, v1, v2);
}
static inline int32_t f_morph_slots(tn_arr * v0) {
int32_t t_1 = f_slots(v0);
return t_1;
}
static inline uint8_t f_morph_envelope(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5) {
uint8_t t_1 = f_envelope(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline float f_morph_reach(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4) {
float t_1 = f_reach_morph_bounds(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_morph_skinned(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
uint8_t t_1 = f_skinned(v0, v1, v2, v3, v4);
return t_1;
}
static inline int64_t f_morph_bytes(tn_arr * v0, tn_arr * v1, int64_t v2) {
int64_t t_1 = f_bytes_morph_bounds(v0, v1, v2);
return t_1;
}
static void f_morph_mark(tn_arr * v0, tn_arr * v1) {
f_mark_morph_bounds(v0, v1);
}
static inline uint8_t f_morph_weights(tn_arr * v0) {
uint8_t t_1 = f_weights(v0);
return t_1;
}
static inline uint8_t f_face_routes_fault(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
uint8_t t_1 = f_fault_face_routes(v0, v1, v2);
return t_1;
}
static inline uint8_t f_face_route_usable(int32_t v0, float v1) {
uint8_t t_1 = f_usable_face_routes(v0, v1);
return t_1;
}
static inline uint8_t f_face_bend(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, uint8_t v4) {
uint8_t t_1 = f_bend(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_face_weigh(tn_arr * v0, tn_arr * v1, float v2, tn_arr * v3) {
uint8_t t_1 = f_weigh(v0, v1, v2, v3);
return t_1;
}
static inline float f_bust_time(int32_t v0) {
float t_1 = f_key_time(v0);
return t_1;
}
static void f_bust_look_around(S_vec4 v0, uint64_t v1, tn_arr * v2) {
f_look_around(v0, v1, v2);
}
static void f_bust_breathe(S_vec3 v0, uint8_t v1, float v2, tn_arr * v3) {
f_breathe(v0, v1, v2, v3);
}
static inline float f_sinf_math(float v0) { return x_sinf(v0); }
static inline float f_cosf_math(float v0) { return x_cosf(v0); }
static inline float f_cosf_people_studio(float v0) { return x_cosf(v0); }
static inline float f_sinf_people_studio(float v0) { return x_sinf(v0); }
static tn_arr * f_ids(void) {
static const struct { int32_t len; char d[8]; } s_1 = { 7, { 110,101,117,116,114,97,108,0 } };
static const struct { int32_t len; char d[9]; } s_2 = { 8, { 112,111,114,116,114,97,105,116,0 } };
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 119,97,114,109,0 } };
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 99,111,111,108,0 } };
static const struct { int32_t len; char d[9]; } s_5 = { 8, { 100,114,97,109,97,116,105,99,0 } };
static const struct { int32_t len; char d[4]; } s_6 = { 3, { 114,105,109,0 } };
static const struct { int32_t len; char d[4]; } s_7 = { 3, { 103,101,108,0 } };
static const struct { int32_t len; char d[8]; } s_8 = { 7, { 99,97,116,97,108,111,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(8, 8, 87795171350);
#else
tn_arr * t_9 = tn_arr_new(8, 4, 87795171350);
#endif
((tn_str * *)t_9->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_9->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_9->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_9->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_9->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_9->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_9->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_9->p)[7] = ((tn_str *)&s_8);
return t_9;
}
static tn_arr * f_labels(void) {
static const struct { int32_t len; char d[42]; } s_1 = { 41, { 48,49,32,-62,-73,32,-48,-99,-48,-75,-48,-71,-47,-126,-47,-128,-48,-80,-48,-69,-47,-116,-48,-67,-48,-80,-47,-113,32,-47,-127,-47,-126,-47,-125,-48,-76,-48,-72,-47,-113,0 } };
static const struct { int32_t len; char d[34]; } s_2 = { 33, { 48,50,32,-62,-73,32,-48,-100,-47,-113,-48,-77,-48,-70,-48,-72,-48,-71,32,-48,-65,-48,-66,-47,-128,-47,-126,-47,-128,-48,-75,-47,-126,0 } };
static const struct { int32_t len; char d[30]; } s_3 = { 29, { 48,51,32,-62,-73,32,-48,-94,-47,-111,-48,-65,-48,-69,-47,-117,-48,-71,32,-48,-78,-48,-75,-47,-121,-48,-75,-47,-128,0 } };
static const struct { int32_t len; char d[38]; } s_4 = { 37, { 48,52,32,-62,-73,32,-48,-91,-48,-66,-48,-69,-48,-66,-48,-76,-48,-67,-47,-117,-48,-71,32,-48,-76,-48,-67,-48,-75,-48,-78,-48,-67,-48,-66,-48,-71,0 } };
static const struct { int32_t len; char d[44]; } s_5 = { 43, { 48,53,32,-62,-73,32,-48,-102,-48,-66,-48,-67,-47,-126,-47,-128,-48,-80,-47,-127,-47,-126,-48,-67,-47,-117,-48,-71,32,-48,-65,-48,-66,-47,-128,-47,-126,-47,-128,-48,-75,-47,-126,0 } };
static const struct { int32_t len; char d[34]; } s_6 = { 33, { 48,54,32,-62,-73,32,-48,-102,-48,-66,-48,-67,-47,-126,-47,-128,-48,-66,-48,-78,-48,-66,-48,-71,32,-47,-127,-48,-78,-48,-75,-47,-126,0 } };
static const struct { int32_t len; char d[36]; } s_7 = { 35, { 48,55,32,-62,-73,32,-48,-90,-48,-78,-48,-75,-47,-126,-48,-67,-47,-117,-48,-75,32,-47,-124,-48,-72,-48,-69,-47,-116,-47,-126,-47,-128,-47,-117,0 } };
static const struct { int32_t len; char d[36]; } s_8 = { 35, { 48,56,32,-62,-73,32,-48,-95,-48,-78,-48,-75,-47,-126,-48,-69,-47,-117,-48,-71,32,-48,-70,-48,-80,-47,-126,-48,-80,-48,-69,-48,-66,-48,-77,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(8, 8, 87795171351);
#else
tn_arr * t_9 = tn_arr_new(8, 4, 87795171351);
#endif
((tn_str * *)t_9->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_9->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_9->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_9->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_9->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_9->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_9->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_9->p)[7] = ((tn_str *)&s_8);
return t_9;
}
static tn_enum * f_rig_people_studio(tn_str * v0) {
tn_enum * t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 110,101,117,116,114,97,108,0 } };
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 112,111,114,116,114,97,105,116,0 } };
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 119,97,114,109,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 99,111,111,108,0 } };
static const struct { int32_t len; char d[9]; } s_7 = { 8, { 100,114,97,109,97,116,105,99,0 } };
static const struct { int32_t len; char d[4]; } s_8 = { 3, { 114,105,109,0 } };
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 103,101,108,0 } };
static const struct { int32_t len; char d[8]; } s_10 = { 7, { 99,97,116,97,108,111,103,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
S_vec3 t_11 = f_shader_new_vec3_float_float_float((-0.45f), (0.7f), (1.0f));
S_vec3 t_12 = f_shader_new_vec3_float_float_float((1.0f), (0.96f), (0.9f));
S_vec3 t_13 = f_shader_new_vec3_float_float_float((0.2f), (0.23f), (0.28f));
S_vec3 t_14 = f_shader_new_vec3_float_float_float((0.22f), (0.24f), (0.28f));
S_vec3 t_15 = f_shader_new_vec3_float_float_float((0.8f), (0.8f), (0.8f));
S_vec3 t_16 = f_shader_new_vec3_float_float_float((0.8f), (0.9f), (1.0f));
S_vec3 t_17 = f_shader_new_vec3_float_float_float((-0.65f), (1.15f), (-0.6f));
S_vec3 t_18 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
S_vec3 t_19 = f_shader_new_vec3_float_float_float((0.0f), (1.6f), (0.1f));
S_vec3 t_20 = f_shader_new_vec3_float_float_float((1.0f), (0.95f), (0.9f));
S_people_studio_StudioRig t_21 = (S_people_studio_StudioRig){ .f0 = t_11, .f1 = t_12, .f2 = (0.85f), .f3 = t_13, .f4 = t_14, .f5 = ((S_people_studio_StudioLamp){ .f0 = t_15, .f1 = (2.8f), .f2 = t_16, .f3 = (0.4f) }), .f6 = ((S_people_studio_StudioLamp){ .f0 = t_17, .f1 = (2.5f), .f2 = t_18, .f3 = (0.65f) }), .f7 = ((S_people_studio_StudioLamp){ .f0 = t_19, .f1 = (2.5f), .f2 = t_20, .f3 = (0.3f) }) };
tn_enum * t_22 = tn_alloc(sizeof(V_279d10b6));
t_22->tag = 0;
((V_279d10b6 *)t_22)->f0 = t_21;
t_1 = t_22;
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
S_vec3 t_23 = f_shader_new_vec3_float_float_float((-0.35f), (0.45f), (1.0f));
S_vec3 t_24 = f_shader_new_vec3_float_float_float((1.0f), (0.88f), (0.78f));
S_vec3 t_25 = f_shader_new_vec3_float_float_float((0.24f), (0.22f), (0.23f));
S_vec3 t_26 = f_shader_new_vec3_float_float_float((0.29f), (0.24f), (0.23f));
S_vec3 t_27 = f_shader_new_vec3_float_float_float((0.65f), (0.85f), (1.0f));
S_vec3 t_28 = f_shader_new_vec3_float_float_float((0.82f), (0.88f), (1.0f));
S_vec3 t_29 = f_shader_new_vec3_float_float_float((-0.6f), (1.15f), (-0.6f));
S_vec3 t_30 = f_shader_new_vec3_float_float_float((1.0f), (0.8f), (0.66f));
S_vec3 t_31 = f_shader_new_vec3_float_float_float((0.0f), (0.3f), (1.0f));
S_vec3 t_32 = f_shader_new_vec3_float_float_float((1.0f), (0.92f), (0.85f));
S_people_studio_StudioRig t_33 = (S_people_studio_StudioRig){ .f0 = t_23, .f1 = t_24, .f2 = (0.7f), .f3 = t_25, .f4 = t_26, .f5 = ((S_people_studio_StudioLamp){ .f0 = t_27, .f1 = (3.0f), .f2 = t_28, .f3 = (0.45f) }), .f6 = ((S_people_studio_StudioLamp){ .f0 = t_29, .f1 = (2.5f), .f2 = t_30, .f3 = (0.5f) }), .f7 = ((S_people_studio_StudioLamp){ .f0 = t_31, .f1 = (2.5f), .f2 = t_32, .f3 = (0.2f) }) };
tn_enum * t_34 = tn_alloc(sizeof(V_279d10b6));
t_34->tag = 0;
((V_279d10b6 *)t_34)->f0 = t_33;
t_1 = t_34;
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
S_vec3 t_35 = f_shader_new_vec3_float_float_float((-0.8f), (0.4f), (0.7f));
S_vec3 t_36 = f_shader_new_vec3_float_float_float((1.0f), (0.62f), (0.32f));
S_vec3 t_37 = f_shader_new_vec3_float_float_float((0.16f), (0.13f), (0.16f));
S_vec3 t_38 = f_shader_new_vec3_float_float_float((0.22f), (0.12f), (0.075f));
S_vec3 t_39 = f_shader_new_vec3_float_float_float((0.8f), (0.8f), (0.8f));
S_vec3 t_40 = f_shader_new_vec3_float_float_float((0.48f), (0.65f), (1.0f));
S_vec3 t_41 = f_shader_new_vec3_float_float_float((-0.6f), (1.0f), (-0.7f));
S_vec3 t_42 = f_shader_new_vec3_float_float_float((1.0f), (0.46f), (0.18f));
S_vec3 t_43 = f_shader_new_vec3_float_float_float((0.0f), (1.5f), (0.0f));
S_vec3 t_44 = f_shader_new_vec3_float_float_float((1.0f), (0.78f), (0.5f));
S_people_studio_StudioRig t_45 = (S_people_studio_StudioRig){ .f0 = t_35, .f1 = t_36, .f2 = (1.05f), .f3 = t_37, .f4 = t_38, .f5 = ((S_people_studio_StudioLamp){ .f0 = t_39, .f1 = (3.0f), .f2 = t_40, .f3 = (0.3f) }), .f6 = ((S_people_studio_StudioLamp){ .f0 = t_41, .f1 = (2.5f), .f2 = t_42, .f3 = (0.8f) }), .f7 = ((S_people_studio_StudioLamp){ .f0 = t_43, .f1 = (2.5f), .f2 = t_44, .f3 = (0.2f) }) };
tn_enum * t_46 = tn_alloc(sizeof(V_279d10b6));
t_46->tag = 0;
((V_279d10b6 *)t_46)->f0 = t_45;
t_1 = t_46;
} else
if (tn_streq(t_2, ((tn_str *)&s_6))) {
S_vec3 t_47 = f_shader_new_vec3_float_float_float((0.7f), (0.8f), (1.0f));
S_vec3 t_48 = f_shader_new_vec3_float_float_float((0.7f), (0.85f), (1.0f));
S_vec3 t_49 = f_shader_new_vec3_float_float_float((0.16f), (0.22f), (0.32f));
S_vec3 t_50 = f_shader_new_vec3_float_float_float((0.13f), (0.2f), (0.3f));
S_vec3 t_51 = f_shader_new_vec3_float_float_float((-0.8f), (0.8f), (0.8f));
S_vec3 t_52 = f_shader_new_vec3_float_float_float((0.65f), (0.8f), (1.0f));
S_vec3 t_53 = f_shader_new_vec3_float_float_float((0.6f), (1.15f), (-0.6f));
S_vec3 t_54 = f_shader_new_vec3_float_float_float((0.65f), (0.9f), (1.0f));
S_vec3 t_55 = f_shader_new_vec3_float_float_float((0.0f), (1.6f), (0.0f));
S_vec3 t_56 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
S_people_studio_StudioRig t_57 = (S_people_studio_StudioRig){ .f0 = t_47, .f1 = t_48, .f2 = (0.95f), .f3 = t_49, .f4 = t_50, .f5 = ((S_people_studio_StudioLamp){ .f0 = t_51, .f1 = (3.0f), .f2 = t_52, .f3 = (0.4f) }), .f6 = ((S_people_studio_StudioLamp){ .f0 = t_53, .f1 = (2.5f), .f2 = t_54, .f3 = (0.7f) }), .f7 = ((S_people_studio_StudioLamp){ .f0 = t_55, .f1 = (2.5f), .f2 = t_56, .f3 = (0.25f) }) };
tn_enum * t_58 = tn_alloc(sizeof(V_279d10b6));
t_58->tag = 0;
((V_279d10b6 *)t_58)->f0 = t_57;
t_1 = t_58;
} else
if (tn_streq(t_2, ((tn_str *)&s_7))) {
S_vec3 t_59 = f_shader_new_vec3_float_float_float((-0.9f), (0.4f), (0.45f));
S_vec3 t_60 = f_shader_new_vec3_float_float_float((1.0f), (0.85f), (0.68f));
S_vec3 t_61 = f_shader_new_vec3_float_float_float((0.055f), (0.065f), (0.085f));
S_vec3 t_62 = f_shader_new_vec3_float_float_float((0.035f), (0.04f), (0.055f));
S_vec3 t_63 = f_shader_new_vec3_float_float_float((0.85f), (0.8f), (0.8f));
S_vec3 t_64 = f_shader_new_vec3_float_float_float((0.55f), (0.7f), (1.0f));
S_vec3 t_65 = f_shader_new_vec3_float_float_float((0.7f), (1.2f), (-0.6f));
S_vec3 t_66 = f_shader_new_vec3_float_float_float((0.7f), (0.82f), (1.0f));
S_vec3 t_67 = f_shader_new_vec3_float_float_float((0.0f), (1.6f), (0.0f));
S_vec3 t_68 = f_shader_new_vec3_float_float_float((1.0f), (0.8f), (0.6f));
S_people_studio_StudioRig t_69 = (S_people_studio_StudioRig){ .f0 = t_59, .f1 = t_60, .f2 = (1.1f), .f3 = t_61, .f4 = t_62, .f5 = ((S_people_studio_StudioLamp){ .f0 = t_63, .f1 = (2.5f), .f2 = t_64, .f3 = (0.08f) }), .f6 = ((S_people_studio_StudioLamp){ .f0 = t_65, .f1 = (2.5f), .f2 = t_66, .f3 = (0.75f) }), .f7 = ((S_people_studio_StudioLamp){ .f0 = t_67, .f1 = (2.5f), .f2 = t_68, .f3 = (0.15f) }) };
tn_enum * t_70 = tn_alloc(sizeof(V_279d10b6));
t_70->tag = 0;
((V_279d10b6 *)t_70)->f0 = t_69;
t_1 = t_70;
} else
if (tn_streq(t_2, ((tn_str *)&s_8))) {
S_vec3 t_71 = f_shader_new_vec3_float_float_float((0.1f), (0.45f), (1.0f));
S_vec3 t_72 = f_shader_new_vec3_float_float_float((0.8f), (0.88f), (1.0f));
S_vec3 t_73 = f_shader_new_vec3_float_float_float((0.07f), (0.09f), (0.12f));
S_vec3 t_74 = f_shader_new_vec3_float_float_float((0.055f), (0.07f), (0.09f));
S_vec3 t_75 = f_shader_new_vec3_float_float_float((-0.65f), (1.05f), (-0.55f));
S_vec3 t_76 = f_shader_new_vec3_float_float_float((0.55f), (0.75f), (1.0f));
S_vec3 t_77 = f_shader_new_vec3_float_float_float((0.65f), (1.05f), (-0.55f));
S_vec3 t_78 = f_shader_new_vec3_float_float_float((1.0f), (0.68f), (0.4f));
S_vec3 t_79 = f_shader_new_vec3_float_float_float((0.0f), (0.85f), (1.0f));
S_vec3 t_80 = f_shader_new_vec3_float_float_float((1.0f), (0.95f), (0.9f));
S_people_studio_StudioRig t_81 = (S_people_studio_StudioRig){ .f0 = t_71, .f1 = t_72, .f2 = (0.35f), .f3 = t_73, .f4 = t_74, .f5 = ((S_people_studio_StudioLamp){ .f0 = t_75, .f1 = (2.5f), .f2 = t_76, .f3 = (1.1f) }), .f6 = ((S_people_studio_StudioLamp){ .f0 = t_77, .f1 = (2.5f), .f2 = t_78, .f3 = (1.1f) }), .f7 = ((S_people_studio_StudioLamp){ .f0 = t_79, .f1 = (2.5f), .f2 = t_80, .f3 = (0.25f) }) };
tn_enum * t_82 = tn_alloc(sizeof(V_279d10b6));
t_82->tag = 0;
((V_279d10b6 *)t_82)->f0 = t_81;
t_1 = t_82;
} else
if (tn_streq(t_2, ((tn_str *)&s_9))) {
S_vec3 t_83 = f_shader_new_vec3_float_float_float((-0.7f), (0.6f), (0.7f));
S_vec3 t_84 = f_shader_new_vec3_float_float_float((0.45f), (0.8f), (1.0f));
S_vec3 t_85 = f_shader_new_vec3_float_float_float((0.1f), (0.055f), (0.14f));
S_vec3 t_86 = f_shader_new_vec3_float_float_float((0.12f), (0.045f), (0.18f));
S_vec3 t_87 = f_shader_new_vec3_float_float_float((0.7f), (0.85f), (0.5f));
S_vec3 t_88 = f_shader_new_vec3_float_float_float((1.0f), (0.2f), (0.5f));
S_vec3 t_89 = f_shader_new_vec3_float_float_float((-0.6f), (1.15f), (-0.6f));
S_vec3 t_90 = f_shader_new_vec3_float_float_float((0.2f), (0.8f), (1.0f));
S_vec3 t_91 = f_shader_new_vec3_float_float_float((0.6f), (1.3f), (-0.5f));
S_vec3 t_92 = f_shader_new_vec3_float_float_float((0.8f), (0.3f), (1.0f));
S_people_studio_StudioRig t_93 = (S_people_studio_StudioRig){ .f0 = t_83, .f1 = t_84, .f2 = (0.8f), .f3 = t_85, .f4 = t_86, .f5 = ((S_people_studio_StudioLamp){ .f0 = t_87, .f1 = (2.5f), .f2 = t_88, .f3 = (0.75f) }), .f6 = ((S_people_studio_StudioLamp){ .f0 = t_89, .f1 = (2.5f), .f2 = t_90, .f3 = (0.9f) }), .f7 = ((S_people_studio_StudioLamp){ .f0 = t_91, .f1 = (2.5f), .f2 = t_92, .f3 = (0.7f) }) };
tn_enum * t_94 = tn_alloc(sizeof(V_279d10b6));
t_94->tag = 0;
((V_279d10b6 *)t_94)->f0 = t_93;
t_1 = t_94;
} else
if (tn_streq(t_2, ((tn_str *)&s_10))) {
S_vec3 t_95 = f_shader_new_vec3_float_float_float((-0.2f), (0.65f), (1.0f));
S_vec3 t_96 = f_shader_new_vec3_float_float_float((1.0f), (0.98f), (0.95f));
S_vec3 t_97 = f_shader_new_vec3_float_float_float((0.34f), (0.35f), (0.38f));
S_vec3 t_98 = f_shader_new_vec3_float_float_float((0.72f), (0.73f), (0.75f));
S_vec3 t_99 = f_shader_new_vec3_float_float_float((0.8f), (0.9f), (0.9f));
S_vec3 t_100 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
S_vec3 t_101 = f_shader_new_vec3_float_float_float((-0.8f), (0.9f), (0.9f));
S_vec3 t_102 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
S_vec3 t_103 = f_shader_new_vec3_float_float_float((0.0f), (1.5f), (-0.6f));
S_vec3 t_104 = f_shader_new_vec3_float_float_float((1.0f), (1.0f), (1.0f));
S_people_studio_StudioRig t_105 = (S_people_studio_StudioRig){ .f0 = t_95, .f1 = t_96, .f2 = (0.8f), .f3 = t_97, .f4 = t_98, .f5 = ((S_people_studio_StudioLamp){ .f0 = t_99, .f1 = (3.0f), .f2 = t_100, .f3 = (0.5f) }), .f6 = ((S_people_studio_StudioLamp){ .f0 = t_101, .f1 = (3.0f), .f2 = t_102, .f3 = (0.35f) }), .f7 = ((S_people_studio_StudioLamp){ .f0 = t_103, .f1 = (3.0f), .f2 = t_104, .f3 = (0.6f) }) };
tn_enum * t_106 = tn_alloc(sizeof(V_279d10b6));
t_106->tag = 0;
((V_279d10b6 *)t_106)->f0 = t_105;
t_1 = t_106;
} else
if (1) {
t_1 = ((tn_enum *)&tags[1]);
} else
__builtin_unreachable();
return t_1;
}
static inline S_vec3 f_turned_people_studio(S_vec3 v0, float v1) {
float v2;
float v3;
float t_1 = f_cosf_people_studio(v1);
v2 = t_1;
float t_2 = f_sinf_people_studio(v1);
v3 = t_2;
float t_3 = v0.f0;
float t_4 = v0.f2;
float t_5 = v0.f1;
float t_6 = v0.f0;
float t_7 = v0.f2;
S_vec3 t_8 = f_shader_new_vec3_float_float_float(((v2 * t_3) + (v3 * t_4)), t_5, (((- v3) * t_6) + (v2 * t_7)));
return t_8;
}
static inline float f_angle(float v0) {
return (v0 * (0.017453292f));
}
static inline S_people_studio_StudioRig f_set_up(S_people_studio_StudioRig v0, float v1, float v2, S_vec3 v3, float v4) {
float v5;
S_people_studio_StudioLamp v6;
void * v7;
float t_1 = f_angle(v1);
v5 = t_1;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(28);
#else
void * t_2 = tn_alloc(24);
#endif
*(void **)t_2 = (void *)f_set_up_lambda;
*(S_vec3 * *)((char *)t_2 + 8) = B_S_vec3(v3);
#if __SIZEOF_POINTER__ == 8
*(float *)((char *)t_2 + 16) = v5;
*(float *)((char *)t_2 + 20) = v4;
*(float *)((char *)t_2 + 24) = v2;
#else
*(float *)((char *)t_2 + 12) = v5;
*(float *)((char *)t_2 + 16) = v4;
*(float *)((char *)t_2 + 20) = v2;
#endif
v7 = t_2;
S_vec3 t_3 = v0.f0;
S_vec3 t_4 = f_turned_people_studio(t_3, v5);
S_vec3 t_5 = v0.f1;
float t_6 = v0.f2;
S_vec3 t_7 = v0.f3;
S_vec3 t_8 = f_shader_mul_vec3_float(t_7, v2);
S_vec3 t_9 = v0.f3;
S_vec3 t_10 = f_shader_mul_vec3_float(t_9, ((0.55f) * v2));
S_people_studio_StudioLamp t_11 = v0.f5;
S_people_studio_StudioLamp t_12 = ((S_people_studio_StudioLamp (*)(void *, S_people_studio_StudioLamp))*(void **)v7)(v7, t_11);
S_people_studio_StudioLamp t_13 = v0.f6;
S_people_studio_StudioLamp t_14 = ((S_people_studio_StudioLamp (*)(void *, S_people_studio_StudioLamp))*(void **)v7)(v7, t_13);
S_people_studio_StudioLamp t_15 = v0.f7;
S_people_studio_StudioLamp t_16 = ((S_people_studio_StudioLamp (*)(void *, S_people_studio_StudioLamp))*(void **)v7)(v7, t_15);
S_people_studio_StudioRig t_17 = (S_people_studio_StudioRig){ .f0 = t_4, .f1 = t_5, .f2 = (t_6 * v2), .f3 = t_8, .f4 = t_10, .f5 = t_12, .f6 = t_14, .f7 = t_16 };
return t_17;
}
static void f_numbers_people_studio(S_people_studio_StudioRig v0, tn_arr * v1) {
tn_arr * v2;
S_people_studio_StudioLamp v3;
float v4;
int32_t v5;
char *mark = tn_mark();
float t_1 = v0.f0.f0;
float t_2 = v0.f0.f1;
float t_3 = v0.f0.f2;
float t_4 = v0.f1.f0;
float t_5 = v0.f1.f1;
float t_6 = v0.f1.f2;
float t_7 = v0.f2;
float t_8 = v0.f3.f0;
float t_9 = v0.f3.f1;
float t_10 = v0.f3.f2;
float t_11 = v0.f4.f0;
float t_12 = v0.f4.f1;
float t_13 = v0.f4.f2;
tn_arr * t_14 = tn_arr_new(13, 4, 87795171431);
((float *)t_14->p)[0] = t_1;
((float *)t_14->p)[1] = t_2;
((float *)t_14->p)[2] = t_3;
((float *)t_14->p)[3] = t_4;
((float *)t_14->p)[4] = t_5;
((float *)t_14->p)[5] = t_6;
((float *)t_14->p)[6] = t_7;
((float *)t_14->p)[7] = t_8;
((float *)t_14->p)[8] = t_9;
((float *)t_14->p)[9] = t_10;
((float *)t_14->p)[10] = t_11;
((float *)t_14->p)[11] = t_12;
((float *)t_14->p)[12] = t_13;
v2 = t_14;
S_people_studio_StudioLamp t_15 = v0.f5;
S_people_studio_StudioLamp t_16 = v0.f6;
S_people_studio_StudioLamp t_17 = v0.f7;
tn_arr * t_18 = tn_arr_new(3, sizeof(S_people_studio_StudioLamp), 87795171435);
((S_people_studio_StudioLamp *)t_18->p)[0] = t_15;
((S_people_studio_StudioLamp *)t_18->p)[1] = t_16;
((S_people_studio_StudioLamp *)t_18->p)[2] = t_17;
tn_arr * t_19 = t_18;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
for (int64_t it_19 = 0; it_19 < t_19->len; it_19++) { tn_release(m_20);
v3 = ((S_people_studio_StudioLamp *)t_19->p)[it_19];
float t_21 = v3.f0.f0;
float t_22 = v3.f0.f1;
float t_23 = v3.f0.f2;
float t_24 = v3.f1;
float t_25 = v3.f2.f0;
float t_26 = v3.f2.f1;
float t_27 = v3.f2.f2;
float t_28 = v3.f3;
tn_arr * t_29 = tn_arr_new(8, 4, 87795171436);
((float *)t_29->p)[0] = t_21;
((float *)t_29->p)[1] = t_22;
((float *)t_29->p)[2] = t_23;
((float *)t_29->p)[3] = t_24;
((float *)t_29->p)[4] = t_25;
((float *)t_29->p)[5] = t_26;
((float *)t_29->p)[6] = t_27;
((float *)t_29->p)[7] = t_28;
tn_arr * t_30 = t_29;
for (int64_t it_30 = 0; it_30 < t_30->len; it_30++) { 
v4 = ((float *)t_30->p)[it_30];
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
((float *)v2->p)[v2->len++] = v4;
}


}
tn_release(m_20);
tn_side_exit(&sv0);
int64_t l_31 = v1->len; void *d_31 = v1->p;
int64_t l_32 = v2->len; void *d_32 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 37, l_31) && tn_fits(INT64_C(0), 0, 37, l_32), 1), 1, 1.0)) {
for (v5 = 0; v5 < 37; v5++) { 
int64_t t_33 = (int64_t)v5;
float t_34 = ((float *)d_32)[(int64_t)v5];
((float *)d_31)[t_33] = t_34;
}
} else {
for (v5 = 0; v5 < 37; v5++) { 
int64_t t_35 = (int64_t)v5;
int64_t t_36 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_32, 0)) tn_panic(1, 87795171438, t_36, l_32);
float t_37 = ((float *)d_32)[t_36];
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 87795171438, t_35, l_31);
((float *)d_31)[t_35] = t_37;
}

}

tn_release(mark);
}
static inline float f__matched_people_studio(S_vec3 v0, S_vec3 v1, float v2, float v3) {
S_vec3 v4;
float v5;
float v6;
S_vec3 t_1 = f_shader_sub_vec3_vec3(v0, v1);
v4 = t_1;
float t_2 = f_shader_fn_dot_vec3_vec3(v4, v4);
v5 = t_2;
float t_3 = tn_min_f32((v5 / (v2 * v2)), (0.99f));
v6 = ((1.0f) - t_3);
return ((v3 * ((1.0f) + v5)) / (v6 * v6));
}
static void f_in_hall(S_people_studio_StudioRig v0, float v1, float v2, S_vec3 v3, float v4, float v5, float v6, tn_arr * v7) {
float v8;
float v9;
S_vec3 v10;
S_vec3 v11;
S_vec3 v12;
float v13;
tn_arr * v14;
int32_t v15;
S_people_studio_StudioLamp v16;
S_vec3 v17;
float v18;
S_vec3 v19;
float v20;
float v21;
float v22;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = tn_max_f32((0.01f), v4);
v8 = t_1;
float t_2 = f_angle(v1);
v9 = (t_2 + v5);
S_vec3 t_3 = f_shader_new_vec3_float_float_float((0.0f), ((0.93f) * v8), (0.0f));
S_vec3 t_4 = f_shader_add_vec3_vec3(v3, t_3);
v10 = t_4;
S_vec3 t_5 = v0.f0;
S_vec3 t_6 = f_turned_people_studio(t_5, v9);
v11 = t_6;
float t_7 = f_shader_fn_dot_vec3_vec3(v11, v11);
float t_8 = sqrtf(t_7);
S_vec3 t_9 = f_shader_mul_vec3_float(v11, ((1.0f) / t_8));
S_vec3 t_10 = f_shader_mul_vec3_float(t_9, (v6 * v8));
S_vec3 t_11 = f_shader_add_vec3_vec3(v10, t_10);
v12 = t_11;
v13 = (((2.5f) * v6) * v8);
int64_t t_12 = (int64_t)0;
S_vec3 t_13 = v0.f1;
float t_14 = v0.f2;
float t_15 = f__matched_people_studio(v12, v10, v13, (t_14 * v2));
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v7->len, 0)) tn_panic(1, 87795171463, t_12, v7->len);
((S_people_studio_HallLamp *)v7->p)[t_12] = ((S_people_studio_HallLamp){ .f0 = v12, .f1 = t_13, .f2 = t_15, .f3 = v13, .f4 = ((0.25f) * v8) });
S_people_studio_StudioLamp t_16 = v0.f5;
S_people_studio_StudioLamp t_17 = v0.f6;
S_people_studio_StudioLamp t_18 = v0.f7;
tn_arr * t_19 = tn_arr_new(3, sizeof(S_people_studio_StudioLamp), 87795171464);
((S_people_studio_StudioLamp *)t_19->p)[0] = t_16;
((S_people_studio_StudioLamp *)t_19->p)[1] = t_17;
((S_people_studio_StudioLamp *)t_19->p)[2] = t_18;
v14 = t_19;
int64_t l_20 = v14->len; void *d_20 = v14->p;
int64_t l_21 = v7->len; void *d_21 = v7->p;
int64_t t_22 = 1;
int64_t t_23 = INT64_C(0) + t_22;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_20) && tn_fits(t_23, 0, 3, l_21), 1), 1, 1.0)) {
for (v15 = 0; v15 < 3; v15++) { 
S_people_studio_StudioLamp t_24 = ((S_people_studio_StudioLamp *)d_20)[(int64_t)v15];
v16 = t_24;
S_vec3 t_25 = v16.f0;
S_vec3 t_26 = f_turned_people_studio(t_25, v9);
S_vec3 t_27 = f_shader_mul_vec3_float(t_26, v8);
S_vec3 t_28 = f_shader_add_vec3_vec3(v3, t_27);
v17 = t_28;
float t_29 = v16.f1;
v18 = (t_29 * v8);
S_vec3 t_30 = f_shader_sub_vec3_vec3(v17, v10);
v19 = t_30;
float t_31 = f_shader_fn_dot_vec3_vec3(v19, v19);
v20 = t_31;
v21 = (v18 * v18);
float t_32;
uint8_t t_33 = ((uint8_t)tn_lt_f32(v20, v21));
switch (t_33) {
case INT64_C(1):
{
t_32 = (((1.0f) - (v20 / v21)) * ((1.0f) - (v20 / v21)));
break;
}
default: {
t_32 = (0.0f);
break;
}
}
v22 = t_32;
int64_t t_34 = ((int64_t)v15 + (int64_t)1);
S_vec3 t_35 = v16.f2;
float t_36 = v16.f3;
float t_37 = f__matched_people_studio(v17, v10, v18, ((t_36 * v2) * v22));
((S_people_studio_HallLamp *)d_21)[t_34] = ((S_people_studio_HallLamp){ .f0 = v17, .f1 = t_35, .f2 = t_37, .f3 = v18, .f4 = ((0.12f) * v8) });
}
} else {
for (v15 = 0; v15 < 3; v15++) { 
int64_t t_38 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_20, 0)) tn_panic(1, 87795171466, t_38, l_20);
S_people_studio_StudioLamp t_39 = ((S_people_studio_StudioLamp *)d_20)[t_38];
v16 = t_39;
S_vec3 t_40 = v16.f0;
S_vec3 t_41 = f_turned_people_studio(t_40, v9);
S_vec3 t_42 = f_shader_mul_vec3_float(t_41, v8);
S_vec3 t_43 = f_shader_add_vec3_vec3(v3, t_42);
v17 = t_43;
float t_44 = v16.f1;
v18 = (t_44 * v8);
S_vec3 t_45 = f_shader_sub_vec3_vec3(v17, v10);
v19 = t_45;
float t_46 = f_shader_fn_dot_vec3_vec3(v19, v19);
v20 = t_46;
v21 = (v18 * v18);
float t_47;
uint8_t t_48 = ((uint8_t)tn_lt_f32(v20, v21));
switch (t_48) {
case INT64_C(1):
{
t_47 = (((1.0f) - (v20 / v21)) * ((1.0f) - (v20 / v21)));
break;
}
default: {
t_47 = (0.0f);
break;
}
}
v22 = t_47;
int64_t t_49 = ((int64_t)v15 + (int64_t)1);
S_vec3 t_50 = v16.f2;
float t_51 = v16.f3;
float t_52 = f__matched_people_studio(v17, v10, v18, ((t_51 * v2) * v22));
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_21, 0)) tn_panic(1, 87795171473, t_49, l_21);
((S_people_studio_HallLamp *)d_21)[t_49] = ((S_people_studio_HallLamp){ .f0 = v17, .f1 = t_50, .f2 = t_52, .f3 = v18, .f4 = ((0.12f) * v8) });
}

}

}
static void f_wall_people_studio(S_vec3 v0, float v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
float v5;
float v6;
S_vec3 v7;
float v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
float v13;
S_vec3 v14;
int32_t v15;
tn_arr * v16;
int32_t v17;
char *mark = tn_mark();
int64_t l_1 = v3->len; void *d_1 = v3->p;
int64_t l_2 = v2->len; void *d_2 = v2->p;
char *m_3 = tn_mark();
{
for (v4 = 0; v4 < 67; v4++) { tn_release(m_3);
v5 = (0.0f);
v6 = (4.0f);
S_vec3 t_4 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
v7 = t_4;
if ((v4 == 1)) {
v6 = (-1.0f);
}
if ((v4 > 1)) {
v8 = ((((float)(v4 - 1)) / (64.0f)) * (1.5707964f));
float t_5 = f_cosf_people_studio(v8);
v5 = ((1.0f) - t_5);
float t_6 = f_sinf_people_studio(v8);
v6 = ((-1.0f) - t_6);
float t_7 = f_cosf_people_studio(v8);
float t_8 = f_sinf_people_studio(v8);
S_vec3 t_9 = f_shader_new_vec3_float_float_float((0.0f), t_7, t_8);
v7 = t_9;
}
if ((v4 == (67 - 1))) {
v5 = (4.0f);
v6 = (-2.0f);
S_vec3 t_10 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
v7 = t_10;
}
if ((v4 > 0)) {
v9 = ((v4 * 2) - 2);
tn_arr * t_11 = tn_arr_new(6, 4, 87795171499);
((int32_t *)t_11->p)[0] = v9;
((int32_t *)t_11->p)[1] = (v9 + 1);
((int32_t *)t_11->p)[2] = (v9 + 3);
((int32_t *)t_11->p)[3] = v9;
((int32_t *)t_11->p)[4] = (v9 + 3);
((int32_t *)t_11->p)[5] = (v9 + 2);
v10 = t_11;
int64_t l_12 = v10->len; void *d_12 = v10->p;
int64_t t_13 = v4;
int64_t t_14 = 1;
int64_t t_15 = t_13 - t_14;
int64_t t_16 = 6;
int64_t t_17 = t_15 * t_16;
int64_t t_18 = INT64_C(0) + t_17;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_18, 0, 6, l_1) && tn_fits(INT64_C(0), 0, 6, l_12), 1), 1, 1.0)) {
for (v11 = 0; v11 < 6; v11++) { 
int64_t t_19 = ((((int64_t)v4 - (int64_t)1) * (int64_t)6) + (int64_t)v11);
int32_t t_20 = ((int32_t *)d_12)[(int64_t)v11];
((int32_t *)d_1)[t_19] = t_20;
}
} else {
for (v11 = 0; v11 < 6; v11++) { 
int64_t t_21 = ((((int64_t)v4 - (int64_t)1) * (int64_t)6) + (int64_t)v11);
int64_t t_22 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_12, 0)) tn_panic(1, 87795171500, t_22, l_12);
int32_t t_23 = ((int32_t *)d_12)[t_22];
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_1, 0)) tn_panic(1, 87795171500, t_21, l_1);
((int32_t *)d_1)[t_21] = t_23;
}

}

}
char *m_24 = tn_mark();
{
for (v12 = 0; v12 < 2; v12++) { tn_release(m_24);
float t_25;
uint8_t t_26 = (v12 == 0);
switch (t_26) {
case INT64_C(1):
{
t_25 = (-5.0f);
break;
}
default: {
t_25 = (5.0f);
break;
}
}
v13 = t_25;
S_vec3 t_27 = f_shader_new_vec3_float_float_float(v13, v5, v6);
S_vec3 t_28 = f_shader_mul_vec3_float(t_27, v1);
S_vec3 t_29 = f_shader_add_vec3_vec3(v0, t_28);
v14 = t_29;
v15 = (((v4 * 2) + v12) * 6);
float t_30 = v14.f0;
float t_31 = v14.f1;
float t_32 = v14.f2;
float t_33 = v7.f0;
float t_34 = v7.f1;
float t_35 = v7.f2;
tn_arr * t_36 = tn_arr_new(6, 4, 87795171506);
((float *)t_36->p)[0] = t_30;
((float *)t_36->p)[1] = t_31;
((float *)t_36->p)[2] = t_32;
((float *)t_36->p)[3] = t_33;
((float *)t_36->p)[4] = t_34;
((float *)t_36->p)[5] = t_35;
v16 = t_36;
int64_t l_37 = v16->len; void *d_37 = v16->p;
int64_t t_38 = v15;
int64_t t_39 = INT64_C(0) + t_38;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_39, 0, 6, l_2) && tn_fits(INT64_C(0), 0, 6, l_37), 1), 1, 1.0)) {
for (v17 = 0; v17 < 6; v17++) { 
int64_t t_40 = ((int64_t)v15 + (int64_t)v17);
float t_41 = ((float *)d_37)[(int64_t)v17];
((float *)d_2)[t_40] = t_41;
}
} else {
for (v17 = 0; v17 < 6; v17++) { 
int64_t t_42 = ((int64_t)v15 + (int64_t)v17);
int64_t t_43 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_37, 0)) tn_panic(1, 87795171507, t_43, l_37);
float t_44 = ((float *)d_37)[t_43];
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_2, 0)) tn_panic(1, 87795171507, t_42, l_2);
((float *)d_2)[t_42] = t_44;
}

}

}
tn_release(m_24);
}

}
tn_release(m_3);
}

tn_release(mark);
}
static inline int32_t f_card_picture(tn_arr * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t t_1;
int32_t t_2 = v0->len;
uint8_t t_3 = ((t_2 / 4) > 4096);
switch (t_3) {
case INT64_C(1):
{
t_1 = 61;
break;
}
default: {
t_1 = 1;
break;
}
}
v1 = t_1;
v2 = 0;
v3 = 0;
v4 = 0;
v5 = 0;
int64_t l_4 = v0->len; void *d_4 = v0->p;
for (;;) { 
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v5, 3, &t_5), 0)) tn_panic(217, 87795171519, 0, 0);
int32_t t_6 = v0->len;
if (!(t_5 < t_6)) break;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_7), 0)) tn_panic(217, 87795171520, 0, 0);
v2 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v5, 3, &t_8), 0)) tn_panic(217, 87795171521, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_4, 0)) tn_panic(1, 87795171521, t_9, l_4);
int32_t t_10 = ((tn_u8 *)d_4)[t_9];
v6 = t_10;
if ((v6 < 200)) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 87795171522, 0, 0);
v3 = t_11;
}
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_4, 0)) tn_panic(1, 87795171523, t_12, l_4);
int32_t t_13 = ((tn_u8 *)d_4)[t_12];
int32_t t_14 = (t_13 - v6);
int32_t t_15 = t_14 < 0 ? -t_14 : t_14;
if ((t_15 <= 2)) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_16), 0)) tn_panic(217, 87795171523, 0, 0);
v4 = t_16;
}
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(4, v1, &t_17), 0)) tn_panic(217, 87795171524, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v5, t_17, &t_18), 0)) tn_panic(217, 87795171524, 0, 0);
v5 = t_18;
}


int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v3, 100, &t_19), 0)) tn_panic(217, 87795171526, 0, 0);
if ((t_19 < v2)) {
return 1;
}
int32_t t_20;
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v4, 100, &t_21), 0)) tn_panic(217, 87795171527, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v2, 98, &t_22), 0)) tn_panic(217, 87795171527, 0, 0);
uint8_t t_23 = (t_21 >= t_22);
switch (t_23) {
case INT64_C(1):
{
t_20 = 2;
break;
}
default: {
t_20 = 0;
break;
}
}
return t_20;
}
static inline float f_fmodf_people_walk(float v0, float v1) { return x_fmodf(v0, v1); }
static tn_arr * f__walker_names(void) {
static const struct { int32_t len; char d[8]; } s_1 = { 7, { 116,104,105,103,104,95,108,0 } };
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 99,97,108,102,95,108,0 } };
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 102,111,111,116,95,108,0 } };
static const struct { int32_t len; char d[8]; } s_4 = { 7, { 116,104,105,103,104,95,114,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 99,97,108,102,95,114,0 } };
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 102,111,111,116,95,114,0 } };
static const struct { int32_t len; char d[11]; } s_7 = { 10, { 117,112,112,101,114,97,114,109,95,108,0 } };
static const struct { int32_t len; char d[11]; } s_8 = { 10, { 117,112,112,101,114,97,114,109,95,114,0 } };
static const struct { int32_t len; char d[11]; } s_9 = { 10, { 108,111,119,101,114,97,114,109,95,108,0 } };
static const struct { int32_t len; char d[11]; } s_10 = { 10, { 108,111,119,101,114,97,114,109,95,114,0 } };
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 110,101,99,107,95,48,49,0 } };
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 104,101,97,100,0 } };
static const struct { int32_t len; char d[9]; } s_13 = { 8, { 115,112,105,110,101,95,48,51,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_14 = tn_arr_new(13, 8, 116433879051);
#else
tn_arr * t_14 = tn_arr_new(13, 4, 116433879051);
#endif
((tn_str * *)t_14->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_14->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_14->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_14->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_14->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_14->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_14->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_14->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_14->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_14->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_14->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_14->p)[11] = ((tn_str *)&s_12);
((tn_str * *)t_14->p)[12] = ((tn_str *)&s_13);
return t_14;
}
static tn_arr * f__captured_names(void) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 72,105,112,115,0 } };
static const struct { int32_t len; char d[10]; } s_2 = { 9, { 76,101,102,116,85,112,76,101,103,0 } };
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 76,101,102,116,76,101,103,0 } };
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 76,101,102,116,70,111,111,116,0 } };
static const struct { int32_t len; char d[11]; } s_5 = { 10, { 82,105,103,104,116,85,112,76,101,103,0 } };
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 82,105,103,104,116,76,101,103,0 } };
static const struct { int32_t len; char d[10]; } s_7 = { 9, { 82,105,103,104,116,70,111,111,116,0 } };
static const struct { int32_t len; char d[10]; } s_8 = { 9, { 76,111,119,101,114,66,97,99,107,0 } };
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 83,112,105,110,101,0 } };
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 83,112,105,110,101,49,0 } };
static const struct { int32_t len; char d[5]; } s_11 = { 4, { 78,101,99,107,0 } };
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 72,101,97,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(12, 8, 116433879057);
#else
tn_arr * t_13 = tn_arr_new(12, 4, 116433879057);
#endif
((tn_str * *)t_13->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_13->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_13->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_13->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_13->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_13->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_13->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_13->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_13->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_13->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_13->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_13->p)[11] = ((tn_str *)&s_12);
return t_13;
}
static tn_arr * f__following_names(void) {
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 112,101,108,118,105,115,0 } };
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 116,104,105,103,104,95,108,0 } };
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 99,97,108,102,95,108,0 } };
static const struct { int32_t len; char d[7]; } s_4 = { 6, { 102,111,111,116,95,108,0 } };
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 116,104,105,103,104,95,114,0 } };
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 99,97,108,102,95,114,0 } };
static const struct { int32_t len; char d[7]; } s_7 = { 6, { 102,111,111,116,95,114,0 } };
static const struct { int32_t len; char d[9]; } s_8 = { 8, { 115,112,105,110,101,95,48,49,0 } };
static const struct { int32_t len; char d[9]; } s_9 = { 8, { 115,112,105,110,101,95,48,50,0 } };
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 115,112,105,110,101,95,48,51,0 } };
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 110,101,99,107,95,48,49,0 } };
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 104,101,97,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(12, 8, 116433879060);
#else
tn_arr * t_13 = tn_arr_new(12, 4, 116433879060);
#endif
((tn_str * *)t_13->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_13->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_13->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_13->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_13->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_13->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_13->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_13->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_13->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_13->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_13->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_13->p)[11] = ((tn_str *)&s_12);
return t_13;
}
static inline uint8_t f__is_root_people_walk(tn_str * v0) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 114,111,111,116,0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 114,111,111,116,46,0 } };
uint8_t t_4 = tn_starts(v0, ((tn_str *)&s_3));
t_2 = t_4;
}
return t_2;
}
static inline uint8_t f__belongs(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
v3 = v1;
int64_t l_1 = v0->len; void *d_1 = v0->p;
for (;;) { 
if (!(v3 >= 0)) break;
if ((v3 == v2)) {
return 1;
}
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)l_1, 0)) tn_panic(1, 116433879072, t_2, l_1);
int32_t t_3 = ((int32_t *)d_1)[t_2];
v3 = t_3;
}


return 0;
}
static tn_arr * f__members_people_walk(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t t_1 = v0->len;
int64_t a_2 = 0, n_2 = tn_range_len(a_2, t_1, 116433879077);
tn_arr *t_2 = tn_arr_new(n_2, 4, 116433879077);
int32_t *o_2 = t_2->p;
struct c_mesh_reduce_122 c_mesh_reduce_122 = { a_2, o_2, v0, v1 };
if (tn_par(w_mesh_reduce_121, &c_mesh_reduce_122, sizeof c_mesh_reduce_122, n_2, 0, 2)) {
t_2->len = tn_par_pack(o_2, 4);
} else {
int64_t k_2 = 0;
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v2 = a_2 + i_2;
uint8_t t_3 = f__belongs(v0, v2, v1);
o_2[k_2] = v2; k_2 += t_3;
}
t_2->len = k_2;
}
return t_2;
}
static tn_arr * f_roots(tn_arr * v0) {
int32_t v1;
int32_t t_1 = v0->len;
int64_t a_2 = 0, n_2 = tn_range_len(a_2, t_1, 116433879080);
tn_arr *t_2 = tn_arr_new(n_2, 4, 116433879080);
int32_t *o_2 = t_2->p;
struct c_mesh_reduce_123 c_mesh_reduce_123 = { a_2, o_2, v0 };
if (tn_par(w_mesh_reduce_122, &c_mesh_reduce_123, sizeof c_mesh_reduce_123, n_2, 0, 2)) {
t_2->len = tn_par_pack(o_2, 4);
} else {
int64_t k_2 = 0;
char *m_2 = tn_mark();
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
tn_release(m_2);
v1 = a_2 + i_2;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879080, t_3, v0->len);
tn_str * t_4 = ((tn_str * *)v0->p)[t_3];
tn_str * t_5 = f_known_as(t_4);
uint8_t t_6 = f__is_root_people_walk(t_5);
o_2[k_2] = v1; k_2 += t_6;
}
tn_release(m_2);
t_2->len = k_2;
}
return t_2;
}
static inline uint8_t f_walkers(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
tn_arr * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
tn_str * v8;
int32_t v9;
int32_t v10;
char *mark = tn_mark();
tn_arr * t_1 = f__members_people_walk(v1, v2);
v4 = t_1;
tn_arr * t_2 = f__walker_names();
v5 = t_2;
int64_t l_3 = v3->len; void *d_3 = v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 13, l_3), 1), 1, 1.0)) {
for (v6 = 0; v6 < 13; v6++) { 
int64_t t_4 = (int64_t)v6;
((int32_t *)d_3)[t_4] = (-1);
}
} else {
for (v6 = 0; v6 < 13; v6++) { 
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 116433879086, t_5, l_3);
((int32_t *)d_3)[t_5] = (-1);
}

}

tn_arr * t_6 = v4;
int32_t t_7 = t_6->len;
int64_t l_8 = v0->len; void *d_8 = v0->p;
int64_t l_9 = v5->len; void *d_9 = v5->p;
int64_t l_10 = v3->len; void *d_10 = v3->p;
char *m_11 = tn_mark();
for (int64_t it_6 = 0; it_6 < t_7; it_6++) { tn_release(m_11);
v7 = ((int32_t *)t_6->p)[it_6];
int64_t t_12 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_8, 0)) tn_panic(1, 116433879088, t_12, l_8);
tn_str * t_13 = ((tn_str * *)d_8)[t_12];
tn_str * t_14 = f_known_as(t_13);
v8 = t_14;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 13, l_9) && tn_fits(INT64_C(0), 0, 13, l_10), 1), 1, 1.0)) {
for (v9 = 0; v9 < 13; v9++) { 
tn_str * t_15 = ((tn_str * *)d_9)[(int64_t)v9];
if (((uint8_t)tn_streq(t_15, v8))) {
int64_t t_16 = (int64_t)v9;
((int32_t *)d_10)[t_16] = v7;
}
}
} else {
for (v9 = 0; v9 < 13; v9++) { 
int64_t t_17 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_9, 0)) tn_panic(1, 116433879090, t_17, l_9);
tn_str * t_18 = ((tn_str * *)d_9)[t_17];
if (((uint8_t)tn_streq(t_18, v8))) {
int64_t t_19 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_10, 0)) tn_panic(1, 116433879090, t_19, l_10);
((int32_t *)d_10)[t_19] = v7;
}
}

}

}
tn_release(m_11);

int64_t l_20 = v3->len; void *d_20 = v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 10, l_20), 1), 1, 1.0)) {
for (v10 = 0; v10 < 10; v10++) { 
int32_t t_21 = ((int32_t *)d_20)[(int64_t)v10];
if ((t_21 < 0)) {
uint8_t t_22 = 0;
tn_release(mark); return t_22;
}
}
} else {
for (v10 = 0; v10 < 10; v10++) { 
int64_t t_23 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_20, 0)) tn_panic(1, 116433879094, t_23, l_20);
int32_t t_24 = ((int32_t *)d_20)[t_23];
if ((t_24 < 0)) {
uint8_t t_25 = 0;
tn_release(mark); return t_25;
}
}

}

uint8_t t_26 = 1;
tn_release(mark); return t_26;
}
static void f_captured(tn_arr * v0, tn_arr * v1, int32_t v2, void * v3) {
tn_arr * v4;
int32_t v5;
tn_arr * v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
tn_arr * t_1 = f__members_people_walk(v1, v2);
v4 = t_1;
tn_arr *x_2 = v4;
int64_t n_2 = x_2->len;
int32_t *p_2 = x_2->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_2 = tn_arr_new(n_2, 8, 116433879102);
#else
tn_arr *t_2 = tn_arr_new(n_2, 4, 116433879102);
#endif
tn_str * *o_2 = t_2->p;
struct c_mesh_reduce_124 c_mesh_reduce_124 = { p_2, o_2, v0 };
if (tn_par(w_mesh_reduce_123, &c_mesh_reduce_124, sizeof c_mesh_reduce_124, n_2, 0, 2)) {
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v5 = p_2[i_2];
int64_t t_3 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879102, t_3, v0->len);
tn_str * t_4 = ((tn_str * *)v0->p)[t_3];
tn_str * t_5 = f_known_as(t_4);
o_2[i_2] = t_5;
}
}
v6 = t_2;
tn_arr * t_6 = f__following_names();
v7 = t_6;
tn_arr * t_7 = f__captured_names();
v8 = t_7;
{
for (v9 = 0; v9 < 12; v9++) { 
int32_t t_8 = v4->len;
int32_t t_9 = t_8;
{
for (v10 = 0; v10 < t_9; v10++) { 
int64_t t_10 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v6->len, 0)) tn_panic(1, 116433879107, t_10, v6->len);
tn_str * t_11 = ((tn_str * *)v6->p)[t_10];
int64_t t_12 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v7->len, 0)) tn_panic(1, 116433879107, t_12, v7->len);
tn_str * t_13 = ((tn_str * *)v7->p)[t_12];
if (((uint8_t)tn_streq(t_11, t_13))) {
int64_t t_14 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v8->len, 0)) tn_panic(1, 116433879108, t_14, v8->len);
tn_str * t_15 = ((tn_str * *)v8->p)[t_14];
int64_t t_16 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v4->len, 0)) tn_panic(1, 116433879108, t_16, v4->len);
int32_t t_17 = ((int32_t *)v4->p)[t_16];
((void (*)(void *, tn_str *, int32_t))*(void **)v3)(v3, t_15, t_17);
break;
}
}

}

}

}

}
static tn_arr * f_partial(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
tn_arr * v5;
int32_t v6;
tn_arr * v7;
int32_t v8;
tn_map * v9;
int32_t v10;
tn_str * v11;
int32_t v12;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_people_walk_WalkLoan), 116433879122);
v5 = t_1;
tn_arr *x_2 = v3;
int64_t n_2 = x_2->len;
int32_t *p_2 = x_2->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_2 = tn_arr_new(n_2, 8, 116433879123);
#else
tn_arr *t_2 = tn_arr_new(n_2, 4, 116433879123);
#endif
tn_str * *o_2 = t_2->p;
struct c_mesh_reduce_125 c_mesh_reduce_125 = { p_2, o_2, v0 };
if (tn_par(w_mesh_reduce_124, &c_mesh_reduce_125, sizeof c_mesh_reduce_125, n_2, 0, 2)) {
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v6 = p_2[i_2];
int64_t t_3 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879123, t_3, v0->len);
tn_str * t_4 = ((tn_str * *)v0->p)[t_3];
tn_str * t_5 = f_known_as(t_4);
o_2[i_2] = t_5;
}
}
v7 = t_2;
int32_t t_6 = v3->len;
int32_t t_7 = t_6;
{
for (v8 = 0; v8 < t_7; v8++) { 
int64_t t_8 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v4->len, 0)) tn_panic(1, 116433879125, t_8, v4->len);
int32_t t_9 = ((int32_t *)v4->p)[t_8];
uint8_t t_10 = (t_9 == 0);
if (t_10) {
int64_t t_11 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v7->len, 0)) tn_panic(1, 116433879125, t_11, v7->len);
tn_str * t_12 = ((tn_str * *)v7->p)[t_11];
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 114,111,111,116,0 } };
t_10 = ((uint8_t)tn_streq(t_12, ((tn_str *)&s_13)));
}
if (t_10) {
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_people_walk_WalkLoan));
((S_people_walk_WalkLoan *)v5->p)[v5->len++] = ((S_people_walk_WalkLoan){ .f0 = v8, .f1 = v2 });
break;
}
}

}

int32_t t_14 = v5->len;
if ((t_14 == 0)) {
return v5;
}
tn_map * t_15 = tn_map_new(0);
v9 = t_15;
tn_arr * t_16 = f__members_people_walk(v1, v2);
tn_arr * t_17 = t_16;
int32_t t_18 = t_17->len;
int64_t l_19 = v0->len; void *d_19 = v0->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
for (int64_t it_17 = 0; it_17 < t_18; it_17++) { tn_release(m_20);
v10 = ((int32_t *)t_17->p)[it_17];
int64_t t_21 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_19, 0)) tn_panic(1, 116433879133, t_21, l_19);
tn_str * t_22 = ((tn_str * *)d_19)[t_21];
tn_str * t_23 = f_known_as(t_22);
v11 = t_23;
uint8_t t_24 = tn_map_find(v9, (int64_t)v11, 1) != 0;
if ((!t_24)) {
*(int32_t *)tn_map_put_in(v9, (int64_t)v11, 1, &sv0) = v10;
}
}
tn_release(m_20);
tn_side_exit(&sv0);
int32_t t_25 = v3->len;
int32_t t_26 = t_25;
{
for (v12 = 0; v12 < t_26; v12++) { 
int64_t t_27 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v7->len, 0)) tn_panic(1, 116433879137, t_27, v7->len);
tn_str * t_28 = ((tn_str * *)v7->p)[t_27];
static const struct { int32_t len; char d[5]; } s_29 = { 4, { 114,111,111,116,0 } };
uint8_t t_30 = ((uint8_t)!tn_streq(t_28, ((tn_str *)&s_29)));
if (t_30) {
int64_t t_31 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v7->len, 0)) tn_panic(1, 116433879137, t_31, v7->len);
tn_str * t_32 = ((tn_str * *)v7->p)[t_31];
uint8_t t_33 = tn_map_find(v9, (int64_t)t_32, 1) != 0;
t_30 = t_33;
}
if (t_30) {
int64_t t_34 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v7->len, 0)) tn_panic(1, 116433879137, t_34, v7->len);
tn_str * t_35 = ((tn_str * *)v7->p)[t_34];
int32_t t_36 = *(int32_t *)tn_map_at(v9, (int64_t)t_35, 1, 116433879137);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, sizeof(S_people_walk_WalkLoan));
((S_people_walk_WalkLoan *)v5->p)[v5->len++] = ((S_people_walk_WalkLoan){ .f0 = v12, .f1 = t_36 });
}
}

}

return v5;
}
static inline uint8_t f_holds_head(tn_str * v0) {
tn_str * v1;
char *mark = tn_mark();
tn_str * t_1 = f_known_as(v0);
v1 = t_1;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 110,101,99,107,95,48,49,0 } };
uint8_t t_3 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_2)));
if (!t_3) {
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 104,101,97,100,0 } };
t_3 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_4)));
}
uint8_t t_5 = t_3;
tn_release(mark); return t_5;
}
static S_people_walk__Names * f__of_people_walk(tn_arr * v0, tn_arr * v1, int32_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_arr * t_1 = f__members_people_walk(v1, v2);
v3 = t_1;
tn_arr *x_2 = v3;
int64_t n_2 = x_2->len;
int32_t *p_2 = x_2->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_2 = tn_arr_new(n_2, 8, 116433879157);
#else
tn_arr *t_2 = tn_arr_new(n_2, 4, 116433879157);
#endif
tn_str * *o_2 = t_2->p;
struct c_mesh_reduce_126 c_mesh_reduce_126 = { p_2, o_2, v0 };
if (tn_par(w_mesh_reduce_125, &c_mesh_reduce_126, sizeof c_mesh_reduce_126, n_2, 0, 2)) {
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v4 = p_2[i_2];
int64_t t_3 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879157, t_3, v0->len);
tn_str * t_4 = ((tn_str * *)v0->p)[t_3];
tn_str * t_5 = f_own_name(t_4);
o_2[i_2] = t_5;
}
}
tn_arr *x_6 = v3;
int64_t n_6 = x_6->len;
int32_t *p_6 = x_6->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_6 = tn_arr_new(n_6, 8, 116433879157);
#else
tn_arr *t_6 = tn_arr_new(n_6, 4, 116433879157);
#endif
tn_str * *o_6 = t_6->p;
struct c_mesh_reduce_127 c_mesh_reduce_127 = { p_6, o_6, v0 };
if (tn_par(w_mesh_reduce_126, &c_mesh_reduce_127, sizeof c_mesh_reduce_127, n_6, 0, 2)) {
} else {
for (int64_t i_6 = 0; i_6 < n_6; i_6++) {
v5 = p_6[i_6];
int64_t t_7 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879157, t_7, v0->len);
tn_str * t_8 = ((tn_str * *)v0->p)[t_7];
tn_str * t_9 = f_known_as(t_8);
o_6[i_6] = t_9;
}
}
S_people_walk__Names * t_10 = tn_alloc(sizeof(S_people_walk__Names));
t_10->f0 = t_2;
t_10->f1 = t_6;
t_10->f2 = v3;
return t_10;
}
static inline int32_t f__find_people_walk(S_people_walk__Names * v0, tn_arr * v1) {
tn_str * v2;
int32_t v3;
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v2 = ((tn_str * *)t_1->p)[it_1];
tn_arr * t_3 = v0->f2;
int32_t t_4 = t_3->len;
int32_t t_5 = t_4;
tn_arr *r_6 = v0->f0; int64_t l_6 = r_6 ? r_6->len : 0; void *d_6 = r_6 ? r_6->p : 0;
tn_arr *r_7 = v0->f1; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
tn_arr *r_8 = v0->f2; int64_t l_8 = r_8 ? r_8->len : 0; void *d_8 = r_8 ? r_8->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6) && tn_fits(INT64_C(0), 0, t_5, l_7) && tn_fits(INT64_C(0), 0, t_5, l_8), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_5; v3++) { 
tn_str * t_9 = ((tn_str * *)d_6)[(int64_t)v3];
uint8_t t_10 = ((uint8_t)tn_streq(t_9, v2));
if (!t_10) {
tn_str * t_11 = ((tn_str * *)d_7)[(int64_t)v3];
t_10 = ((uint8_t)tn_streq(t_11, v2));
}
if (t_10) {
int32_t t_12 = ((int32_t *)d_8)[(int64_t)v3];
return t_12;
}
}
} else {
for (v3 = 0; v3 < t_5; v3++) { 
tn_arr * t_13 = v0->f0;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 116433879164, t_14, t_13->len);
tn_str * t_15 = ((tn_str * *)t_13->p)[t_14];
uint8_t t_16 = ((uint8_t)tn_streq(t_15, v2));
if (!t_16) {
tn_arr * t_17 = v0->f1;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 116433879164, t_18, t_17->len);
tn_str * t_19 = ((tn_str * *)t_17->p)[t_18];
t_16 = ((uint8_t)tn_streq(t_19, v2));
}
if (t_16) {
tn_arr * t_20 = v0->f2;
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 116433879164, t_21, t_20->len);
int32_t t_22 = ((int32_t *)t_20->p)[t_21];
return t_22;
}
}

}

}


return (-1);
}
static S_people_walk_WalkPart * f__part_people_walk(tn_str * v0, int32_t v1, tn_str * v2, int32_t v3) {
uint8_t v4;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)!tn_streq(v2, ((tn_str *)&s_1)));
if (t_2) {
t_2 = (v3 >= 0);
}
v4 = t_2;
tn_str * t_3;
uint8_t t_4 = v4;
switch (t_4) {
case INT64_C(1):
{
t_3 = v2;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
t_3 = ((tn_str *)&s_5);
break;
}
}
int32_t t_6;
uint8_t t_7 = v4;
switch (t_7) {
case INT64_C(1):
{
t_6 = v3;
break;
}
default: {
t_6 = (-1);
break;
}
}
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
S_people_walk_WalkPart * t_10 = tn_alloc(sizeof(S_people_walk_WalkPart));
t_10->f0 = v0;
t_10->f1 = v1;
t_10->f2 = t_3;
t_10->f3 = t_6;
t_10->f4 = ((tn_str *)&s_8);
t_10->f5 = ((tn_str *)&s_9);
t_10->f6 = (-1);
t_10->f7 = (-1);
return t_10;
}
static tn_arr * f__limbs_people_walk(void) {
static const struct { int32_t len; char d[9]; } s_1 = { 8, { 99,108,97,118,105,99,108,101,0 } };
static const struct { int32_t len; char d[9]; } s_2 = { 8, { 117,112,112,101,114,97,114,109,0 } };
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 108,111,119,101,114,97,114,109,0 } };
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 104,97,110,100,0 } };
static const struct { int32_t len; char d[10]; } s_5 = { 9, { 109,105,100,100,108,101,95,48,49,0 } };
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 116,104,105,103,104,0 } };
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 99,97,108,102,0 } };
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 102,111,111,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(8, 8, 116433879186);
#else
tn_arr * t_9 = tn_arr_new(8, 4, 116433879186);
#endif
((tn_str * *)t_9->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_9->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_9->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_9->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_9->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_9->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_9->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_9->p)[7] = ((tn_str *)&s_8);
return t_9;
}
static tn_arr * f__limb_sources(void) {
static const struct { int32_t len; char d[9]; } s_1 = { 8, { 83,104,111,117,108,100,101,114,0 } };
static const struct { int32_t len; char d[4]; } s_2 = { 3, { 65,114,109,0 } };
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 70,111,114,101,65,114,109,0 } };
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 72,97,110,100,0 } };
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
static const struct { int32_t len; char d[6]; } s_6 = { 5, { 85,112,76,101,103,0 } };
static const struct { int32_t len; char d[4]; } s_7 = { 3, { 76,101,103,0 } };
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 70,111,111,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(8, 8, 116433879187);
#else
tn_arr * t_9 = tn_arr_new(8, 4, 116433879187);
#endif
((tn_str * *)t_9->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_9->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_9->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_9->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_9->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_9->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_9->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_9->p)[7] = ((tn_str *)&s_8);
return t_9;
}
static tn_arr * f__limb_aims(void) {
static const struct { int32_t len; char d[4]; } s_1 = { 3, { 65,114,109,0 } };
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 70,111,114,101,65,114,109,0 } };
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 72,97,110,100,0 } };
static const struct { int32_t len; char d[11]; } s_4 = { 10, { 70,105,110,103,101,114,66,97,115,101,0 } };
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
static const struct { int32_t len; char d[4]; } s_6 = { 3, { 76,101,103,0 } };
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 70,111,111,116,0 } };
static const struct { int32_t len; char d[8]; } s_8 = { 7, { 84,111,101,66,97,115,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(8, 8, 116433879188);
#else
tn_arr * t_9 = tn_arr_new(8, 4, 116433879188);
#endif
((tn_str * *)t_9->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_9->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_9->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_9->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_9->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_9->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_9->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_9->p)[7] = ((tn_str *)&s_8);
return t_9;
}
static inline uint8_t f_parts_people_walk(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, void * v4) {
S_people_walk__Names * v5;
int32_t v6;
int32_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
tn_arr * v14;
tn_str * v15;
tn_str * v16;
int32_t v17;
tn_arr * v18;
S_people_walk_WalkPart * v19;
S_people_walk_WalkPart * v20;
tn_arr * v21;
tn_arr * v22;
int32_t v23;
tn_str * v24;
int32_t v25;
int32_t v26;
int32_t v27;
int32_t v28;
int32_t v29;
S_people_walk__Names * t_1 = f__of_people_walk(v0, v1, v2);
v5 = t_1;
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 112,101,108,118,105,115,0 } };
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 72,105,112,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(2, 8, 116433879197);
#else
tn_arr * t_4 = tn_arr_new(2, 4, 116433879197);
#endif
((tn_str * *)t_4->p)[0] = ((tn_str *)&s_2);
((tn_str * *)t_4->p)[1] = ((tn_str *)&s_3);
int32_t t_5 = f__find_people_walk(v5, t_4);
v6 = t_5;
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 115,112,105,110,101,95,48,53,0 } };
static const struct { int32_t len; char d[9]; } s_7 = { 8, { 115,112,105,110,101,95,48,51,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_new(2, 8, 116433879198);
#else
tn_arr * t_8 = tn_arr_new(2, 4, 116433879198);
#endif
((tn_str * *)t_8->p)[0] = ((tn_str *)&s_6);
((tn_str * *)t_8->p)[1] = ((tn_str *)&s_7);
int32_t t_9 = f__find_people_walk(v5, t_8);
v7 = t_9;
uint8_t t_10 = (v7 >= 0);
if (t_10) {
int64_t t_11 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 116433879199, t_11, v0->len);
tn_str * t_12 = ((tn_str * *)v0->p)[t_11];
tn_str * t_13 = f_own_name(t_12);
static const struct { int32_t len; char d[9]; } s_14 = { 8, { 115,112,105,110,101,95,48,53,0 } };
t_10 = ((uint8_t)tn_streq(t_13, ((tn_str *)&s_14)));
}
v8 = t_10;
static const struct { int32_t len; char d[9]; } s_15 = { 8, { 115,112,105,110,101,95,48,49,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_16 = tn_arr_new(1, 8, 116433879200);
#else
tn_arr * t_16 = tn_arr_new(1, 4, 116433879200);
#endif
((tn_str * *)t_16->p)[0] = ((tn_str *)&s_15);
int32_t t_17 = f__find_people_walk(v5, t_16);
v9 = t_17;
tn_str * t_18;
uint8_t t_19 = v8;
switch (t_19) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s_20 = { 8, { 115,112,105,110,101,95,48,51,0 } };
t_18 = ((tn_str *)&s_20);
break;
}
default: {
static const struct { int32_t len; char d[9]; } s_21 = { 8, { 115,112,105,110,101,95,48,50,0 } };
t_18 = ((tn_str *)&s_21);
break;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_22 = tn_arr_new(1, 8, 116433879201);
#else
tn_arr * t_22 = tn_arr_new(1, 4, 116433879201);
#endif
((tn_str * *)t_22->p)[0] = t_18;
int32_t t_23 = f__find_people_walk(v5, t_22);
v10 = t_23;
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 110,101,99,107,95,48,49,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_25 = tn_arr_new(1, 8, 116433879202);
#else
tn_arr * t_25 = tn_arr_new(1, 4, 116433879202);
#endif
((tn_str * *)t_25->p)[0] = ((tn_str *)&s_24);
int32_t t_26 = f__find_people_walk(v5, t_25);
v11 = t_26;
static const struct { int32_t len; char d[8]; } s_27 = { 7, { 110,101,99,107,95,48,50,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_28 = tn_arr_new(1, 8, 116433879203);
#else
tn_arr * t_28 = tn_arr_new(1, 4, 116433879203);
#endif
((tn_str * *)t_28->p)[0] = ((tn_str *)&s_27);
int32_t t_29 = f__find_people_walk(v5, t_28);
v12 = t_29;
static const struct { int32_t len; char d[5]; } s_30 = { 4, { 104,101,97,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_31 = tn_arr_new(1, 8, 116433879204);
#else
tn_arr * t_31 = tn_arr_new(1, 4, 116433879204);
#endif
((tn_str * *)t_31->p)[0] = ((tn_str *)&s_30);
int32_t t_32 = f__find_people_walk(v5, t_31);
v13 = t_32;
tn_arr * t_33 = tn_arr_new(0, 4, 116433879205);
v14 = t_33;
static const struct { int32_t len; char d[3]; } s_34 = { 2, { 95,108,0 } };
static const struct { int32_t len; char d[3]; } s_35 = { 2, { 95,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_36 = tn_arr_new(2, 8, 116433879206);
#else
tn_arr * t_36 = tn_arr_new(2, 4, 116433879206);
#endif
((tn_str * *)t_36->p)[0] = ((tn_str *)&s_34);
((tn_str * *)t_36->p)[1] = ((tn_str *)&s_35);
tn_arr * t_37 = t_36;
tn_side sv0; tn_side_enter(&sv0);
char *m_38 = tn_mark();
for (int64_t it_37 = 0; it_37 < t_37->len; it_37++) { tn_release(m_38);
v15 = ((tn_str * *)t_37->p)[it_37];
tn_arr * t_39 = f__limbs_people_walk();
tn_arr * t_40 = t_39;
tn_side sv1; tn_side_enter(&sv1);
char *m_41 = tn_mark();
for (int64_t it_40 = 0; it_40 < t_40->len; it_40++) { tn_release(m_41);
v16 = ((tn_str * *)t_40->p)[it_40];
tn_str * t_42 = tn_concat(v16, v15);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_43 = tn_arr_new(1, 8, 116433879208);
#else
tn_arr * t_43 = tn_arr_new(1, 4, 116433879208);
#endif
((tn_str * *)t_43->p)[0] = t_42;
int32_t t_44 = f__find_people_walk(v5, t_43);
v17 = t_44;
static const struct { int32_t len; char d[10]; } s_45 = { 9, { 109,105,100,100,108,101,95,48,49,0 } };
uint8_t t_46 = ((uint8_t)tn_streq(v16, ((tn_str *)&s_45)));
if (t_46) {
t_46 = (v17 < 0);
}
if (t_46) {
static const struct { int32_t len; char d[18]; } s_47 = { 17, { 109,105,100,100,108,101,95,109,101,116,97,99,97,114,112,97,108,0 } };
tn_str * t_48 = tn_concat(((tn_str *)&s_47), v15);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_49 = tn_arr_new(1, 8, 116433879209);
#else
tn_arr * t_49 = tn_arr_new(1, 4, 116433879209);
#endif
((tn_str * *)t_49->p)[0] = t_48;
int32_t t_50 = f__find_people_walk(v5, t_49);
v17 = t_50;
}
if (__builtin_expect(v14->len == v14->cap, 0)) tn_grow_in(v14, 4, &sv0);
((int32_t *)v14->p)[v14->len++] = v17;
}
tn_release(m_41);
tn_side_exit(&sv1);
}
tn_release(m_38);
tn_side_exit(&sv0);
static const struct { int32_t len; char d[7]; } s_51 = { 6, { 98,97,108,108,95,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_52 = tn_arr_new(1, 8, 116433879213);
#else
tn_arr * t_52 = tn_arr_new(1, 4, 116433879213);
#endif
((tn_str * *)t_52->p)[0] = ((tn_str *)&s_51);
int32_t t_53 = f__find_people_walk(v5, t_52);
static const struct { int32_t len; char d[7]; } s_54 = { 6, { 98,97,108,108,95,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_55 = tn_arr_new(1, 8, 116433879213);
#else
tn_arr * t_55 = tn_arr_new(1, 4, 116433879213);
#endif
((tn_str * *)t_55->p)[0] = ((tn_str *)&s_54);
int32_t t_56 = f__find_people_walk(v5, t_55);
tn_arr * t_57 = tn_arr_new(2, 4, 116433879213);
((int32_t *)t_57->p)[0] = t_53;
((int32_t *)t_57->p)[1] = t_56;
v18 = t_57;
if ((v6 >= 0)) {
static const struct { int32_t len; char d[5]; } s_58 = { 4, { 72,105,112,115,0 } };
static const struct { int32_t len; char d[7]; } s_59 = { 6, { 83,112,105,110,101,49,0 } };
S_people_walk_WalkPart * t_60 = f__part_people_walk(((tn_str *)&s_58), v6, ((tn_str *)&s_59), v7);
v19 = t_60;
static const struct { int32_t len; char d[10]; } s_61 = { 9, { 76,101,102,116,85,112,76,101,103,0 } };
v19->f4 = ((tn_str *)&s_61);
static const struct { int32_t len; char d[11]; } s_62 = { 10, { 82,105,103,104,116,85,112,76,101,103,0 } };
v19->f5 = ((tn_str *)&s_62);
int64_t t_63 = (int64_t)5;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v14->len, 0)) tn_panic(1, 116433879218, t_63, v14->len);
int32_t t_64 = ((int32_t *)v14->p)[t_63];
v19->f6 = t_64;
int64_t t_65 = (int64_t)13;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v14->len, 0)) tn_panic(1, 116433879219, t_65, v14->len);
int32_t t_66 = ((int32_t *)v14->p)[t_65];
v19->f7 = t_66;
((void (*)(void *, S_people_walk_WalkPart *))*(void **)v4)(v4, v19);
}
if ((v9 >= 0)) {
static const struct { int32_t len; char d[10]; } s_67 = { 9, { 76,111,119,101,114,66,97,99,107,0 } };
static const struct { int32_t len; char d[6]; } s_68 = { 5, { 83,112,105,110,101,0 } };
S_people_walk_WalkPart * t_69 = f__part_people_walk(((tn_str *)&s_67), v9, ((tn_str *)&s_68), v10);
((void (*)(void *, S_people_walk_WalkPart *))*(void **)v4)(v4, t_69);
}
if ((v10 >= 0)) {
static const struct { int32_t len; char d[6]; } s_70 = { 5, { 83,112,105,110,101,0 } };
static const struct { int32_t len; char d[7]; } s_71 = { 6, { 83,112,105,110,101,49,0 } };
S_people_walk_WalkPart * t_72 = f__part_people_walk(((tn_str *)&s_70), v10, ((tn_str *)&s_71), v7);
((void (*)(void *, S_people_walk_WalkPart *))*(void **)v4)(v4, t_72);
}
if ((v7 >= 0)) {
static const struct { int32_t len; char d[7]; } s_73 = { 6, { 83,112,105,110,101,49,0 } };
static const struct { int32_t len; char d[5]; } s_74 = { 4, { 78,101,99,107,0 } };
S_people_walk_WalkPart * t_75 = f__part_people_walk(((tn_str *)&s_73), v7, ((tn_str *)&s_74), v11);
v20 = t_75;
static const struct { int32_t len; char d[8]; } s_76 = { 7, { 76,101,102,116,65,114,109,0 } };
v20->f4 = ((tn_str *)&s_76);
static const struct { int32_t len; char d[9]; } s_77 = { 8, { 82,105,103,104,116,65,114,109,0 } };
v20->f5 = ((tn_str *)&s_77);
int64_t t_78 = (int64_t)1;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v14->len, 0)) tn_panic(1, 116433879228, t_78, v14->len);
int32_t t_79 = ((int32_t *)v14->p)[t_78];
v20->f6 = t_79;
int64_t t_80 = (int64_t)9;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v14->len, 0)) tn_panic(1, 116433879229, t_80, v14->len);
int32_t t_81 = ((int32_t *)v14->p)[t_80];
v20->f7 = t_81;
((void (*)(void *, S_people_walk_WalkPart *))*(void **)v4)(v4, v20);
}
if ((v11 >= 0)) {
static const struct { int32_t len; char d[5]; } s_82 = { 4, { 78,101,99,107,0 } };
static const struct { int32_t len; char d[6]; } s_83 = { 5, { 78,101,99,107,49,0 } };
int32_t t_84;
uint8_t t_85 = (v12 >= 0);
switch (t_85) {
case INT64_C(1):
{
t_84 = v12;
break;
}
default: {
t_84 = v13;
break;
}
}
S_people_walk_WalkPart * t_86 = f__part_people_walk(((tn_str *)&s_82), v11, ((tn_str *)&s_83), t_84);
((void (*)(void *, S_people_walk_WalkPart *))*(void **)v4)(v4, t_86);
}
if ((v12 >= 0)) {
static const struct { int32_t len; char d[6]; } s_87 = { 5, { 78,101,99,107,49,0 } };
static const struct { int32_t len; char d[5]; } s_88 = { 4, { 72,101,97,100,0 } };
S_people_walk_WalkPart * t_89 = f__part_people_walk(((tn_str *)&s_87), v12, ((tn_str *)&s_88), v13);
((void (*)(void *, S_people_walk_WalkPart *))*(void **)v4)(v4, t_89);
}
if ((v13 >= 0)) {
static const struct { int32_t len; char d[5]; } s_90 = { 4, { 72,101,97,100,0 } };
static const struct { int32_t len; char d[1]; } s_91 = { 0, { 0 } };
S_people_walk_WalkPart * t_92 = f__part_people_walk(((tn_str *)&s_90), v13, ((tn_str *)&s_91), (-1));
((void (*)(void *, S_people_walk_WalkPart *))*(void **)v4)(v4, t_92);
}
tn_arr * t_93 = f__limb_sources();
v21 = t_93;
tn_arr * t_94 = f__limb_aims();
v22 = t_94;
{
for (v23 = 0; v23 < 2; v23++) { 
tn_str * t_95;
uint8_t t_96 = (v23 == 0);
switch (t_96) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_97 = { 4, { 76,101,102,116,0 } };
t_95 = ((tn_str *)&s_97);
break;
}
default: {
static const struct { int32_t len; char d[6]; } s_98 = { 5, { 82,105,103,104,116,0 } };
t_95 = ((tn_str *)&s_98);
break;
}
}
v24 = t_95;
{
for (v25 = 0; v25 < 8; v25++) { 
int64_t t_99 = (((int64_t)8 * (int64_t)v23) + (int64_t)v25);
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v14->len, 0)) tn_panic(1, 116433879240, t_99, v14->len);
int32_t t_100 = ((int32_t *)v14->p)[t_99];
v26 = t_100;
uint8_t t_101 = (v25 == 4);
if (!t_101) {
t_101 = (v26 < 0);
}
if (t_101) {
continue;
}
int64_t t_102 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v21->len, 0)) tn_panic(1, 116433879242, t_102, v21->len);
tn_str * t_103 = ((tn_str * *)v21->p)[t_102];
tn_str * t_104 = tn_concat(v24, t_103);
int64_t t_105 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)v22->len, 0)) tn_panic(1, 116433879242, t_105, v22->len);
tn_str * t_106 = ((tn_str * *)v22->p)[t_105];
tn_str * t_107 = tn_concat(v24, t_106);
int32_t t_108;
uint8_t t_109 = (v25 == 7);
switch (t_109) {
case INT64_C(1):
{
int64_t t_110 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v18->len, 0)) tn_panic(1, 116433879242, t_110, v18->len);
int32_t t_111 = ((int32_t *)v18->p)[t_110];
t_108 = t_111;
break;
}
default: {
int64_t t_112 = ((((int64_t)8 * (int64_t)v23) + (int64_t)v25) + (int64_t)1);
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v14->len, 0)) tn_panic(1, 116433879242, t_112, v14->len);
int32_t t_113 = ((int32_t *)v14->p)[t_112];
t_108 = t_113;
break;
}
}
S_people_walk_WalkPart * t_114 = f__part_people_walk(t_104, v26, t_107, t_108);
((void (*)(void *, S_people_walk_WalkPart *))*(void **)v4)(v4, t_114);
}

}

int64_t t_115 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)v18->len, 0)) tn_panic(1, 116433879244, t_115, v18->len);
int32_t t_116 = ((int32_t *)v18->p)[t_115];
if ((t_116 >= 0)) {
static const struct { int32_t len; char d[8]; } s_117 = { 7, { 84,111,101,66,97,115,101,0 } };
tn_str * t_118 = tn_concat(v24, ((tn_str *)&s_117));
int64_t t_119 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v18->len, 0)) tn_panic(1, 116433879244, t_119, v18->len);
int32_t t_120 = ((int32_t *)v18->p)[t_119];
static const struct { int32_t len; char d[1]; } s_121 = { 0, { 0 } };
S_people_walk_WalkPart * t_122 = f__part_people_walk(t_118, t_120, ((tn_str *)&s_121), (-1));
((void (*)(void *, S_people_walk_WalkPart *))*(void **)v4)(v4, t_122);
}
}

}

int64_t t_123 = (int64_t)0;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)v3->len, 0)) tn_panic(1, 116433879246, t_123, v3->len);
((int32_t *)v3->p)[t_123] = v6;
int64_t l_124 = v3->len; void *d_124 = v3->p;
int64_t l_125 = v14->len; void *d_125 = v14->p;
int64_t l_126 = v18->len; void *d_126 = v18->p;
{
for (v27 = 0; v27 < 2; v27++) { 
int64_t t_127 = 1;
int64_t t_128 = 4;
int64_t t_129 = v27;
int64_t t_130 = t_128 * t_129;
int64_t t_131 = t_127 + t_130;
int64_t t_132 = INT64_C(0) + t_131;
int64_t t_133 = 8;
int64_t t_134 = v27;
int64_t t_135 = t_133 * t_134;
int64_t t_136 = 5;
int64_t t_137 = t_135 + t_136;
int64_t t_138 = INT64_C(0) + t_137;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_132, 0, 3, l_124) && tn_fits(t_138, 0, 3, l_125), 1), 1, 1.0)) {
for (v28 = 0; v28 < 3; v28++) { 
int64_t t_139 = (((int64_t)1 + ((int64_t)4 * (int64_t)v27)) + (int64_t)v28);
int32_t t_140 = ((int32_t *)d_125)[((((int64_t)8 * (int64_t)v27) + (int64_t)5) + (int64_t)v28)];
((int32_t *)d_124)[t_139] = t_140;
}
} else {
for (v28 = 0; v28 < 3; v28++) { 
int64_t t_141 = (((int64_t)1 + ((int64_t)4 * (int64_t)v27)) + (int64_t)v28);
int64_t t_142 = ((((int64_t)8 * (int64_t)v27) + (int64_t)5) + (int64_t)v28);
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_125, 0)) tn_panic(1, 116433879248, t_142, l_125);
int32_t t_143 = ((int32_t *)d_125)[t_142];
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)l_124, 0)) tn_panic(1, 116433879248, t_141, l_124);
((int32_t *)d_124)[t_141] = t_143;
}

}

int64_t t_144 = ((int64_t)4 + ((int64_t)4 * (int64_t)v27));
int64_t t_145 = (int64_t)v27;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)l_126, 0)) tn_panic(1, 116433879249, t_145, l_126);
int32_t t_146 = ((int32_t *)d_126)[t_145];
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)l_124, 0)) tn_panic(1, 116433879249, t_144, l_124);
((int32_t *)d_124)[t_144] = t_146;
}

}

int64_t t_147 = (int64_t)9;
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)v3->len, 0)) tn_panic(1, 116433879251, t_147, v3->len);
((int32_t *)v3->p)[t_147] = v9;
int64_t t_148 = (int64_t)10;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)v3->len, 0)) tn_panic(1, 116433879252, t_148, v3->len);
((int32_t *)v3->p)[t_148] = v7;
int64_t t_149 = (int64_t)11;
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)v3->len, 0)) tn_panic(1, 116433879253, t_149, v3->len);
((int32_t *)v3->p)[t_149] = v11;
int64_t t_150 = (int64_t)12;
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)v3->len, 0)) tn_panic(1, 116433879254, t_150, v3->len);
((int32_t *)v3->p)[t_150] = v13;
int64_t t_151 = (int64_t)13;
int64_t t_152 = (int64_t)0;
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)v14->len, 0)) tn_panic(1, 116433879255, t_152, v14->len);
int32_t t_153 = ((int32_t *)v14->p)[t_152];
if (__builtin_expect((uint64_t)t_151 >= (uint64_t)v3->len, 0)) tn_panic(1, 116433879255, t_151, v3->len);
((int32_t *)v3->p)[t_151] = t_153;
int64_t t_154 = (int64_t)14;
int64_t t_155 = (int64_t)8;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v14->len, 0)) tn_panic(1, 116433879256, t_155, v14->len);
int32_t t_156 = ((int32_t *)v14->p)[t_155];
if (__builtin_expect((uint64_t)t_154 >= (uint64_t)v3->len, 0)) tn_panic(1, 116433879256, t_154, v3->len);
((int32_t *)v3->p)[t_154] = t_156;
tn_arr * t_157 = tn_arr_new(7, 4, 116433879257);
((int32_t *)t_157->p)[0] = 0;
((int32_t *)t_157->p)[1] = 1;
((int32_t *)t_157->p)[2] = 2;
((int32_t *)t_157->p)[3] = 3;
((int32_t *)t_157->p)[4] = 5;
((int32_t *)t_157->p)[5] = 6;
((int32_t *)t_157->p)[6] = 7;
tn_arr * t_158 = t_157;
int32_t t_159 = t_158->len;
int64_t l_160 = v3->len; void *d_160 = v3->p;
for (int64_t it_158 = 0; it_158 < t_159; it_158++) { 
v29 = ((int32_t *)t_158->p)[it_158];
int64_t t_161 = (int64_t)v29;
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)l_160, 0)) tn_panic(1, 116433879258, t_161, l_160);
int32_t t_162 = ((int32_t *)d_160)[t_161];
if ((t_162 < 0)) {
return 0;
}
}


return 1;
}
static inline uint8_t f__same_rest(S_pose_Row v0, S_pose_Row v1) {
S_vec3 v2;
uint8_t v3;
S_vec3 t_1 = v0.f0;
S_vec3 t_2 = v1.f0;
S_vec3 t_3 = f_shader_sub_vec3_vec3(t_1, t_2);
v2 = t_3;
float t_4 = f_shader_fn_dot_vec3_vec3(v2, v2);
float t_5 = sqrtf(t_4);
S_vec3 t_6 = v0.f0;
S_vec3 t_7 = v0.f0;
float t_8 = f_shader_fn_dot_vec3_vec3(t_6, t_7);
float t_9 = sqrtf(t_8);
v3 = ((uint8_t)tn_lt_f32(t_5, ((0.0001f) * ((1.0f) + t_9))));
uint8_t t_10 = v3;
if (t_10) {
S_vec4 t_11 = v0.f1;
S_vec4 t_12 = v1.f1;
float t_13 = f_shader_fn_dot_vec4_vec4(t_11, t_12);
float t_14 = fabsf(t_13);
float t_15 = (t_14 - (1.0f));
float t_16 = fabsf(t_15);
t_10 = (t_16 < (1e-5f));
}
return t_10;
}
static inline uint8_t f_twins(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6) {
tn_map * v7;
int32_t v8;
tn_str * v9;
int32_t v10;
tn_str * v11;
char *mark = tn_mark();
tn_map * t_1 = tn_map_new(0);
v7 = t_1;
tn_arr * t_2 = f__members_people_walk(v1, v3);
tn_arr * t_3 = t_2;
int32_t t_4 = t_3->len;
int64_t l_5 = v0->len; void *d_5 = v0->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { tn_release(m_6);
v8 = ((int32_t *)t_3->p)[it_3];
int64_t t_7 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 116433879274, t_7, l_5);
tn_str * t_8 = ((tn_str * *)d_5)[t_7];
tn_str * t_9 = f_own_name(t_8);
v9 = t_9;
uint8_t t_10 = tn_map_find(v7, (int64_t)v9, 1) != 0;
if ((!t_10)) {
*(int32_t *)tn_map_put_in(v7, (int64_t)v9, 1, &sv0) = v8;
}
}
tn_release(m_6);
tn_side_exit(&sv0);
int32_t t_11 = v5->len;
int32_t t_12 = t_11;
int64_t l_13 = v5->len; void *d_13 = v5->p;
int64_t l_14 = v6->len; void *d_14 = v6->p;
int64_t l_15 = v0->len; void *d_15 = v0->p;
int64_t l_16 = v2->len; void *d_16 = v2->p;
char *m_17 = tn_mark();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_12, l_13) && tn_fits(INT64_C(0), 0, t_12, l_14), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_12; v10++) { tn_release(m_17);
int32_t t_18 = ((int32_t *)d_13)[(int64_t)v10];
if ((t_18 == v4)) {
int64_t t_19 = (int64_t)v10;
((int32_t *)d_14)[t_19] = v3;
continue;
}
int32_t t_20 = ((int32_t *)d_13)[(int64_t)v10];
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_15, 0)) tn_panic(1, 116433879282, t_21, l_15);
tn_str * t_22 = ((tn_str * *)d_15)[t_21];
tn_str * t_23 = f_own_name(t_22);
v11 = t_23;
uint8_t t_24 = tn_map_find(v7, (int64_t)v11, 1) != 0;
if ((!t_24)) {
uint8_t t_25 = 0;
tn_release(mark); return t_25;
}
int64_t t_26 = (int64_t)v10;
int32_t t_27 = *(int32_t *)tn_map_at(v7, (int64_t)v11, 1, 116433879284);
((int32_t *)d_14)[t_26] = t_27;
int32_t t_28 = *(int32_t *)tn_map_at(v7, (int64_t)v11, 1, 116433879285);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_16, 0)) tn_panic(1, 116433879285, t_29, l_16);
S_pose_Row t_30 = ((S_pose_Row *)d_16)[t_29];
int32_t t_31 = ((int32_t *)d_13)[(int64_t)v10];
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_16, 0)) tn_panic(1, 116433879285, t_32, l_16);
S_pose_Row t_33 = ((S_pose_Row *)d_16)[t_32];
uint8_t t_34 = f__same_rest(t_30, t_33);
if ((!t_34)) {
uint8_t t_35 = 0;
tn_release(mark); return t_35;
}
}
} else {
for (v10 = 0; v10 < t_12; v10++) { tn_release(m_17);
int64_t t_36 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_13, 0)) tn_panic(1, 116433879278, t_36, l_13);
int32_t t_37 = ((int32_t *)d_13)[t_36];
if ((t_37 == v4)) {
int64_t t_38 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_14, 0)) tn_panic(1, 116433879279, t_38, l_14);
((int32_t *)d_14)[t_38] = v3;
continue;
}
int64_t t_39 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_13, 0)) tn_panic(1, 116433879282, t_39, l_13);
int32_t t_40 = ((int32_t *)d_13)[t_39];
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_15, 0)) tn_panic(1, 116433879282, t_41, l_15);
tn_str * t_42 = ((tn_str * *)d_15)[t_41];
tn_str * t_43 = f_own_name(t_42);
v11 = t_43;
uint8_t t_44 = tn_map_find(v7, (int64_t)v11, 1) != 0;
if ((!t_44)) {
uint8_t t_45 = 0;
tn_release(mark); return t_45;
}
int64_t t_46 = (int64_t)v10;
int32_t t_47 = *(int32_t *)tn_map_at(v7, (int64_t)v11, 1, 116433879284);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_14, 0)) tn_panic(1, 116433879284, t_46, l_14);
((int32_t *)d_14)[t_46] = t_47;
int32_t t_48 = *(int32_t *)tn_map_at(v7, (int64_t)v11, 1, 116433879285);
int64_t t_49 = (int64_t)t_48;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_16, 0)) tn_panic(1, 116433879285, t_49, l_16);
S_pose_Row t_50 = ((S_pose_Row *)d_16)[t_49];
int64_t t_51 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_13, 0)) tn_panic(1, 116433879285, t_51, l_13);
int32_t t_52 = ((int32_t *)d_13)[t_51];
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_16, 0)) tn_panic(1, 116433879285, t_53, l_16);
S_pose_Row t_54 = ((S_pose_Row *)d_16)[t_53];
uint8_t t_55 = f__same_rest(t_50, t_54);
if ((!t_55)) {
uint8_t t_56 = 0;
tn_release(mark); return t_56;
}
}
tn_release(m_17);
}

uint8_t t_57 = 1;
tn_release(mark); return t_57;
}
static __attribute__((always_inline)) inline S_mat4 f__placed_people_walk__6(S_people_walk_WalkBody * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
S_pose_Row v4;
S_mat4 v5;
if ((v3 < 0)) {
S_mat4 t_1 = f_same_model_draft();
return t_1;
}
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879300, t_2, v2->len);
uint8_t t_3 = ((tn_u8 *)v2->p)[t_2];
if ((!t_3)) {
S_pose_Pose * t_4 = v0->f1;
tn_arr * t_5 = t_4->f0;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 116433879301, t_6, t_5->len);
S_pose_Row t_7 = ((S_pose_Row *)t_5->p)[t_6];
v4 = t_7;
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 116433879302, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
S_mat4 t_11 = f__placed_people_walk(v0, v1, v2, t_10);
v5 = t_11;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879303, t_12, v1->len);
S_vec3 t_13 = v4.f0;
S_vec4 t_14 = v4.f1;
S_vec3 t_15 = v4.f2;
S_mat4 t_16 = f_local_pose(t_13, t_14, t_15);
S_mat4 t_17 = f_shader_mul_mat4_mat4(v5, t_16);
((S_mat4 *)v1->p)[t_12] = t_17;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879304, t_18, v2->len);
((tn_u8 *)v2->p)[t_18] = 1;
}
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879306, t_19, v1->len);
S_mat4 t_20 = ((S_mat4 *)v1->p)[t_19];
return t_20;
}
static __attribute__((always_inline)) inline S_mat4 f__placed_people_walk__5(S_people_walk_WalkBody * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
S_pose_Row v4;
S_mat4 v5;
if ((v3 < 0)) {
S_mat4 t_1 = f_same_model_draft();
return t_1;
}
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879300, t_2, v2->len);
uint8_t t_3 = ((tn_u8 *)v2->p)[t_2];
if ((!t_3)) {
S_pose_Pose * t_4 = v0->f1;
tn_arr * t_5 = t_4->f0;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 116433879301, t_6, t_5->len);
S_pose_Row t_7 = ((S_pose_Row *)t_5->p)[t_6];
v4 = t_7;
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 116433879302, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
S_mat4 t_11 = f__placed_people_walk__6(v0, v1, v2, t_10);
v5 = t_11;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879303, t_12, v1->len);
S_vec3 t_13 = v4.f0;
S_vec4 t_14 = v4.f1;
S_vec3 t_15 = v4.f2;
S_mat4 t_16 = f_local_pose(t_13, t_14, t_15);
S_mat4 t_17 = f_shader_mul_mat4_mat4(v5, t_16);
((S_mat4 *)v1->p)[t_12] = t_17;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879304, t_18, v2->len);
((tn_u8 *)v2->p)[t_18] = 1;
}
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879306, t_19, v1->len);
S_mat4 t_20 = ((S_mat4 *)v1->p)[t_19];
return t_20;
}
static __attribute__((always_inline)) inline S_mat4 f__placed_people_walk__4(S_people_walk_WalkBody * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
S_pose_Row v4;
S_mat4 v5;
if ((v3 < 0)) {
S_mat4 t_1 = f_same_model_draft();
return t_1;
}
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879300, t_2, v2->len);
uint8_t t_3 = ((tn_u8 *)v2->p)[t_2];
if ((!t_3)) {
S_pose_Pose * t_4 = v0->f1;
tn_arr * t_5 = t_4->f0;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 116433879301, t_6, t_5->len);
S_pose_Row t_7 = ((S_pose_Row *)t_5->p)[t_6];
v4 = t_7;
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 116433879302, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
S_mat4 t_11 = f__placed_people_walk__5(v0, v1, v2, t_10);
v5 = t_11;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879303, t_12, v1->len);
S_vec3 t_13 = v4.f0;
S_vec4 t_14 = v4.f1;
S_vec3 t_15 = v4.f2;
S_mat4 t_16 = f_local_pose(t_13, t_14, t_15);
S_mat4 t_17 = f_shader_mul_mat4_mat4(v5, t_16);
((S_mat4 *)v1->p)[t_12] = t_17;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879304, t_18, v2->len);
((tn_u8 *)v2->p)[t_18] = 1;
}
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879306, t_19, v1->len);
S_mat4 t_20 = ((S_mat4 *)v1->p)[t_19];
return t_20;
}
static __attribute__((always_inline)) inline S_mat4 f__placed_people_walk__3(S_people_walk_WalkBody * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
S_pose_Row v4;
S_mat4 v5;
if ((v3 < 0)) {
S_mat4 t_1 = f_same_model_draft();
return t_1;
}
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879300, t_2, v2->len);
uint8_t t_3 = ((tn_u8 *)v2->p)[t_2];
if ((!t_3)) {
S_pose_Pose * t_4 = v0->f1;
tn_arr * t_5 = t_4->f0;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 116433879301, t_6, t_5->len);
S_pose_Row t_7 = ((S_pose_Row *)t_5->p)[t_6];
v4 = t_7;
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 116433879302, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
S_mat4 t_11 = f__placed_people_walk__4(v0, v1, v2, t_10);
v5 = t_11;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879303, t_12, v1->len);
S_vec3 t_13 = v4.f0;
S_vec4 t_14 = v4.f1;
S_vec3 t_15 = v4.f2;
S_mat4 t_16 = f_local_pose(t_13, t_14, t_15);
S_mat4 t_17 = f_shader_mul_mat4_mat4(v5, t_16);
((S_mat4 *)v1->p)[t_12] = t_17;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879304, t_18, v2->len);
((tn_u8 *)v2->p)[t_18] = 1;
}
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879306, t_19, v1->len);
S_mat4 t_20 = ((S_mat4 *)v1->p)[t_19];
return t_20;
}
static __attribute__((always_inline)) inline S_mat4 f__placed_people_walk__2(S_people_walk_WalkBody * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
S_pose_Row v4;
S_mat4 v5;
if ((v3 < 0)) {
S_mat4 t_1 = f_same_model_draft();
return t_1;
}
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879300, t_2, v2->len);
uint8_t t_3 = ((tn_u8 *)v2->p)[t_2];
if ((!t_3)) {
S_pose_Pose * t_4 = v0->f1;
tn_arr * t_5 = t_4->f0;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 116433879301, t_6, t_5->len);
S_pose_Row t_7 = ((S_pose_Row *)t_5->p)[t_6];
v4 = t_7;
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 116433879302, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
S_mat4 t_11 = f__placed_people_walk__3(v0, v1, v2, t_10);
v5 = t_11;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879303, t_12, v1->len);
S_vec3 t_13 = v4.f0;
S_vec4 t_14 = v4.f1;
S_vec3 t_15 = v4.f2;
S_mat4 t_16 = f_local_pose(t_13, t_14, t_15);
S_mat4 t_17 = f_shader_mul_mat4_mat4(v5, t_16);
((S_mat4 *)v1->p)[t_12] = t_17;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879304, t_18, v2->len);
((tn_u8 *)v2->p)[t_18] = 1;
}
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879306, t_19, v1->len);
S_mat4 t_20 = ((S_mat4 *)v1->p)[t_19];
return t_20;
}
static __attribute__((always_inline)) inline S_mat4 f__placed_people_walk__1(S_people_walk_WalkBody * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
S_pose_Row v4;
S_mat4 v5;
if ((v3 < 0)) {
S_mat4 t_1 = f_same_model_draft();
return t_1;
}
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879300, t_2, v2->len);
uint8_t t_3 = ((tn_u8 *)v2->p)[t_2];
if ((!t_3)) {
S_pose_Pose * t_4 = v0->f1;
tn_arr * t_5 = t_4->f0;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 116433879301, t_6, t_5->len);
S_pose_Row t_7 = ((S_pose_Row *)t_5->p)[t_6];
v4 = t_7;
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 116433879302, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
S_mat4 t_11 = f__placed_people_walk__2(v0, v1, v2, t_10);
v5 = t_11;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879303, t_12, v1->len);
S_vec3 t_13 = v4.f0;
S_vec4 t_14 = v4.f1;
S_vec3 t_15 = v4.f2;
S_mat4 t_16 = f_local_pose(t_13, t_14, t_15);
S_mat4 t_17 = f_shader_mul_mat4_mat4(v5, t_16);
((S_mat4 *)v1->p)[t_12] = t_17;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879304, t_18, v2->len);
((tn_u8 *)v2->p)[t_18] = 1;
}
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879306, t_19, v1->len);
S_mat4 t_20 = ((S_mat4 *)v1->p)[t_19];
return t_20;
}
static inline S_mat4 f__placed_people_walk(S_people_walk_WalkBody * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
S_pose_Row v4;
S_mat4 v5;
if ((v3 < 0)) {
S_mat4 t_1 = f_same_model_draft();
return t_1;
}
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879300, t_2, v2->len);
uint8_t t_3 = ((tn_u8 *)v2->p)[t_2];
if ((!t_3)) {
S_pose_Pose * t_4 = v0->f1;
tn_arr * t_5 = t_4->f0;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 116433879301, t_6, t_5->len);
S_pose_Row t_7 = ((S_pose_Row *)t_5->p)[t_6];
v4 = t_7;
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 116433879302, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
S_mat4 t_11 = f__placed_people_walk__1(v0, v1, v2, t_10);
v5 = t_11;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879303, t_12, v1->len);
S_vec3 t_13 = v4.f0;
S_vec4 t_14 = v4.f1;
S_vec3 t_15 = v4.f2;
S_mat4 t_16 = f_local_pose(t_13, t_14, t_15);
S_mat4 t_17 = f_shader_mul_mat4_mat4(v5, t_16);
((S_mat4 *)v1->p)[t_12] = t_17;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 116433879304, t_18, v2->len);
((tn_u8 *)v2->p)[t_18] = 1;
}
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 116433879306, t_19, v1->len);
S_mat4 t_20 = ((S_mat4 *)v1->p)[t_19];
return t_20;
}
static tn_arr * f_beside_people_walk(S_people_walk_WalkBody * v0, int32_t v1, int32_t v2, tn_arr * v3, S_pose_ClipNumbers * v4, float v5, tn_arr * v6, tn_arr * v7) {
tn_map * v8;
int32_t v9;
tn_str * v10;
tn_arr * v11;
tn_arr * v12;
tn_arr * v13;
int32_t v14;
tn_str * v15;
int32_t v16;
tn_arr * v17;
int32_t v18;
int32_t v19;
tn_arr * v20;
int32_t v21;
int32_t v22;
int32_t v23;
S_pose_Row v24;
S_pose_Pose * v25;
S_mat4 v26;
tn_arr * v27;
S_mat4 v28;
tn_arr * v29;
tn_arr * v30;
tn_arr * v31;
int32_t v32;
int32_t v33;
int32_t v34;
int32_t v35;
S_mat4 v36;
S_mat4 v37;
S_vec4 v38;
int32_t v39;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_map * t_1 = tn_map_new(0);
v8 = t_1;
tn_arr * t_2 = v0->f2;
tn_arr * t_3 = f__members_people_walk(t_2, v2);
tn_arr * t_4 = t_3;
int32_t t_5 = t_4->len;
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { tn_release(m_6);
v9 = ((int32_t *)t_4->p)[it_4];
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 116433879315, t_8, t_7->len);
tn_str * t_9 = ((tn_str * *)t_7->p)[t_8];
tn_str * t_10 = f_own_name(t_9);
v10 = t_10;
uint8_t t_11 = tn_map_find(v8, (int64_t)v10, 1) != 0;
if ((!t_11)) {
*(int32_t *)tn_map_put_in(v8, (int64_t)v10, 1, &sv0) = v9;
}
}
tn_release(m_6);
tn_side_exit(&sv0);
tn_arr * t_12 = tn_arr_new(0, 4, 116433879318);
v11 = t_12;
tn_arr * t_13 = v0->f0;
int32_t t_14 = t_13->len;
tn_arr * t_15 = tn_arr_fill(t_14, &(int32_t){ (-1) }, 4, 116433879319);
v12 = t_15;
tn_arr * t_16 = v0->f0;
int32_t t_17 = t_16->len;
tn_arr * t_18 = tn_arr_fill(t_17, &(int32_t){ 0 }, 4, 116433879320);
v13 = t_18;
tn_arr * t_19 = v0->f2;
tn_arr * t_20 = f__members_people_walk(t_19, v1);
tn_arr * t_21 = t_20;
tn_side sv1; tn_side_enter(&sv1);
char *m_22 = tn_mark();
for (int64_t it_21 = 0; it_21 < t_21->len; it_21++) { tn_release(m_22);
v14 = ((int32_t *)t_21->p)[it_21];
tn_arr * t_23 = v0->f0;
int64_t t_24 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 116433879322, t_24, t_23->len);
tn_str * t_25 = ((tn_str * *)t_23->p)[t_24];
tn_str * t_26 = f_own_name(t_25);
v15 = t_26;
uint8_t t_27 = tn_map_find(v8, (int64_t)v15, 1) != 0;
if (t_27) {
int64_t t_28 = (int64_t)v14;
int32_t t_29 = *(int32_t *)tn_map_at(v8, (int64_t)v15, 1, 116433879323);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v12->len, 0)) tn_panic(1, 116433879323, t_28, v12->len);
((int32_t *)v12->p)[t_28] = t_29;
}
if ((v14 == v1)) {
int64_t t_30 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v12->len, 0)) tn_panic(1, 116433879324, t_30, v12->len);
((int32_t *)v12->p)[t_30] = v2;
}
int64_t t_31 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v12->len, 0)) tn_panic(1, 116433879325, t_31, v12->len);
int32_t t_32 = ((int32_t *)v12->p)[t_31];
if ((t_32 < 0)) {
continue;
}
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow_in(v11, 4, &sv1);
((int32_t *)v11->p)[v11->len++] = v14;
tn_arr * t_33 = v0->f2;
int64_t t_34 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 116433879327, t_34, t_33->len);
int32_t t_35 = ((int32_t *)t_33->p)[t_34];
v16 = t_35;
int64_t l_36 = v13->len; void *d_36 = v13->p;
for (;;) { 
if (!(v16 >= 0)) break;
int64_t t_37 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_36, 0)) tn_panic(1, 116433879329, t_37, l_36);
int32_t t_38 = ((int32_t *)d_36)[t_37];
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 1, &t_39), 0)) tn_panic(217, 116433879329, 0, 0);
((int32_t *)d_36)[t_37] = t_39;
tn_arr * t_40 = v0->f2;
int64_t t_41 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 116433879330, t_41, t_40->len);
int32_t t_42 = ((int32_t *)t_40->p)[t_41];
v16 = t_42;
}


}
tn_release(m_22);
tn_side_exit(&sv1);
tn_arr * t_43 = tn_arr_new(0, 4, 116433879333);
v17 = t_43;
int32_t t_44 = v11->len;
if ((t_44 < 2)) {
return v17;
}
tn_arr *x_45 = v11;
int64_t n_45 = x_45->len;
int32_t *p_45 = x_45->p;
tn_arr *t_45 = tn_arr_new(n_45, 4, 116433879335);
int32_t *o_45 = t_45->p;
struct c_mesh_reduce_128 c_mesh_reduce_128 = { p_45, o_45, v13 };
if (tn_par(w_mesh_reduce_127, &c_mesh_reduce_128, sizeof c_mesh_reduce_128, n_45, 6, 0)) {
} else {
for (int64_t i_45 = 0; i_45 < n_45; i_45++) {
v18 = p_45[i_45];
int64_t t_46 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v13->len, 0)) tn_panic(1, 116433879335, t_46, v13->len);
int32_t t_47 = ((int32_t *)v13->p)[t_46];
o_45[i_45] = t_47;
}
}
tn_sort_keys(x_45, 4, t_45, 4);
int32_t t_48 = v11->len;
int32_t t_49 = t_48;
int64_t l_50 = v7->len; void *d_50 = v7->p;
int64_t l_51 = v11->len; void *d_51 = v11->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_49, l_50) && tn_fits(INT64_C(0), 0, t_49, l_51), 1), 1, 1.0)) {
for (v19 = 0; v19 < t_49; v19++) { 
int64_t t_52 = (int64_t)v19;
int32_t t_53 = ((int32_t *)d_51)[(int64_t)v19];
((int32_t *)d_50)[t_52] = t_53;
}
} else {
for (v19 = 0; v19 < t_49; v19++) { 
int64_t t_54 = (int64_t)v19;
int64_t t_55 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_51, 0)) tn_panic(1, 116433879336, t_55, l_51);
int32_t t_56 = ((int32_t *)d_51)[t_55];
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_50, 0)) tn_panic(1, 116433879336, t_54, l_50);
((int32_t *)d_50)[t_54] = t_56;
}

}

tn_arr * t_57 = tn_arr_new(0, sizeof(S_mat4), 116433879337);
v20 = t_57;
tn_arr * t_58 = v11;
for (int64_t it_58 = 0; it_58 < t_58->len; it_58++) { 
v21 = ((int32_t *)t_58->p)[it_58];
tn_arr * t_59 = v0->f4;
int64_t t_60 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v12->len, 0)) tn_panic(1, 116433879338, t_60, v12->len);
int32_t t_61 = ((int32_t *)v12->p)[t_60];
int64_t t_62 = (int64_t)t_61;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_59->len, 0)) tn_panic(1, 116433879338, t_62, t_59->len);
S_mat4 t_63 = ((S_mat4 *)t_59->p)[t_62];
S_mat4 t_64 = f_inverse_model_draft(t_63);
if (__builtin_expect(v20->len == v20->cap, 0)) tn_grow(v20, sizeof(S_mat4));
((S_mat4 *)v20->p)[v20->len++] = t_64;
}


int32_t t_65 = v6->len;
v22 = t_65;
int32_t t_66 = v11->len;
int32_t t_67; if (__builtin_expect(__builtin_mul_overflow(t_66, v22, &t_67), 0)) tn_panic(217, 116433879340, 0, 0);
int32_t t_68; if (__builtin_expect(__builtin_mul_overflow(t_67, 7, &t_68), 0)) tn_panic(217, 116433879340, 0, 0);
int32_t t_69 = t_68;
{
for (v23 = 0; v23 < t_69; v23++) { 
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, 4);
((float *)v17->p)[v17->len++] = (0.0f);
}

}

S_pose_Pose * t_70 = v0->f1;
tn_arr * t_71 = t_70->f0;
tn_arr *x_72 = t_71;
int64_t n_72 = x_72->len;
S_pose_Row *p_72 = x_72->p;
tn_arr *t_72 = tn_arr_new(n_72, sizeof(S_pose_Row), 116433879341);
S_pose_Row *o_72 = t_72->p;
struct c_mesh_reduce_129 c_mesh_reduce_129 = { p_72, o_72 };
if (tn_par(w_mesh_reduce_128, &c_mesh_reduce_129, sizeof c_mesh_reduce_129, n_72, 4, 0)) {
} else {
for (int64_t i_72 = 0; i_72 < n_72; i_72++) {
v24 = p_72[i_72];
o_72[i_72] = v24;
}
}
tn_arr * t_73 = tn_arr_new(0, 4, 116433879341);
S_pose_Pose * t_74 = tn_alloc(sizeof(S_pose_Pose));
t_74->f0 = t_72;
t_74->f1 = t_73;
v25 = t_74;
tn_arr * t_75 = v0->f4;
tn_arr *x_76 = t_75;
int64_t n_76 = x_76->len;
S_mat4 *p_76 = x_76->p;
tn_arr *t_76 = tn_arr_new(n_76, sizeof(S_mat4), 116433879342);
S_mat4 *o_76 = t_76->p;
struct c_mesh_reduce_130 c_mesh_reduce_130 = { p_76, o_76 };
if (tn_par(w_mesh_reduce_129, &c_mesh_reduce_130, sizeof c_mesh_reduce_130, n_76, 4, 0)) {
} else {
for (int64_t i_76 = 0; i_76 < n_76; i_76++) {
v26 = p_76[i_76];
o_76[i_76] = v26;
}
}
v27 = t_76;
tn_arr * t_77 = v0->f4;
tn_arr *x_78 = t_77;
int64_t n_78 = x_78->len;
S_mat4 *p_78 = x_78->p;
tn_arr *t_78 = tn_arr_new(n_78, sizeof(S_mat4), 116433879343);
S_mat4 *o_78 = t_78->p;
struct c_mesh_reduce_131 c_mesh_reduce_131 = { p_78, o_78 };
if (tn_par(w_mesh_reduce_130, &c_mesh_reduce_131, sizeof c_mesh_reduce_131, n_78, 4, 0)) {
} else {
for (int64_t i_78 = 0; i_78 < n_78; i_78++) {
v28 = p_78[i_78];
o_78[i_78] = v28;
}
}
v29 = t_78;
tn_arr * t_79 = v0->f0;
int32_t t_80 = t_79->len;
tn_arr * t_81 = tn_arr_fill(t_80, &(uint8_t){ 0 }, 1, 116433879344);
v30 = t_81;
tn_arr * t_82 = tn_arr_new(0, 1, 116433879345);
v31 = t_82;
int32_t t_83 = v22;
int64_t l_84 = v6->len; void *d_84 = v6->p;
int64_t l_85 = v30->len; void *d_85 = v30->p;
int64_t l_86 = v11->len; void *d_86 = v11->p;
int64_t l_87 = v12->len; void *d_87 = v12->p;
int64_t l_88 = v27->len; void *d_88 = v27->p;
int64_t l_89 = v20->len; void *d_89 = v20->p;
int64_t l_90 = v29->len; void *d_90 = v29->p;
int64_t l_91 = v17->len; void *d_91 = v17->p;
{
for (v32 = 0; v32 < t_83; v32++) { 
tn_arr * t_92 = v25->f0;
S_pose_Pose * t_93 = v0->f1;
tn_arr * t_94 = t_93->f0;
f_rest_pose(t_92, t_94);
int64_t t_95 = (int64_t)v32;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)l_84, 0)) tn_panic(1, 116433879348, t_95, l_84);
float t_96 = ((float *)d_84)[t_95];
float t_97 = tn_min_f32(t_96, v5);
tn_ks = ks; tn_ksd = 0;
f_sample_pose(v25, v3, v4, t_97, (1.0f), v31);
tn_arr * t_98 = v25->f0;
tn_arr * t_99 = v0->f2;
tn_arr * t_100 = v0->f3;
f_place_pose(t_98, t_99, t_100, v27);
int32_t t_101 = v30->len;
int32_t t_102 = t_101;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_102, l_85), 1), 1, 1.0)) {
for (v33 = 0; v33 < t_102; v33++) { 
int64_t t_103 = (int64_t)v33;
((tn_u8 *)d_85)[t_103] = 0;
}
} else {
for (v33 = 0; v33 < t_102; v33++) { 
int64_t t_104 = (int64_t)v33;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)l_85, 0)) tn_panic(1, 116433879350, t_104, l_85);
((tn_u8 *)d_85)[t_104] = 0;
}

}

int32_t t_105 = v11->len;
int32_t t_106 = t_105;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_106, l_86) && tn_fits(INT64_C(0), 0, t_106, l_89), 1), 1, 1.0)) {
for (v34 = 0; v34 < t_106; v34++) { 
int32_t t_107 = ((int32_t *)d_86)[(int64_t)v34];
v35 = t_107;
int64_t t_108 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)l_87, 0)) tn_panic(1, 116433879353, t_108, l_87);
int32_t t_109 = ((int32_t *)d_87)[t_108];
int64_t t_110 = (int64_t)t_109;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_88, 0)) tn_panic(1, 116433879353, t_110, l_88);
S_mat4 t_111 = ((S_mat4 *)d_88)[t_110];
S_mat4 t_112 = ((S_mat4 *)d_89)[(int64_t)v34];
S_mat4 t_113 = f_shader_mul_mat4_mat4(t_111, t_112);
tn_arr * t_114 = v0->f4;
int64_t t_115 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)t_114->len, 0)) tn_panic(1, 116433879353, t_115, t_114->len);
S_mat4 t_116 = ((S_mat4 *)t_114->p)[t_115];
S_mat4 t_117 = f_shader_mul_mat4_mat4(t_113, t_116);
v36 = t_117;
tn_arr * t_118 = v0->f2;
int64_t t_119 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)t_118->len, 0)) tn_panic(1, 116433879354, t_119, t_118->len);
int32_t t_120 = ((int32_t *)t_118->p)[t_119];
S_mat4 t_121 = f__placed_people_walk(v0, v29, v30, t_120);
S_mat4 t_122 = f_inverse_model_draft(t_121);
S_mat4 t_123 = f_shader_mul_mat4_mat4(t_122, v36);
v37 = t_123;
int64_t t_124 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)l_90, 0)) tn_panic(1, 116433879355, t_124, l_90);
((S_mat4 *)d_90)[t_124] = v36;
int64_t t_125 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)l_85, 0)) tn_panic(1, 116433879356, t_125, l_85);
((tn_u8 *)d_85)[t_125] = 1;
S_vec4 t_126 = f_turn_of_pose(v37);
v38 = t_126;
int32_t t_127; if (__builtin_expect(__builtin_mul_overflow(v34, v22, &t_127), 0)) tn_panic(217, 116433879358, 0, 0);
int32_t t_128; if (__builtin_expect(__builtin_add_overflow(t_127, v32, &t_128), 0)) tn_panic(217, 116433879358, 0, 0);
int32_t t_129; if (__builtin_expect(__builtin_mul_overflow(t_128, 7, &t_129), 0)) tn_panic(217, 116433879358, 0, 0);
v39 = t_129;
int64_t t_130 = (int64_t)v39;
float t_131 = v38.f0;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879359, t_130, l_91);
((float *)d_91)[t_130] = t_131;
int32_t t_132; if (__builtin_expect(__builtin_add_overflow(v39, 1, &t_132), 0)) tn_panic(217, 116433879360, 0, 0);
int64_t t_133 = (int64_t)t_132;
float t_134 = v38.f1;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879360, t_133, l_91);
((float *)d_91)[t_133] = t_134;
int32_t t_135; if (__builtin_expect(__builtin_add_overflow(v39, 2, &t_135), 0)) tn_panic(217, 116433879361, 0, 0);
int64_t t_136 = (int64_t)t_135;
float t_137 = v38.f2;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879361, t_136, l_91);
((float *)d_91)[t_136] = t_137;
int32_t t_138; if (__builtin_expect(__builtin_add_overflow(v39, 3, &t_138), 0)) tn_panic(217, 116433879362, 0, 0);
int64_t t_139 = (int64_t)t_138;
float t_140 = v38.f3;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879362, t_139, l_91);
((float *)d_91)[t_139] = t_140;
int32_t t_141; if (__builtin_expect(__builtin_add_overflow(v39, 4, &t_141), 0)) tn_panic(217, 116433879363, 0, 0);
int64_t t_142 = (int64_t)t_141;
float t_143 = v37.f3.f0;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879363, t_142, l_91);
((float *)d_91)[t_142] = t_143;
int32_t t_144; if (__builtin_expect(__builtin_add_overflow(v39, 5, &t_144), 0)) tn_panic(217, 116433879364, 0, 0);
int64_t t_145 = (int64_t)t_144;
float t_146 = v37.f3.f1;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879364, t_145, l_91);
((float *)d_91)[t_145] = t_146;
int32_t t_147; if (__builtin_expect(__builtin_add_overflow(v39, 6, &t_147), 0)) tn_panic(217, 116433879365, 0, 0);
int64_t t_148 = (int64_t)t_147;
float t_149 = v37.f3.f2;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879365, t_148, l_91);
((float *)d_91)[t_148] = t_149;
}
} else {
for (v34 = 0; v34 < t_106; v34++) { 
int64_t t_150 = (int64_t)v34;
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)l_86, 0)) tn_panic(1, 116433879352, t_150, l_86);
int32_t t_151 = ((int32_t *)d_86)[t_150];
v35 = t_151;
int64_t t_152 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)l_87, 0)) tn_panic(1, 116433879353, t_152, l_87);
int32_t t_153 = ((int32_t *)d_87)[t_152];
int64_t t_154 = (int64_t)t_153;
if (__builtin_expect((uint64_t)t_154 >= (uint64_t)l_88, 0)) tn_panic(1, 116433879353, t_154, l_88);
S_mat4 t_155 = ((S_mat4 *)d_88)[t_154];
int64_t t_156 = (int64_t)v34;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)l_89, 0)) tn_panic(1, 116433879353, t_156, l_89);
S_mat4 t_157 = ((S_mat4 *)d_89)[t_156];
S_mat4 t_158 = f_shader_mul_mat4_mat4(t_155, t_157);
tn_arr * t_159 = v0->f4;
int64_t t_160 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)t_159->len, 0)) tn_panic(1, 116433879353, t_160, t_159->len);
S_mat4 t_161 = ((S_mat4 *)t_159->p)[t_160];
S_mat4 t_162 = f_shader_mul_mat4_mat4(t_158, t_161);
v36 = t_162;
tn_arr * t_163 = v0->f2;
int64_t t_164 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_164 >= (uint64_t)t_163->len, 0)) tn_panic(1, 116433879354, t_164, t_163->len);
int32_t t_165 = ((int32_t *)t_163->p)[t_164];
S_mat4 t_166 = f__placed_people_walk(v0, v29, v30, t_165);
S_mat4 t_167 = f_inverse_model_draft(t_166);
S_mat4 t_168 = f_shader_mul_mat4_mat4(t_167, v36);
v37 = t_168;
int64_t t_169 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_169 >= (uint64_t)l_90, 0)) tn_panic(1, 116433879355, t_169, l_90);
((S_mat4 *)d_90)[t_169] = v36;
int64_t t_170 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_170 >= (uint64_t)l_85, 0)) tn_panic(1, 116433879356, t_170, l_85);
((tn_u8 *)d_85)[t_170] = 1;
S_vec4 t_171 = f_turn_of_pose(v37);
v38 = t_171;
int32_t t_172; if (__builtin_expect(__builtin_mul_overflow(v34, v22, &t_172), 0)) tn_panic(217, 116433879358, 0, 0);
int32_t t_173; if (__builtin_expect(__builtin_add_overflow(t_172, v32, &t_173), 0)) tn_panic(217, 116433879358, 0, 0);
int32_t t_174; if (__builtin_expect(__builtin_mul_overflow(t_173, 7, &t_174), 0)) tn_panic(217, 116433879358, 0, 0);
v39 = t_174;
int64_t t_175 = (int64_t)v39;
float t_176 = v38.f0;
if (__builtin_expect((uint64_t)t_175 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879359, t_175, l_91);
((float *)d_91)[t_175] = t_176;
int32_t t_177; if (__builtin_expect(__builtin_add_overflow(v39, 1, &t_177), 0)) tn_panic(217, 116433879360, 0, 0);
int64_t t_178 = (int64_t)t_177;
float t_179 = v38.f1;
if (__builtin_expect((uint64_t)t_178 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879360, t_178, l_91);
((float *)d_91)[t_178] = t_179;
int32_t t_180; if (__builtin_expect(__builtin_add_overflow(v39, 2, &t_180), 0)) tn_panic(217, 116433879361, 0, 0);
int64_t t_181 = (int64_t)t_180;
float t_182 = v38.f2;
if (__builtin_expect((uint64_t)t_181 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879361, t_181, l_91);
((float *)d_91)[t_181] = t_182;
int32_t t_183; if (__builtin_expect(__builtin_add_overflow(v39, 3, &t_183), 0)) tn_panic(217, 116433879362, 0, 0);
int64_t t_184 = (int64_t)t_183;
float t_185 = v38.f3;
if (__builtin_expect((uint64_t)t_184 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879362, t_184, l_91);
((float *)d_91)[t_184] = t_185;
int32_t t_186; if (__builtin_expect(__builtin_add_overflow(v39, 4, &t_186), 0)) tn_panic(217, 116433879363, 0, 0);
int64_t t_187 = (int64_t)t_186;
float t_188 = v37.f3.f0;
if (__builtin_expect((uint64_t)t_187 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879363, t_187, l_91);
((float *)d_91)[t_187] = t_188;
int32_t t_189; if (__builtin_expect(__builtin_add_overflow(v39, 5, &t_189), 0)) tn_panic(217, 116433879364, 0, 0);
int64_t t_190 = (int64_t)t_189;
float t_191 = v37.f3.f1;
if (__builtin_expect((uint64_t)t_190 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879364, t_190, l_91);
((float *)d_91)[t_190] = t_191;
int32_t t_192; if (__builtin_expect(__builtin_add_overflow(v39, 6, &t_192), 0)) tn_panic(217, 116433879365, 0, 0);
int64_t t_193 = (int64_t)t_192;
float t_194 = v37.f3.f2;
if (__builtin_expect((uint64_t)t_193 >= (uint64_t)l_91, 0)) tn_panic(1, 116433879365, t_193, l_91);
((float *)d_91)[t_193] = t_194;
}

}

}

}

return v17;
}
static tn_arr * f_arms(tn_arr * v0, tn_arr * v1, S_pose_ClipNumbers * v2, float v3, float v4, int32_t v5) {
tn_arr * v6;
S_pose_Row v7;
S_pose_Pose * v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
S_vec4 v12;
int32_t v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(t_1, v5, &t_2), 0)) tn_panic(217, 116433879373, 0, 0);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_2, 4, &t_3), 0)) tn_panic(217, 116433879373, 0, 0);
tn_arr * t_4 = tn_arr_fill(t_3, &(float){ (0.0f) }, 4, 116433879373);
v6 = t_4;
tn_arr *x_5 = v0;
int64_t n_5 = x_5->len;
S_pose_Row *p_5 = x_5->p;
tn_arr *t_5 = tn_arr_new(n_5, sizeof(S_pose_Row), 116433879374);
S_pose_Row *o_5 = t_5->p;
struct c_mesh_reduce_132 c_mesh_reduce_132 = { p_5, o_5 };
if (tn_par(w_mesh_reduce_131, &c_mesh_reduce_132, sizeof c_mesh_reduce_132, n_5, 4, 0)) {
} else {
for (int64_t i_5 = 0; i_5 < n_5; i_5++) {
v7 = p_5[i_5];
o_5[i_5] = v7;
}
}
tn_arr * t_6 = tn_arr_new(0, 4, 116433879374);
S_pose_Pose * t_7 = tn_alloc(sizeof(S_pose_Pose));
t_7->f0 = t_5;
t_7->f1 = t_6;
v8 = t_7;
tn_arr * t_8 = tn_arr_new(0, 1, 116433879375);
v9 = t_8;
int32_t t_9 = v5;
int64_t l_10 = v1->len; void *d_10 = v1->p;
int64_t l_11 = v6->len; void *d_11 = v6->p;
{
for (v10 = 0; v10 < t_9; v10++) { 
tn_arr * t_12 = v8->f0;
f_rest_pose(t_12, v0);
float t_13 = f_fmodf_people_walk(((((float)v10) * v4) + (0.25f)), v3);
tn_ks = ks; tn_ksd = 0;
f_sample_pose(v8, v1, v2, t_13, (1.0f), v9);
int32_t t_14 = v1->len;
int32_t t_15 = t_14;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_15, l_10), 1), 1, 1.0)) {
for (v11 = 0; v11 < t_15; v11++) { 
tn_arr * t_16 = v8->f0;
int64_t t_17 = (int64_t)v11;
int32_t t_18 = ((S_pose_ClipTrack *)d_10)[t_17].f0;
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_16->len, 0)) tn_panic(1, 116433879380, t_19, t_16->len);
S_vec4 t_20 = ((S_pose_Row *)t_16->p)[t_19].f1;
v12 = t_20;
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v11, v5, &t_21), 0)) tn_panic(217, 116433879381, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, v10, &t_22), 0)) tn_panic(217, 116433879381, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(t_22, 4, &t_23), 0)) tn_panic(217, 116433879381, 0, 0);
v13 = t_23;
int64_t t_24 = (int64_t)v13;
float t_25 = v12.f0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_11, 0)) tn_panic(1, 116433879382, t_24, l_11);
((float *)d_11)[t_24] = t_25;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v13, 1, &t_26), 0)) tn_panic(217, 116433879383, 0, 0);
int64_t t_27 = (int64_t)t_26;
float t_28 = v12.f1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_11, 0)) tn_panic(1, 116433879383, t_27, l_11);
((float *)d_11)[t_27] = t_28;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v13, 2, &t_29), 0)) tn_panic(217, 116433879384, 0, 0);
int64_t t_30 = (int64_t)t_29;
float t_31 = v12.f2;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_11, 0)) tn_panic(1, 116433879384, t_30, l_11);
((float *)d_11)[t_30] = t_31;
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v13, 3, &t_32), 0)) tn_panic(217, 116433879385, 0, 0);
int64_t t_33 = (int64_t)t_32;
float t_34 = v12.f3;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_11, 0)) tn_panic(1, 116433879385, t_33, l_11);
((float *)d_11)[t_33] = t_34;
}
} else {
for (v11 = 0; v11 < t_15; v11++) { 
tn_arr * t_35 = v8->f0;
int64_t t_36 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_10, 0)) tn_panic(1, 116433879380, t_36, l_10);
int32_t t_37 = ((S_pose_ClipTrack *)d_10)[t_36].f0;
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_35->len, 0)) tn_panic(1, 116433879380, t_38, t_35->len);
S_vec4 t_39 = ((S_pose_Row *)t_35->p)[t_38].f1;
v12 = t_39;
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(v11, v5, &t_40), 0)) tn_panic(217, 116433879381, 0, 0);
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(t_40, v10, &t_41), 0)) tn_panic(217, 116433879381, 0, 0);
int32_t t_42; if (__builtin_expect(__builtin_mul_overflow(t_41, 4, &t_42), 0)) tn_panic(217, 116433879381, 0, 0);
v13 = t_42;
int64_t t_43 = (int64_t)v13;
float t_44 = v12.f0;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_11, 0)) tn_panic(1, 116433879382, t_43, l_11);
((float *)d_11)[t_43] = t_44;
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v13, 1, &t_45), 0)) tn_panic(217, 116433879383, 0, 0);
int64_t t_46 = (int64_t)t_45;
float t_47 = v12.f1;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_11, 0)) tn_panic(1, 116433879383, t_46, l_11);
((float *)d_11)[t_46] = t_47;
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(v13, 2, &t_48), 0)) tn_panic(217, 116433879384, 0, 0);
int64_t t_49 = (int64_t)t_48;
float t_50 = v12.f2;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_11, 0)) tn_panic(1, 116433879384, t_49, l_11);
((float *)d_11)[t_49] = t_50;
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(v13, 3, &t_51), 0)) tn_panic(217, 116433879385, 0, 0);
int64_t t_52 = (int64_t)t_51;
float t_53 = v12.f3;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_11, 0)) tn_panic(1, 116433879385, t_52, l_11);
((float *)d_11)[t_52] = t_53;
}

}

}

}

return v6;
}
static inline uint8_t f__part_face_routes(float v0) {
uint8_t t_1 = (v0 >= (0.0f));
if (t_1) {
t_1 = (v0 <= (1.0f));
}
return t_1;
}
static inline uint8_t f_weights(tn_arr * v0) {
float v1;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
float *p_1 = x_1->p;
uint8_t t_1 = 1;
struct c_mesh_reduce_133 c_mesh_reduce_133 = { p_1, 0 };
if (tn_par(w_mesh_reduce_132, &c_mesh_reduce_133, sizeof c_mesh_reduce_133, n_1, 13, 1)) {
t_1 = !tn_par_any();
} else {
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v1 = p_1[i_1];
uint8_t t_2 = f__part_face_routes(v1);
if (!t_2) { t_1 = 0; break; }
}
}
return t_1;
}
static inline uint8_t f__gain_face_routes(float v0) {
uint8_t t_1 = (v0 >= (0.0f));
if (t_1) {
t_1 = (v0 <= (4.0f));
}
return t_1;
}
static inline uint8_t f_fault_face_routes(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_map * v3;
S_face_routes_FaceRoute v4;
int32_t v5;
int32_t v6;
char *mark = tn_mark();
tn_map * t_1 = tn_map_new(0);
v3 = t_1;
tn_arr * t_2 = v0;
int32_t t_3 = t_2->len;
int64_t l_4 = v1->len; void *d_4 = v1->p;
int64_t l_5 = v2->len; void *d_5 = v2->p;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { 
v4 = ((S_face_routes_FaceRoute *)t_2->p)[it_2];
int32_t t_6 = v4.f0;
uint8_t t_7 = (t_6 < 0);
if (!t_7) {
int32_t t_8 = v4.f0;
t_7 = (t_8 >= 52);
}
if (t_7) {
uint8_t t_9 = 1;
tn_release(mark); return t_9;
}
int32_t t_10 = v4.f1;
uint8_t t_11 = (t_10 < 0);
if (!t_11) {
int32_t t_12 = v4.f1;
int32_t t_13 = v1->len;
t_11 = (t_12 >= t_13);
}
if (t_11) {
uint8_t t_14 = 2;
tn_release(mark); return t_14;
}
int32_t t_15 = v4.f2;
uint8_t t_16 = (t_15 < 0);
if (!t_16) {
int32_t t_17 = v4.f2;
t_16 = (t_17 >= 64);
}
if (t_16) {
uint8_t t_18 = 3;
tn_release(mark); return t_18;
}
float t_19 = v4.f3;
uint8_t t_20 = f__gain_face_routes(t_19);
if ((!t_20)) {
uint8_t t_21 = 4;
tn_release(mark); return t_21;
}
int32_t t_22 = v4.f1;
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 55515807780, t_23, l_4);
int32_t t_24 = ((int32_t *)d_4)[t_23];
v5 = t_24;
uint8_t t_25 = (v5 < 0);
if (!t_25) {
int32_t t_26 = v2->len;
t_25 = (v5 >= t_26);
}
if (t_25) {
uint8_t t_27 = 5;
tn_release(mark); return t_27;
}
int32_t t_28 = v4.f2;
int64_t t_29 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_5, 0)) tn_panic(1, 55515807782, t_29, l_5);
int32_t t_30 = ((int32_t *)d_5)[t_29];
if ((t_28 >= t_30)) {
uint8_t t_31 = 6;
tn_release(mark); return t_31;
}
int32_t t_32 = v4.f1;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(t_32, 64, &t_33), 0)) tn_panic(217, 55515807783, 0, 0);
int32_t t_34 = v4.f2;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_33, t_34, &t_35), 0)) tn_panic(217, 55515807783, 0, 0);
v6 = t_35;
uint8_t t_36 = tn_map_find(v3, (int64_t)v6, 0) != 0;
if (t_36) {
uint8_t t_37 = 7;
tn_release(mark); return t_37;
}
*(uint8_t *)tn_map_put(v3, (int64_t)v6, 0) = 1;
}


uint8_t t_38 = 0;
tn_release(mark); return t_38;
}
static inline uint8_t f_usable_face_routes(int32_t v0, float v1) {
uint8_t t_1;
uint8_t t_2 = (v0 < 0);
if (!t_2) {
t_2 = (v0 >= 52);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 1;
break;
}
default: {
uint8_t t_4;
uint8_t t_5 = f__gain_face_routes(v1);
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = 0;
break;
}
default: {
t_4 = 4;
break;
}
}
t_1 = t_4;
break;
}
}
return t_1;
}
static inline uint8_t f_bend(tn_arr * v0, tn_arr * v1, tn_arr * v2, float v3, uint8_t v4) {
S_face_routes_FaceRoute v5;
float v6;
float v7;
S_face_routes_FaceRoute v8;
int32_t v9;
float v10;
float v11;
uint8_t t_1 = f__part_face_routes(v3);
if ((!t_1)) {
return 0;
}
tn_arr * t_2 = v0;
int32_t t_3 = t_2->len;
int64_t l_4 = v1->len; void *d_4 = v1->p;
int64_t l_5 = v2->len; void *d_5 = v2->p;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { 
v5 = ((S_face_routes_FaceRoute *)t_2->p)[it_2];
int32_t t_6 = v5.f0;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_4, 0)) tn_panic(1, 55515807796, t_7, l_4);
float t_8 = ((float *)d_4)[t_7];
v6 = t_8;
int32_t t_9 = v5.f1;
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(t_9, 74, &t_10), 0)) tn_panic(217, 55515807797, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 10, &t_11), 0)) tn_panic(217, 55515807797, 0, 0);
int32_t t_12 = v5.f2;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_11, t_12, &t_13), 0)) tn_panic(217, 55515807797, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_5, 0)) tn_panic(1, 55515807797, t_14, l_5);
float t_15 = ((float *)d_5)[t_14];
v7 = t_15;
uint8_t t_16 = ((v6 - v6) != (0.0f));
if (!t_16) {
t_16 = ((v7 - v7) != (0.0f));
}
if (t_16) {
return 0;
}
}


tn_arr * t_17 = v0;
int32_t t_18 = t_17->len;
int64_t l_19 = v2->len; void *d_19 = v2->p;
int64_t l_20 = v1->len; void *d_20 = v1->p;
for (int64_t it_17 = 0; it_17 < t_18; it_17++) { 
v8 = ((S_face_routes_FaceRoute *)t_17->p)[it_17];
int32_t t_21 = v8.f1;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(t_21, 74, &t_22), 0)) tn_panic(217, 55515807801, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, 10, &t_23), 0)) tn_panic(217, 55515807801, 0, 0);
int32_t t_24 = v8.f2;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_23, t_24, &t_25), 0)) tn_panic(217, 55515807801, 0, 0);
v9 = t_25;
int64_t t_26 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_19, 0)) tn_panic(1, 55515807802, t_26, l_19);
float t_27 = ((float *)d_19)[t_26];
v10 = t_27;
int32_t t_28 = v8.f0;
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_20, 0)) tn_panic(1, 55515807803, t_29, l_20);
float t_30 = ((float *)d_20)[t_29];
float t_31 = v8.f3;
float t_32 = f_shader_fn_clamp_float_float_float((t_30 * t_31), (0.0f), (1.0f));
v11 = t_32;
int64_t t_33 = (int64_t)v9;
float t_34;
uint8_t t_35 = v4;
switch (t_35) {
case INT64_C(1):
{
float t_36 = f_shader_fn_clamp_float_float_float((v10 + (v11 * v3)), (0.0f), (1.0f));
t_34 = t_36;
break;
}
default: {
t_34 = (v10 + ((v11 - v10) * v3));
break;
}
}
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_19, 0)) tn_panic(1, 55515807804, t_33, l_19);
((float *)d_19)[t_33] = t_34;
}


return 1;
}
static inline uint8_t f_weigh(tn_arr * v0, tn_arr * v1, float v2, tn_arr * v3) {
S_face_routes_FaceRoute v4;
int32_t v5;
S_face_routes_FaceRoute v6;
uint8_t t_1 = f__part_face_routes(v2);
if ((!t_1)) {
return 0;
}
tn_arr * t_2 = v0;
int32_t t_3 = t_2->len;
int64_t l_4 = v1->len; void *d_4 = v1->p;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { 
v4 = ((S_face_routes_FaceRoute *)t_2->p)[it_2];
int32_t t_5 = v4.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 55515807813, t_6, l_4);
float t_7 = ((float *)d_4)[t_6];
uint8_t t_8 = f__part_face_routes(t_7);
if ((!t_8)) {
return 0;
}
}


int32_t t_9 = v3->len;
int32_t t_10 = t_9;
int64_t l_11 = v3->len; void *d_11 = v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_10; v5++) { 
int64_t t_12 = (int64_t)v5;
((float *)d_11)[t_12] = (0.0f);
}
} else {
for (v5 = 0; v5 < t_10; v5++) { 
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_11, 0)) tn_panic(1, 55515807815, t_13, l_11);
((float *)d_11)[t_13] = (0.0f);
}

}

tn_arr * t_14 = v0;
int32_t t_15 = t_14->len;
int64_t l_16 = v3->len; void *d_16 = v3->p;
int64_t l_17 = v1->len; void *d_17 = v1->p;
for (int64_t it_14 = 0; it_14 < t_15; it_14++) { 
v6 = ((S_face_routes_FaceRoute *)t_14->p)[it_14];
int32_t t_18 = v6.f2;
int64_t t_19 = (int64_t)t_18;
int32_t t_20 = v6.f0;
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_17, 0)) tn_panic(1, 55515807816, t_21, l_17);
float t_22 = ((float *)d_17)[t_21];
float t_23 = v6.f3;
float t_24 = f_shader_fn_clamp_float_float_float(((t_22 * t_23) * v2), (0.0f), (1.0f));
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_16, 0)) tn_panic(1, 55515807816, t_19, l_16);
((float *)d_16)[t_19] = t_24;
}


return 1;
}
static inline float f_key_time(int32_t v0) {
return (((24.0f) * ((float)v0)) / ((float)(241 - 1)));
}
static void f_look_around(S_vec4 v0, uint64_t v1, tn_arr * v2) {
float v3;
float v4;
float v5;
int32_t v6;
float v7;
float v8;
float v9;
float v10;
float v11;
float v12;
S_vec4 v13;
S_vec4 v14;
float t_1 = f_hash_face_idle(v1, INT64_C(11));
v3 = (t_1 * (6.2831855f));
float t_2 = f_hash_face_idle(v1, INT64_C(12));
v4 = (t_2 * (6.2831855f));
float t_3 = f_hash_face_idle(v1, INT64_C(13));
v5 = (t_3 * (6.2831855f));
int64_t l_4 = v2->len; void *d_4 = v2->p;
int64_t t_5 = INT64_C(0) * 4;
int64_t t_6 = INT64_C(0) * 4;
int64_t t_7 = 1;
int64_t t_8 = t_6 + t_7;
int64_t t_9 = INT64_C(0) * 4;
int64_t t_10 = 2;
int64_t t_11 = t_9 + t_10;
int64_t t_12 = INT64_C(0) * 4;
int64_t t_13 = 3;
int64_t t_14 = t_12 + t_13;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_5, (int64_t)(0) * 4, ((int64_t)(241) - 1) * 4 + 1, l_4) && tn_fits(t_8, (int64_t)(0) * 4, ((int64_t)(241) - 1) * 4 + 1, l_4) && tn_fits(t_11, (int64_t)(0) * 4, ((int64_t)(241) - 1) * 4 + 1, l_4) && tn_fits(t_14, (int64_t)(0) * 4, ((int64_t)(241) - 1) * 4 + 1, l_4), 1), 1, 1.0)) {
for (v6 = 0; v6 < 241; v6++) { 
float t_15 = f_key_time(v6);
v7 = t_15;
v8 = (f_sinf_math(((((6.2831855f) * v7) / (12.0f)) + v3)));
float t_16 = fabsf(v8);
v9 = (((v8 * t_16) * (0.8f)) + (v8 * (0.2f)));
v10 = (((0.2f) * v9) + ((0.035f) * (f_sinf_math(((((6.2831855f) * v7) / (4.8f)) + v4)))));
v11 = ((-0.02f) + ((0.045f) * (f_sinf_math(((((6.2831855f) * v7) / (8.0f)) + v5)))));
v12 = ((0.03f) * (f_sinf_math((((((6.2831855f) * v7) / (6.0f)) + v3) + v4))));
S_vec3 t_17 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec4 t_18 = f_around_pose(t_17, v10);
S_vec4 t_19 = f_quat_mul(v0, t_18);
S_vec3 t_20 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_vec4 t_21 = f_around_pose(t_20, v11);
S_vec4 t_22 = f_quat_mul(t_19, t_21);
v13 = t_22;
S_vec3 t_23 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
S_vec4 t_24 = f_around_pose(t_23, v12);
S_vec4 t_25 = f_quat_mul(v13, t_24);
S_vec4 t_26 = f_unit_turn_model_draft(t_25);
v14 = t_26;
int64_t t_27 = ((int64_t)v6 * (int64_t)4);
float t_28 = v14.f0;
((float *)d_4)[t_27] = t_28;
int64_t t_29 = (((int64_t)v6 * (int64_t)4) + (int64_t)1);
float t_30 = v14.f1;
((float *)d_4)[t_29] = t_30;
int64_t t_31 = (((int64_t)v6 * (int64_t)4) + (int64_t)2);
float t_32 = v14.f2;
((float *)d_4)[t_31] = t_32;
int64_t t_33 = (((int64_t)v6 * (int64_t)4) + (int64_t)3);
float t_34 = v14.f3;
((float *)d_4)[t_33] = t_34;
}
} else {
for (v6 = 0; v6 < 241; v6++) { 
float t_35 = f_key_time(v6);
v7 = t_35;
v8 = (f_sinf_math(((((6.2831855f) * v7) / (12.0f)) + v3)));
float t_36 = fabsf(v8);
v9 = (((v8 * t_36) * (0.8f)) + (v8 * (0.2f)));
v10 = (((0.2f) * v9) + ((0.035f) * (f_sinf_math(((((6.2831855f) * v7) / (4.8f)) + v4)))));
v11 = ((-0.02f) + ((0.045f) * (f_sinf_math(((((6.2831855f) * v7) / (8.0f)) + v5)))));
v12 = ((0.03f) * (f_sinf_math((((((6.2831855f) * v7) / (6.0f)) + v3) + v4))));
S_vec3 t_37 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec4 t_38 = f_around_pose(t_37, v10);
S_vec4 t_39 = f_quat_mul(v0, t_38);
S_vec3 t_40 = f_shader_new_vec3_float_float_float((1.0f), (0.0f), (0.0f));
S_vec4 t_41 = f_around_pose(t_40, v11);
S_vec4 t_42 = f_quat_mul(t_39, t_41);
v13 = t_42;
S_vec3 t_43 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (1.0f));
S_vec4 t_44 = f_around_pose(t_43, v12);
S_vec4 t_45 = f_quat_mul(v13, t_44);
S_vec4 t_46 = f_unit_turn_model_draft(t_45);
v14 = t_46;
int64_t t_47 = ((int64_t)v6 * (int64_t)4);
float t_48 = v14.f0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_4, 0)) tn_panic(1, 55515807842, t_47, l_4);
((float *)d_4)[t_47] = t_48;
int64_t t_49 = (((int64_t)v6 * (int64_t)4) + (int64_t)1);
float t_50 = v14.f1;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_4, 0)) tn_panic(1, 55515807843, t_49, l_4);
((float *)d_4)[t_49] = t_50;
int64_t t_51 = (((int64_t)v6 * (int64_t)4) + (int64_t)2);
float t_52 = v14.f2;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_4, 0)) tn_panic(1, 55515807844, t_51, l_4);
((float *)d_4)[t_51] = t_52;
int64_t t_53 = (((int64_t)v6 * (int64_t)4) + (int64_t)3);
float t_54 = v14.f3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_4, 0)) tn_panic(1, 55515807845, t_53, l_4);
((float *)d_4)[t_53] = t_54;
}

}

}
static void f_breathe(S_vec3 v0, uint8_t v1, float v2, tn_arr * v3) {
int32_t v4;
float v5;
float v6;
int64_t l_1 = v3->len; void *d_1 = v3->p;
int64_t t_2 = INT64_C(0) * 3;
int64_t t_3 = INT64_C(0) * 3;
int64_t t_4 = 1;
int64_t t_5 = t_3 + t_4;
int64_t t_6 = INT64_C(0) * 3;
int64_t t_7 = 2;
int64_t t_8 = t_6 + t_7;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_2, (int64_t)(0) * 3, ((int64_t)(241) - 1) * 3 + 1, l_1) && tn_fits(t_5, (int64_t)(0) * 3, ((int64_t)(241) - 1) * 3 + 1, l_1) && tn_fits(t_8, (int64_t)(0) * 3, ((int64_t)(241) - 1) * 3 + 1, l_1), 1), 1, 1.0)) {
for (v4 = 0; v4 < 241; v4++) { 
float t_9 = f_key_time(v4);
v5 = ((0.5f) - ((0.5f) * (f_cosf_math((((6.2831855f) * t_9) / (4.0f))))));
v6 = (1.0f);
int64_t t_10 = ((int64_t)v4 * (int64_t)3);
float t_11;
uint8_t t_12 = v1;
switch (t_12) {
case INT64_C(1):
{
float t_13 = v0.f0;
t_11 = (t_13 * (v6 + (((0.6f) * v2) * v5)));
break;
}
default: {
float t_14 = v0.f0;
t_11 = t_14;
break;
}
}
((float *)d_1)[t_10] = t_11;
int64_t t_15 = (((int64_t)v4 * (int64_t)3) + (int64_t)1);
float t_16;
uint8_t t_17 = v1;
switch (t_17) {
case INT64_C(1):
{
float t_18 = v0.f1;
t_16 = (t_18 * (v6 + (v2 * v5)));
break;
}
default: {
float t_19 = v0.f1;
t_16 = (t_19 + (v2 * v5));
break;
}
}
((float *)d_1)[t_15] = t_16;
int64_t t_20 = (((int64_t)v4 * (int64_t)3) + (int64_t)2);
float t_21;
uint8_t t_22 = v1;
switch (t_22) {
case INT64_C(1):
{
float t_23 = v0.f2;
t_21 = (t_23 * (v6 + (((1.4f) * v2) * v5)));
break;
}
default: {
float t_24 = v0.f2;
t_21 = t_24;
break;
}
}
((float *)d_1)[t_20] = t_21;
}
} else {
for (v4 = 0; v4 < 241; v4++) { 
float t_25 = f_key_time(v4);
v5 = ((0.5f) - ((0.5f) * (f_cosf_math((((6.2831855f) * t_25) / (4.0f))))));
v6 = (1.0f);
int64_t t_26 = ((int64_t)v4 * (int64_t)3);
float t_27;
uint8_t t_28 = v1;
switch (t_28) {
case INT64_C(1):
{
float t_29 = v0.f0;
t_27 = (t_29 * (v6 + (((0.6f) * v2) * v5)));
break;
}
default: {
float t_30 = v0.f0;
t_27 = t_30;
break;
}
}
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_1, 0)) tn_panic(1, 55515807854, t_26, l_1);
((float *)d_1)[t_26] = t_27;
int64_t t_31 = (((int64_t)v4 * (int64_t)3) + (int64_t)1);
float t_32;
uint8_t t_33 = v1;
switch (t_33) {
case INT64_C(1):
{
float t_34 = v0.f1;
t_32 = (t_34 * (v6 + (v2 * v5)));
break;
}
default: {
float t_35 = v0.f1;
t_32 = (t_35 + (v2 * v5));
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_1, 0)) tn_panic(1, 55515807855, t_31, l_1);
((float *)d_1)[t_31] = t_32;
int64_t t_36 = (((int64_t)v4 * (int64_t)3) + (int64_t)2);
float t_37;
uint8_t t_38 = v1;
switch (t_38) {
case INT64_C(1):
{
float t_39 = v0.f2;
t_37 = (t_39 * (v6 + (((1.4f) * v2) * v5)));
break;
}
default: {
float t_40 = v0.f2;
t_37 = t_40;
break;
}
}
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_1, 0)) tn_panic(1, 55515807856, t_36, l_1);
((float *)d_1)[t_36] = t_37;
}

}

}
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
static inline S_vec4 f_no_turn(void) {
S_vec4 t_1 = f_shader_new_vec4_float_float_float_float((0.0f), (0.0f), (0.0f), (1.0f));
return t_1;
}
static inline S_vec4 f_unit_turn_model_draft(S_vec4 v0) {
float v1;
float t_1 = f_shader_fn_dot_vec4_vec4(v0, v0);
float t_2 = sqrtf(t_1);
v1 = t_2;
S_vec4 t_3;
uint8_t t_4 = (v1 > (1e-8f));
switch (t_4) {
case INT64_C(1):
{
S_vec4 t_5 = f_shader_div_vec4_float(v0, v1);
t_3 = t_5;
break;
}
default: {
S_vec4 t_6 = f_no_turn();
t_3 = t_6;
break;
}
}
return t_3;
}
static inline S_mat4 f_same_model_draft(void) {
S_mat4 t_1 = f_shader_new_mat4_float((1.0f));
return t_1;
}
static inline S_mat4 f_inverse_model_draft(S_mat4 v0) {
S_vec4 v1;
S_vec4 v2;
S_vec4 v3;
S_vec4 v4;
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
S_vec4 t_1 = v0.f0;
v1 = t_1;
S_vec4 t_2 = v0.f1;
v2 = t_2;
S_vec4 t_3 = v0.f2;
v3 = t_3;
S_vec4 t_4 = v0.f3;
v4 = t_4;
float t_5 = v2.f1;
float t_6 = v3.f2;
float t_7 = v4.f3;
float t_8 = v2.f1;
float t_9 = v3.f3;
float t_10 = v4.f2;
float t_11 = v3.f1;
float t_12 = v2.f2;
float t_13 = v4.f3;
float t_14 = v3.f1;
float t_15 = v2.f3;
float t_16 = v4.f2;
float t_17 = ((((t_5 * t_6) * t_7) - ((t_8 * t_9) * t_10)) - ((t_11 * t_12) * t_13)) + ((t_14 * t_15) * t_16);
float t_18 = v4.f1;
float t_19 = v2.f2;
float t_20 = v3.f3;
float t_21 = v4.f1;
float t_22 = v2.f3;
float t_23 = v3.f2;
v5 = ((t_17 + ((t_18 * t_19) * t_20)) - ((t_21 * t_22) * t_23));
float t_24 = v2.f0;
float t_25 = v3.f2;
float t_26 = v4.f3;
float t_27 = v2.f0;
float t_28 = v3.f3;
float t_29 = v4.f2;
float t_30 = v3.f0;
float t_31 = v2.f2;
float t_32 = v4.f3;
float t_33 = v3.f0;
float t_34 = v2.f3;
float t_35 = v4.f2;
float t_36 = (((((- t_24) * t_25) * t_26) + ((t_27 * t_28) * t_29)) + ((t_30 * t_31) * t_32)) - ((t_33 * t_34) * t_35);
float t_37 = v4.f0;
float t_38 = v2.f2;
float t_39 = v3.f3;
float t_40 = v4.f0;
float t_41 = v2.f3;
float t_42 = v3.f2;
v6 = ((t_36 - ((t_37 * t_38) * t_39)) + ((t_40 * t_41) * t_42));
float t_43 = v2.f0;
float t_44 = v3.f1;
float t_45 = v4.f3;
float t_46 = v2.f0;
float t_47 = v3.f3;
float t_48 = v4.f1;
float t_49 = v3.f0;
float t_50 = v2.f1;
float t_51 = v4.f3;
float t_52 = v3.f0;
float t_53 = v2.f3;
float t_54 = v4.f1;
float t_55 = ((((t_43 * t_44) * t_45) - ((t_46 * t_47) * t_48)) - ((t_49 * t_50) * t_51)) + ((t_52 * t_53) * t_54);
float t_56 = v4.f0;
float t_57 = v2.f1;
float t_58 = v3.f3;
float t_59 = v4.f0;
float t_60 = v2.f3;
float t_61 = v3.f1;
v7 = ((t_55 + ((t_56 * t_57) * t_58)) - ((t_59 * t_60) * t_61));
float t_62 = v2.f0;
float t_63 = v3.f1;
float t_64 = v4.f2;
float t_65 = v2.f0;
float t_66 = v3.f2;
float t_67 = v4.f1;
float t_68 = v3.f0;
float t_69 = v2.f1;
float t_70 = v4.f2;
float t_71 = v3.f0;
float t_72 = v2.f2;
float t_73 = v4.f1;
float t_74 = (((((- t_62) * t_63) * t_64) + ((t_65 * t_66) * t_67)) + ((t_68 * t_69) * t_70)) - ((t_71 * t_72) * t_73);
float t_75 = v4.f0;
float t_76 = v2.f1;
float t_77 = v3.f2;
float t_78 = v4.f0;
float t_79 = v2.f2;
float t_80 = v3.f1;
v8 = ((t_74 - ((t_75 * t_76) * t_77)) + ((t_78 * t_79) * t_80));
float t_81 = v1.f1;
float t_82 = v3.f2;
float t_83 = v4.f3;
float t_84 = v1.f1;
float t_85 = v3.f3;
float t_86 = v4.f2;
float t_87 = v3.f1;
float t_88 = v1.f2;
float t_89 = v4.f3;
float t_90 = v3.f1;
float t_91 = v1.f3;
float t_92 = v4.f2;
float t_93 = (((((- t_81) * t_82) * t_83) + ((t_84 * t_85) * t_86)) + ((t_87 * t_88) * t_89)) - ((t_90 * t_91) * t_92);
float t_94 = v4.f1;
float t_95 = v1.f2;
float t_96 = v3.f3;
float t_97 = v4.f1;
float t_98 = v1.f3;
float t_99 = v3.f2;
v9 = ((t_93 - ((t_94 * t_95) * t_96)) + ((t_97 * t_98) * t_99));
float t_100 = v1.f0;
float t_101 = v3.f2;
float t_102 = v4.f3;
float t_103 = v1.f0;
float t_104 = v3.f3;
float t_105 = v4.f2;
float t_106 = v3.f0;
float t_107 = v1.f2;
float t_108 = v4.f3;
float t_109 = v3.f0;
float t_110 = v1.f3;
float t_111 = v4.f2;
float t_112 = ((((t_100 * t_101) * t_102) - ((t_103 * t_104) * t_105)) - ((t_106 * t_107) * t_108)) + ((t_109 * t_110) * t_111);
float t_113 = v4.f0;
float t_114 = v1.f2;
float t_115 = v3.f3;
float t_116 = v4.f0;
float t_117 = v1.f3;
float t_118 = v3.f2;
v10 = ((t_112 + ((t_113 * t_114) * t_115)) - ((t_116 * t_117) * t_118));
float t_119 = v1.f0;
float t_120 = v3.f1;
float t_121 = v4.f3;
float t_122 = v1.f0;
float t_123 = v3.f3;
float t_124 = v4.f1;
float t_125 = v3.f0;
float t_126 = v1.f1;
float t_127 = v4.f3;
float t_128 = v3.f0;
float t_129 = v1.f3;
float t_130 = v4.f1;
float t_131 = (((((- t_119) * t_120) * t_121) + ((t_122 * t_123) * t_124)) + ((t_125 * t_126) * t_127)) - ((t_128 * t_129) * t_130);
float t_132 = v4.f0;
float t_133 = v1.f1;
float t_134 = v3.f3;
float t_135 = v4.f0;
float t_136 = v1.f3;
float t_137 = v3.f1;
v11 = ((t_131 - ((t_132 * t_133) * t_134)) + ((t_135 * t_136) * t_137));
float t_138 = v1.f0;
float t_139 = v3.f1;
float t_140 = v4.f2;
float t_141 = v1.f0;
float t_142 = v3.f2;
float t_143 = v4.f1;
float t_144 = v3.f0;
float t_145 = v1.f1;
float t_146 = v4.f2;
float t_147 = v3.f0;
float t_148 = v1.f2;
float t_149 = v4.f1;
float t_150 = ((((t_138 * t_139) * t_140) - ((t_141 * t_142) * t_143)) - ((t_144 * t_145) * t_146)) + ((t_147 * t_148) * t_149);
float t_151 = v4.f0;
float t_152 = v1.f1;
float t_153 = v3.f2;
float t_154 = v4.f0;
float t_155 = v1.f2;
float t_156 = v3.f1;
v12 = ((t_150 + ((t_151 * t_152) * t_153)) - ((t_154 * t_155) * t_156));
float t_157 = v1.f1;
float t_158 = v2.f2;
float t_159 = v4.f3;
float t_160 = v1.f1;
float t_161 = v2.f3;
float t_162 = v4.f2;
float t_163 = v2.f1;
float t_164 = v1.f2;
float t_165 = v4.f3;
float t_166 = v2.f1;
float t_167 = v1.f3;
float t_168 = v4.f2;
float t_169 = ((((t_157 * t_158) * t_159) - ((t_160 * t_161) * t_162)) - ((t_163 * t_164) * t_165)) + ((t_166 * t_167) * t_168);
float t_170 = v4.f1;
float t_171 = v1.f2;
float t_172 = v2.f3;
float t_173 = v4.f1;
float t_174 = v1.f3;
float t_175 = v2.f2;
v13 = ((t_169 + ((t_170 * t_171) * t_172)) - ((t_173 * t_174) * t_175));
float t_176 = v1.f0;
float t_177 = v2.f2;
float t_178 = v4.f3;
float t_179 = v1.f0;
float t_180 = v2.f3;
float t_181 = v4.f2;
float t_182 = v2.f0;
float t_183 = v1.f2;
float t_184 = v4.f3;
float t_185 = v2.f0;
float t_186 = v1.f3;
float t_187 = v4.f2;
float t_188 = (((((- t_176) * t_177) * t_178) + ((t_179 * t_180) * t_181)) + ((t_182 * t_183) * t_184)) - ((t_185 * t_186) * t_187);
float t_189 = v4.f0;
float t_190 = v1.f2;
float t_191 = v2.f3;
float t_192 = v4.f0;
float t_193 = v1.f3;
float t_194 = v2.f2;
v14 = ((t_188 - ((t_189 * t_190) * t_191)) + ((t_192 * t_193) * t_194));
float t_195 = v1.f0;
float t_196 = v2.f1;
float t_197 = v4.f3;
float t_198 = v1.f0;
float t_199 = v2.f3;
float t_200 = v4.f1;
float t_201 = v2.f0;
float t_202 = v1.f1;
float t_203 = v4.f3;
float t_204 = v2.f0;
float t_205 = v1.f3;
float t_206 = v4.f1;
float t_207 = ((((t_195 * t_196) * t_197) - ((t_198 * t_199) * t_200)) - ((t_201 * t_202) * t_203)) + ((t_204 * t_205) * t_206);
float t_208 = v4.f0;
float t_209 = v1.f1;
float t_210 = v2.f3;
float t_211 = v4.f0;
float t_212 = v1.f3;
float t_213 = v2.f1;
v15 = ((t_207 + ((t_208 * t_209) * t_210)) - ((t_211 * t_212) * t_213));
float t_214 = v1.f0;
float t_215 = v2.f1;
float t_216 = v4.f2;
float t_217 = v1.f0;
float t_218 = v2.f2;
float t_219 = v4.f1;
float t_220 = v2.f0;
float t_221 = v1.f1;
float t_222 = v4.f2;
float t_223 = v2.f0;
float t_224 = v1.f2;
float t_225 = v4.f1;
float t_226 = (((((- t_214) * t_215) * t_216) + ((t_217 * t_218) * t_219)) + ((t_220 * t_221) * t_222)) - ((t_223 * t_224) * t_225);
float t_227 = v4.f0;
float t_228 = v1.f1;
float t_229 = v2.f2;
float t_230 = v4.f0;
float t_231 = v1.f2;
float t_232 = v2.f1;
v16 = ((t_226 - ((t_227 * t_228) * t_229)) + ((t_230 * t_231) * t_232));
float t_233 = v1.f1;
float t_234 = v2.f2;
float t_235 = v3.f3;
float t_236 = v1.f1;
float t_237 = v2.f3;
float t_238 = v3.f2;
float t_239 = v2.f1;
float t_240 = v1.f2;
float t_241 = v3.f3;
float t_242 = v2.f1;
float t_243 = v1.f3;
float t_244 = v3.f2;
float t_245 = (((((- t_233) * t_234) * t_235) + ((t_236 * t_237) * t_238)) + ((t_239 * t_240) * t_241)) - ((t_242 * t_243) * t_244);
float t_246 = v3.f1;
float t_247 = v1.f2;
float t_248 = v2.f3;
float t_249 = v3.f1;
float t_250 = v1.f3;
float t_251 = v2.f2;
v17 = ((t_245 - ((t_246 * t_247) * t_248)) + ((t_249 * t_250) * t_251));
float t_252 = v1.f0;
float t_253 = v2.f2;
float t_254 = v3.f3;
float t_255 = v1.f0;
float t_256 = v2.f3;
float t_257 = v3.f2;
float t_258 = v2.f0;
float t_259 = v1.f2;
float t_260 = v3.f3;
float t_261 = v2.f0;
float t_262 = v1.f3;
float t_263 = v3.f2;
float t_264 = ((((t_252 * t_253) * t_254) - ((t_255 * t_256) * t_257)) - ((t_258 * t_259) * t_260)) + ((t_261 * t_262) * t_263);
float t_265 = v3.f0;
float t_266 = v1.f2;
float t_267 = v2.f3;
float t_268 = v3.f0;
float t_269 = v1.f3;
float t_270 = v2.f2;
v18 = ((t_264 + ((t_265 * t_266) * t_267)) - ((t_268 * t_269) * t_270));
float t_271 = v1.f0;
float t_272 = v2.f1;
float t_273 = v3.f3;
float t_274 = v1.f0;
float t_275 = v2.f3;
float t_276 = v3.f1;
float t_277 = v2.f0;
float t_278 = v1.f1;
float t_279 = v3.f3;
float t_280 = v2.f0;
float t_281 = v1.f3;
float t_282 = v3.f1;
float t_283 = (((((- t_271) * t_272) * t_273) + ((t_274 * t_275) * t_276)) + ((t_277 * t_278) * t_279)) - ((t_280 * t_281) * t_282);
float t_284 = v3.f0;
float t_285 = v1.f1;
float t_286 = v2.f3;
float t_287 = v3.f0;
float t_288 = v1.f3;
float t_289 = v2.f1;
v19 = ((t_283 - ((t_284 * t_285) * t_286)) + ((t_287 * t_288) * t_289));
float t_290 = v1.f0;
float t_291 = v2.f1;
float t_292 = v3.f2;
float t_293 = v1.f0;
float t_294 = v2.f2;
float t_295 = v3.f1;
float t_296 = v2.f0;
float t_297 = v1.f1;
float t_298 = v3.f2;
float t_299 = v2.f0;
float t_300 = v1.f2;
float t_301 = v3.f1;
float t_302 = ((((t_290 * t_291) * t_292) - ((t_293 * t_294) * t_295)) - ((t_296 * t_297) * t_298)) + ((t_299 * t_300) * t_301);
float t_303 = v3.f0;
float t_304 = v1.f1;
float t_305 = v2.f2;
float t_306 = v3.f0;
float t_307 = v1.f2;
float t_308 = v2.f1;
v20 = ((t_302 + ((t_303 * t_304) * t_305)) - ((t_306 * t_307) * t_308));
float t_309 = v1.f0;
float t_310 = v1.f1;
float t_311 = v1.f2;
float t_312 = v1.f3;
v21 = ((((t_309 * v5) + (t_310 * v6)) + (t_311 * v7)) + (t_312 * v8));
float t_313 = fabsf(v21);
if ((t_313 < (1e-12f))) {
S_mat4 t_314 = f_same_model_draft();
return t_314;
}
v22 = ((1.0f) / v21);
S_vec4 t_315 = f_shader_new_vec4_float_float_float_float(v5, v9, v13, v17);
S_vec4 t_316 = f_shader_mul_vec4_float(t_315, v22);
S_vec4 t_317 = f_shader_new_vec4_float_float_float_float(v6, v10, v14, v18);
S_vec4 t_318 = f_shader_mul_vec4_float(t_317, v22);
S_vec4 t_319 = f_shader_new_vec4_float_float_float_float(v7, v11, v15, v19);
S_vec4 t_320 = f_shader_mul_vec4_float(t_319, v22);
S_vec4 t_321 = f_shader_new_vec4_float_float_float_float(v8, v12, v16, v20);
S_vec4 t_322 = f_shader_mul_vec4_float(t_321, v22);
S_mat4 t_323 = f_shader_new_mat4_vec4_vec4_vec4_vec4(t_316, t_318, t_320, t_322);
return t_323;
}
static inline float f_nextafterf(float v0, float v1) { return x_nextafterf(v0, v1); }
static inline float f__below_morph_bounds(double v0) {
float t_1 = f_nextafterf(((float)v0), ((- (1.0f)) / (0.0f)));
return t_1;
}
static inline float f__above_morph_bounds(double v0) {
float t_1 = f_nextafterf(((float)v0), ((1.0f) / (0.0f)));
return t_1;
}
static inline uint8_t f__fits_morph_bounds(float v0) {
float t_1 = fabsf(v0);
return (t_1 <= (100000000.0f));
}
static inline uint8_t f_sure_morph_bounds(S_face_shapes_ShapePoint v0) {
float t_1 = v0.f0;
uint8_t t_2 = f__fits_morph_bounds(t_1);
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = v0.f1;
uint8_t t_5 = f__fits_morph_bounds(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
uint8_t t_8 = f__fits_morph_bounds(t_7);
t_6 = t_8;
}
uint8_t t_9 = t_6;
if (t_9) {
float t_10 = v0.f3;
uint8_t t_11 = f__fits_morph_bounds(t_10);
t_9 = t_11;
}
uint8_t t_12 = t_9;
if (t_12) {
float t_13 = v0.f4;
uint8_t t_14 = f__fits_morph_bounds(t_13);
t_12 = t_14;
}
uint8_t t_15 = t_12;
if (t_15) {
float t_16 = v0.f5;
uint8_t t_17 = f__fits_morph_bounds(t_16);
t_15 = t_17;
}
uint8_t t_18 = t_15;
if (t_18) {
float t_19 = v0.f6;
uint8_t t_20 = f__fits_morph_bounds(t_19);
t_18 = t_20;
}
uint8_t t_21 = t_18;
if (t_21) {
float t_22 = v0.f7;
uint8_t t_23 = f__fits_morph_bounds(t_22);
t_21 = t_23;
}
uint8_t t_24 = t_21;
if (t_24) {
float t_25 = v0.f8;
uint8_t t_26 = f__fits_morph_bounds(t_25);
t_24 = t_26;
}
return t_24;
}
static inline S_morph_bounds_MorphRow f_packed_morph_bounds(S_face_shapes_ShapePoint v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
float t_5 = v0.f4;
float t_6 = v0.f5;
float t_7 = v0.f6;
float t_8 = v0.f7;
float t_9 = v0.f8;
S_morph_bounds_MorphRow t_10 = (S_morph_bounds_MorphRow){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = (0.0f), .f4 = t_4, .f5 = t_5, .f6 = t_6, .f7 = (0.0f), .f8 = t_7, .f9 = t_8, .f10 = t_9, .f11 = (0.0f) };
return t_10;
}
static inline uint8_t f_pack_morph_bounds(tn_arr * v0, tn_arr * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
S_face_shapes_ShapePoint t_5 = ((S_face_shapes_ShapePoint *)d_3)[(int64_t)v2];
uint8_t t_6 = f_sure_morph_bounds(t_5);
if ((!t_6)) {
return 0;
}
int64_t t_7 = (int64_t)v2;
S_face_shapes_ShapePoint t_8 = ((S_face_shapes_ShapePoint *)d_3)[(int64_t)v2];
S_morph_bounds_MorphRow t_9 = f_packed_morph_bounds(t_8);
((S_morph_bounds_MorphRow *)d_4)[t_7] = t_9;
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 46774878252, t_10, l_3);
S_face_shapes_ShapePoint t_11 = ((S_face_shapes_ShapePoint *)d_3)[t_10];
uint8_t t_12 = f_sure_morph_bounds(t_11);
if ((!t_12)) {
return 0;
}
int64_t t_13 = (int64_t)v2;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_3, 0)) tn_panic(1, 46774878253, t_14, l_3);
S_face_shapes_ShapePoint t_15 = ((S_face_shapes_ShapePoint *)d_3)[t_14];
S_morph_bounds_MorphRow t_16 = f_packed_morph_bounds(t_15);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 46774878253, t_13, l_4);
((S_morph_bounds_MorphRow *)d_4)[t_13] = t_16;
}

}

return 1;
}
static void f_unpack_morph_bounds(tn_arr * v0, tn_arr * v1) {
int32_t v2;
S_morph_bounds_MorphRow v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
S_morph_bounds_MorphRow t_5 = ((S_morph_bounds_MorphRow *)d_3)[(int64_t)v2];
v3 = t_5;
int64_t t_6 = (int64_t)v2;
float t_7 = v3.f0;
float t_8 = v3.f1;
float t_9 = v3.f2;
float t_10 = v3.f4;
float t_11 = v3.f5;
float t_12 = v3.f6;
float t_13 = v3.f8;
float t_14 = v3.f9;
float t_15 = v3.f10;
S_face_shapes_ShapePoint t_16 = (S_face_shapes_ShapePoint){ .f0 = t_7, .f1 = t_8, .f2 = t_9, .f3 = t_10, .f4 = t_11, .f5 = t_12, .f6 = t_13, .f7 = t_14, .f8 = t_15 };
((S_face_shapes_ShapePoint *)d_4)[t_6] = t_16;
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 46774878260, t_17, l_3);
S_morph_bounds_MorphRow t_18 = ((S_morph_bounds_MorphRow *)d_3)[t_17];
v3 = t_18;
int64_t t_19 = (int64_t)v2;
float t_20 = v3.f0;
float t_21 = v3.f1;
float t_22 = v3.f2;
float t_23 = v3.f4;
float t_24 = v3.f5;
float t_25 = v3.f6;
float t_26 = v3.f8;
float t_27 = v3.f9;
float t_28 = v3.f10;
S_face_shapes_ShapePoint t_29 = (S_face_shapes_ShapePoint){ .f0 = t_20, .f1 = t_21, .f2 = t_22, .f3 = t_23, .f4 = t_24, .f5 = t_25, .f6 = t_26, .f7 = t_27, .f8 = t_28 };
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_4, 0)) tn_panic(1, 46774878261, t_19, l_4);
((S_face_shapes_ShapePoint *)d_4)[t_19] = t_29;
}

}

}
static inline S_face_shapes_ShapePoint f__point_morph_bounds(S_model_draft_DraftVertex v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
float t_5 = v0.f4;
float t_6 = v0.f5;
float t_7 = v0.f8;
float t_8 = v0.f9;
float t_9 = v0.f10;
S_face_shapes_ShapePoint t_10 = (S_face_shapes_ShapePoint){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = t_4, .f4 = t_5, .f5 = t_6, .f6 = t_7, .f7 = t_8, .f8 = t_9 };
return t_10;
}
static inline uint8_t f_pack_model(tn_arr * v0, tn_arr * v1) {
int32_t v2;
S_face_shapes_ShapePoint v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
S_model_draft_DraftVertex t_5 = ((S_model_draft_DraftVertex *)d_3)[(int64_t)v2];
S_face_shapes_ShapePoint t_6 = f__point_morph_bounds(t_5);
v3 = t_6;
uint8_t t_7 = f_sure_morph_bounds(v3);
if ((!t_7)) {
return 0;
}
int64_t t_8 = (int64_t)v2;
S_morph_bounds_MorphRow t_9 = f_packed_morph_bounds(v3);
((S_morph_bounds_MorphRow *)d_4)[t_8] = t_9;
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 46774878271, t_10, l_3);
S_model_draft_DraftVertex t_11 = ((S_model_draft_DraftVertex *)d_3)[t_10];
S_face_shapes_ShapePoint t_12 = f__point_morph_bounds(t_11);
v3 = t_12;
uint8_t t_13 = f_sure_morph_bounds(v3);
if ((!t_13)) {
return 0;
}
int64_t t_14 = (int64_t)v2;
S_morph_bounds_MorphRow t_15 = f_packed_morph_bounds(v3);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_4, 0)) tn_panic(1, 46774878273, t_14, l_4);
((S_morph_bounds_MorphRow *)d_4)[t_14] = t_15;
}

}

return 1;
}
static void f_points_of_morph_bounds(tn_arr * v0, tn_arr * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v1->len; void *d_3 = v1->p;
int64_t l_4 = v0->len; void *d_4 = v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_5 = (int64_t)v2;
S_model_draft_DraftVertex t_6 = ((S_model_draft_DraftVertex *)d_4)[(int64_t)v2];
S_face_shapes_ShapePoint t_7 = f__point_morph_bounds(t_6);
((S_face_shapes_ShapePoint *)d_3)[t_5] = t_7;
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_8 = (int64_t)v2;
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_4, 0)) tn_panic(1, 46774878279, t_9, l_4);
S_model_draft_DraftVertex t_10 = ((S_model_draft_DraftVertex *)d_4)[t_9];
S_face_shapes_ShapePoint t_11 = f__point_morph_bounds(t_10);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 46774878279, t_8, l_3);
((S_face_shapes_ShapePoint *)d_3)[t_8] = t_11;
}

}

}
static void f_moved_morph_bounds(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
S_model_draft_DraftVertex v4;
S_face_shapes_ShapePoint v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
int64_t l_5 = v2->len; void *d_5 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4) && tn_fits(INT64_C(0), 0, t_2, l_5), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) { 
S_model_draft_DraftVertex t_6 = ((S_model_draft_DraftVertex *)d_3)[(int64_t)v3];
v4 = t_6;
S_face_shapes_ShapePoint t_7 = ((S_face_shapes_ShapePoint *)d_4)[(int64_t)v3];
v5 = t_7;
int64_t t_8 = (int64_t)v3;
float t_9 = v5.f0;
float t_10 = v5.f1;
float t_11 = v5.f2;
float t_12 = v5.f3;
float t_13 = v5.f4;
float t_14 = v5.f5;
float t_15 = v4.f6;
float t_16 = v4.f7;
float t_17 = v5.f6;
float t_18 = v5.f7;
float t_19 = v5.f8;
float t_20 = v4.f11;
int32_t t_21 = v4.f12;
int32_t t_22 = v4.f13;
int32_t t_23 = v4.f14;
S_model_draft_DraftVertex t_24 = (S_model_draft_DraftVertex){ .f0 = t_9, .f1 = t_10, .f2 = t_11, .f3 = t_12, .f4 = t_13, .f5 = t_14, .f6 = t_15, .f7 = t_16, .f8 = t_17, .f9 = t_18, .f10 = t_19, .f11 = t_20, .f12 = t_21, .f13 = t_22, .f14 = t_23 };
((S_model_draft_DraftVertex *)d_5)[t_8] = t_24;
}
} else {
for (v3 = 0; v3 < t_2; v3++) { 
int64_t t_25 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_3, 0)) tn_panic(1, 46774878285, t_25, l_3);
S_model_draft_DraftVertex t_26 = ((S_model_draft_DraftVertex *)d_3)[t_25];
v4 = t_26;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_4, 0)) tn_panic(1, 46774878286, t_27, l_4);
S_face_shapes_ShapePoint t_28 = ((S_face_shapes_ShapePoint *)d_4)[t_27];
v5 = t_28;
int64_t t_29 = (int64_t)v3;
float t_30 = v5.f0;
float t_31 = v5.f1;
float t_32 = v5.f2;
float t_33 = v5.f3;
float t_34 = v5.f4;
float t_35 = v5.f5;
float t_36 = v4.f6;
float t_37 = v4.f7;
float t_38 = v5.f6;
float t_39 = v5.f7;
float t_40 = v5.f8;
float t_41 = v4.f11;
int32_t t_42 = v4.f12;
int32_t t_43 = v4.f13;
int32_t t_44 = v4.f14;
S_model_draft_DraftVertex t_45 = (S_model_draft_DraftVertex){ .f0 = t_30, .f1 = t_31, .f2 = t_32, .f3 = t_33, .f4 = t_34, .f5 = t_35, .f6 = t_36, .f7 = t_37, .f8 = t_38, .f9 = t_39, .f10 = t_40, .f11 = t_41, .f12 = t_42, .f13 = t_43, .f14 = t_44 };
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_5, 0)) tn_panic(1, 46774878287, t_29, l_5);
((S_model_draft_DraftVertex *)d_5)[t_29] = t_45;
}

}

}
static inline int32_t f_slots(tn_arr * v0) {
int32_t v1;
S_model_draft_DraftVertex v2;
int32_t v3;
v1 = 0;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v2 = ((S_model_draft_DraftVertex *)t_1->p)[it_1];
{
for (v3 = 0; v3 < 4; v3++) { 
int32_t t_3 = v2.f14;
if ((((t_3 >> ((8 * v3) & 31)) & 255) != 0)) {
int32_t t_4 = v2.f13;
int32_t t_5 = (((t_4 >> ((8 * v3) & 31)) & 255) + 1);
int32_t t_6 = t_5 > v1 ? t_5 : v1;
v1 = t_6;
}
}

}

}


return v1;
}
static inline uint8_t f_envelope(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5) {
int32_t v6;
double v7;
double v8;
double v9;
double v10;
double v11;
double v12;
int32_t v13;
int32_t v14;
int32_t v15;
S_model_draft_DraftVertex v16;
double v17;
double v18;
double v19;
double v20;
double v21;
double v22;
double v23;
double v24;
double v25;
int32_t v26;
S_face_shapes_ShapeLink v27;
S_face_shapes_ShapeRow v28;
double v29;
double v30;
double v31;
double v32;
double v33;
double v34;
double v35;
int32_t t_1 = v0->len;
v6 = t_1;
uint8_t t_2 = (v6 == 0);
if (!t_2) {
int32_t t_3 = v1->len;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_4), 0)) tn_panic(217, 46774878309, 0, 0);
t_2 = (t_3 != t_4);
}
uint8_t t_5 = t_2;
if (!t_5) {
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 46774878309, t_6, v1->len);
int32_t t_7 = ((int32_t *)v1->p)[t_6];
t_5 = (t_7 != 0);
}
uint8_t t_8 = t_5;
if (!t_8) {
int64_t t_9 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 46774878309, t_9, v1->len);
int32_t t_10 = ((int32_t *)v1->p)[t_9];
int32_t t_11 = v2->len;
t_8 = (t_10 != t_11);
}
if (t_8) {
return 0;
}
v7 = (1e100);
v8 = (1e100);
v9 = (1e100);
v10 = (-1e100);
v11 = (-1e100);
v12 = (-1e100);
int32_t t_12 = v6;
int64_t l_13 = v1->len; void *d_13 = v1->p;
int64_t l_14 = v0->len; void *d_14 = v0->p;
int64_t l_15 = v2->len; void *d_15 = v2->p;
int64_t l_16 = v3->len; void *d_16 = v3->p;
{
for (v13 = 0; v13 < t_12; v13++) { 
int64_t t_17 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_13, 0)) tn_panic(1, 46774878317, t_17, l_13);
int32_t t_18 = ((int32_t *)d_13)[t_17];
v14 = t_18;
int64_t t_19 = ((int64_t)v13 + (int64_t)1);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_13, 0)) tn_panic(1, 46774878318, t_19, l_13);
int32_t t_20 = ((int32_t *)d_13)[t_19];
v15 = t_20;
uint8_t t_21 = (v15 < v14);
if (!t_21) {
int32_t t_22 = v2->len;
t_21 = (v15 > t_22);
}
uint8_t t_23 = t_21;
if (!t_23) {
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(v15, v14, &t_24), 0)) tn_panic(217, 46774878319, 0, 0);
t_23 = (t_24 > 65536);
}
if (t_23) {
return 0;
}
int64_t t_25 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_14, 0)) tn_panic(1, 46774878320, t_25, l_14);
S_model_draft_DraftVertex t_26 = ((S_model_draft_DraftVertex *)d_14)[t_25];
v16 = t_26;
float t_27 = v16.f0;
v17 = ((double)t_27);
float t_28 = v16.f1;
v18 = ((double)t_28);
float t_29 = v16.f2;
v19 = ((double)t_29);
v20 = v17;
v21 = v18;
v22 = v19;
double t_30 = fabs(v17);
v23 = t_30;
double t_31 = fabs(v18);
v24 = t_31;
double t_32 = fabs(v19);
v25 = t_32;
int32_t t_33 = v15;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v14, t_33, l_15), 1), 1, 1.0)) {
for (v26 = v14; v26 < t_33; v26++) { 
S_face_shapes_ShapeLink t_34 = ((S_face_shapes_ShapeLink *)d_15)[(int64_t)v26];
v27 = t_34;
int32_t t_35 = v27.f0;
uint8_t t_36 = (t_35 < 0);
if (!t_36) {
int32_t t_37 = v27.f0;
t_36 = (t_37 >= v4);
}
uint8_t t_38 = t_36;
if (!t_38) {
int32_t t_39 = v27.f1;
t_38 = (t_39 < 0);
}
uint8_t t_40 = t_38;
if (!t_40) {
int32_t t_41 = v27.f1;
int32_t t_42 = v3->len;
t_40 = (t_41 >= t_42);
}
if (t_40) {
return 0;
}
int32_t t_43 = v27.f1;
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_16, 0)) tn_panic(1, 46774878333, t_44, l_16);
S_face_shapes_ShapeRow t_45 = ((S_face_shapes_ShapeRow *)d_16)[t_44];
v28 = t_45;
int32_t t_46 = v28.f0;
if ((t_46 != v13)) {
return 0;
}
float t_47 = v28.f4;
v29 = ((double)t_47);
float t_48 = v28.f5;
v30 = ((double)t_48);
float t_49 = v28.f6;
v31 = ((double)t_49);
double t_50 = tn_min_f64(v29, (0.0));
v17 = (v17 + t_50);
double t_51 = tn_min_f64(v30, (0.0));
v18 = (v18 + t_51);
double t_52 = tn_min_f64(v31, (0.0));
v19 = (v19 + t_52);
double t_53 = tn_max_f64(v29, (0.0));
v20 = (v20 + t_53);
double t_54 = tn_max_f64(v30, (0.0));
v21 = (v21 + t_54);
double t_55 = tn_max_f64(v31, (0.0));
v22 = (v22 + t_55);
double t_56 = fabs(v29);
v23 = (v23 + t_56);
double t_57 = fabs(v30);
v24 = (v24 + t_57);
double t_58 = fabs(v31);
v25 = (v25 + t_58);
}
} else {
for (v26 = v14; v26 < t_33; v26++) { 
int64_t t_59 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_15, 0)) tn_panic(1, 46774878331, t_59, l_15);
S_face_shapes_ShapeLink t_60 = ((S_face_shapes_ShapeLink *)d_15)[t_59];
v27 = t_60;
int32_t t_61 = v27.f0;
uint8_t t_62 = (t_61 < 0);
if (!t_62) {
int32_t t_63 = v27.f0;
t_62 = (t_63 >= v4);
}
uint8_t t_64 = t_62;
if (!t_64) {
int32_t t_65 = v27.f1;
t_64 = (t_65 < 0);
}
uint8_t t_66 = t_64;
if (!t_66) {
int32_t t_67 = v27.f1;
int32_t t_68 = v3->len;
t_66 = (t_67 >= t_68);
}
if (t_66) {
return 0;
}
int32_t t_69 = v27.f1;
int64_t t_70 = (int64_t)t_69;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)l_16, 0)) tn_panic(1, 46774878333, t_70, l_16);
S_face_shapes_ShapeRow t_71 = ((S_face_shapes_ShapeRow *)d_16)[t_70];
v28 = t_71;
int32_t t_72 = v28.f0;
if ((t_72 != v13)) {
return 0;
}
float t_73 = v28.f4;
v29 = ((double)t_73);
float t_74 = v28.f5;
v30 = ((double)t_74);
float t_75 = v28.f6;
v31 = ((double)t_75);
double t_76 = tn_min_f64(v29, (0.0));
v17 = (v17 + t_76);
double t_77 = tn_min_f64(v30, (0.0));
v18 = (v18 + t_77);
double t_78 = tn_min_f64(v31, (0.0));
v19 = (v19 + t_78);
double t_79 = tn_max_f64(v29, (0.0));
v20 = (v20 + t_79);
double t_80 = tn_max_f64(v30, (0.0));
v21 = (v21 + t_80);
double t_81 = tn_max_f64(v31, (0.0));
v22 = (v22 + t_81);
double t_82 = fabs(v29);
v23 = (v23 + t_82);
double t_83 = fabs(v30);
v24 = (v24 + t_83);
double t_84 = fabs(v31);
v25 = (v25 + t_84);
}

}

int32_t t_85; if (__builtin_expect(__builtin_sub_overflow(v15, v14, &t_85), 0)) tn_panic(217, 46774878348, 0, 0);
int32_t t_86; if (__builtin_expect(__builtin_add_overflow(t_85, 1, &t_86), 0)) tn_panic(217, 46774878348, 0, 0);
v32 = ((2e-6) * ((double)t_86));
v33 = (v32 * (v23 + (1.0)));
v34 = (v32 * (v24 + (1.0)));
v35 = (v32 * (v25 + (1.0)));
v17 = (v17 - v33);
v18 = (v18 - v34);
v19 = (v19 - v35);
v20 = (v20 + v33);
v21 = (v21 + v34);
v22 = (v22 + v35);
double t_87 = fabs(v17);
uint8_t t_88 = (t_87 <= (100000000.0));
if (t_88) {
double t_89 = fabs(v18);
t_88 = (t_89 <= (100000000.0));
}
uint8_t t_90 = t_88;
if (t_90) {
double t_91 = fabs(v19);
t_90 = (t_91 <= (100000000.0));
}
uint8_t t_92 = t_90;
if (t_92) {
double t_93 = fabs(v20);
t_92 = (t_93 <= (100000000.0));
}
uint8_t t_94 = t_92;
if (t_94) {
double t_95 = fabs(v21);
t_94 = (t_95 <= (100000000.0));
}
uint8_t t_96 = t_94;
if (t_96) {
double t_97 = fabs(v22);
t_96 = (t_97 <= (100000000.0));
}
if ((!t_96)) {
return 0;
}
double t_98 = tn_min_f64(v7, v17);
v7 = t_98;
double t_99 = tn_min_f64(v8, v18);
v8 = t_99;
double t_100 = tn_min_f64(v9, v19);
v9 = t_100;
double t_101 = tn_max_f64(v10, v20);
v10 = t_101;
double t_102 = tn_max_f64(v11, v21);
v11 = t_102;
double t_103 = tn_max_f64(v12, v22);
v12 = t_103;
}

}

int64_t t_104 = (int64_t)0;
float t_105 = f__below_morph_bounds(v7);
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)v5->len, 0)) tn_panic(1, 46774878366, t_104, v5->len);
((float *)v5->p)[t_104] = t_105;
int64_t t_106 = (int64_t)1;
float t_107 = f__below_morph_bounds(v8);
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v5->len, 0)) tn_panic(1, 46774878367, t_106, v5->len);
((float *)v5->p)[t_106] = t_107;
int64_t t_108 = (int64_t)2;
float t_109 = f__below_morph_bounds(v9);
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v5->len, 0)) tn_panic(1, 46774878368, t_108, v5->len);
((float *)v5->p)[t_108] = t_109;
int64_t t_110 = (int64_t)3;
float t_111 = f__above_morph_bounds(v10);
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v5->len, 0)) tn_panic(1, 46774878369, t_110, v5->len);
((float *)v5->p)[t_110] = t_111;
int64_t t_112 = (int64_t)4;
float t_113 = f__above_morph_bounds(v11);
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v5->len, 0)) tn_panic(1, 46774878370, t_112, v5->len);
((float *)v5->p)[t_112] = t_113;
int64_t t_114 = (int64_t)5;
float t_115 = f__above_morph_bounds(v12);
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v5->len, 0)) tn_panic(1, 46774878371, t_114, v5->len);
((float *)v5->p)[t_114] = t_115;
return 1;
}
static inline uint8_t f__box_morph_bounds(float v0, float v1, float v2, float v3, float v4, float v5) {
float v6;
v6 = (8192.0f);
uint8_t t_1 = (v0 <= v3);
if (t_1) {
t_1 = (v1 <= v4);
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v2 <= v5);
}
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = fabsf(v0);
t_3 = (t_4 <= v6);
}
uint8_t t_5 = t_3;
if (t_5) {
float t_6 = fabsf(v1);
t_5 = (t_6 <= v6);
}
uint8_t t_7 = t_5;
if (t_7) {
float t_8 = fabsf(v2);
t_7 = (t_8 <= v6);
}
uint8_t t_9 = t_7;
if (t_9) {
float t_10 = fabsf(v3);
t_9 = (t_10 <= v6);
}
uint8_t t_11 = t_9;
if (t_11) {
float t_12 = fabsf(v4);
t_11 = (t_12 <= v6);
}
uint8_t t_13 = t_11;
if (t_13) {
float t_14 = fabsf(v5);
t_13 = (t_14 <= v6);
}
return t_13;
}
static inline float f_reach_morph_bounds(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4) {
double v5;
S_morph_bounds_BoundPart v6;
float v7;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 46774878383, t_1, v1->len);
float t_2 = ((float *)v1->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 46774878383, t_3, v1->len);
float t_4 = ((float *)v1->p)[t_3];
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 46774878383, t_5, v1->len);
float t_6 = ((float *)v1->p)[t_5];
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 46774878383, t_7, v1->len);
float t_8 = ((float *)v1->p)[t_7];
int64_t t_9 = (int64_t)4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 46774878383, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
int64_t t_11 = (int64_t)5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 46774878383, t_11, v1->len);
float t_12 = ((float *)v1->p)[t_11];
uint8_t t_13 = f__box_morph_bounds(t_2, t_4, t_6, t_8, t_10, t_12);
uint8_t t_14 = (!t_13);
if (!t_14) {
int32_t t_15 = v0->len;
t_14 = (t_15 == 0);
}
uint8_t t_16 = t_14;
if (!t_16) {
int32_t t_17 = v0->len;
t_16 = (t_17 > 65536);
}
if (t_16) {
return (-1.0f);
}
v5 = (0.0);
tn_arr * t_18 = v0;
int32_t t_19 = t_18->len;
int64_t l_20 = v1->len; void *d_20 = v1->p;
for (int64_t it_18 = 0; it_18 < t_19; it_18++) { 
v6 = ((S_morph_bounds_BoundPart *)t_18->p)[it_18];
uint8_t t_21 = v6.f9;
int32_t t_22 = v6.f8;
uint8_t t_23 = (t_21 != (t_22 > 0));
if (!t_23) {
uint8_t t_24 = v6.f9;
uint8_t t_25 = t_24;
if (t_25) {
int32_t t_26 = v6.f8;
uint8_t t_27 = (t_26 > v4);
if (!t_27) {
int32_t t_28 = v6.f8;
t_27 = (t_28 < v3);
}
t_25 = t_27;
}
t_23 = t_25;
}
if (t_23) {
return (-1.0f);
}
int32_t t_29 = v6.f7;
uint8_t t_30 = (t_29 <= 0);
if (!t_30) {
int32_t t_31 = v6.f6;
t_30 = (t_31 < 0);
}
uint8_t t_32 = t_30;
if (!t_32) {
int32_t t_33 = v6.f6;
int32_t t_34 = v6.f7;
int32_t t_35; if (__builtin_expect(__builtin_sub_overflow(v2, t_34, &t_35), 0)) tn_panic(217, 46774878387, 0, 0);
t_32 = (t_33 > t_35);
}
uint8_t t_36 = t_32;
if (!t_36) {
float t_37 = v6.f0;
float t_38 = v6.f1;
float t_39 = v6.f2;
float t_40 = v6.f3;
float t_41 = v6.f4;
float t_42 = v6.f5;
uint8_t t_43 = f__box_morph_bounds(t_37, t_38, t_39, t_40, t_41, t_42);
t_36 = (!t_43);
}
if (t_36) {
return (-1.0f);
}
float t_44 = v6.f0;
int64_t t_45 = (int64_t)0;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_20, 0)) tn_panic(1, 46774878388, t_45, l_20);
float t_46 = ((float *)d_20)[t_45];
double t_47 = tn_max_f64(v5, (((double)t_44) - ((double)t_46)));
v5 = t_47;
float t_48 = v6.f1;
int64_t t_49 = (int64_t)1;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_20, 0)) tn_panic(1, 46774878389, t_49, l_20);
float t_50 = ((float *)d_20)[t_49];
double t_51 = tn_max_f64(v5, (((double)t_48) - ((double)t_50)));
v5 = t_51;
float t_52 = v6.f2;
int64_t t_53 = (int64_t)2;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_20, 0)) tn_panic(1, 46774878390, t_53, l_20);
float t_54 = ((float *)d_20)[t_53];
double t_55 = tn_max_f64(v5, (((double)t_52) - ((double)t_54)));
v5 = t_55;
int64_t t_56 = (int64_t)3;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_20, 0)) tn_panic(1, 46774878391, t_56, l_20);
float t_57 = ((float *)d_20)[t_56];
float t_58 = v6.f3;
double t_59 = tn_max_f64(v5, (((double)t_57) - ((double)t_58)));
v5 = t_59;
int64_t t_60 = (int64_t)4;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_20, 0)) tn_panic(1, 46774878392, t_60, l_20);
float t_61 = ((float *)d_20)[t_60];
float t_62 = v6.f4;
double t_63 = tn_max_f64(v5, (((double)t_61) - ((double)t_62)));
v5 = t_63;
int64_t t_64 = (int64_t)5;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_20, 0)) tn_panic(1, 46774878393, t_64, l_20);
float t_65 = ((float *)d_20)[t_64];
float t_66 = v6.f5;
double t_67 = tn_max_f64(v5, (((double)t_65) - ((double)t_66)));
v5 = t_67;
}


if ((v5 >= (8192.0))) {
return (-1.0f);
}
float t_68 = f__above_morph_bounds((v5 + (0.001)));
v7 = t_68;
float t_69;
uint8_t t_70 = (v7 <= (8192.0f));
switch (t_70) {
case INT64_C(1):
{
t_69 = v7;
break;
}
default: {
t_69 = (-1.0f);
break;
}
}
return t_69;
}
static inline uint8_t f__affine(S_mat4 v0) {
int32_t v1;
S_vec4 v2;
{
for (v1 = 0; v1 < 4; v1++) { 
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 0,1,2,3,0 } };
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)((tn_str *)&s_1)->len, 0)) tn_panic(1, 46774878402, t_2, ((tn_str *)&s_1)->len);
int32_t t_3 = (uint8_t)((tn_str *)&s_1)->d[t_2];
S_vec4 t_4 = f_shader_at_mat4(v0, t_3);
v2 = t_4;
float t_5 = v2.f0;
float t_6 = v2.f0;
uint8_t t_7 = ((t_5 - t_6) == (0.0f));
if (t_7) {
float t_8 = v2.f1;
float t_9 = v2.f1;
t_7 = ((t_8 - t_9) == (0.0f));
}
uint8_t t_10 = t_7;
if (t_10) {
float t_11 = v2.f2;
float t_12 = v2.f2;
t_10 = ((t_11 - t_12) == (0.0f));
}
uint8_t t_13 = (!t_10);
if (!t_13) {
float t_14 = v2.f3;
float t_15;
uint8_t t_16 = (v1 == 3);
switch (t_16) {
case INT64_C(1):
{
t_15 = (1.0f);
break;
}
default: {
t_15 = (0.0f);
break;
}
}
t_13 = (t_14 != t_15);
}
if (t_13) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f_skinned(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
tn_arr * v5;
tn_arr * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
S_mat4 v10;
int32_t v11;
double v12;
double v13;
double v14;
int32_t v15;
double v16;
double v17;
int32_t v18;
double v19;
int32_t t_1 = v1->len;
uint8_t t_2 = (t_1 == 0);
if (!t_2) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v3->len, 0)) tn_panic(1, 46774878411, t_3, v3->len);
float t_4 = ((float *)v3->p)[t_3];
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 46774878411, t_5, v3->len);
float t_6 = ((float *)v3->p)[t_5];
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v3->len, 0)) tn_panic(1, 46774878411, t_7, v3->len);
float t_8 = ((float *)v3->p)[t_7];
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v3->len, 0)) tn_panic(1, 46774878411, t_9, v3->len);
float t_10 = ((float *)v3->p)[t_9];
int64_t t_11 = (int64_t)4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 46774878411, t_11, v3->len);
float t_12 = ((float *)v3->p)[t_11];
int64_t t_13 = (int64_t)5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v3->len, 0)) tn_panic(1, 46774878411, t_13, v3->len);
float t_14 = ((float *)v3->p)[t_13];
uint8_t t_15 = f__box_morph_bounds(t_4, t_6, t_8, t_10, t_12, t_14);
t_2 = (!t_15);
}
if (t_2) {
return 0;
}
tn_arr * t_16 = tn_arr_new(3, 8, 46774878412);
((double *)t_16->p)[0] = (0.0);
((double *)t_16->p)[1] = (0.0);
((double *)t_16->p)[2] = (0.0);
v5 = t_16;
tn_arr * t_17 = tn_arr_new(3, 8, 46774878413);
((double *)t_17->p)[0] = (0.0);
((double *)t_17->p)[1] = (0.0);
((double *)t_17->p)[2] = (0.0);
v6 = t_17;
tn_arr * t_18 = tn_arr_new(3, 8, 46774878414);
((double *)t_18->p)[0] = (0.0);
((double *)t_18->p)[1] = (0.0);
((double *)t_18->p)[2] = (0.0);
v7 = t_18;
int32_t t_19 = v1->len;
int32_t t_20 = t_19;
int64_t l_21 = v1->len; void *d_21 = v1->p;
int64_t l_22 = v0->len; void *d_22 = v0->p;
int64_t l_23 = v2->len; void *d_23 = v2->p;
int64_t l_24 = v3->len; void *d_24 = v3->p;
int64_t l_25 = v5->len; void *d_25 = v5->p;
int64_t l_26 = v6->len; void *d_26 = v6->p;
int64_t l_27 = v7->len; void *d_27 = v7->p;
{
for (v8 = 0; v8 < t_20; v8++) { 
int64_t t_28 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_21, 0)) tn_panic(1, 46774878416, t_28, l_21);
int32_t t_29 = ((int32_t *)d_21)[t_28];
v9 = t_29;
uint8_t t_30 = (v9 < 0);
if (!t_30) {
int32_t t_31 = v0->len;
t_30 = (v9 >= t_31);
}
uint8_t t_32 = t_30;
if (!t_32) {
int64_t t_33 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_22, 0)) tn_panic(1, 46774878417, t_33, l_22);
S_mat4 t_34 = ((S_mat4 *)d_22)[t_33];
uint8_t t_35 = f__affine(t_34);
t_32 = (!t_35);
}
uint8_t t_36 = t_32;
if (!t_36) {
int64_t t_37 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_23, 0)) tn_panic(1, 46774878417, t_37, l_23);
S_mat4 t_38 = ((S_mat4 *)d_23)[t_37];
uint8_t t_39 = f__affine(t_38);
t_36 = (!t_39);
}
if (t_36) {
return 0;
}
int64_t t_40 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_22, 0)) tn_panic(1, 46774878418, t_40, l_22);
S_mat4 t_41 = ((S_mat4 *)d_22)[t_40];
int64_t t_42 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_23, 0)) tn_panic(1, 46774878418, t_42, l_23);
S_mat4 t_43 = ((S_mat4 *)d_23)[t_42];
S_mat4 t_44 = f_shader_mul_mat4_mat4(t_41, t_43);
v10 = t_44;
uint8_t t_45 = f__affine(v10);
if ((!t_45)) {
return 0;
}
{
for (v11 = 0; v11 < 3; v11++) { 
S_vec4 t_46 = v10.f3;
static const struct { int32_t len; char d[5]; } s_47 = { 4, { 0,1,2,3,0 } };
int64_t t_48 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)((tn_str *)&s_47)->len, 0)) tn_panic(1, 46774878421, t_48, ((tn_str *)&s_47)->len);
int32_t t_49 = (uint8_t)((tn_str *)&s_47)->d[t_48];
float t_50 = f_shader_at_vec4(t_46, t_49);
v12 = ((double)t_50);
v13 = v12;
double t_51 = fabs(v12);
v14 = t_51;
int64_t t_52 = 3;
int64_t t_53 = INT64_C(0) + t_52;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_24) && tn_fits(t_53, 0, 3, l_24), 1), 1, 1.0)) {
for (v15 = 0; v15 < 3; v15++) { 
static const struct { int32_t len; char d[5]; } s_54 = { 4, { 0,1,2,3,0 } };
int64_t t_55 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)((tn_str *)&s_54)->len, 0)) tn_panic(1, 46774878425, t_55, ((tn_str *)&s_54)->len);
int32_t t_56 = (uint8_t)((tn_str *)&s_54)->d[t_55];
S_vec4 t_57 = f_shader_at_mat4(v10, t_56);
static const struct { int32_t len; char d[5]; } s_58 = { 4, { 0,1,2,3,0 } };
int64_t t_59 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)((tn_str *)&s_58)->len, 0)) tn_panic(1, 46774878425, t_59, ((tn_str *)&s_58)->len);
int32_t t_60 = (uint8_t)((tn_str *)&s_58)->d[t_59];
float t_61 = f_shader_at_vec4(t_57, t_60);
float t_62 = ((float *)d_24)[(int64_t)v15];
v16 = (((double)t_61) * ((double)t_62));
static const struct { int32_t len; char d[5]; } s_63 = { 4, { 0,1,2,3,0 } };
int64_t t_64 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)((tn_str *)&s_63)->len, 0)) tn_panic(1, 46774878426, t_64, ((tn_str *)&s_63)->len);
int32_t t_65 = (uint8_t)((tn_str *)&s_63)->d[t_64];
S_vec4 t_66 = f_shader_at_mat4(v10, t_65);
static const struct { int32_t len; char d[5]; } s_67 = { 4, { 0,1,2,3,0 } };
int64_t t_68 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)((tn_str *)&s_67)->len, 0)) tn_panic(1, 46774878426, t_68, ((tn_str *)&s_67)->len);
int32_t t_69 = (uint8_t)((tn_str *)&s_67)->d[t_68];
float t_70 = f_shader_at_vec4(t_66, t_69);
float t_71 = ((float *)d_24)[((int64_t)v15 + (int64_t)3)];
v17 = (((double)t_70) * ((double)t_71));
double t_72 = tn_min_f64(v16, v17);
v12 = (v12 + t_72);
double t_73 = tn_max_f64(v16, v17);
v13 = (v13 + t_73);
double t_74 = fabs(v16);
double t_75 = fabs(v17);
double t_76 = tn_max_f64(t_74, t_75);
v14 = (v14 + t_76);
}
} else {
for (v15 = 0; v15 < 3; v15++) { 
static const struct { int32_t len; char d[5]; } s_77 = { 4, { 0,1,2,3,0 } };
int64_t t_78 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)((tn_str *)&s_77)->len, 0)) tn_panic(1, 46774878425, t_78, ((tn_str *)&s_77)->len);
int32_t t_79 = (uint8_t)((tn_str *)&s_77)->d[t_78];
S_vec4 t_80 = f_shader_at_mat4(v10, t_79);
static const struct { int32_t len; char d[5]; } s_81 = { 4, { 0,1,2,3,0 } };
int64_t t_82 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)((tn_str *)&s_81)->len, 0)) tn_panic(1, 46774878425, t_82, ((tn_str *)&s_81)->len);
int32_t t_83 = (uint8_t)((tn_str *)&s_81)->d[t_82];
float t_84 = f_shader_at_vec4(t_80, t_83);
int64_t t_85 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_24, 0)) tn_panic(1, 46774878425, t_85, l_24);
float t_86 = ((float *)d_24)[t_85];
v16 = (((double)t_84) * ((double)t_86));
static const struct { int32_t len; char d[5]; } s_87 = { 4, { 0,1,2,3,0 } };
int64_t t_88 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)((tn_str *)&s_87)->len, 0)) tn_panic(1, 46774878426, t_88, ((tn_str *)&s_87)->len);
int32_t t_89 = (uint8_t)((tn_str *)&s_87)->d[t_88];
S_vec4 t_90 = f_shader_at_mat4(v10, t_89);
static const struct { int32_t len; char d[5]; } s_91 = { 4, { 0,1,2,3,0 } };
int64_t t_92 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)((tn_str *)&s_91)->len, 0)) tn_panic(1, 46774878426, t_92, ((tn_str *)&s_91)->len);
int32_t t_93 = (uint8_t)((tn_str *)&s_91)->d[t_92];
float t_94 = f_shader_at_vec4(t_90, t_93);
int64_t t_95 = ((int64_t)v15 + (int64_t)3);
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)l_24, 0)) tn_panic(1, 46774878426, t_95, l_24);
float t_96 = ((float *)d_24)[t_95];
v17 = (((double)t_94) * ((double)t_96));
double t_97 = tn_min_f64(v16, v17);
v12 = (v12 + t_97);
double t_98 = tn_max_f64(v16, v17);
v13 = (v13 + t_98);
double t_99 = fabs(v16);
double t_100 = fabs(v17);
double t_101 = tn_max_f64(t_99, t_100);
v14 = (v14 + t_101);
}

}

int64_t t_102 = (int64_t)v11;
int64_t t_103 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_25, 0)) tn_panic(1, 46774878431, t_103, l_25);
double t_104 = ((double *)d_25)[t_103];
double t_105 = tn_min_f64(t_104, v12);
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)l_25, 0)) tn_panic(1, 46774878431, t_102, l_25);
((double *)d_25)[t_102] = t_105;
int64_t t_106 = (int64_t)v11;
int64_t t_107 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)l_26, 0)) tn_panic(1, 46774878432, t_107, l_26);
double t_108 = ((double *)d_26)[t_107];
double t_109 = tn_max_f64(t_108, v13);
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_26, 0)) tn_panic(1, 46774878432, t_106, l_26);
((double *)d_26)[t_106] = t_109;
int64_t t_110 = (int64_t)v11;
int64_t t_111 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)l_27, 0)) tn_panic(1, 46774878433, t_111, l_27);
double t_112 = ((double *)d_27)[t_111];
double t_113 = tn_max_f64(t_112, v14);
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_27, 0)) tn_panic(1, 46774878433, t_110, l_27);
((double *)d_27)[t_110] = t_113;
}

}

}

}

int64_t l_114 = v7->len; void *d_114 = v7->p;
int64_t l_115 = v5->len; void *d_115 = v5->p;
int64_t l_116 = v6->len; void *d_116 = v6->p;
int64_t l_117 = v4->len; void *d_117 = v4->p;
int64_t t_118 = 3;
int64_t t_119 = INT64_C(0) + t_118;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 3, l_114) && tn_fits(INT64_C(0), 0, 3, l_115) && tn_fits(INT64_C(0), 0, 3, l_116) && tn_fits(INT64_C(0), 0, 3, l_117) && tn_fits(t_119, 0, 3, l_117), 1), 1, 1.0)) {
for (v18 = 0; v18 < 3; v18++) { 
double t_120 = ((double *)d_114)[(int64_t)v18];
v19 = ((0.0001) * (t_120 + (1.0)));
double t_121 = ((double *)d_115)[(int64_t)v18];
uint8_t t_122 = ((t_121 - v19) >= (- (8192.0)));
if (t_122) {
double t_123 = ((double *)d_116)[(int64_t)v18];
t_122 = ((t_123 + v19) <= (8192.0));
}
if ((!t_122)) {
return 0;
}
int64_t t_124 = (int64_t)v18;
double t_125 = ((double *)d_115)[(int64_t)v18];
float t_126 = f__below_morph_bounds((t_125 - v19));
((float *)d_117)[t_124] = t_126;
int64_t t_127 = ((int64_t)v18 + (int64_t)3);
double t_128 = ((double *)d_116)[(int64_t)v18];
float t_129 = f__above_morph_bounds((t_128 + v19));
((float *)d_117)[t_127] = t_129;
}
} else {
for (v18 = 0; v18 < 3; v18++) { 
int64_t t_130 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_114, 0)) tn_panic(1, 46774878437, t_130, l_114);
double t_131 = ((double *)d_114)[t_130];
v19 = ((0.0001) * (t_131 + (1.0)));
int64_t t_132 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)l_115, 0)) tn_panic(1, 46774878438, t_132, l_115);
double t_133 = ((double *)d_115)[t_132];
uint8_t t_134 = ((t_133 - v19) >= (- (8192.0)));
if (t_134) {
int64_t t_135 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)l_116, 0)) tn_panic(1, 46774878438, t_135, l_116);
double t_136 = ((double *)d_116)[t_135];
t_134 = ((t_136 + v19) <= (8192.0));
}
if ((!t_134)) {
return 0;
}
int64_t t_137 = (int64_t)v18;
int64_t t_138 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)l_115, 0)) tn_panic(1, 46774878439, t_138, l_115);
double t_139 = ((double *)d_115)[t_138];
float t_140 = f__below_morph_bounds((t_139 - v19));
if (__builtin_expect((uint64_t)t_137 >= (uint64_t)l_117, 0)) tn_panic(1, 46774878439, t_137, l_117);
((float *)d_117)[t_137] = t_140;
int64_t t_141 = ((int64_t)v18 + (int64_t)3);
int64_t t_142 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_116, 0)) tn_panic(1, 46774878440, t_142, l_116);
double t_143 = ((double *)d_116)[t_142];
float t_144 = f__above_morph_bounds((t_143 + v19));
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)l_117, 0)) tn_panic(1, 46774878440, t_141, l_117);
((float *)d_117)[t_141] = t_144;
}

}

int64_t t_145 = (int64_t)0;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)v4->len, 0)) tn_panic(1, 46774878442, t_145, v4->len);
float t_146 = ((float *)v4->p)[t_145];
int64_t t_147 = (int64_t)1;
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)v4->len, 0)) tn_panic(1, 46774878442, t_147, v4->len);
float t_148 = ((float *)v4->p)[t_147];
int64_t t_149 = (int64_t)2;
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)v4->len, 0)) tn_panic(1, 46774878442, t_149, v4->len);
float t_150 = ((float *)v4->p)[t_149];
int64_t t_151 = (int64_t)3;
if (__builtin_expect((uint64_t)t_151 >= (uint64_t)v4->len, 0)) tn_panic(1, 46774878442, t_151, v4->len);
float t_152 = ((float *)v4->p)[t_151];
int64_t t_153 = (int64_t)4;
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)v4->len, 0)) tn_panic(1, 46774878442, t_153, v4->len);
float t_154 = ((float *)v4->p)[t_153];
int64_t t_155 = (int64_t)5;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v4->len, 0)) tn_panic(1, 46774878442, t_155, v4->len);
float t_156 = ((float *)v4->p)[t_155];
uint8_t t_157 = f__box_morph_bounds(t_146, t_148, t_150, t_152, t_154, t_156);
return t_157;
}
static inline int64_t f_bytes_morph_bounds(tn_arr * v0, tn_arr * v1, int64_t v2) {
int64_t v3;
int32_t v4;
v3 = ((int64_t)INT64_C(0));
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) { 
int64_t t_5 = ((int64_t *)d_3)[(int64_t)v4];
uint8_t t_6 = (t_5 < INT64_C(0));
if (!t_6) {
int64_t t_7 = ((int64_t *)d_4)[(int64_t)v4];
t_6 = (t_7 <= INT64_C(0));
}
uint8_t t_8 = t_6;
if (!t_8) {
int64_t t_9 = ((int64_t *)d_3)[(int64_t)v4];
int64_t t_10 = ((int64_t *)d_4)[(int64_t)v4];
int64_t t_11 = (v2 - v3);
if (__builtin_expect(t_10 == 0, 0)) tn_panic(2, 46774878449, 0, 0);
if (__builtin_expect(t_10 == -1 && t_11 == INT64_MIN, 0)) tn_panic(3, 46774878449, 0, 0);
t_8 = (t_9 > (t_11 / t_10));
}
if (t_8) {
return INT64_C(-1);
}
int64_t t_12 = ((int64_t *)d_3)[(int64_t)v4];
int64_t t_13 = ((int64_t *)d_4)[(int64_t)v4];
v3 = (v3 + (t_12 * t_13));
}
} else {
for (v4 = 0; v4 < t_2; v4++) { 
int64_t t_14 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_3, 0)) tn_panic(1, 46774878449, t_14, l_3);
int64_t t_15 = ((int64_t *)d_3)[t_14];
uint8_t t_16 = (t_15 < INT64_C(0));
if (!t_16) {
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_4, 0)) tn_panic(1, 46774878449, t_17, l_4);
int64_t t_18 = ((int64_t *)d_4)[t_17];
t_16 = (t_18 <= INT64_C(0));
}
uint8_t t_19 = t_16;
if (!t_19) {
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_3, 0)) tn_panic(1, 46774878449, t_20, l_3);
int64_t t_21 = ((int64_t *)d_3)[t_20];
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_4, 0)) tn_panic(1, 46774878449, t_22, l_4);
int64_t t_23 = ((int64_t *)d_4)[t_22];
int64_t t_24 = (v2 - v3);
if (__builtin_expect(t_23 == 0, 0)) tn_panic(2, 46774878449, 0, 0);
if (__builtin_expect(t_23 == -1 && t_24 == INT64_MIN, 0)) tn_panic(3, 46774878449, 0, 0);
t_19 = (t_21 > (t_24 / t_23));
}
if (t_19) {
return INT64_C(-1);
}
int64_t t_25 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_3, 0)) tn_panic(1, 46774878450, t_25, l_3);
int64_t t_26 = ((int64_t *)d_3)[t_25];
int64_t t_27 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_4, 0)) tn_panic(1, 46774878450, t_27, l_4);
int64_t t_28 = ((int64_t *)d_4)[t_27];
v3 = (v3 + (t_26 * t_28));
}

}

return v3;
}
static void f_mark_morph_bounds(tn_arr * v0, tn_arr * v1) {
uint64_t v2;
uint64_t v3;
int32_t v4;
uint64_t v5;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 46774878457, t_1, v0->len);
uint64_t t_2 = ((uint64_t *)v0->p)[t_1];
int32_t t_3 = v1->len;
v2 = (t_2 ^ ((uint64_t)((int64_t)t_3)));
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 46774878458, t_4, v0->len);
uint64_t t_5 = ((uint64_t *)v0->p)[t_4];
int32_t t_6 = v1->len;
v3 = (t_5 + ((uint64_t)((int64_t)t_6)));
if (1) {
tn_arr * t_7 = v1;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) { 
v4 = ((int32_t *)t_7->p)[it_7];
v5 = (((uint64_t)((int64_t)v4)) & UINT64_C(4294967295));
v2 = ((v2 ^ v5) * UINT64_C(1099511628211));
v2 = (v2 ^ (v2 >> (29 & 63)));
v3 = ((v3 ^ v5) * UINT64_C(11400714785074694791));
v3 = (((uint64_t)((uint64_t)v3 << (13 & 63))) | (v3 >> (51 & 63)));
}


}
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 46774878468, t_9, v0->len);
((uint64_t *)v0->p)[t_9] = v2;
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 46774878469, t_10, v0->len);
((uint64_t *)v0->p)[t_10] = v3;
}
static inline S_vec4 f_between_pose(S_vec4 v0, S_vec4 v1, float v2) {
S_vec4 v3;
S_vec4 t_1;
float t_2 = f_shader_fn_dot_vec4_vec4(v0, v1);
uint8_t t_3 = ((uint8_t)tn_lt_f32(t_2, (0.0f)));
switch (t_3) {
case INT64_C(1):
{
S_vec4 t_4 = f_shader_neg_vec4(v1);
t_1 = t_4;
break;
}
default: {
t_1 = v1;
break;
}
}
v3 = t_1;
S_vec4 t_5 = f_shader_sub_vec4_vec4(v3, v0);
S_vec4 t_6 = f_shader_mul_vec4_float(t_5, v2);
S_vec4 t_7 = f_shader_add_vec4_vec4(v0, t_6);
S_vec4 t_8 = f_unit_turn_model_draft(t_7);
return t_8;
}
static inline S_vec3 f_direction_pose(S_vec3 v0) {
S_vec3 t_1 = f_unit_model_draft(v0);
return t_1;
}
static inline S_vec4 f_around_pose(S_vec3 v0, float v1) {
S_vec3 t_1 = f_direction_pose(v0);
float t_2 = f_shader_fn_sin_float((v1 * (0.5f)));
S_vec3 t_3 = f_shader_mul_vec3_float(t_1, t_2);
float t_4 = f_shader_fn_cos_float((v1 * (0.5f)));
S_vec4 t_5 = f_shader_new_vec4_vec3_float(t_3, t_4);
return t_5;
}
static inline int32_t f__key_pose(tn_arr * v0, S_pose_ClipTrack v1, float v2) {
float v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t t_1 = v1.f5;
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261572, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
v3 = t_3;
int32_t t_4 = v1.f4;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 15418261573, 0, 0);
v4 = t_5;
int32_t t_6 = v1.f5;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v4, &t_7), 0)) tn_panic(217, 15418261574, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261574, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
int32_t t_10 = tn_f2i32((((v2 - v3) / (t_9 - v3)) * ((float)v4)));
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_11), 0)) tn_panic(217, 15418261574, 0, 0);
int32_t t_12 = t_11 < t_10 ? t_11 : t_10;
v5 = t_12;
v6 = 0;
v7 = v4;
int32_t t_13 = v1.f5;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, v5, &t_14), 0)) tn_panic(217, 15418261577, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261577, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
if ((t_16 <= v2)) {
int32_t t_17 = v1.f5;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v5, &t_18), 0)) tn_panic(217, 15418261578, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 15418261578, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261578, t_20, v0->len);
float t_21 = ((float *)v0->p)[t_20];
if (((uint8_t)tn_lt_f32(v2, t_21))) {
return v5;
}
v6 = (v5 + 1);
} else {
v7 = v5;
}
int64_t l_22 = v0->len; void *d_22 = v0->p;
for (;;) { 
int32_t t_23; if (__builtin_expect(__builtin_sub_overflow(v7, v6, &t_23), 0)) tn_panic(217, 15418261583, 0, 0);
if (!(t_23 > 1)) break;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v6, v7, &t_24), 0)) tn_panic(217, 15418261584, 0, 0);
v8 = (t_24 / 2);
int32_t t_25 = v1.f5;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v8, &t_26), 0)) tn_panic(217, 15418261585, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_22, 0)) tn_panic(1, 15418261585, t_27, l_22);
float t_28 = ((float *)d_22)[t_27];
if ((t_28 <= v2)) {
v6 = v8;
} else {
v7 = v8;
}
}


return v6;
}
static inline S_pose__Moment f__moment(tn_arr * v0, S_pose_ClipTrack v1, float v2) {
int32_t v3;
uint8_t v4;
int32_t v5;
float v6;
float v7;
int32_t t_1 = v1.f4;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 15418261619, 0, 0);
v3 = t_2;
int32_t t_3 = v1.f5;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, v3, &t_4), 0)) tn_panic(217, 15418261620, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261620, t_5, v0->len);
float t_6 = ((float *)v0->p)[t_5];
v4 = (v2 >= t_6);
int32_t t_7 = v1.f5;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261621, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
uint8_t t_10 = (v2 <= t_9);
if (!t_10) {
t_10 = (v3 == 0);
}
if (t_10) {
int32_t t_11 = v1.f5;
int32_t t_12 = v1.f4;
return ((S_pose__Moment){ .f0 = t_11, .f1 = t_12, .f2 = 0, .f3 = (0.0f), .f4 = (0.0f), .f5 = 0 });
}
if (v4) {
int32_t t_13 = v1.f5;
int32_t t_14 = v1.f4;
return ((S_pose__Moment){ .f0 = t_13, .f1 = t_14, .f2 = v3, .f3 = (0.0f), .f4 = (0.0f), .f5 = 0 });
}
int32_t t_15 = f__key_pose(v0, v1, v2);
v5 = t_15;
int32_t t_16 = v1.f5;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, v5, &t_17), 0)) tn_panic(217, 15418261624, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261624, t_18, v0->len);
float t_19 = ((float *)v0->p)[t_18];
v6 = t_19;
int32_t t_20 = v1.f5;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, v5, &t_21), 0)) tn_panic(217, 15418261625, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, 1, &t_22), 0)) tn_panic(217, 15418261625, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261625, t_23, v0->len);
float t_24 = ((float *)v0->p)[t_23];
v7 = (t_24 - v6);
int32_t t_25 = v1.f5;
int32_t t_26 = v1.f4;
float t_27;
uint8_t t_28 = ((uint8_t)tn_lt_f32((0.0f), v7));
switch (t_28) {
case INT64_C(1):
{
t_27 = ((v2 - v6) / v7);
break;
}
default: {
t_27 = (0.0f);
break;
}
}
return ((S_pose__Moment){ .f0 = t_25, .f1 = t_26, .f2 = v5, .f3 = t_27, .f4 = v7, .f5 = 1 });
}
static inline S_pose__Moment f__again_pose(S_pose__Moment v0, tn_arr * v1, S_pose_ClipTrack v2, float v3) {
S_pose__Moment t_1;
int32_t t_2 = v0.f0;
int32_t t_3 = v2.f5;
uint8_t t_4 = (t_2 == t_3);
if (t_4) {
int32_t t_5 = v0.f1;
int32_t t_6 = v2.f4;
t_4 = (t_5 == t_6);
}
uint8_t t_7 = t_4;
switch (t_7) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
S_pose__Moment t_8 = f__moment(v1, v2, v3);
t_1 = t_8;
break;
}
}
return t_1;
}
static inline S_pose__Moment f__never(void) {
return ((S_pose__Moment){ .f0 = (-1), .f1 = 0, .f2 = 0, .f3 = (0.0f), .f4 = (0.0f), .f5 = 0 });
}
static inline S_pose__Spot f__spot_pose(S_pose__Moment v0, S_pose_ClipTrack v1) {
uint8_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
uint8_t t_1 = v1.f2;
v2 = (t_1 == 2);
int32_t t_2;
uint8_t t_3 = v1.f1;
uint8_t t_4 = (t_3 == 3);
switch (t_4) {
case INT64_C(1):
{
int32_t t_5 = v1.f3;
t_2 = t_5;
break;
}
default: {
t_2 = 1;
break;
}
}
v3 = t_2;
int32_t t_6;
uint8_t t_7 = v2;
switch (t_7) {
case INT64_C(1):
{
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v3, 3, &t_8), 0)) tn_panic(217, 15418261647, 0, 0);
t_6 = t_8;
break;
}
default: {
t_6 = v3;
break;
}
}
v4 = t_6;
int32_t t_9 = v1.f6;
int32_t t_10 = v0.f2;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(t_10, v4, &t_11), 0)) tn_panic(217, 15418261648, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_9, t_11, &t_12), 0)) tn_panic(217, 15418261648, 0, 0);
int32_t t_13;
uint8_t t_14 = v2;
switch (t_14) {
case INT64_C(1):
{
t_13 = v3;
break;
}
default: {
t_13 = 0;
break;
}
}
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_12, t_13, &t_15), 0)) tn_panic(217, 15418261648, 0, 0);
v5 = t_15;
int32_t t_16;
uint8_t t_17 = v0.f5;
uint8_t t_18 = t_17;
if (t_18) {
uint8_t t_19 = v1.f2;
t_18 = (t_19 != 0);
}
uint8_t t_20 = t_18;
switch (t_20) {
case INT64_C(1):
{
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v5, v4, &t_21), 0)) tn_panic(217, 15418261649, 0, 0);
t_16 = t_21;
break;
}
default: {
t_16 = v5;
break;
}
}
float t_22 = v0.f3;
float t_23 = v0.f4;
return ((S_pose__Spot){ .f0 = v5, .f1 = t_16, .f2 = t_22, .f3 = t_23 });
}
static inline S_vec4 f__parts_pose(S_pose__Spot v0) {
float v1;
float v2;
float v3;
float t_1 = v0.f2;
v1 = t_1;
v2 = (v1 * v1);
v3 = (v2 * v1);
S_vec4 t_2 = f_shader_new_vec4_float_float_float_float(((((2.0f) * v3) - ((3.0f) * v2)) + (1.0f)), ((v3 - ((2.0f) * v2)) + v1), (((-2.0f) * v3) + ((3.0f) * v2)), (v3 - v2));
return t_2;
}
static inline float f__number_pose(tn_arr * v0, S_pose_ClipTrack v1, S_pose__Spot v2, int32_t v3) {
float v4;
float v5;
S_vec4 v6;
int32_t t_1 = v2.f0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, v3, &t_2), 0)) tn_panic(217, 15418261662, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261662, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
v4 = t_4;
int32_t t_5 = v2.f0;
int32_t t_6 = v2.f1;
if ((t_5 == t_6)) {
return v4;
}
int32_t t_7 = v2.f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, v3, &t_8), 0)) tn_panic(217, 15418261664, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261664, t_9, v0->len);
float t_10 = ((float *)v0->p)[t_9];
v5 = t_10;
uint8_t t_11 = v1.f2;
if ((t_11 != 2)) {
float t_12 = v2.f2;
return (v4 + ((v5 - v4) * t_12));
}
S_vec4 t_13 = f__parts_pose(v2);
v6 = t_13;
float t_14 = v6.f0;
float t_15 = v6.f1;
int32_t t_16 = v2.f0;
int32_t t_17 = v1.f3;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_16, t_17, &t_18), 0)) tn_panic(217, 15418261667, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, v3, &t_19), 0)) tn_panic(217, 15418261667, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261667, t_20, v0->len);
float t_21 = ((float *)v0->p)[t_20];
float t_22 = v2.f3;
float t_23 = v6.f2;
float t_24 = v6.f3;
int32_t t_25 = v2.f1;
int32_t t_26 = v1.f3;
int32_t t_27; if (__builtin_expect(__builtin_sub_overflow(t_25, t_26, &t_27), 0)) tn_panic(217, 15418261667, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, v3, &t_28), 0)) tn_panic(217, 15418261667, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261667, t_29, v0->len);
float t_30 = ((float *)v0->p)[t_29];
float t_31 = v2.f3;
return ((((t_14 * v4) + (t_15 * (t_21 * t_22))) + (t_23 * v5)) + (t_24 * (t_30 * t_31)));
}
static inline S_vec3 f__three_pose(S_pose_ClipNumbers * v0, S_pose_ClipTrack v1, S_pose__Moment v2) {
S_pose__Spot v3;
S_vec3 v4;
S_vec3 v5;
S_vec4 v6;
S_pose__Spot t_1 = f__spot_pose(v2, v1);
v3 = t_1;
tn_arr * t_2 = v0->f2;
int32_t t_3 = v3.f0;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 15418261672, t_4, t_2->len);
S_vec3 t_5 = ((S_vec3 *)t_2->p)[t_4];
v4 = t_5;
int32_t t_6 = v3.f0;
int32_t t_7 = v3.f1;
if ((t_6 == t_7)) {
return v4;
}
tn_arr * t_8 = v0->f2;
int32_t t_9 = v3.f1;
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 15418261674, t_10, t_8->len);
S_vec3 t_11 = ((S_vec3 *)t_8->p)[t_10];
v5 = t_11;
uint8_t t_12 = v1.f2;
if ((t_12 != 2)) {
S_vec3 t_13 = f_shader_sub_vec3_vec3(v5, v4);
float t_14 = v3.f2;
S_vec3 t_15 = f_shader_mul_vec3_float(t_13, t_14);
S_vec3 t_16 = f_shader_add_vec3_vec3(v4, t_15);
return t_16;
}
S_vec4 t_17 = f__parts_pose(v3);
v6 = t_17;
float t_18 = v6.f0;
S_vec3 t_19 = f_shader_mul_vec3_float(v4, t_18);
tn_arr * t_20 = v0->f2;
int32_t t_21 = v3.f0;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, 1, &t_22), 0)) tn_panic(217, 15418261677, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15418261677, t_23, t_20->len);
S_vec3 t_24 = ((S_vec3 *)t_20->p)[t_23];
float t_25 = v3.f3;
S_vec3 t_26 = f_shader_mul_vec3_float(t_24, t_25);
float t_27 = v6.f1;
S_vec3 t_28 = f_shader_mul_vec3_float(t_26, t_27);
S_vec3 t_29 = f_shader_add_vec3_vec3(t_19, t_28);
float t_30 = v6.f2;
S_vec3 t_31 = f_shader_mul_vec3_float(v5, t_30);
S_vec3 t_32 = f_shader_add_vec3_vec3(t_29, t_31);
tn_arr * t_33 = v0->f2;
int32_t t_34 = v3.f1;
int32_t t_35; if (__builtin_expect(__builtin_sub_overflow(t_34, 1, &t_35), 0)) tn_panic(217, 15418261677, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_33->len, 0)) tn_panic(1, 15418261677, t_36, t_33->len);
S_vec3 t_37 = ((S_vec3 *)t_33->p)[t_36];
float t_38 = v3.f3;
S_vec3 t_39 = f_shader_mul_vec3_float(t_37, t_38);
float t_40 = v6.f3;
S_vec3 t_41 = f_shader_mul_vec3_float(t_39, t_40);
S_vec3 t_42 = f_shader_add_vec3_vec3(t_32, t_41);
return t_42;
}
static inline S_vec4 f__turn_pose(S_pose_ClipNumbers * v0, S_pose_ClipTrack v1, S_pose__Moment v2) {
S_pose__Spot v3;
S_vec4 v4;
S_vec4 v5;
S_vec4 v6;
S_pose__Spot t_1 = f__spot_pose(v2, v1);
v3 = t_1;
tn_arr * t_2 = v0->f3;
int32_t t_3 = v3.f0;
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 15418261682, t_4, t_2->len);
S_vec4 t_5 = ((S_vec4 *)t_2->p)[t_4];
v4 = t_5;
int32_t t_6 = v3.f0;
int32_t t_7 = v3.f1;
if ((t_6 == t_7)) {
return v4;
}
tn_arr * t_8 = v0->f3;
int32_t t_9 = v3.f1;
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 15418261684, t_10, t_8->len);
S_vec4 t_11 = ((S_vec4 *)t_8->p)[t_10];
v5 = t_11;
uint8_t t_12 = v1.f2;
if ((t_12 != 2)) {
float t_13 = v3.f2;
S_vec4 t_14 = f_between_pose(v4, v5, t_13);
return t_14;
}
S_vec4 t_15 = f__parts_pose(v3);
v6 = t_15;
float t_16 = v6.f0;
S_vec4 t_17 = f_shader_mul_vec4_float(v4, t_16);
tn_arr * t_18 = v0->f3;
int32_t t_19 = v3.f0;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 15418261687, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_18->len, 0)) tn_panic(1, 15418261687, t_21, t_18->len);
S_vec4 t_22 = ((S_vec4 *)t_18->p)[t_21];
float t_23 = v3.f3;
S_vec4 t_24 = f_shader_mul_vec4_float(t_22, t_23);
float t_25 = v6.f1;
S_vec4 t_26 = f_shader_mul_vec4_float(t_24, t_25);
S_vec4 t_27 = f_shader_add_vec4_vec4(t_17, t_26);
float t_28 = v6.f2;
S_vec4 t_29 = f_shader_mul_vec4_float(v5, t_28);
S_vec4 t_30 = f_shader_add_vec4_vec4(t_27, t_29);
tn_arr * t_31 = v0->f3;
int32_t t_32 = v3.f1;
int32_t t_33; if (__builtin_expect(__builtin_sub_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 15418261687, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_31->len, 0)) tn_panic(1, 15418261687, t_34, t_31->len);
S_vec4 t_35 = ((S_vec4 *)t_31->p)[t_34];
float t_36 = v3.f3;
S_vec4 t_37 = f_shader_mul_vec4_float(t_35, t_36);
float t_38 = v6.f3;
S_vec4 t_39 = f_shader_mul_vec4_float(t_37, t_38);
S_vec4 t_40 = f_shader_add_vec4_vec4(t_30, t_39);
S_vec4 t_41 = f_unit_turn_model_draft(t_40);
return t_41;
}
static inline uint8_t f__known_pose(S_pose_ClipTrack v0, int32_t v1) {
int32_t t_1 = v0.f0;
uint8_t t_2 = (t_1 >= 0);
if (t_2) {
int32_t t_3 = v0.f0;
t_2 = (t_3 < v1);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v0.f4;
t_4 = (t_5 > 0);
}
return t_4;
}
static void f__bend_pose(tn_arr * v0, S_pose_ClipNumbers * v1, S_pose_ClipTrack v2, S_pose__Moment v3, float v4) {
S_pose__Spot v5;
float v6;
int32_t v7;
int32_t v8;
S_pose__Spot t_1 = f__spot_pose(v3, v2);
v5 = t_1;
float t_2 = tn_min_f32(v4, (1.0f));
v6 = t_2;
int32_t t_3 = v2.f0;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(t_3, 74, &t_4), 0)) tn_panic(217, 15418261697, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 10, &t_5), 0)) tn_panic(217, 15418261697, 0, 0);
v7 = t_5;
int32_t t_6 = v2.f3;
int32_t t_7 = 64 < t_6 ? 64 : t_6;
int32_t t_8 = t_7;
int64_t l_9 = v0->len; void *d_9 = v0->p;
int64_t t_10 = v7;
int64_t t_11 = INT64_C(0) + t_10;
int64_t t_12 = v7;
int64_t t_13 = INT64_C(0) + t_12;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_11, 0, t_8) && tn_fits(t_11, 0, t_8, l_9) && tn_fits_int(t_13, 0, t_8) && tn_fits(t_13, 0, t_8, l_9), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_8; v8++) { 
int64_t t_14 = ((int64_t)v7 + (int64_t)v8);
float t_15 = ((float *)d_9)[t_14];
tn_arr * t_16 = v1->f1;
float t_17 = f__number_pose(t_16, v2, v5, v8);
float t_18 = ((float *)d_9)[((int64_t)v7 + (int64_t)v8)];
((float *)d_9)[t_14] = (t_15 + ((t_17 - t_18) * v6));
}
} else {
for (v8 = 0; v8 < t_8; v8++) { 
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v7, v8, &t_19), 0)) tn_panic(217, 15418261698, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_9, 0)) tn_panic(1, 15418261698, t_20, l_9);
float t_21 = ((float *)d_9)[t_20];
tn_arr * t_22 = v1->f1;
float t_23 = f__number_pose(t_22, v2, v5, v8);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v7, v8, &t_24), 0)) tn_panic(217, 15418261698, 0, 0);
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_9, 0)) tn_panic(1, 15418261698, t_25, l_9);
float t_26 = ((float *)d_9)[t_25];
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_9, 0)) tn_panic(1, 15418261698, t_20, l_9);
((float *)d_9)[t_20] = (t_21 + ((t_23 - t_26) * v6));
}

}

}
static void f_sample_pose(S_pose_Pose * v0, tn_arr * v1, S_pose_ClipNumbers * v2, float v3, float v4, tn_arr * v5) {
tn_arr * v6;
int32_t v7;
S_pose__Moment v8;
S_pose_ClipTrack v9;
S_vec4 v10;
S_vec3 v11;
S_vec3 v12;
S_vec3 v13;
S_vec3 v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((!((uint8_t)tn_lt_f32((0.0f), v4)))) {
return;
}
tn_arr * t_1 = v0->f0;
v6 = t_1;
int32_t t_2 = v6->len;
v7 = t_2;
S_pose__Moment t_3 = f__never();
v8 = t_3;
tn_arr * t_4 = v1;
int32_t t_5 = t_4->len;
int64_t l_6 = v5->len; void *d_6 = v5->p;
int64_t l_7 = v6->len; void *d_7 = v6->p;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { 
v9 = ((S_pose_ClipTrack *)t_4->p)[it_4];
uint8_t t_8 = f__known_pose(v9, v7);
uint8_t t_9 = (!t_8);
if (!t_9) {
int32_t t_10 = v5->len;
uint8_t t_11 = (t_10 > 0);
if (t_11) {
int32_t t_12 = v9.f0;
int32_t t_13 = v5->len;
uint8_t t_14 = (t_12 >= t_13);
if (!t_14) {
int32_t t_15 = v9.f0;
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_6, 0)) tn_panic(1, 15418261709, t_16, l_6);
int32_t t_17 = ((tn_u8 *)d_6)[t_16];
t_14 = (t_17 == 0);
}
t_11 = t_14;
}
t_9 = t_11;
}
if (t_9) {
continue;
}
tn_arr * t_18 = v2->f0;
S_pose__Moment t_19 = f__again_pose(v8, t_18, v9, v3);
v8 = t_19;
uint8_t t_20 = v9.f1;
uint8_t t_21 = t_20;
switch (t_21) {
case INT64_C(1):
{
S_vec4 t_22 = f__turn_pose(v2, v9, v8);
v10 = t_22;
int32_t t_23 = v9.f0;
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_7, 0)) tn_panic(1, 15418261714, t_24, l_7);
S_vec4 t_25;
uint8_t t_26 = (v4 >= (1.0f));
switch (t_26) {
case INT64_C(1):
{
t_25 = v10;
break;
}
default: {
int32_t t_27 = v9.f0;
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_7, 0)) tn_panic(1, 15418261714, t_28, l_7);
S_vec4 t_29 = ((S_pose_Row *)d_7)[t_28].f1;
S_vec4 t_30 = f_between_pose(t_29, v10, v4);
t_25 = t_30;
break;
}
}
((S_pose_Row *)d_7)[t_24].f1 = t_25;
break;
}
case INT64_C(0):
{
S_vec3 t_31 = f__three_pose(v2, v9, v8);
v11 = t_31;
int32_t t_32 = v9.f0;
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_7, 0)) tn_panic(1, 15418261718, t_33, l_7);
S_vec3 t_34 = ((S_pose_Row *)d_7)[t_33].f0;
v12 = t_34;
int32_t t_35 = v9.f0;
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_7, 0)) tn_panic(1, 15418261719, t_36, l_7);
S_vec3 t_37;
uint8_t t_38 = (v4 >= (1.0f));
switch (t_38) {
case INT64_C(1):
{
t_37 = v11;
break;
}
default: {
S_vec3 t_39 = f_shader_sub_vec3_vec3(v11, v12);
S_vec3 t_40 = f_shader_mul_vec3_float(t_39, v4);
S_vec3 t_41 = f_shader_add_vec3_vec3(v12, t_40);
t_37 = t_41;
break;
}
}
((S_pose_Row *)d_7)[t_36].f0 = t_37;
break;
}
case INT64_C(2):
{
S_vec3 t_42 = f__three_pose(v2, v9, v8);
v13 = t_42;
int32_t t_43 = v9.f0;
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_7, 0)) tn_panic(1, 15418261723, t_44, l_7);
S_vec3 t_45 = ((S_pose_Row *)d_7)[t_44].f2;
v14 = t_45;
int32_t t_46 = v9.f0;
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_7, 0)) tn_panic(1, 15418261724, t_47, l_7);
S_vec3 t_48;
uint8_t t_49 = (v4 >= (1.0f));
switch (t_49) {
case INT64_C(1):
{
t_48 = v13;
break;
}
default: {
S_vec3 t_50 = f_shader_sub_vec3_vec3(v13, v14);
S_vec3 t_51 = f_shader_mul_vec3_float(t_50, v4);
S_vec3 t_52 = f_shader_add_vec3_vec3(v14, t_51);
t_48 = t_52;
break;
}
}
((S_pose_Row *)d_7)[t_47].f2 = t_48;
break;
}
case INT64_C(3):
{
tn_arr * t_53 = v0->f1;
int32_t t_54 = t_53->len;
if ((t_54 > 0)) {
tn_arr * t_55 = v0->f1;
f__bend_pose(t_55, v2, v9, v8, v4);
}
break;
}
default: __builtin_unreachable();
}
}


}
static void f_rest_pose(tn_arr * v0, tn_arr * v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_5 = (int64_t)v2;
int64_t t_6 = (int64_t)v2;
S_vec3 t_7 = ((S_pose_Row *)d_4)[t_6].f0;
((S_pose_Row *)d_3)[t_5].f0 = t_7;
int64_t t_8 = (int64_t)v2;
int64_t t_9 = (int64_t)v2;
S_vec4 t_10 = ((S_pose_Row *)d_4)[t_9].f1;
((S_pose_Row *)d_3)[t_8].f1 = t_10;
int64_t t_11 = (int64_t)v2;
int64_t t_12 = (int64_t)v2;
S_vec3 t_13 = ((S_pose_Row *)d_4)[t_12].f2;
((S_pose_Row *)d_3)[t_11].f2 = t_13;
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_3, 0)) tn_panic(1, 15418261855, t_14, l_3);
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_4, 0)) tn_panic(1, 15418261855, t_15, l_4);
S_vec3 t_16 = ((S_pose_Row *)d_4)[t_15].f0;
((S_pose_Row *)d_3)[t_14].f0 = t_16;
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 15418261856, t_17, l_3);
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_4, 0)) tn_panic(1, 15418261856, t_18, l_4);
S_vec4 t_19 = ((S_pose_Row *)d_4)[t_18].f1;
((S_pose_Row *)d_3)[t_17].f1 = t_19;
int64_t t_20 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_3, 0)) tn_panic(1, 15418261857, t_20, l_3);
int64_t t_21 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_4, 0)) tn_panic(1, 15418261857, t_21, l_4);
S_vec3 t_22 = ((S_pose_Row *)d_4)[t_21].f2;
((S_pose_Row *)d_3)[t_20].f2 = t_22;
}

}

}
static inline S_mat4 f_local_pose(S_vec3 v0, S_vec4 v1, S_vec3 v2) {
S_mat4 v3;
S_mat4 t_1 = f_rotation(v1);
v3 = t_1;
S_vec4 t_2 = v3.f0;
float t_3 = v2.f0;
S_vec4 t_4 = f_shader_mul_vec4_float(t_2, t_3);
S_vec4 t_5 = v3.f1;
float t_6 = v2.f1;
S_vec4 t_7 = f_shader_mul_vec4_float(t_5, t_6);
S_vec4 t_8 = v3.f2;
float t_9 = v2.f2;
S_vec4 t_10 = f_shader_mul_vec4_float(t_8, t_9);
S_vec4 t_11 = f_shader_new_vec4_vec3_float(v0, (1.0f));
S_mat4 t_12 = f_shader_new_mat4_vec4_vec4_vec4_vec4(t_4, t_7, t_10, t_11);
return t_12;
}
static void f__place_node(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3) {
S_mat4 v4;
int32_t v5;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261870, t_1, v0->len);
S_vec3 t_2 = ((S_pose_Row *)v0->p)[t_1].f0;
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261870, t_3, v0->len);
S_vec4 t_4 = ((S_pose_Row *)v0->p)[t_3].f1;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 15418261870, t_5, v0->len);
S_vec3 t_6 = ((S_pose_Row *)v0->p)[t_5].f2;
S_mat4 t_7 = f_local_pose(t_2, t_4, t_6);
v4 = t_7;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 15418261871, t_8, v1->len);
int32_t t_9 = ((int32_t *)v1->p)[t_8];
v5 = t_9;
if ((v5 >= 0)) {
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 15418261872, t_10, v3->len);
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v3->len, 0)) tn_panic(1, 15418261872, t_11, v3->len);
S_mat4 t_12 = ((S_mat4 *)v3->p)[t_11];
S_mat4 t_13 = f_shader_mul_mat4_mat4(t_12, v4);
((S_mat4 *)v3->p)[t_10] = t_13;
} else {
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 15418261872, t_14, v3->len);
((S_mat4 *)v3->p)[t_14] = v4;
}
}
static void f_place_pose(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
tn_arr * t_1 = v2;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v4 = ((int32_t *)t_1->p)[it_1];
f__place_node(v0, v1, v4, v3);
}


}
static inline S_vec4 f_turn_of_pose(S_mat4 v0) {
float t_1 = v0.f0.f0;
float t_2 = v0.f0.f1;
float t_3 = v0.f0.f2;
S_vec3 t_4 = f_shader_new_vec3_float_float_float(t_1, t_2, t_3);
S_vec3 t_5 = f_direction_pose(t_4);
float t_6 = v0.f1.f0;
float t_7 = v0.f1.f1;
float t_8 = v0.f1.f2;
S_vec3 t_9 = f_shader_new_vec3_float_float_float(t_6, t_7, t_8);
S_vec3 t_10 = f_direction_pose(t_9);
float t_11 = v0.f2.f0;
float t_12 = v0.f2.f1;
float t_13 = v0.f2.f2;
S_vec3 t_14 = f_shader_new_vec3_float_float_float(t_11, t_12, t_13);
S_vec3 t_15 = f_direction_pose(t_14);
S_vec4 t_16 = f_turn_of_axes(t_5, t_10, t_15);
return t_16;
}
static inline S_vec4 f_turn_of_axes(S_vec3 v0, S_vec3 v1, S_vec3 v2) {
float v3;
float v4;
float v5;
float v6;
float v7;
float t_1 = v0.f0;
float t_2 = v1.f1;
float t_3 = v2.f2;
v3 = ((t_1 + t_2) + t_3);
if (((uint8_t)tn_lt_f32((0.0f), v3))) {
float t_4 = sqrtf((v3 + (1.0f)));
v4 = (t_4 * (2.0f));
float t_5 = v1.f2;
float t_6 = v2.f1;
float t_7 = v2.f0;
float t_8 = v0.f2;
float t_9 = v0.f1;
float t_10 = v1.f0;
S_vec4 t_11 = f_shader_new_vec4_float_float_float_float(((t_5 - t_6) / v4), ((t_7 - t_8) / v4), ((t_9 - t_10) / v4), (v4 / (4.0f)));
S_vec4 t_12 = f_unit_turn_model_draft(t_11);
return t_12;
}
float t_13 = v0.f0;
float t_14 = v1.f1;
uint8_t t_15 = ((uint8_t)tn_lt_f32(t_14, t_13));
if (t_15) {
float t_16 = v0.f0;
float t_17 = v2.f2;
t_15 = ((uint8_t)tn_lt_f32(t_17, t_16));
}
if (t_15) {
float t_18 = v0.f0;
float t_19 = v1.f1;
float t_20 = v2.f2;
float t_21 = sqrtf(((((1.0f) + t_18) - t_19) - t_20));
v5 = (t_21 * (2.0f));
float t_22 = v1.f0;
float t_23 = v0.f1;
float t_24 = v2.f0;
float t_25 = v0.f2;
float t_26 = v1.f2;
float t_27 = v2.f1;
S_vec4 t_28 = f_shader_new_vec4_float_float_float_float((v5 / (4.0f)), ((t_22 + t_23) / v5), ((t_24 + t_25) / v5), ((t_26 - t_27) / v5));
S_vec4 t_29 = f_unit_turn_model_draft(t_28);
return t_29;
}
float t_30 = v1.f1;
float t_31 = v2.f2;
if (((uint8_t)tn_lt_f32(t_31, t_30))) {
float t_32 = v1.f1;
float t_33 = v0.f0;
float t_34 = v2.f2;
float t_35 = sqrtf(((((1.0f) + t_32) - t_33) - t_34));
v6 = (t_35 * (2.0f));
float t_36 = v1.f0;
float t_37 = v0.f1;
float t_38 = v2.f1;
float t_39 = v1.f2;
float t_40 = v2.f0;
float t_41 = v0.f2;
S_vec4 t_42 = f_shader_new_vec4_float_float_float_float(((t_36 + t_37) / v6), (v6 / (4.0f)), ((t_38 + t_39) / v6), ((t_40 - t_41) / v6));
S_vec4 t_43 = f_unit_turn_model_draft(t_42);
return t_43;
}
float t_44 = v2.f2;
float t_45 = v0.f0;
float t_46 = v1.f1;
float t_47 = sqrtf(((((1.0f) + t_44) - t_45) - t_46));
v7 = (t_47 * (2.0f));
float t_48 = v2.f0;
float t_49 = v0.f2;
float t_50 = v2.f1;
float t_51 = v1.f2;
float t_52 = v0.f1;
float t_53 = v1.f0;
S_vec4 t_54 = f_shader_new_vec4_float_float_float_float(((t_48 + t_49) / v7), ((t_50 + t_51) / v7), (v7 / (4.0f)), ((t_52 - t_53) / v7));
S_vec4 t_55 = f_unit_turn_model_draft(t_54);
return t_55;
}
static inline uint8_t f_sure_sculpt_draw(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f__sure_vec(S_vectors_Vec v0) {
float t_1 = v0.f0;
uint8_t t_2 = f_sure_sculpt_draw(t_1);
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = v0.f1;
uint8_t t_5 = f_sure_sculpt_draw(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
uint8_t t_8 = f_sure_sculpt_draw(t_7);
t_6 = t_8;
}
return t_6;
}
static inline uint8_t f_sure_all(tn_arr * v0) {
S_mat4 v1;
int32_t v2;
S_vec4 v3;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v1 = ((S_mat4 *)t_1->p)[it_1];
{
for (v2 = 0; v2 < 4; v2++) { 
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 0,1,2,3,0 } };
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)((tn_str *)&s_3)->len, 0)) tn_panic(1, 133664079909, t_4, ((tn_str *)&s_3)->len);
int32_t t_5 = (uint8_t)((tn_str *)&s_3)->d[t_4];
S_vec4 t_6 = f_shader_at_mat4(v1, t_5);
v3 = t_6;
float t_7 = v3.f0;
uint8_t t_8 = f_sure_sculpt_draw(t_7);
uint8_t t_9 = (!t_8);
if (!t_9) {
float t_10 = v3.f1;
uint8_t t_11 = f_sure_sculpt_draw(t_10);
t_9 = (!t_11);
}
uint8_t t_12 = t_9;
if (!t_12) {
float t_13 = v3.f2;
uint8_t t_14 = f_sure_sculpt_draw(t_13);
t_12 = (!t_14);
}
uint8_t t_15 = t_12;
if (!t_15) {
float t_16 = v3.f3;
uint8_t t_17 = f_sure_sculpt_draw(t_16);
t_15 = (!t_17);
}
if (t_15) {
return 0;
}
}

}

}


return 1;
}
static inline float f__alpha_sculpt_draw(S_model_draft_DraftVertex v0, S_sculpt_draw_SculptPart v1) {
float t_1;
uint8_t t_2 = v1.f4;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = v0.f12;
t_1 = (((float)((t_4 >> (24 & 31)) & 255)) / (255.0f));
break;
}
default: {
t_1 = (1.0f);
break;
}
}
return t_1;
}
static inline uint8_t f__same_side(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1;
int32_t t_2 = v0->len;
uint8_t t_3 = (t_2 == 0);
switch (t_3) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 133664079919, t_4, v0->len);
int32_t t_5 = ((int32_t *)v0->p)[t_4];
t_1 = t_5;
break;
}
}
v3 = t_1;
uint8_t t_6 = (v3 >= 0);
if (t_6) {
t_6 = (v3 < v2);
}
return t_6;
}
static inline int32_t f_triangles_sculpt_draw(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
S_sculpt_draw_SculptPart v5;
v4 = 0;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v5 = ((S_sculpt_draw_SculptPart *)t_1->p)[it_1];
int32_t t_3 = v5.f0;
uint8_t t_4 = (t_3 < 0);
if (!t_4) {
int32_t t_5 = v5.f0;
t_4 = (t_5 > v1);
}
uint8_t t_6 = t_4;
if (!t_6) {
int32_t t_7 = v5.f1;
t_6 = (t_7 < 0);
}
uint8_t t_8 = t_6;
if (!t_8) {
int32_t t_9 = v5.f1;
int32_t t_10 = v5.f0;
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(v1, t_10, &t_11), 0)) tn_panic(217, 133664079927, 0, 0);
t_8 = (t_9 > t_11);
}
uint8_t t_12 = t_8;
if (!t_12) {
int32_t t_13 = v5.f1;
t_12 = ((t_13 % 3) != 0);
}
if (t_12) {
return (-1);
}
int32_t t_14 = v5.f1;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v4, (t_14 / 3), &t_15), 0)) tn_panic(217, 133664079928, 0, 0);
v4 = t_15;
uint8_t t_16 = (v4 > v3);
if (!t_16) {
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(v3, v4, &t_17), 0)) tn_panic(217, 133664079929, 0, 0);
t_16 = (v2 > t_17);
}
if (t_16) {
return (-1);
}
}


return v4;
}
static inline uint8_t f_corners_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int32_t v6, uint8_t v7, tn_arr * v8, tn_arr * v9) {
int32_t v10;
int32_t v11;
int32_t v12;
S_sculpt_draw_SculptPart v13;
int32_t v14;
int32_t v15;
uint8_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
S_vectors_Vec v22;
S_model_draft_DraftVertex v23;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v10 = 0;
v11 = 0;
v12 = 0;
tn_arr * t_1 = v4;
int32_t t_2 = t_1->len;
int64_t l_3 = v3->len; void *d_3 = v3->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
int64_t l_5 = v0->len; void *d_5 = v0->p;
int64_t l_6 = v2->len; void *d_6 = v2->p;
int64_t l_7 = v9->len; void *d_7 = v9->p;
int64_t l_8 = v8->len; void *d_8 = v8->p;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v13 = ((S_sculpt_draw_SculptPart *)t_1->p)[it_1];
int32_t t_9 = v13.f1;
int32_t t_10 = (t_9 / 3);
{
for (v14 = 0; v14 < t_10; v14++) { 
int32_t t_11 = v13.f0;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, (v14 * 3), &t_12), 0)) tn_panic(217, 133664079946, 0, 0);
v15 = t_12;
uint8_t t_13 = v7;
if (t_13) {
uint8_t t_14 = v13.f2;
uint8_t t_15 = t_14;
if (!t_15) {
uint8_t t_16 = v13.f3;
t_15 = t_16;
}
t_13 = t_15;
}
v16 = t_13;
int64_t t_17 = v15;
int64_t t_18 = INT64_C(0) + t_17;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_18, 0, 3) && tn_fits(t_18, 0, 3, l_3), 1), 1, 1.0)) {
for (v17 = 0; v17 < 3; v17++) { 
int32_t t_19 = ((int32_t *)d_3)[((int64_t)v15 + (int64_t)v17)];
v18 = t_19;
uint8_t t_20 = (v18 < 0);
if (!t_20) {
int32_t t_21 = v0->len;
t_20 = (v18 >= t_21);
}
uint8_t t_22 = t_20;
if (!t_22) {
int64_t t_23 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 133664079950, t_23, l_4);
int32_t t_24 = ((tn_u8 *)d_4)[t_23];
t_22 = (t_24 == 0);
}
uint8_t t_25 = t_22;
if (!t_25) {
int64_t t_26 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_5, 0)) tn_panic(1, 133664079950, t_26, l_5);
S_vectors_Vec t_27 = ((S_vectors_Vec *)d_5)[t_26];
uint8_t t_28 = f__sure_vec(t_27);
t_25 = (!t_28);
}
if (t_25) {
return 0;
}
uint8_t t_29 = f__same_side(v5, v18, v6);
if ((!t_29)) {
v16 = 0;
}
}
} else {
for (v17 = 0; v17 < 3; v17++) { 
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v15, v17, &t_30), 0)) tn_panic(217, 133664079949, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_3, 0)) tn_panic(1, 133664079949, t_31, l_3);
int32_t t_32 = ((int32_t *)d_3)[t_31];
v18 = t_32;
uint8_t t_33 = (v18 < 0);
if (!t_33) {
int32_t t_34 = v0->len;
t_33 = (v18 >= t_34);
}
uint8_t t_35 = t_33;
if (!t_35) {
int64_t t_36 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_4, 0)) tn_panic(1, 133664079950, t_36, l_4);
int32_t t_37 = ((tn_u8 *)d_4)[t_36];
t_35 = (t_37 == 0);
}
uint8_t t_38 = t_35;
if (!t_38) {
int64_t t_39 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_5, 0)) tn_panic(1, 133664079950, t_39, l_5);
S_vectors_Vec t_40 = ((S_vectors_Vec *)d_5)[t_39];
uint8_t t_41 = f__sure_vec(t_40);
t_38 = (!t_41);
}
if (t_38) {
return 0;
}
uint8_t t_42 = f__same_side(v5, v18, v6);
if ((!t_42)) {
v16 = 0;
}
}

}

int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_43), 0)) tn_panic(217, 133664079953, 0, 0);
v10 = t_43;
int32_t t_44;
uint8_t t_45 = v16;
if (t_45) {
t_45 = (v10 <= 1000000);
}
uint8_t t_46 = t_45;
switch (t_46) {
case INT64_C(1):
{
t_44 = v10;
break;
}
default: {
t_44 = 0;
break;
}
}
v19 = t_44;
int64_t t_47 = v15;
int64_t t_48 = INT64_C(0) + t_47;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_48, 0, 3) && tn_fits(t_48, 0, 3, l_3) && tn_counts_in(v11, INT64_C(1), 0, 3) && tn_counts_in(v12, INT64_C(1), 0, 3), 1), 1, 1.0)) {
for (v20 = 0; v20 < 3; v20++) { 
int32_t t_49 = ((int32_t *)d_3)[((int64_t)v15 + (int64_t)v20)];
v21 = t_49;
int64_t t_50 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_5, 0)) tn_panic(1, 133664079957, t_50, l_5);
S_vectors_Vec t_51 = ((S_vectors_Vec *)d_5)[t_50];
v22 = t_51;
uint8_t t_52 = v13.f2;
if (t_52) {
int64_t t_53 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_6, 0)) tn_panic(1, 133664079959, t_53, l_6);
S_model_draft_DraftVertex t_54 = ((S_model_draft_DraftVertex *)d_6)[t_53];
v23 = t_54;
float t_55 = v23.f6;
uint8_t t_56 = f_sure_sculpt_draw(t_55);
uint8_t t_57 = (!t_56);
if (!t_57) {
float t_58 = v23.f7;
uint8_t t_59 = f_sure_sculpt_draw(t_58);
t_57 = (!t_59);
}
if (t_57) {
return 0;
}
int64_t t_60 = (int64_t)v12;
float t_61 = v22.f0;
float t_62 = v22.f1;
float t_63 = v22.f2;
float t_64 = v23.f6;
float t_65 = v23.f7;
float t_66 = f__alpha_sculpt_draw(v23, v13);
S_sculpt_draw_SculptHoleCorner t_67 = (S_sculpt_draw_SculptHoleCorner){ .f0 = t_61, .f1 = t_62, .f2 = t_63, .f3 = v19, .f4 = t_64, .f5 = t_65, .f6 = t_66, .f7 = (0.0f) };
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_7, 0)) tn_panic(1, 133664079961, t_60, l_7);
((S_sculpt_draw_SculptHoleCorner *)d_7)[t_60] = t_67;
v12 = (v12 + 1);
} else {
int64_t t_68 = (int64_t)v11;
float t_69 = v22.f0;
float t_70 = v22.f1;
float t_71 = v22.f2;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_8, 0)) tn_panic(1, 133664079964, t_68, l_8);
((S_sculpt_draw_SculptCorner *)d_8)[t_68] = ((S_sculpt_draw_SculptCorner){ .f0 = t_69, .f1 = t_70, .f2 = t_71, .f3 = v19 });
v11 = (v11 + 1);
}
}
} else {
for (v20 = 0; v20 < 3; v20++) { 
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(v15, v20, &t_72), 0)) tn_panic(217, 133664079956, 0, 0);
int64_t t_73 = (int64_t)t_72;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_3, 0)) tn_panic(1, 133664079956, t_73, l_3);
int32_t t_74 = ((int32_t *)d_3)[t_73];
v21 = t_74;
int64_t t_75 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_5, 0)) tn_panic(1, 133664079957, t_75, l_5);
S_vectors_Vec t_76 = ((S_vectors_Vec *)d_5)[t_75];
v22 = t_76;
uint8_t t_77 = v13.f2;
if (t_77) {
int64_t t_78 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_6, 0)) tn_panic(1, 133664079959, t_78, l_6);
S_model_draft_DraftVertex t_79 = ((S_model_draft_DraftVertex *)d_6)[t_78];
v23 = t_79;
float t_80 = v23.f6;
uint8_t t_81 = f_sure_sculpt_draw(t_80);
uint8_t t_82 = (!t_81);
if (!t_82) {
float t_83 = v23.f7;
uint8_t t_84 = f_sure_sculpt_draw(t_83);
t_82 = (!t_84);
}
if (t_82) {
return 0;
}
int64_t t_85 = (int64_t)v12;
float t_86 = v22.f0;
float t_87 = v22.f1;
float t_88 = v22.f2;
float t_89 = v23.f6;
float t_90 = v23.f7;
float t_91 = f__alpha_sculpt_draw(v23, v13);
S_sculpt_draw_SculptHoleCorner t_92 = (S_sculpt_draw_SculptHoleCorner){ .f0 = t_86, .f1 = t_87, .f2 = t_88, .f3 = v19, .f4 = t_89, .f5 = t_90, .f6 = t_91, .f7 = (0.0f) };
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_7, 0)) tn_panic(1, 133664079961, t_85, l_7);
((S_sculpt_draw_SculptHoleCorner *)d_7)[t_85] = t_92;
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(v12, 1, &t_93), 0)) tn_panic(217, 133664079962, 0, 0);
v12 = t_93;
} else {
int64_t t_94 = (int64_t)v11;
float t_95 = v22.f0;
float t_96 = v22.f1;
float t_97 = v22.f2;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)l_8, 0)) tn_panic(1, 133664079964, t_94, l_8);
((S_sculpt_draw_SculptCorner *)d_8)[t_94] = ((S_sculpt_draw_SculptCorner){ .f0 = t_95, .f1 = t_96, .f2 = t_97, .f3 = v19 });
int32_t t_98; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_98), 0)) tn_panic(217, 133664079965, 0, 0);
v11 = t_98;
}
}

}

}

}

}


return 1;
}
static inline S_vectors_Vec f__put_sculpt_draw(S_mat4 v0, float v1, float v2, float v3) {
S_vec4 v4;
S_vec4 t_1 = f_shader_new_vec4_float_float_float_float(v1, v2, v3, (1.0f));
S_vec4 t_2 = f_shader_mul_mat4_vec4(v0, t_1);
v4 = t_2;
float t_3 = v4.f0;
float t_4 = v4.f1;
float t_5 = v4.f2;
return ((S_vectors_Vec){ .f0 = t_3, .f1 = t_4, .f2 = t_5 });
}
static inline int32_t f_hiding(tn_arr * v0, tn_arr * v1, tn_arr * v2, S_mat4 v3, tn_arr * v4) {
int32_t v5;
int32_t v6;
int32_t v7;
S_vectors_Vec v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = v1->len;
int32_t t_3 = t_2 > t_1 ? t_2 : t_1;
v5 = t_3;
int32_t t_4 = v2->len;
int32_t t_5 = t_4;
int64_t l_6 = v2->len; void *d_6 = v2->p;
int64_t l_7 = v0->len; void *d_7 = v0->p;
int64_t l_8 = v1->len; void *d_8 = v1->p;
int64_t l_9 = v4->len; void *d_9 = v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_6) && tn_fits(INT64_C(0), 0, t_5, l_9), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_5; v6++) { 
int32_t t_10 = ((int32_t *)d_6)[(int64_t)v6];
v7 = t_10;
uint8_t t_11 = (v7 < 0);
if (!t_11) {
t_11 = (v7 >= v5);
}
if (t_11) {
return v6;
}
S_vectors_Vec t_12;
int32_t t_13 = v0->len;
uint8_t t_14 = (t_13 > 0);
switch (t_14) {
case INT64_C(1):
{
int64_t t_15 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_7, 0)) tn_panic(1, 133664079984, t_15, l_7);
float t_16 = ((S_vectors_Vec *)d_7)[t_15].f0;
int64_t t_17 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_7, 0)) tn_panic(1, 133664079984, t_17, l_7);
float t_18 = ((S_vectors_Vec *)d_7)[t_17].f1;
int64_t t_19 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_7, 0)) tn_panic(1, 133664079984, t_19, l_7);
float t_20 = ((S_vectors_Vec *)d_7)[t_19].f2;
S_vectors_Vec t_21 = f__put_sculpt_draw(v3, t_16, t_18, t_20);
t_12 = t_21;
break;
}
default: {
int64_t t_22 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_8, 0)) tn_panic(1, 133664079984, t_22, l_8);
float t_23 = ((S_model_draft_DraftVertex *)d_8)[t_22].f0;
int64_t t_24 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_8, 0)) tn_panic(1, 133664079984, t_24, l_8);
float t_25 = ((S_model_draft_DraftVertex *)d_8)[t_24].f1;
int64_t t_26 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_8, 0)) tn_panic(1, 133664079984, t_26, l_8);
float t_27 = ((S_model_draft_DraftVertex *)d_8)[t_26].f2;
S_vectors_Vec t_28 = f__put_sculpt_draw(v3, t_23, t_25, t_27);
t_12 = t_28;
break;
}
}
v8 = t_12;
uint8_t t_29 = f__sure_vec(v8);
if ((!t_29)) {
return v6;
}
int64_t t_30 = (int64_t)v6;
float t_31 = v8.f0;
float t_32 = v8.f1;
float t_33 = v8.f2;
((S_sculpt_draw_SculptCorner *)d_9)[t_30] = ((S_sculpt_draw_SculptCorner){ .f0 = t_31, .f1 = t_32, .f2 = t_33, .f3 = 0 });
}
} else {
for (v6 = 0; v6 < t_5; v6++) { 
int64_t t_34 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_6, 0)) tn_panic(1, 133664079982, t_34, l_6);
int32_t t_35 = ((int32_t *)d_6)[t_34];
v7 = t_35;
uint8_t t_36 = (v7 < 0);
if (!t_36) {
t_36 = (v7 >= v5);
}
if (t_36) {
return v6;
}
S_vectors_Vec t_37;
int32_t t_38 = v0->len;
uint8_t t_39 = (t_38 > 0);
switch (t_39) {
case INT64_C(1):
{
int64_t t_40 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_7, 0)) tn_panic(1, 133664079984, t_40, l_7);
float t_41 = ((S_vectors_Vec *)d_7)[t_40].f0;
int64_t t_42 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_7, 0)) tn_panic(1, 133664079984, t_42, l_7);
float t_43 = ((S_vectors_Vec *)d_7)[t_42].f1;
int64_t t_44 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_7, 0)) tn_panic(1, 133664079984, t_44, l_7);
float t_45 = ((S_vectors_Vec *)d_7)[t_44].f2;
S_vectors_Vec t_46 = f__put_sculpt_draw(v3, t_41, t_43, t_45);
t_37 = t_46;
break;
}
default: {
int64_t t_47 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_8, 0)) tn_panic(1, 133664079984, t_47, l_8);
float t_48 = ((S_model_draft_DraftVertex *)d_8)[t_47].f0;
int64_t t_49 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_8, 0)) tn_panic(1, 133664079984, t_49, l_8);
float t_50 = ((S_model_draft_DraftVertex *)d_8)[t_49].f1;
int64_t t_51 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_8, 0)) tn_panic(1, 133664079984, t_51, l_8);
float t_52 = ((S_model_draft_DraftVertex *)d_8)[t_51].f2;
S_vectors_Vec t_53 = f__put_sculpt_draw(v3, t_48, t_50, t_52);
t_37 = t_53;
break;
}
}
v8 = t_37;
uint8_t t_54 = f__sure_vec(v8);
if ((!t_54)) {
return v6;
}
int64_t t_55 = (int64_t)v6;
float t_56 = v8.f0;
float t_57 = v8.f1;
float t_58 = v8.f2;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_9, 0)) tn_panic(1, 133664079986, t_55, l_9);
((S_sculpt_draw_SculptCorner *)d_9)[t_55] = ((S_sculpt_draw_SculptCorner){ .f0 = t_56, .f1 = t_57, .f2 = t_58, .f3 = 0 });
}

}

int32_t t_59 = v2->len;
return t_59;
}
static inline uint8_t f__palette_same(tn_arr * v0, S_sculpt_draw_SculptPart v1, S_sculpt_draw_SculptPart v2) {
int32_t v3;
int32_t t_1 = v1.f6;
int32_t t_2 = v2.f6;
if ((t_1 != t_2)) {
return 0;
}
int32_t t_3 = v1.f6;
int32_t t_4 = t_3;
int64_t l_5 = v0->len; void *d_5 = v0->p;
{
for (v3 = 0; v3 < t_4; v3++) { 
int32_t t_6 = v1.f5;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, v3, &t_7), 0)) tn_panic(217, 133664080009, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_5, 0)) tn_panic(1, 133664080009, t_8, l_5);
int32_t t_9 = ((int32_t *)d_5)[t_8];
int32_t t_10 = v2.f5;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v3, &t_11), 0)) tn_panic(217, 133664080009, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_5, 0)) tn_panic(1, 133664080009, t_12, l_5);
int32_t t_13 = ((int32_t *)d_5)[t_12];
if ((t_9 != t_13)) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f_skin_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5) {
tn_arr * v6;
int32_t v7;
S_sculpt_draw_SculptPart v8;
int32_t v9;
int32_t v10;
S_model_draft_DraftVertex v11;
tn_arr * v12;
tn_arr * v13;
float v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_arr_fill(t_1, &(int32_t){ (-1) }, 4, 133664080017);
v6 = t_2;
int32_t t_3 = v2->len;
int32_t t_4 = t_3;
int64_t l_5 = v2->len; void *d_5 = v2->p;
int64_t l_6 = v1->len; void *d_6 = v1->p;
int64_t l_7 = v6->len; void *d_7 = v6->p;
int64_t l_8 = v0->len; void *d_8 = v0->p;
int64_t l_9 = v3->len; void *d_9 = v3->p;
int64_t l_10 = v5->len; void *d_10 = v5->p;
char *m_11 = tn_mark();
{
for (v7 = 0; v7 < t_4; v7++) { tn_release(m_11);
int64_t t_12 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_5, 0)) tn_panic(1, 133664080019, t_12, l_5);
S_sculpt_draw_SculptPart t_13 = ((S_sculpt_draw_SculptPart *)d_5)[t_12];
v8 = t_13;
int32_t t_14 = v8.f0;
int32_t t_15 = v8.f0;
int32_t t_16 = v8.f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_15, t_16, &t_17), 0)) tn_panic(217, 133664080020, 0, 0);
int32_t t_18 = t_17;
char *m_19 = tn_mark();
{
for (v9 = t_14; v9 < t_18; v9++) { tn_release(m_19);
int64_t t_20 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_6, 0)) tn_panic(1, 133664080021, t_20, l_6);
int32_t t_21 = ((int32_t *)d_6)[t_20];
v10 = t_21;
uint8_t t_22 = (v10 < 0);
if (!t_22) {
int32_t t_23 = v0->len;
t_22 = (v10 >= t_23);
}
if (t_22) {
return 0;
}
int64_t t_24 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_7, 0)) tn_panic(1, 133664080023, t_24, l_7);
int32_t t_25 = ((int32_t *)d_7)[t_24];
if ((t_25 >= 0)) {
int64_t t_26 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_7, 0)) tn_panic(1, 133664080024, t_26, l_7);
int32_t t_27 = ((int32_t *)d_7)[t_26];
uint8_t t_28 = (t_27 != v7);
if (t_28) {
int64_t t_29 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_7, 0)) tn_panic(1, 133664080024, t_29, l_7);
int32_t t_30 = ((int32_t *)d_7)[t_29];
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_5, 0)) tn_panic(1, 133664080024, t_31, l_5);
S_sculpt_draw_SculptPart t_32 = ((S_sculpt_draw_SculptPart *)d_5)[t_31];
uint8_t t_33 = f__palette_same(v3, t_32, v8);
t_28 = (!t_33);
}
if (t_28) {
return 0;
}
continue;
}
int64_t t_34 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_7, 0)) tn_panic(1, 133664080027, t_34, l_7);
((int32_t *)d_7)[t_34] = v7;
int64_t t_35 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_8, 0)) tn_panic(1, 133664080028, t_35, l_8);
S_model_draft_DraftVertex t_36 = ((S_model_draft_DraftVertex *)d_8)[t_35];
v11 = t_36;
tn_arr * t_37 = tn_arr_new(4, 4, 133664080029);
((int32_t *)t_37->p)[0] = 0;
((int32_t *)t_37->p)[1] = 0;
((int32_t *)t_37->p)[2] = 0;
((int32_t *)t_37->p)[3] = 0;
v12 = t_37;
tn_arr * t_38 = tn_arr_new(4, 4, 133664080030);
((float *)t_38->p)[0] = (0.0f);
((float *)t_38->p)[1] = (0.0f);
((float *)t_38->p)[2] = (0.0f);
((float *)t_38->p)[3] = (0.0f);
v13 = t_38;
v14 = (0.0f);
int64_t l_39 = v12->len; void *d_39 = v12->p;
int64_t l_40 = v13->len; void *d_40 = v13->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_39) && tn_fits(INT64_C(0), 0, 4, l_40), 1), 1, 1.0)) {
for (v15 = 0; v15 < 4; v15++) { 
int32_t t_41 = v11.f14;
v16 = ((t_41 >> ((8 * v15) & 31)) & 255);
if ((v16 == 0)) {
continue;
}
int32_t t_42 = v11.f13;
v17 = ((t_42 >> ((8 * v15) & 31)) & 255);
int32_t t_43 = v8.f6;
if ((v17 >= t_43)) {
return 0;
}
int32_t t_44 = v8.f5;
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(t_44, v17, &t_45), 0)) tn_panic(217, 133664080037, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_9, 0)) tn_panic(1, 133664080037, t_46, l_9);
int32_t t_47 = ((int32_t *)d_9)[t_46];
v18 = t_47;
uint8_t t_48 = (v18 < 0);
if (!t_48) {
t_48 = (v18 >= v4);
}
if (t_48) {
return 0;
}
int64_t t_49 = (int64_t)v15;
((int32_t *)d_39)[t_49] = v18;
int64_t t_50 = (int64_t)v15;
((float *)d_40)[t_50] = (((float)v16) / (255.0f));
float t_51 = ((float *)d_40)[(int64_t)v15];
v14 = (v14 + t_51);
}
} else {
for (v15 = 0; v15 < 4; v15++) { 
int32_t t_52 = v11.f14;
v16 = ((t_52 >> ((8 * v15) & 31)) & 255);
if ((v16 == 0)) {
continue;
}
int32_t t_53 = v11.f13;
v17 = ((t_53 >> ((8 * v15) & 31)) & 255);
int32_t t_54 = v8.f6;
if ((v17 >= t_54)) {
return 0;
}
int32_t t_55 = v8.f5;
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v17, &t_56), 0)) tn_panic(217, 133664080037, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_9, 0)) tn_panic(1, 133664080037, t_57, l_9);
int32_t t_58 = ((int32_t *)d_9)[t_57];
v18 = t_58;
uint8_t t_59 = (v18 < 0);
if (!t_59) {
t_59 = (v18 >= v4);
}
if (t_59) {
return 0;
}
int64_t t_60 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_39, 0)) tn_panic(1, 133664080039, t_60, l_39);
((int32_t *)d_39)[t_60] = v18;
int64_t t_61 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_40, 0)) tn_panic(1, 133664080040, t_61, l_40);
((float *)d_40)[t_61] = (((float)v16) / (255.0f));
int64_t t_62 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_40, 0)) tn_panic(1, 133664080041, t_62, l_40);
float t_63 = ((float *)d_40)[t_62];
v14 = (v14 + t_63);
}

}

if ((!((uint8_t)tn_lt_f32((0.0f), v14)))) {
return 0;
}
int64_t t_64 = (int64_t)v10;
int64_t t_65 = (int64_t)0;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v12->len, 0)) tn_panic(1, 133664080044, t_65, v12->len);
int32_t t_66 = ((int32_t *)v12->p)[t_65];
int64_t t_67 = (int64_t)1;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v12->len, 0)) tn_panic(1, 133664080044, t_67, v12->len);
int32_t t_68 = ((int32_t *)v12->p)[t_67];
int64_t t_69 = (int64_t)2;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v12->len, 0)) tn_panic(1, 133664080044, t_69, v12->len);
int32_t t_70 = ((int32_t *)v12->p)[t_69];
int64_t t_71 = (int64_t)3;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v12->len, 0)) tn_panic(1, 133664080044, t_71, v12->len);
int32_t t_72 = ((int32_t *)v12->p)[t_71];
int64_t t_73 = (int64_t)0;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v13->len, 0)) tn_panic(1, 133664080044, t_73, v13->len);
float t_74 = ((float *)v13->p)[t_73];
int64_t t_75 = (int64_t)1;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v13->len, 0)) tn_panic(1, 133664080044, t_75, v13->len);
float t_76 = ((float *)v13->p)[t_75];
int64_t t_77 = (int64_t)2;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v13->len, 0)) tn_panic(1, 133664080044, t_77, v13->len);
float t_78 = ((float *)v13->p)[t_77];
int64_t t_79 = (int64_t)3;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v13->len, 0)) tn_panic(1, 133664080044, t_79, v13->len);
float t_80 = ((float *)v13->p)[t_79];
S_sculpt_draw_SculptSkin t_81 = (S_sculpt_draw_SculptSkin){ .f0 = t_66, .f1 = t_68, .f2 = t_70, .f3 = t_72, .f4 = t_74, .f5 = t_76, .f6 = t_78, .f7 = t_80 };
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_10, 0)) tn_panic(1, 133664080044, t_64, l_10);
((S_sculpt_draw_SculptSkin *)d_10)[t_64] = t_81;
}
tn_release(m_19);
}

}
tn_release(m_11);
}

return 1;
}
static inline uint8_t f_joints_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int32_t t_1 = v2->len;
int32_t t_2 = t_1;
int64_t l_3 = v2->len; void *d_3 = v2->p;
int64_t l_4 = v3->len; void *d_4 = v3->p;
int64_t l_5 = v0->len; void *d_5 = v0->p;
int64_t l_6 = v1->len; void *d_6 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4) && tn_fits(INT64_C(0), 0, t_2, l_6), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) { 
int32_t t_7 = ((int32_t *)d_3)[(int64_t)v4];
uint8_t t_8 = (t_7 < 0);
if (!t_8) {
int32_t t_9 = ((int32_t *)d_3)[(int64_t)v4];
int32_t t_10 = v0->len;
t_8 = (t_9 >= t_10);
}
if (t_8) {
return 0;
}
int64_t t_11 = (int64_t)v4;
int32_t t_12 = ((int32_t *)d_3)[(int64_t)v4];
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_5, 0)) tn_panic(1, 133664080054, t_13, l_5);
S_mat4 t_14 = ((S_mat4 *)d_5)[t_13];
S_mat4 t_15 = ((S_mat4 *)d_6)[(int64_t)v4];
S_mat4 t_16 = f_shader_mul_mat4_mat4(t_14, t_15);
((S_mat4 *)d_4)[t_11] = t_16;
}
} else {
for (v4 = 0; v4 < t_2; v4++) { 
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 133664080053, t_17, l_3);
int32_t t_18 = ((int32_t *)d_3)[t_17];
uint8_t t_19 = (t_18 < 0);
if (!t_19) {
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_3, 0)) tn_panic(1, 133664080053, t_20, l_3);
int32_t t_21 = ((int32_t *)d_3)[t_20];
int32_t t_22 = v0->len;
t_19 = (t_21 >= t_22);
}
if (t_19) {
return 0;
}
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 133664080054, t_23, l_4);
int64_t t_24 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_3, 0)) tn_panic(1, 133664080054, t_24, l_3);
int32_t t_25 = ((int32_t *)d_3)[t_24];
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_5, 0)) tn_panic(1, 133664080054, t_26, l_5);
S_mat4 t_27 = ((S_mat4 *)d_5)[t_26];
int64_t t_28 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_6, 0)) tn_panic(1, 133664080054, t_28, l_6);
S_mat4 t_29 = ((S_mat4 *)d_6)[t_28];
S_mat4 t_30 = f_shader_mul_mat4_mat4(t_27, t_29);
((S_mat4 *)d_4)[t_23] = t_30;
}

}

uint8_t t_31 = f_sure_all(v3);
return t_31;
}
static inline uint8_t f_numbered(tn_arr * v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4, tn_arr * v5) {
int32_t v6;
S_sculpt_draw_SculptPart v7;
int32_t v8;
uint8_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v6 = 0;
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v5->len; void *d_4 = v5->p;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v7 = ((S_sculpt_draw_SculptPart *)t_1->p)[it_1];
int32_t t_5 = v7.f1;
int32_t t_6 = (t_5 / 3);
{
for (v8 = 0; v8 < t_6; v8++) { 
v9 = 1;
{
for (v10 = 0; v10 < 3; v10++) { 
int32_t t_7 = v7.f0;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, (v8 * 3), &t_8), 0)) tn_panic(217, 133664080066, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, v10, &t_9), 0)) tn_panic(217, 133664080066, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 133664080066, t_10, l_3);
int32_t t_11 = ((int32_t *)d_3)[t_10];
v11 = t_11;
uint8_t t_12 = (v11 < 0);
if (!t_12) {
t_12 = (v11 >= v2);
}
if (t_12) {
return 0;
}
uint8_t t_13 = f__same_side(v3, v11, v4);
if ((!t_13)) {
v9 = 0;
}
}

}

int64_t t_14 = v6;
int64_t t_15 = 3;
int64_t t_16 = t_14 * t_15;
int64_t t_17 = INT64_C(0) + t_16;
if (__builtin_expect_with_probability(__builtin_expect(t_16 == (int32_t)t_16 && tn_fits_int(t_17, 0, 3) && tn_fits(t_17, 0, 3, l_4), 1), 1, 1.0)) {
for (v12 = 0; v12 < 3; v12++) { 
int64_t t_18 = (((int64_t)v6 * (int64_t)3) + (int64_t)v12);
int32_t t_19 = v7.f0;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, (v8 * 3), &t_20), 0)) tn_panic(217, 133664080070, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, v12, &t_21), 0)) tn_panic(217, 133664080070, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_3, 0)) tn_panic(1, 133664080070, t_22, l_3);
int32_t t_23 = ((int32_t *)d_3)[t_22];
int32_t t_24;
uint8_t t_25 = v9;
switch (t_25) {
case INT64_C(1):
{
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_26), 0)) tn_panic(217, 133664080070, 0, 0);
t_24 = t_26;
break;
}
default: {
t_24 = 0;
break;
}
}
((S_sculpt_draw_SculptIndex *)d_4)[t_18] = ((S_sculpt_draw_SculptIndex){ .f0 = t_23, .f1 = t_24 });
}
} else {
for (v12 = 0; v12 < 3; v12++) { 
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(v6, 3, &t_27), 0)) tn_panic(217, 133664080070, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, v12, &t_28), 0)) tn_panic(217, 133664080070, 0, 0);
int64_t t_29 = (int64_t)t_28;
int32_t t_30 = v7.f0;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, (v8 * 3), &t_31), 0)) tn_panic(217, 133664080070, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, v12, &t_32), 0)) tn_panic(217, 133664080070, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_3, 0)) tn_panic(1, 133664080070, t_33, l_3);
int32_t t_34 = ((int32_t *)d_3)[t_33];
int32_t t_35;
uint8_t t_36 = v9;
switch (t_36) {
case INT64_C(1):
{
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_37), 0)) tn_panic(217, 133664080070, 0, 0);
t_35 = t_37;
break;
}
default: {
t_35 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_4, 0)) tn_panic(1, 133664080070, t_29, l_4);
((S_sculpt_draw_SculptIndex *)d_4)[t_29] = ((S_sculpt_draw_SculptIndex){ .f0 = t_34, .f1 = t_35 });
}

}

int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_38), 0)) tn_panic(217, 133664080071, 0, 0);
v6 = t_38;
}

}

}


return 1;
}
static inline uint8_t f_holes(tn_arr * v0, S_sculpt_draw_SculptPart v1, tn_arr * v2) {
int32_t v3;
S_model_draft_DraftVertex v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v2->len; void *d_4 = v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) { 
S_model_draft_DraftVertex t_5 = ((S_model_draft_DraftVertex *)d_3)[(int64_t)v3];
v4 = t_5;
float t_6 = v4.f6;
uint8_t t_7 = f_sure_sculpt_draw(t_6);
uint8_t t_8 = (!t_7);
if (!t_8) {
float t_9 = v4.f7;
uint8_t t_10 = f_sure_sculpt_draw(t_9);
t_8 = (!t_10);
}
if (t_8) {
return 0;
}
int64_t t_11 = (int64_t)v3;
float t_12 = v4.f6;
float t_13 = v4.f7;
float t_14 = f__alpha_sculpt_draw(v4, v1);
((S_sculpt_draw_SculptHole *)d_4)[t_11] = ((S_sculpt_draw_SculptHole){ .f0 = t_12, .f1 = t_13, .f2 = t_14, .f3 = (0.0f) });
}
} else {
for (v3 = 0; v3 < t_2; v3++) { 
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_3, 0)) tn_panic(1, 133664080080, t_15, l_3);
S_model_draft_DraftVertex t_16 = ((S_model_draft_DraftVertex *)d_3)[t_15];
v4 = t_16;
float t_17 = v4.f6;
uint8_t t_18 = f_sure_sculpt_draw(t_17);
uint8_t t_19 = (!t_18);
if (!t_19) {
float t_20 = v4.f7;
uint8_t t_21 = f_sure_sculpt_draw(t_20);
t_19 = (!t_21);
}
if (t_19) {
return 0;
}
int64_t t_22 = (int64_t)v3;
float t_23 = v4.f6;
float t_24 = v4.f7;
float t_25 = f__alpha_sculpt_draw(v4, v1);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_4, 0)) tn_panic(1, 133664080082, t_22, l_4);
((S_sculpt_draw_SculptHole *)d_4)[t_22] = ((S_sculpt_draw_SculptHole){ .f0 = t_23, .f1 = t_24, .f2 = t_25, .f3 = (0.0f) });
}

}

return 1;
}
static inline uint8_t f_usable_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5) {
S_sculpt_draw_SculptHole v6;
S_sculpt_draw_SculptIndex v7;
S_sculpt_draw_SculptSkin v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
char *mark = tn_mark();
uint8_t t_1 = f_sure_all(v0);
if ((!t_1)) {
uint8_t t_2 = 0;
tn_release(mark); return t_2;
}
tn_arr * t_3 = v1;
int32_t t_4 = t_3->len;
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { 
v6 = ((S_sculpt_draw_SculptHole *)t_3->p)[it_3];
float t_5 = v6.f0;
uint8_t t_6 = f_sure_sculpt_draw(t_5);
uint8_t t_7 = (!t_6);
if (!t_7) {
float t_8 = v6.f1;
uint8_t t_9 = f_sure_sculpt_draw(t_8);
t_7 = (!t_9);
}
uint8_t t_10 = t_7;
if (!t_10) {
float t_11 = v6.f2;
uint8_t t_12 = f_sure_sculpt_draw(t_11);
t_10 = (!t_12);
}
uint8_t t_13 = t_10;
if (!t_13) {
float t_14 = v6.f3;
uint8_t t_15 = f_sure_sculpt_draw(t_14);
t_13 = (!t_15);
}
if (t_13) {
uint8_t t_16 = 0;
tn_release(mark); return t_16;
}
}


tn_arr * t_17 = v2;
int32_t t_18 = t_17->len;
for (int64_t it_17 = 0; it_17 < t_18; it_17++) { 
v7 = ((S_sculpt_draw_SculptIndex *)t_17->p)[it_17];
int32_t t_19 = v7.f0;
uint8_t t_20 = (t_19 < 0);
if (!t_20) {
int32_t t_21 = v7.f0;
t_20 = (t_21 >= v5);
}
if (t_20) {
uint8_t t_22 = 0;
tn_release(mark); return t_22;
}
}


tn_arr * t_23 = v3;
int32_t t_24 = t_23->len;
char *m_25 = tn_mark();
for (int64_t it_23 = 0; it_23 < t_24; it_23++) { tn_release(m_25);
v8 = ((S_sculpt_draw_SculptSkin *)t_23->p)[it_23];
int32_t t_26 = v8.f0;
int32_t t_27 = v8.f1;
int32_t t_28 = v8.f2;
int32_t t_29 = v8.f3;
tn_arr * t_30 = tn_arr_new(4, 4, 133664080097);
((int32_t *)t_30->p)[0] = t_26;
((int32_t *)t_30->p)[1] = t_27;
((int32_t *)t_30->p)[2] = t_28;
((int32_t *)t_30->p)[3] = t_29;
v9 = t_30;
float t_31 = v8.f4;
float t_32 = v8.f5;
float t_33 = v8.f6;
float t_34 = v8.f7;
tn_arr * t_35 = tn_arr_new(4, 4, 133664080098);
((float *)t_35->p)[0] = t_31;
((float *)t_35->p)[1] = t_32;
((float *)t_35->p)[2] = t_33;
((float *)t_35->p)[3] = t_34;
v10 = t_35;
int64_t l_36 = v10->len; void *d_36 = v10->p;
int64_t l_37 = v9->len; void *d_37 = v9->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_36) && tn_fits(INT64_C(0), 0, 4, l_37), 1), 1, 1.0)) {
for (v11 = 0; v11 < 4; v11++) { 
float t_38 = ((float *)d_36)[(int64_t)v11];
uint8_t t_39 = (t_38 >= (0.0f));
if (t_39) {
float t_40 = ((float *)d_36)[(int64_t)v11];
t_39 = (t_40 <= (1.0f));
}
if ((!t_39)) {
uint8_t t_41 = 0;
tn_release(mark); return t_41;
}
float t_42 = ((float *)d_36)[(int64_t)v11];
uint8_t t_43 = ((uint8_t)tn_lt_f32((0.0f), t_42));
if (t_43) {
int32_t t_44 = ((int32_t *)d_37)[(int64_t)v11];
uint8_t t_45 = (t_44 < 0);
if (!t_45) {
int32_t t_46 = ((int32_t *)d_37)[(int64_t)v11];
t_45 = (t_46 >= v4);
}
t_43 = t_45;
}
if (t_43) {
uint8_t t_47 = 0;
tn_release(mark); return t_47;
}
}
} else {
for (v11 = 0; v11 < 4; v11++) { 
int64_t t_48 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_36, 0)) tn_panic(1, 133664080100, t_48, l_36);
float t_49 = ((float *)d_36)[t_48];
uint8_t t_50 = (t_49 >= (0.0f));
if (t_50) {
int64_t t_51 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_36, 0)) tn_panic(1, 133664080100, t_51, l_36);
float t_52 = ((float *)d_36)[t_51];
t_50 = (t_52 <= (1.0f));
}
if ((!t_50)) {
uint8_t t_53 = 0;
tn_release(mark); return t_53;
}
int64_t t_54 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_36, 0)) tn_panic(1, 133664080101, t_54, l_36);
float t_55 = ((float *)d_36)[t_54];
uint8_t t_56 = ((uint8_t)tn_lt_f32((0.0f), t_55));
if (t_56) {
int64_t t_57 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_37, 0)) tn_panic(1, 133664080101, t_57, l_37);
int32_t t_58 = ((int32_t *)d_37)[t_57];
uint8_t t_59 = (t_58 < 0);
if (!t_59) {
int64_t t_60 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_37, 0)) tn_panic(1, 133664080101, t_60, l_37);
int32_t t_61 = ((int32_t *)d_37)[t_60];
t_59 = (t_61 >= v4);
}
t_56 = t_59;
}
if (t_56) {
uint8_t t_62 = 0;
tn_release(mark); return t_62;
}
}

}

}
tn_release(m_25);

uint8_t t_63 = 1;
tn_release(mark); return t_63;
}
static void f_rows_sculpt_draw(tn_arr * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
S_vec4 v4;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
{
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_5 = v2;
int64_t t_6 = 12;
int64_t t_7 = t_5 * t_6;
int64_t t_8 = INT64_C(0) + t_7;
int64_t t_9 = v2;
int64_t t_10 = 12;
int64_t t_11 = t_9 * t_10;
int64_t t_12 = 4;
int64_t t_13 = t_11 + t_12;
int64_t t_14 = INT64_C(0) + t_13;
int64_t t_15 = v2;
int64_t t_16 = 12;
int64_t t_17 = t_15 * t_16;
int64_t t_18 = 8;
int64_t t_19 = t_17 + t_18;
int64_t t_20 = INT64_C(0) + t_19;
if (__builtin_expect_with_probability(__builtin_expect(t_7 == (int32_t)t_7 && tn_fits_int(t_8, 0, 4) && tn_fits(t_8, 0, 4, l_4) && t_11 == (int32_t)t_11 && t_13 == (int32_t)t_13 && tn_fits_int(t_14, 0, 4) && tn_fits(t_14, 0, 4, l_4) && t_17 == (int32_t)t_17 && t_19 == (int32_t)t_19 && tn_fits_int(t_20, 0, 4) && tn_fits(t_20, 0, 4, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < 4; v3++) { 
int64_t t_21 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_3, 0)) tn_panic(1, 133664080111, t_21, l_3);
S_mat4 t_22 = ((S_mat4 *)d_3)[t_21];
static const struct { int32_t len; char d[5]; } s_23 = { 4, { 0,1,2,3,0 } };
int64_t t_24 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)((tn_str *)&s_23)->len, 0)) tn_panic(1, 133664080111, t_24, ((tn_str *)&s_23)->len);
int32_t t_25 = (uint8_t)((tn_str *)&s_23)->d[t_24];
S_vec4 t_26 = f_shader_at_mat4(t_22, t_25);
v4 = t_26;
int64_t t_27 = (((int64_t)v2 * (int64_t)12) + (int64_t)v3);
float t_28 = v4.f0;
((float *)d_4)[t_27] = t_28;
int64_t t_29 = ((((int64_t)v2 * (int64_t)12) + (int64_t)4) + (int64_t)v3);
float t_30 = v4.f1;
((float *)d_4)[t_29] = t_30;
int64_t t_31 = ((((int64_t)v2 * (int64_t)12) + (int64_t)8) + (int64_t)v3);
float t_32 = v4.f2;
((float *)d_4)[t_31] = t_32;
}
} else {
for (v3 = 0; v3 < 4; v3++) { 
int64_t t_33 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_3, 0)) tn_panic(1, 133664080111, t_33, l_3);
S_mat4 t_34 = ((S_mat4 *)d_3)[t_33];
static const struct { int32_t len; char d[5]; } s_35 = { 4, { 0,1,2,3,0 } };
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)((tn_str *)&s_35)->len, 0)) tn_panic(1, 133664080111, t_36, ((tn_str *)&s_35)->len);
int32_t t_37 = (uint8_t)((tn_str *)&s_35)->d[t_36];
S_vec4 t_38 = f_shader_at_mat4(t_34, t_37);
v4 = t_38;
int32_t t_39; if (__builtin_expect(__builtin_mul_overflow(v2, 12, &t_39), 0)) tn_panic(217, 133664080112, 0, 0);
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, v3, &t_40), 0)) tn_panic(217, 133664080112, 0, 0);
int64_t t_41 = (int64_t)t_40;
float t_42 = v4.f0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_4, 0)) tn_panic(1, 133664080112, t_41, l_4);
((float *)d_4)[t_41] = t_42;
int32_t t_43; if (__builtin_expect(__builtin_mul_overflow(v2, 12, &t_43), 0)) tn_panic(217, 133664080113, 0, 0);
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(t_43, 4, &t_44), 0)) tn_panic(217, 133664080113, 0, 0);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(t_44, v3, &t_45), 0)) tn_panic(217, 133664080113, 0, 0);
int64_t t_46 = (int64_t)t_45;
float t_47 = v4.f1;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_4, 0)) tn_panic(1, 133664080113, t_46, l_4);
((float *)d_4)[t_46] = t_47;
int32_t t_48; if (__builtin_expect(__builtin_mul_overflow(v2, 12, &t_48), 0)) tn_panic(217, 133664080114, 0, 0);
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(t_48, 8, &t_49), 0)) tn_panic(217, 133664080114, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, v3, &t_50), 0)) tn_panic(217, 133664080114, 0, 0);
int64_t t_51 = (int64_t)t_50;
float t_52 = v4.f2;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_4, 0)) tn_panic(1, 133664080114, t_51, l_4);
((float *)d_4)[t_51] = t_52;
}

}

}

}

}
static inline uint8_t f_seen_sculpt_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5) {
tn_arr * v6;
tn_arr * v7;
int32_t v8;
S_sculpt_draw_SculptSeen v9;
uint8_t v10;
char *mark = tn_mark();
int32_t t_1 = v2->len;
tn_arr * t_2 = tn_arr_fill(t_1, &(uint8_t){ 0 }, 1, 133664080136);
v6 = t_2;
int32_t t_3 = v4->len;
tn_arr * t_4 = tn_arr_fill(t_3, &(int64_t){ ((int64_t)INT64_C(0)) }, 8, 133664080137);
v7 = t_4;
int32_t t_5 = v4->len;
int32_t t_6 = t_5;
int64_t l_7 = v4->len; void *d_7 = v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_6; v8++) { 
int64_t t_8 = (int64_t)v8;
((int32_t *)d_7)[t_8] = (-1);
}
} else {
for (v8 = 0; v8 < t_6; v8++) { 
int64_t t_9 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_7, 0)) tn_panic(1, 133664080138, t_9, l_7);
((int32_t *)d_7)[t_9] = (-1);
}

}

int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v5->len, 0)) tn_panic(1, 133664080139, t_10, v5->len);
((int32_t *)v5->p)[t_10] = (-1);
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v5->len, 0)) tn_panic(1, 133664080140, t_11, v5->len);
((int32_t *)v5->p)[t_11] = 0;
tn_arr * t_12 = v0;
int32_t t_13 = t_12->len;
int64_t l_14 = v1->len; void *d_14 = v1->p;
int64_t l_15 = v4->len; void *d_15 = v4->p;
int64_t l_16 = v7->len; void *d_16 = v7->p;
int64_t l_17 = v2->len; void *d_17 = v2->p;
int64_t l_18 = v6->len; void *d_18 = v6->p;
int64_t l_19 = v5->len; void *d_19 = v5->p;
for (int64_t it_12 = 0; it_12 < t_13; it_12++) { 
v9 = ((S_sculpt_draw_SculptSeen *)t_12->p)[it_12];
uint8_t t_20 = v9.f6;
uint8_t t_21 = (!t_20);
if (!t_21) {
int32_t t_22 = v9.f1;
t_21 = (t_22 < 0);
}
uint8_t t_23 = t_21;
if (!t_23) {
int32_t t_24 = v9.f1;
int32_t t_25 = v1->len;
t_23 = (t_24 >= t_25);
}
uint8_t t_26 = t_23;
if (!t_26) {
int32_t t_27 = v9.f2;
t_26 = (t_27 < 0);
}
uint8_t t_28 = t_26;
if (!t_28) {
int32_t t_29 = v9.f2;
int32_t t_30 = v4->len;
t_28 = (t_29 >= t_30);
}
if (t_28) {
uint8_t t_31 = 7;
tn_release(mark); return t_31;
}
uint8_t t_32 = v9.f7;
uint8_t t_33 = (!t_32);
if (!t_33) {
int32_t t_34 = v9.f5;
t_33 = (t_34 == 0);
}
uint8_t t_35 = t_33;
if (!t_35) {
int64_t t_36 = v9.f0;
t_35 = (t_36 == INT64_C(0));
}
uint8_t t_37 = t_35;
if (!t_37) {
int32_t t_38 = v9.f1;
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_14, 0)) tn_panic(1, 133664080143, t_39, l_14);
int32_t t_40 = ((int32_t *)d_14)[t_39];
int32_t t_41 = v9.f2;
t_37 = (t_40 != t_41);
}
if (t_37) {
uint8_t t_42 = 3;
tn_release(mark); return t_42;
}
int32_t t_43 = v9.f2;
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_15, 0)) tn_panic(1, 133664080144, t_44, l_15);
int32_t t_45 = ((int32_t *)d_15)[t_44];
uint8_t t_46 = (t_45 >= 0);
if (t_46) {
int32_t t_47 = v9.f2;
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_15, 0)) tn_panic(1, 133664080144, t_48, l_15);
int32_t t_49 = ((int32_t *)d_15)[t_48];
int32_t t_50 = v9.f1;
t_46 = (t_49 != t_50);
}
uint8_t t_51 = t_46;
if (!t_51) {
int32_t t_52 = v9.f2;
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_16, 0)) tn_panic(1, 133664080144, t_53, l_16);
int64_t t_54 = ((int64_t *)d_16)[t_53];
uint8_t t_55 = (t_54 != INT64_C(0));
if (t_55) {
int32_t t_56 = v9.f2;
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_16, 0)) tn_panic(1, 133664080144, t_57, l_16);
int64_t t_58 = ((int64_t *)d_16)[t_57];
int64_t t_59 = v9.f0;
t_55 = (t_58 != t_59);
}
t_51 = t_55;
}
if (t_51) {
uint8_t t_60 = 6;
tn_release(mark); return t_60;
}
int32_t t_61 = v9.f2;
int64_t t_62 = (int64_t)t_61;
int32_t t_63 = v9.f1;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_15, 0)) tn_panic(1, 133664080145, t_62, l_15);
((int32_t *)d_15)[t_62] = t_63;
int32_t t_64 = v9.f2;
int64_t t_65 = (int64_t)t_64;
int64_t t_66 = v9.f0;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_16, 0)) tn_panic(1, 133664080146, t_65, l_16);
((int64_t *)d_16)[t_65] = t_66;
int32_t t_67 = v9.f2;
if ((t_67 != v3)) {
continue;
}
int32_t t_68 = v9.f3;
uint8_t t_69 = (t_68 < 0);
if (!t_69) {
int32_t t_70 = v9.f3;
int32_t t_71 = v2->len;
t_69 = (t_70 >= t_71);
}
uint8_t t_72 = t_69;
if (!t_72) {
int32_t t_73 = v9.f3;
int64_t t_74 = (int64_t)t_73;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_17, 0)) tn_panic(1, 133664080148, t_74, l_17);
int32_t t_75 = ((S_sculpt_draw_SculptPart *)d_17)[t_74].f0;
int32_t t_76 = v9.f4;
t_72 = (t_75 != t_76);
}
uint8_t t_77 = t_72;
if (!t_77) {
int32_t t_78 = v9.f3;
int64_t t_79 = (int64_t)t_78;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_17, 0)) tn_panic(1, 133664080148, t_79, l_17);
int32_t t_80 = ((S_sculpt_draw_SculptPart *)d_17)[t_79].f1;
int32_t t_81 = v9.f5;
t_77 = (t_80 != t_81);
}
if (t_77) {
uint8_t t_82 = 5;
tn_release(mark); return t_82;
}
int32_t t_83 = v9.f3;
int64_t t_84 = (int64_t)t_83;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_18, 0)) tn_panic(1, 133664080149, t_84, l_18);
uint8_t t_85 = ((tn_u8 *)d_18)[t_84];
if (t_85) {
uint8_t t_86 = 8;
tn_release(mark); return t_86;
}
int32_t t_87 = v9.f3;
int64_t t_88 = (int64_t)t_87;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_18, 0)) tn_panic(1, 133664080150, t_88, l_18);
((tn_u8 *)d_18)[t_88] = 1;
int64_t t_89 = (int64_t)0;
int32_t t_90 = v9.f1;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_19, 0)) tn_panic(1, 133664080151, t_89, l_19);
((int32_t *)d_19)[t_89] = t_90;
uint8_t t_91 = v9.f8;
if (t_91) {
int64_t t_92 = (int64_t)1;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_19, 0)) tn_panic(1, 133664080152, t_92, l_19);
((int32_t *)d_19)[t_92] = 1;
}
uint8_t t_93 = v9.f8;
uint8_t t_94 = t_93;
if (t_94) {
uint8_t t_95 = v9.f9;
t_94 = (!t_95);
}
if (t_94) {
uint8_t t_96 = 3;
tn_release(mark); return t_96;
}
}


int64_t t_97 = (int64_t)0;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v5->len, 0)) tn_panic(1, 133664080155, t_97, v5->len);
int32_t t_98 = ((int32_t *)v5->p)[t_97];
if ((t_98 < 0)) {
uint8_t t_99 = 4;
tn_release(mark); return t_99;
}
uint8_t t_100;
tn_arr *x_101 = v6;
int64_t n_101 = x_101->len;
tn_u8 *p_101 = x_101->p;
uint8_t t_101 = 1;
struct c_mesh_reduce_136 c_mesh_reduce_136 = { p_101, 0 };
if (tn_par(w_mesh_reduce_134, &c_mesh_reduce_136, sizeof c_mesh_reduce_136, n_101, 2, 1)) {
t_101 = !tn_par_any();
} else {
for (int64_t i_101 = 0; i_101 < n_101; i_101++) {
v10 = p_101[i_101];
if (!v10) { t_101 = 0; break; }
}
}
uint8_t t_102 = t_101;
switch (t_102) {
case INT64_C(1):
{
t_100 = 0;
break;
}
default: {
t_100 = 8;
break;
}
}
uint8_t t_103 = t_100;
tn_release(mark); return t_103;
}
static tn_str * f_sent_text(uint8_t v0) {
uint8_t t_1 = v0;
switch (t_1) {
case INT64_C(0):
{
static const struct { int32_t len; char d[54]; } s_2 = { 53, { 97,99,116,117,97,108,32,82,101,110,100,101,114,101,114,51,68,32,100,105,114,101,99,116,32,109,97,105,110,45,99,111,108,111,117,114,32,100,114,97,119,32,119,97,115,32,101,110,99,111,100,101,100,0 } };
return ((tn_str *)&s_2);
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[58]; } s_3 = { 57, { 115,116,97,103,101,100,32,97,110,100,32,101,110,99,111,100,101,100,32,109,111,100,101,108,32,100,114,97,119,115,32,98,101,108,111,110,103,32,116,111,32,100,105,102,102,101,114,101,110,116,32,102,114,97,109,101,115,0 } };
return ((tn_str *)&s_3);
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[48]; } s_4 = { 47, { 82,101,110,100,101,114,101,114,51,68,32,104,97,115,32,110,111,116,32,101,110,99,111,100,101,100,32,116,104,101,32,109,97,105,110,32,111,112,97,113,117,101,32,112,97,115,115,0 } };
return ((tn_str *)&s_4);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[56]; } s_5 = { 55, { 82,101,110,100,101,114,101,114,51,68,32,115,117,98,109,105,115,115,105,111,110,32,116,114,97,99,107,105,110,103,32,116,114,117,110,99,97,116,101,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,0 } };
return ((tn_str *)&s_5);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[55]; } s_6 = { 54, { 82,101,110,100,101,114,101,114,51,68,32,110,101,118,101,114,32,101,110,99,111,100,101,100,32,97,108,108,32,101,120,112,101,99,116,101,100,32,109,111,100,101,108,32,112,114,105,109,105,116,105,118,101,115,0 } };
return ((tn_str *)&s_6);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[49]; } s_7 = { 48, { 82,101,110,100,101,114,101,114,51,68,32,101,110,99,111,100,101,100,32,97,32,100,105,102,102,101,114,101,110,116,32,100,114,97,119,47,76,79,68,47,112,105,112,101,108,105,110,101,0 } };
return ((tn_str *)&s_7);
break;
}
default: __builtin_unreachable();
}
}
static inline uint8_t f__same_place_sculpt_sent(S_mat4 v0, S_mat4 v1) {
int32_t v2;
S_vec4 v3;
S_vec4 v4;
{
for (v2 = 0; v2 < 4; v2++) { 
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 0,1,2,3,0 } };
int64_t t_2 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)((tn_str *)&s_1)->len, 0)) tn_panic(1, 51824820262, t_2, ((tn_str *)&s_1)->len);
int32_t t_3 = (uint8_t)((tn_str *)&s_1)->d[t_2];
S_vec4 t_4 = f_shader_at_mat4(v0, t_3);
v3 = t_4;
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 0,1,2,3,0 } };
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)((tn_str *)&s_5)->len, 0)) tn_panic(1, 51824820263, t_6, ((tn_str *)&s_5)->len);
int32_t t_7 = (uint8_t)((tn_str *)&s_5)->d[t_6];
S_vec4 t_8 = f_shader_at_mat4(v1, t_7);
v4 = t_8;
float t_9 = v3.f0;
float t_10 = v4.f0;
uint8_t t_11 = (t_9 != t_10);
if (!t_11) {
float t_12 = v3.f1;
float t_13 = v4.f1;
t_11 = (t_12 != t_13);
}
uint8_t t_14 = t_11;
if (!t_14) {
float t_15 = v3.f2;
float t_16 = v4.f2;
t_14 = (t_15 != t_16);
}
uint8_t t_17 = t_14;
if (!t_17) {
float t_18 = v3.f3;
float t_19 = v4.f3;
t_17 = (t_18 != t_19);
}
if (t_17) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__same_holes(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1) {
int32_t t_1 = v0.f8;
int32_t t_2 = v1.f8;
uint8_t t_3 = (t_1 == t_2);
if (t_3) {
float t_4 = v0.f11;
float t_5 = v1.f11;
t_3 = (t_4 == t_5);
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f12;
float t_8 = v1.f12;
t_6 = (t_7 == t_8);
}
uint8_t t_9 = t_6;
if (t_9) {
float t_10 = v0.f13;
float t_11 = v1.f13;
t_9 = (t_10 == t_11);
}
uint8_t t_12 = t_9;
if (t_12) {
float t_13 = v0.f14;
float t_14 = v1.f14;
t_12 = (t_13 == t_14);
}
uint8_t t_15 = t_12;
if (t_15) {
float t_16 = v0.f15;
float t_17 = v1.f15;
t_15 = (t_16 == t_17);
}
uint8_t t_18 = t_15;
if (t_18) {
float t_19 = v0.f16;
float t_20 = v1.f16;
t_18 = (t_19 == t_20);
}
uint8_t t_21 = t_18;
if (t_21) {
float t_22 = v0.f17;
float t_23 = v1.f17;
t_21 = (t_22 == t_23);
}
return t_21;
}
static inline uint8_t f__same_sculpt_sent(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1) {
uint8_t v2;
int32_t v3;
int32_t t_1 = v0.f9;
v2 = ((t_1 & 8) != 0);
int32_t t_2;
uint8_t t_3 = v2;
switch (t_3) {
case INT64_C(1):
{
t_2 = (-1);
break;
}
default: {
t_2 = (~16);
break;
}
}
v3 = t_2;
int32_t t_4 = v0.f4;
int32_t t_5 = v1.f4;
uint8_t t_6 = (t_4 != t_5);
if (!t_6) {
int32_t t_7 = v0.f5;
int32_t t_8 = v1.f5;
t_6 = (t_7 != t_8);
}
uint8_t t_9 = t_6;
if (!t_9) {
int32_t t_10 = v0.f6;
int32_t t_11 = v1.f6;
t_9 = (t_10 != t_11);
}
uint8_t t_12 = t_9;
if (!t_12) {
int32_t t_13 = v0.f7;
int32_t t_14 = v1.f7;
t_12 = (t_13 != t_14);
}
uint8_t t_15 = t_12;
if (!t_15) {
int32_t t_16 = v0.f9;
int32_t t_17 = v1.f9;
t_15 = ((t_16 & v3) != (t_17 & v3));
}
if (t_15) {
return 0;
}
uint8_t t_18 = (!v2);
if (!t_18) {
uint8_t t_19 = f__same_holes(v0, v1);
t_18 = t_19;
}
return t_18;
}
static inline uint8_t f__of_sculpt_sent(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
uint8_t t_3 = (t_1 == t_2);
if (t_3) {
int32_t t_4 = v0.f1;
int32_t t_5 = v1.f1;
t_3 = (t_4 == t_5);
}
uint8_t t_6 = t_3;
if (t_6) {
int32_t t_7 = v0.f2;
int32_t t_8 = v1.f2;
t_6 = (t_7 == t_8);
}
uint8_t t_9 = t_6;
if (t_9) {
int32_t t_10 = v0.f3;
int32_t t_11 = v1.f3;
t_9 = (t_10 == t_11);
}
return t_9;
}
static inline uint8_t f_sent(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, tn_arr * v5) {
int32_t v6;
tn_arr * v7;
int32_t v8;
uint8_t v9;
int32_t v10;
S_sculpt_sent_SculptOrder v11;
int32_t v12;
char *mark = tn_mark();
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v5->len, 0)) tn_panic(1, 51824820284, t_1, v5->len);
((int32_t *)v5->p)[t_1] = 0;
int32_t t_2 = v0->len;
v6 = t_2;
uint8_t t_3 = (v6 == 0);
if (!t_3) {
t_3 = (v6 > 4096);
}
uint8_t t_4 = t_3;
if (!t_4) {
int32_t t_5 = v2->len;
t_4 = (t_5 != v6);
}
if (t_4) {
uint8_t t_6 = 3;
tn_release(mark); return t_6;
}
tn_arr * t_7 = tn_arr_fill(v6, &(uint8_t){ 0 }, 1, 51824820287);
v7 = t_7;
v8 = 0;
v9 = 0;
int32_t t_8 = v6;
int64_t l_9 = v0->len; void *d_9 = v0->p;
int64_t l_10 = v7->len; void *d_10 = v7->p;
int64_t l_11 = v2->len; void *d_11 = v2->p;
int64_t l_12 = v1->len; void *d_12 = v1->p;
int64_t l_13 = v3->len; void *d_13 = v3->p;
int64_t l_14 = v5->len; void *d_14 = v5->p;
{
for (v10 = 0; v10 < t_8; v10++) { 
int64_t t_15 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_9, 0)) tn_panic(1, 51824820291, t_15, l_9);
S_sculpt_sent_SculptOrder t_16 = ((S_sculpt_sent_SculptOrder *)d_9)[t_15];
v11 = t_16;
uint8_t t_17 = v11.f10;
uint8_t t_18 = (!t_17);
if (!t_18) {
int32_t t_19 = v11.f5;
t_18 = (t_19 == 0);
}
uint8_t t_20 = t_18;
if (!t_20) {
int64_t t_21 = v11.f0;
t_20 = (t_21 == INT64_C(0));
}
if (t_20) {
uint8_t t_22 = 5;
tn_release(mark); return t_22;
}
for (;;) { 
uint8_t t_23 = (v8 < v6);
if (t_23) {
int64_t t_24 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_10, 0)) tn_panic(1, 51824820293, t_24, l_10);
uint8_t t_25 = ((tn_u8 *)d_10)[t_24];
t_23 = t_25;
}
if (!t_23) break;
v8 = (v8 + 1);
}


v12 = v8;
for (;;) { 
uint8_t t_26 = (v12 < v6);
if (t_26) {
int64_t t_27 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_10, 0)) tn_panic(1, 51824820295, t_27, l_10);
uint8_t t_28 = ((tn_u8 *)d_10)[t_27];
uint8_t t_29 = t_28;
if (!t_29) {
int64_t t_30 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_11, 0)) tn_panic(1, 51824820295, t_30, l_11);
S_sculpt_sent_SculptOrder t_31 = ((S_sculpt_sent_SculptOrder *)d_11)[t_30];
uint8_t t_32 = f__of_sculpt_sent(t_31, v11);
t_29 = (!t_32);
}
t_26 = t_29;
}
if (!t_26) break;
v12 = (v12 + 1);
}


if ((v12 == v6)) {
uint8_t t_33 = 4;
tn_release(mark); return t_33;
}
int64_t t_34 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_11, 0)) tn_panic(1, 51824820297, t_34, l_11);
uint8_t t_35 = ((S_sculpt_sent_SculptOrder *)d_11)[t_34].f10;
uint8_t t_36 = (!t_35);
if (!t_36) {
int64_t t_37 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_11, 0)) tn_panic(1, 51824820297, t_37, l_11);
S_sculpt_sent_SculptOrder t_38 = ((S_sculpt_sent_SculptOrder *)d_11)[t_37];
uint8_t t_39 = f__same_sculpt_sent(v11, t_38);
t_36 = (!t_39);
}
uint8_t t_40 = t_36;
if (!t_40) {
int64_t t_41 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_12, 0)) tn_panic(1, 51824820297, t_41, l_12);
S_mat4 t_42 = ((S_mat4 *)d_12)[t_41];
int64_t t_43 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_13, 0)) tn_panic(1, 51824820297, t_43, l_13);
S_mat4 t_44 = ((S_mat4 *)d_13)[t_43];
uint8_t t_45 = f__same_place_sculpt_sent(t_42, t_44);
t_40 = (!t_45);
}
if (t_40) {
uint8_t t_46 = 5;
tn_release(mark); return t_46;
}
int64_t t_47 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_10, 0)) tn_panic(1, 51824820298, t_47, l_10);
((tn_u8 *)d_10)[t_47] = 1;
int64_t t_48 = (int64_t)0;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_14, 0)) tn_panic(1, 51824820299, t_48, l_14);
int32_t t_49 = ((int32_t *)d_14)[t_48];
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, 1, &t_50), 0)) tn_panic(217, 51824820299, 0, 0);
((int32_t *)d_14)[t_48] = t_50;
int32_t t_51 = v11.f2;
if ((t_51 == v4)) {
v9 = 1;
}
}

}

uint8_t t_52;
uint8_t t_53 = v9;
switch (t_53) {
case INT64_C(1):
{
t_52 = 0;
break;
}
default: {
t_52 = 4;
break;
}
}
uint8_t t_54 = t_52;
tn_release(mark); return t_54;
}
static inline int32_t f_stream_sculpt_sent(tn_arr * v0, int32_t v1) {
int32_t v2;
S_sculpt_sent_SculptOrder v3;
v2 = 0;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v3 = ((S_sculpt_sent_SculptOrder *)t_1->p)[it_1];
uint8_t t_3 = v3.f10;
uint8_t t_4 = (!t_3);
if (!t_4) {
int32_t t_5 = v3.f2;
t_4 = (t_5 != v1);
}
if (t_4) {
continue;
}
int32_t t_6 = v3.f9;
uint8_t t_7 = ((t_6 & 4) == 0);
if (!t_7) {
int32_t t_8 = v3.f6;
t_7 = (t_8 == 0);
}
uint8_t t_9 = t_7;
if (!t_9) {
int32_t t_10 = v3.f7;
t_9 = (t_10 == 0);
}
uint8_t t_11 = t_9;
if (!t_11) {
uint8_t t_12 = (v2 != 0);
if (t_12) {
int32_t t_13 = v3.f6;
t_12 = (v2 != t_13);
}
t_11 = t_12;
}
if (t_11) {
return 0;
}
int32_t t_14 = v3.f6;
v2 = t_14;
}


return v2;
}
static inline int32_t f_blocker_sculpt_sent(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4) {
int32_t v5;
int32_t v6;
S_sculpt_sent_SculptOrder v7;
S_sculpt_sent_SculptOrder v8;
v5 = (-1);
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = v0->p;
int64_t l_4 = v1->len; void *d_4 = v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) { 
S_sculpt_sent_SculptOrder t_5 = ((S_sculpt_sent_SculptOrder *)d_3)[(int64_t)v6];
v7 = t_5;
uint8_t t_6 = v7.f10;
uint8_t t_7 = (!t_6);
if (!t_7) {
int32_t t_8 = v7.f2;
t_7 = (t_8 != v2);
}
if (t_7) {
continue;
}
int32_t t_9 = v7.f9;
uint8_t t_10 = ((t_9 & 4) == 0);
if (!t_10) {
int32_t t_11 = v7.f6;
t_10 = (t_11 == 0);
}
uint8_t t_12 = t_10;
if (!t_12) {
int32_t t_13 = v7.f6;
t_12 = (t_13 == v4);
}
uint8_t t_14 = t_12;
if (!t_14) {
int32_t t_15 = v7.f7;
t_14 = (t_15 != v3);
}
if (t_14) {
return (-1);
}
if ((v5 < 0)) {
v5 = v6;
continue;
}
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 51824820328, t_16, l_3);
S_sculpt_sent_SculptOrder t_17 = ((S_sculpt_sent_SculptOrder *)d_3)[t_16];
v8 = t_17;
int32_t t_18 = v7.f6;
int32_t t_19 = v8.f6;
uint8_t t_20 = (t_18 != t_19);
if (!t_20) {
int64_t t_21 = v7.f0;
int64_t t_22 = v8.f0;
t_20 = (t_21 != t_22);
}
uint8_t t_23 = t_20;
if (!t_23) {
int32_t t_24 = v7.f9;
int32_t t_25 = v8.f9;
t_23 = ((t_24 & 1) != (t_25 & 1));
}
uint8_t t_26 = t_23;
if (!t_26) {
S_mat4 t_27 = ((S_mat4 *)d_4)[(int64_t)v6];
int64_t t_28 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_4, 0)) tn_panic(1, 51824820329, t_28, l_4);
S_mat4 t_29 = ((S_mat4 *)d_4)[t_28];
uint8_t t_30 = f__same_place_sculpt_sent(t_27, t_29);
t_26 = (!t_30);
}
if (t_26) {
return (-1);
}
}
} else {
for (v6 = 0; v6 < t_2; v6++) { 
int64_t t_31 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_3, 0)) tn_panic(1, 51824820321, t_31, l_3);
S_sculpt_sent_SculptOrder t_32 = ((S_sculpt_sent_SculptOrder *)d_3)[t_31];
v7 = t_32;
uint8_t t_33 = v7.f10;
uint8_t t_34 = (!t_33);
if (!t_34) {
int32_t t_35 = v7.f2;
t_34 = (t_35 != v2);
}
if (t_34) {
continue;
}
int32_t t_36 = v7.f9;
uint8_t t_37 = ((t_36 & 4) == 0);
if (!t_37) {
int32_t t_38 = v7.f6;
t_37 = (t_38 == 0);
}
uint8_t t_39 = t_37;
if (!t_39) {
int32_t t_40 = v7.f6;
t_39 = (t_40 == v4);
}
uint8_t t_41 = t_39;
if (!t_41) {
int32_t t_42 = v7.f7;
t_41 = (t_42 != v3);
}
if (t_41) {
return (-1);
}
if ((v5 < 0)) {
v5 = v6;
continue;
}
int64_t t_43 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_3, 0)) tn_panic(1, 51824820328, t_43, l_3);
S_sculpt_sent_SculptOrder t_44 = ((S_sculpt_sent_SculptOrder *)d_3)[t_43];
v8 = t_44;
int32_t t_45 = v7.f6;
int32_t t_46 = v8.f6;
uint8_t t_47 = (t_45 != t_46);
if (!t_47) {
int64_t t_48 = v7.f0;
int64_t t_49 = v8.f0;
t_47 = (t_48 != t_49);
}
uint8_t t_50 = t_47;
if (!t_50) {
int32_t t_51 = v7.f9;
int32_t t_52 = v8.f9;
t_50 = ((t_51 & 1) != (t_52 & 1));
}
uint8_t t_53 = t_50;
if (!t_53) {
int64_t t_54 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_4, 0)) tn_panic(1, 51824820329, t_54, l_4);
S_mat4 t_55 = ((S_mat4 *)d_4)[t_54];
int64_t t_56 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_4, 0)) tn_panic(1, 51824820329, t_56, l_4);
S_mat4 t_57 = ((S_mat4 *)d_4)[t_56];
uint8_t t_58 = f__same_place_sculpt_sent(t_55, t_57);
t_53 = (!t_58);
}
if (t_53) {
return (-1);
}
}

}

int32_t t_59;
uint8_t t_60 = (v5 >= 0);
if (t_60) {
int64_t t_61 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 51824820331, t_61, v0->len);
int32_t t_62 = ((S_sculpt_sent_SculptOrder *)v0->p)[t_61].f9;
t_60 = ((t_62 & 8) != 0);
}
uint8_t t_63 = t_60;
if (t_63) {
int64_t t_64 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v0->len, 0)) tn_panic(1, 51824820331, t_64, v0->len);
int32_t t_65 = ((S_sculpt_sent_SculptOrder *)v0->p)[t_64].f8;
t_63 = (t_65 != 0);
}
uint8_t t_66 = t_63;
switch (t_66) {
case INT64_C(1):
{
t_59 = v5;
break;
}
default: {
t_59 = (-1);
break;
}
}
return t_59;
}
static inline uint8_t f_same_holes(S_sculpt_sent_SculptOrder v0, S_sculpt_sent_SculptOrder v1) {
int32_t t_1 = v0.f9;
int32_t t_2 = v1.f9;
uint8_t t_3 = ((t_1 & 1) == (t_2 & 1));
if (t_3) {
uint8_t t_4 = f__same_holes(v0, v1);
t_3 = t_4;
}
return t_3;
}
static inline uint8_t f_pickable(tn_arr * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int32_t v4;
uint8_t t_1 = (v2 < 0);
if (!t_1) {
int32_t t_2 = v1->len;
t_1 = (v2 >= t_2);
}
if (t_1) {
return 1;
}
v3 = 0;
tn_arr * t_3 = v0;
int32_t t_4 = t_3->len;
int64_t l_5 = v1->len; void *d_5 = v1->p;
if (tn_counts(v3, INT64_C(1), t_4)) {
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { 
v4 = ((int32_t *)t_3->p)[it_3];
if ((v4 < 0)) {
continue;
}
int32_t t_6 = v1->len;
if ((v4 >= t_6)) {
return 5;
}
if ((v4 == v2)) {
v3 = (v3 + 1);
}
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 51824820347, t_7, l_5);
uint8_t t_8 = ((tn_u8 *)d_5)[t_7];
if (t_8) {
return 4;
}
}

} else
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { 
v4 = ((int32_t *)t_3->p)[it_3];
if ((v4 < 0)) {
continue;
}
int32_t t_9 = v1->len;
if ((v4 >= t_9)) {
return 5;
}
if ((v4 == v2)) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_10), 0)) tn_panic(217, 51824820346, 0, 0);
v3 = t_10;
}
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_5, 0)) tn_panic(1, 51824820347, t_11, l_5);
uint8_t t_12 = ((tn_u8 *)d_5)[t_11];
if (t_12) {
return 4;
}
}


uint8_t t_13;
uint8_t t_14 = (v3 == 0);
switch (t_14) {
case INT64_C(1):
{
t_13 = 2;
break;
}
default: {
uint8_t t_15;
uint8_t t_16 = (v3 > 1);
switch (t_16) {
case INT64_C(1):
{
t_15 = 3;
break;
}
default: {
t_15 = 0;
break;
}
}
t_13 = t_15;
break;
}
}
return t_13;
}
static tn_str * f_pickable_text(uint8_t v0) {
uint8_t t_1 = v0;
switch (t_1) {
case INT64_C(0):
{
static const struct { int32_t len; char d[33]; } s_2 = { 32, { 115,117,112,112,111,114,116,101,100,32,115,101,108,101,99,116,101,100,45,109,101,115,104,32,116,111,112,111,108,111,103,121,0 } };
return ((tn_str *)&s_2);
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[22]; } s_3 = { 21, { 105,110,118,97,108,105,100,32,115,101,108,101,99,116,101,100,32,109,101,115,104,0 } };
return ((tn_str *)&s_3);
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[34]; } s_4 = { 33, { 115,101,108,101,99,116,101,100,32,109,101,115,104,32,104,97,115,32,110,111,32,118,105,115,105,98,108,101,32,110,111,100,101,0 } };
return ((tn_str *)&s_4);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[39]; } s_5 = { 38, { 115,101,108,101,99,116,101,100,32,109,101,115,104,32,104,97,115,32,109,117,108,116,105,112,108,101,32,110,111,100,101,32,111,119,110,101,114,115,0 } };
return ((tn_str *)&s_5);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[47]; } s_6 = { 46, { 82,101,110,100,101,114,101,114,51,68,32,109,97,121,32,115,101,108,101,99,116,32,97,32,100,105,102,102,101,114,101,110,116,32,97,117,116,104,111,114,101,100,32,76,79,68,0 } };
return ((tn_str *)&s_6);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[33]; } s_7 = { 32, { 105,110,118,97,108,105,100,32,110,111,100,101,45,97,116,116,97,99,104,101,100,32,115,99,101,110,101,32,109,101,115,104,0 } };
return ((tn_str *)&s_7);
break;
}
default: __builtin_unreachable();
}
}
static inline int32_t f_colour_sculpt_sent(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 < 0);
if (!t_2) {
t_2 = (v0 >= 1000000);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v0, 1, &t_4), 0)) tn_panic(217, 51824820366, 0, 0);
t_1 = t_4;
break;
}
}
return t_1;
}
static inline int32_t f_triangle_sculpt_sent(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 <= 0);
if (!t_2) {
t_2 = (v0 > 1000000);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = (-1);
break;
}
default: {
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v0, 1, &t_4), 0)) tn_panic(217, 51824820369, 0, 0);
t_1 = t_4;
break;
}
}
return t_1;
}
static inline int32_t f__apart_sculpt_sent(int32_t v0, int32_t v1, int32_t v2) {
int32_t t_1 = (((v0 >> (v2 & 31)) & 255) - ((v1 >> (v2 & 31)) & 255));
int32_t t_2 = t_1 < 0 ? -t_1 : t_1;
return t_2;
}
static inline int32_t f_covers_sculpt_sent(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_arr * v4) {
uint8_t v5;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v4->len, 0)) tn_panic(1, 51824820376, t_1, v4->len);
((int32_t *)v4->p)[t_1] = 0;
uint8_t t_2 = (v3 < 0);
if (!t_2) {
t_2 = (v3 > 765);
}
if (t_2) {
return 3;
}
int64_t t_3 = (int64_t)0;
int32_t t_4 = f__apart_sculpt_sent(v0, v2, 0);
int32_t t_5 = f__apart_sculpt_sent(v0, v2, 8);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 51824820378, 0, 0);
int32_t t_7 = f__apart_sculpt_sent(v0, v2, 16);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_6, t_7, &t_8), 0)) tn_panic(217, 51824820378, 0, 0);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v4->len, 0)) tn_panic(1, 51824820378, t_3, v4->len);
((int32_t *)v4->p)[t_3] = t_8;
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v4->len, 0)) tn_panic(1, 51824820379, t_9, v4->len);
int32_t t_10 = ((int32_t *)v4->p)[t_9];
v5 = (t_10 > v3);
if ((v1 != 0)) {
int32_t t_11;
uint8_t t_12 = v5;
switch (t_12) {
case INT64_C(1):
{
t_11 = 0;
break;
}
default: {
t_11 = 2;
break;
}
}
return t_11;
}
int32_t t_13;
uint8_t t_14 = v5;
switch (t_14) {
case INT64_C(1):
{
t_13 = 3;
break;
}
default: {
t_13 = 1;
break;
}
}
return t_13;
}
static inline float f_depths_sculpt_sent(float v0, float v1, float v2) {
uint8_t t_1 = (v2 >= (0.0f));
if (t_1) {
t_1 = (v2 <= (1.0f));
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v0 >= (0.0f));
}
uint8_t t_3 = t_2;
if (t_3) {
t_3 = (v0 < (1.0f));
}
uint8_t t_4 = t_3;
if (t_4) {
t_4 = (v1 >= (0.0f));
}
uint8_t t_5 = t_4;
if (t_5) {
t_5 = (v1 < (1.0f));
}
if ((!t_5)) {
return (-1.0f);
}
float t_6 = (v0 - v1);
float t_7 = fabsf(t_6);
return t_7;
}
static inline uint8_t f____sculpt_sent(S_sculpt_sent_SculptAsk v0, S_sculpt_sent_SculptAsk v1) {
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
uint8_t t_9 = t_6;
if (t_9) {
int64_t t_10 = v0.f3;
int64_t t_11 = v1.f3;
t_9 = (t_10 == t_11);
}
uint8_t t_12 = t_9;
if (t_12) {
int64_t t_13 = v0.f4;
int64_t t_14 = v1.f4;
t_12 = (t_13 == t_14);
}
uint8_t t_15 = t_12;
if (t_15) {
int64_t t_16 = v0.f5;
int64_t t_17 = v1.f5;
t_15 = (t_16 == t_17);
}
uint8_t t_18 = t_15;
if (t_18) {
int64_t t_19 = v0.f6;
int64_t t_20 = v1.f6;
t_18 = (t_19 == t_20);
}
uint8_t t_21 = t_18;
if (t_21) {
int64_t t_22 = v0.f7;
int64_t t_23 = v1.f7;
t_21 = (t_22 == t_23);
}
return t_21;
}
static inline uint8_t f_valid_sculpt_sent(S_sculpt_sent_SculptAsk v0) {
int64_t t_1 = v0.f0;
uint8_t t_2 = (t_1 != INT64_C(0));
if (t_2) {
int64_t t_3 = v0.f1;
t_2 = (t_3 != INT64_C(0));
}
uint8_t t_4 = t_2;
if (t_4) {
int64_t t_5 = v0.f2;
t_4 = (t_5 != INT64_C(0));
}
uint8_t t_6 = t_4;
if (t_6) {
int64_t t_7 = v0.f3;
t_6 = (t_7 != INT64_C(-1));
}
uint8_t t_8 = t_6;
if (t_8) {
int64_t t_9 = v0.f4;
t_8 = (t_9 > INT64_C(0));
}
uint8_t t_10 = t_8;
if (t_10) {
int64_t t_11 = v0.f5;
t_10 = (t_11 > INT64_C(0));
}
uint8_t t_12 = t_10;
if (t_12) {
int64_t t_13 = v0.f4;
t_12 = (t_13 <= INT64_C(16384));
}
uint8_t t_14 = t_12;
if (t_14) {
int64_t t_15 = v0.f5;
t_14 = (t_15 <= INT64_C(16384));
}
uint8_t t_16 = t_14;
if (t_16) {
int64_t t_17 = v0.f6;
int64_t t_18 = v0.f4;
t_16 = (t_17 < t_18);
}
uint8_t t_19 = t_16;
if (t_19) {
int64_t t_20 = v0.f7;
int64_t t_21 = v0.f5;
t_19 = (t_20 < t_21);
}
return t_19;
}
static inline int32_t f_answer_sculpt_sent(S_sculpt_sent_SculptAsk v0, S_sculpt_sent_SculptAsk v1, int64_t v2, uint64_t v3, int64_t v4, int64_t v5, int32_t v6, float v7, uint8_t v8) {
uint8_t t_1 = f_valid_sculpt_sent(v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f____sculpt_sent_n(v0, v1);
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (!t_4) {
int64_t t_5 = v1.f1;
t_4 = (v2 != t_5);
}
uint8_t t_6 = t_4;
if (!t_6) {
int64_t t_7 = v1.f2;
t_6 = (v3 < ((uint64_t)t_7));
}
uint8_t t_8 = t_6;
if (!t_8) {
int64_t t_9 = v1.f4;
t_8 = (v4 != t_9);
}
uint8_t t_10 = t_8;
if (!t_10) {
int64_t t_11 = v1.f5;
t_10 = (v5 != t_11);
}
if (t_10) {
return (-2);
}
uint8_t t_12 = v8;
if (t_12) {
uint8_t t_13 = (v7 >= (0.0f));
if (t_13) {
t_13 = (v7 <= (1.0f));
}
t_12 = (!t_13);
}
if (t_12) {
return (-2);
}
int32_t t_14 = f_triangle_sculpt_sent(v6);
return t_14;
}
static inline uint8_t f_sources_sculpt_sent(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
tn_arr * v6;
int32_t v7;
char *mark = tn_mark();
uint8_t t_1 = (v1 <= 0);
if (!t_1) {
t_1 = (v1 > v0);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v0 > 1000000);
}
if (t_2) {
uint8_t t_3 = 0;
tn_release(mark); return t_3;
}
int32_t t_4 = v0;
int64_t l_5 = v4->len; void *d_5 = v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_4; v5++) { 
int64_t t_6 = (int64_t)v5;
int32_t t_7;
uint8_t t_8 = (v5 < v1);
switch (t_8) {
case INT64_C(1):
{
t_7 = v5;
break;
}
default: {
t_7 = (-1);
break;
}
}
((int32_t *)d_5)[t_6] = t_7;
}
} else {
for (v5 = 0; v5 < t_4; v5++) { 
int64_t t_9 = (int64_t)v5;
int32_t t_10;
uint8_t t_11 = (v5 < v1);
switch (t_11) {
case INT64_C(1):
{
t_10 = v5;
break;
}
default: {
t_10 = (-1);
break;
}
}
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_5, 0)) tn_panic(1, 51824820416, t_9, l_5);
((int32_t *)d_5)[t_9] = t_10;
}

}

tn_arr * t_12 = tn_arr_fill(v0, &(uint8_t){ 0 }, 1, 51824820417);
v6 = t_12;
int32_t t_13 = v2->len;
int32_t t_14 = t_13;
int64_t l_15 = v2->len; void *d_15 = v2->p;
int64_t l_16 = v3->len; void *d_16 = v3->p;
int64_t l_17 = v6->len; void *d_17 = v6->p;
int64_t l_18 = v4->len; void *d_18 = v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_14, l_15) && tn_fits(INT64_C(0), 0, t_14, l_16), 1), 1, 1.0)) {
for (v7 = 0; v7 < t_14; v7++) { 
int32_t t_19 = ((int32_t *)d_15)[(int64_t)v7];
uint8_t t_20 = (t_19 < 0);
if (!t_20) {
int32_t t_21 = ((int32_t *)d_15)[(int64_t)v7];
t_20 = (t_21 >= v0);
}
uint8_t t_22 = t_20;
if (!t_22) {
int32_t t_23 = ((int32_t *)d_16)[(int64_t)v7];
t_22 = (t_23 < v1);
}
uint8_t t_24 = t_22;
if (!t_24) {
int32_t t_25 = ((int32_t *)d_16)[(int64_t)v7];
t_24 = (t_25 >= v0);
}
uint8_t t_26 = t_24;
if (!t_26) {
int32_t t_27 = ((int32_t *)d_16)[(int64_t)v7];
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_17, 0)) tn_panic(1, 51824820419, t_28, l_17);
uint8_t t_29 = ((tn_u8 *)d_17)[t_28];
t_26 = t_29;
}
if (t_26) {
uint8_t t_30 = 0;
tn_release(mark); return t_30;
}
int32_t t_31 = ((int32_t *)d_16)[(int64_t)v7];
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_17, 0)) tn_panic(1, 51824820420, t_32, l_17);
((tn_u8 *)d_17)[t_32] = 1;
int32_t t_33 = ((int32_t *)d_16)[(int64_t)v7];
int64_t t_34 = (int64_t)t_33;
int32_t t_35;
int32_t t_36 = ((int32_t *)d_15)[(int64_t)v7];
uint8_t t_37 = (t_36 < v1);
switch (t_37) {
case INT64_C(1):
{
int32_t t_38 = ((int32_t *)d_15)[(int64_t)v7];
t_35 = t_38;
break;
}
default: {
t_35 = (-1);
break;
}
}
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_18, 0)) tn_panic(1, 51824820421, t_34, l_18);
((int32_t *)d_18)[t_34] = t_35;
}
} else {
for (v7 = 0; v7 < t_14; v7++) { 
int64_t t_39 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_15, 0)) tn_panic(1, 51824820419, t_39, l_15);
int32_t t_40 = ((int32_t *)d_15)[t_39];
uint8_t t_41 = (t_40 < 0);
if (!t_41) {
int64_t t_42 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_15, 0)) tn_panic(1, 51824820419, t_42, l_15);
int32_t t_43 = ((int32_t *)d_15)[t_42];
t_41 = (t_43 >= v0);
}
uint8_t t_44 = t_41;
if (!t_44) {
int64_t t_45 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_16, 0)) tn_panic(1, 51824820419, t_45, l_16);
int32_t t_46 = ((int32_t *)d_16)[t_45];
t_44 = (t_46 < v1);
}
uint8_t t_47 = t_44;
if (!t_47) {
int64_t t_48 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_16, 0)) tn_panic(1, 51824820419, t_48, l_16);
int32_t t_49 = ((int32_t *)d_16)[t_48];
t_47 = (t_49 >= v0);
}
uint8_t t_50 = t_47;
if (!t_50) {
int64_t t_51 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_16, 0)) tn_panic(1, 51824820419, t_51, l_16);
int32_t t_52 = ((int32_t *)d_16)[t_51];
int64_t t_53 = (int64_t)t_52;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_17, 0)) tn_panic(1, 51824820419, t_53, l_17);
uint8_t t_54 = ((tn_u8 *)d_17)[t_53];
t_50 = t_54;
}
if (t_50) {
uint8_t t_55 = 0;
tn_release(mark); return t_55;
}
int64_t t_56 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_16, 0)) tn_panic(1, 51824820420, t_56, l_16);
int32_t t_57 = ((int32_t *)d_16)[t_56];
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_17, 0)) tn_panic(1, 51824820420, t_58, l_17);
((tn_u8 *)d_17)[t_58] = 1;
int64_t t_59 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_16, 0)) tn_panic(1, 51824820421, t_59, l_16);
int32_t t_60 = ((int32_t *)d_16)[t_59];
int64_t t_61 = (int64_t)t_60;
int32_t t_62;
int64_t t_63 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_15, 0)) tn_panic(1, 51824820421, t_63, l_15);
int32_t t_64 = ((int32_t *)d_15)[t_63];
uint8_t t_65 = (t_64 < v1);
switch (t_65) {
case INT64_C(1):
{
int64_t t_66 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_15, 0)) tn_panic(1, 51824820421, t_66, l_15);
int32_t t_67 = ((int32_t *)d_15)[t_66];
t_62 = t_67;
break;
}
default: {
t_62 = (-1);
break;
}
}
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_18, 0)) tn_panic(1, 51824820421, t_61, l_18);
((int32_t *)d_18)[t_61] = t_62;
}

}

uint8_t t_68 = 1;
tn_release(mark); return t_68;
}
static inline float f_hash_face_idle(uint64_t v0, int64_t v1) {
uint64_t v2;
v2 = (((v0 * UINT64_C(2654435761)) ^ ((((uint64_t)v1) + UINT64_C(2135587861)) * UINT64_C(2246822507))) & UINT64_C(4294967295));
v2 = (v2 ^ (v2 >> (16 & 63)));
v2 = ((v2 * UINT64_C(2146121005)) & UINT64_C(4294967295));
v2 = (v2 ^ (v2 >> (15 & 63)));
v2 = ((v2 * UINT64_C(2221713035)) & UINT64_C(4294967295));
v2 = (v2 ^ (v2 >> (16 & 63)));
return (((float)(v2 & UINT64_C(16777215))) / ((float)16777215));
}
static inline uint8_t f__digit_people_motion(int32_t v0) {
uint8_t t_1 = (v0 >= 48);
if (t_1) {
t_1 = (v0 <= 57);
}
return t_1;
}
static tn_str * f_own_name(tn_str * v0) {
int32_t v1;
int32_t v2;
v1 = 0;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
{
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 10351542294, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
if ((t_4 == 47)) {
v1 = (v2 + 1);
}
}

}

int32_t t_5 = v0->len;
tn_str * t_6 = tn_slice(v0, v1, (int64_t)t_5, 10351542296);
return t_6;
}
static tn_str * f_known_as(tn_str * v0) {
tn_str * v1;
tn_str * v2;
int32_t v3;
tn_arr * v4;
tn_arr * v5;
int32_t v6;
tn_str * t_1 = f_own_name(v0);
v1 = t_1;
static const struct { int32_t len; char d[9]; } s_2 = { 8, { 115,112,105,110,101,95,48,49,0 } };
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 115,112,105,110,101,95,48,50,0 } };
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 115,112,105,110,101,95,48,51,0 } };
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 110,101,99,107,95,48,49,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(4, 8, 10351542302);
#else
tn_arr * t_6 = tn_arr_new(4, 4, 10351542302);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_2);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_3);
((tn_str * *)t_6->p)[2] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[3] = ((tn_str *)&s_5);
tn_arr *x_7 = t_6;
int64_t n_7 = x_7->len;
tn_str * *p_7 = x_7->p;
uint8_t t_7 = 0;
struct c_mesh_reduce_704 c_mesh_reduce_704 = { p_7, 0, v1 };
if (tn_par(w_mesh_reduce_646, &c_mesh_reduce_704, sizeof c_mesh_reduce_704, n_7, 22, 1)) {
t_7 = tn_par_any();
} else {
for (int64_t i_7 = 0; i_7 < n_7; i_7++) {
v2 = p_7[i_7];
if (((uint8_t)tn_streq(v2, v1))) { t_7 = 1; break; }
}
}
if (t_7) {
return v1;
}
int32_t t_8 = v1->len;
v3 = t_8;
for (;;) { 
uint8_t t_9 = (v3 > 0);
if (t_9) {
int64_t t_10 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 10351542304, t_10, v1->len);
int32_t t_11 = (uint8_t)v1->d[t_10];
uint8_t t_12 = f__digit_people_motion(t_11);
t_9 = t_12;
}
if (!t_9) break;
v3 = (v3 - 1);
}


int32_t t_13 = v1->len;
uint8_t t_14 = (v3 < t_13);
if (t_14) {
t_14 = (v3 > 0);
}
uint8_t t_15 = t_14;
if (t_15) {
int64_t t_16 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 10351542305, t_16, v1->len);
int32_t t_17 = (uint8_t)v1->d[t_16];
t_15 = (t_17 == 95);
}
if (t_15) {
tn_str * t_18 = tn_slice(v1, 0, (int64_t)(v3 - 1), 10351542305);
v1 = t_18;
}
static const struct { int32_t len; char d[5]; } s_19 = { 4, { 82,111,111,116,0 } };
static const struct { int32_t len; char d[6]; } s_20 = { 5, { 83,112,105,110,101,0 } };
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 83,112,105,110,101,49,0 } };
static const struct { int32_t len; char d[7]; } s_22 = { 6, { 83,112,105,110,101,50,0 } };
static const struct { int32_t len; char d[5]; } s_23 = { 4, { 78,101,99,107,0 } };
static const struct { int32_t len; char d[8]; } s_24 = { 7, { 76,101,102,116,65,114,109,0 } };
static const struct { int32_t len; char d[9]; } s_25 = { 8, { 82,105,103,104,116,65,114,109,0 } };
static const struct { int32_t len; char d[12]; } s_26 = { 11, { 76,101,102,116,70,111,114,101,65,114,109,0 } };
static const struct { int32_t len; char d[13]; } s_27 = { 12, { 82,105,103,104,116,70,111,114,101,65,114,109,0 } };
static const struct { int32_t len; char d[13]; } s_28 = { 12, { 76,101,102,116,83,104,111,117,108,100,101,114,0 } };
static const struct { int32_t len; char d[14]; } s_29 = { 13, { 82,105,103,104,116,83,104,111,117,108,100,101,114,0 } };
static const struct { int32_t len; char d[9]; } s_30 = { 8, { 76,101,102,116,72,97,110,100,0 } };
static const struct { int32_t len; char d[10]; } s_31 = { 9, { 82,105,103,104,116,72,97,110,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(13, 8, 10351542306);
#else
tn_arr * t_32 = tn_arr_new(13, 4, 10351542306);
#endif
((tn_str * *)t_32->p)[0] = ((tn_str *)&s_19);
((tn_str * *)t_32->p)[1] = ((tn_str *)&s_20);
((tn_str * *)t_32->p)[2] = ((tn_str *)&s_21);
((tn_str * *)t_32->p)[3] = ((tn_str *)&s_22);
((tn_str * *)t_32->p)[4] = ((tn_str *)&s_23);
((tn_str * *)t_32->p)[5] = ((tn_str *)&s_24);
((tn_str * *)t_32->p)[6] = ((tn_str *)&s_25);
((tn_str * *)t_32->p)[7] = ((tn_str *)&s_26);
((tn_str * *)t_32->p)[8] = ((tn_str *)&s_27);
((tn_str * *)t_32->p)[9] = ((tn_str *)&s_28);
((tn_str * *)t_32->p)[10] = ((tn_str *)&s_29);
((tn_str * *)t_32->p)[11] = ((tn_str *)&s_30);
((tn_str * *)t_32->p)[12] = ((tn_str *)&s_31);
v4 = t_32;
static const struct { int32_t len; char d[5]; } s_33 = { 4, { 114,111,111,116,0 } };
static const struct { int32_t len; char d[9]; } s_34 = { 8, { 115,112,105,110,101,95,48,49,0 } };
static const struct { int32_t len; char d[9]; } s_35 = { 8, { 115,112,105,110,101,95,48,50,0 } };
static const struct { int32_t len; char d[9]; } s_36 = { 8, { 115,112,105,110,101,95,48,51,0 } };
static const struct { int32_t len; char d[8]; } s_37 = { 7, { 110,101,99,107,95,48,49,0 } };
static const struct { int32_t len; char d[11]; } s_38 = { 10, { 117,112,112,101,114,97,114,109,95,108,0 } };
static const struct { int32_t len; char d[11]; } s_39 = { 10, { 117,112,112,101,114,97,114,109,95,114,0 } };
static const struct { int32_t len; char d[11]; } s_40 = { 10, { 108,111,119,101,114,97,114,109,95,108,0 } };
static const struct { int32_t len; char d[11]; } s_41 = { 10, { 108,111,119,101,114,97,114,109,95,114,0 } };
static const struct { int32_t len; char d[11]; } s_42 = { 10, { 99,108,97,118,105,99,108,101,95,108,0 } };
static const struct { int32_t len; char d[11]; } s_43 = { 10, { 99,108,97,118,105,99,108,101,95,114,0 } };
static const struct { int32_t len; char d[7]; } s_44 = { 6, { 104,97,110,100,95,108,0 } };
static const struct { int32_t len; char d[7]; } s_45 = { 6, { 104,97,110,100,95,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_46 = tn_arr_new(13, 8, 10351542310);
#else
tn_arr * t_46 = tn_arr_new(13, 4, 10351542310);
#endif
((tn_str * *)t_46->p)[0] = ((tn_str *)&s_33);
((tn_str * *)t_46->p)[1] = ((tn_str *)&s_34);
((tn_str * *)t_46->p)[2] = ((tn_str *)&s_35);
((tn_str * *)t_46->p)[3] = ((tn_str *)&s_36);
((tn_str * *)t_46->p)[4] = ((tn_str *)&s_37);
((tn_str * *)t_46->p)[5] = ((tn_str *)&s_38);
((tn_str * *)t_46->p)[6] = ((tn_str *)&s_39);
((tn_str * *)t_46->p)[7] = ((tn_str *)&s_40);
((tn_str * *)t_46->p)[8] = ((tn_str *)&s_41);
((tn_str * *)t_46->p)[9] = ((tn_str *)&s_42);
((tn_str * *)t_46->p)[10] = ((tn_str *)&s_43);
((tn_str * *)t_46->p)[11] = ((tn_str *)&s_44);
((tn_str * *)t_46->p)[12] = ((tn_str *)&s_45);
v5 = t_46;
int32_t t_47 = v4->len;
int32_t t_48 = t_47;
int64_t l_49 = v4->len; void *d_49 = v4->p;
int64_t l_50 = v5->len; void *d_50 = v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_48, l_49) && tn_fits(INT64_C(0), 0, t_48, l_50), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_48; v6++) { 
tn_str * t_51 = ((tn_str * *)d_49)[(int64_t)v6];
if (((uint8_t)tn_streq(t_51, v1))) {
tn_str * t_52 = ((tn_str * *)d_50)[(int64_t)v6];
return t_52;
}
}
} else {
for (v6 = 0; v6 < t_48; v6++) { 
int64_t t_53 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_49, 0)) tn_panic(1, 10351542315, t_53, l_49);
tn_str * t_54 = ((tn_str * *)d_49)[t_53];
if (((uint8_t)tn_streq(t_54, v1))) {
int64_t t_55 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_50, 0)) tn_panic(1, 10351542315, t_55, l_50);
tn_str * t_56 = ((tn_str * *)d_50)[t_55];
return t_56;
}
}

}

return v1;
}
static inline S_mat4 f_rotation(S_vec4 v0) {
float v1;
float v2;
float v3;
float v4;
float v5;
float v6;
float v7;
float v8;
float v9;
float v10;
float v11;
float v12;
float t_1 = v0.f0;
float t_2 = v0.f0;
v1 = (t_1 + t_2);
float t_3 = v0.f1;
float t_4 = v0.f1;
v2 = (t_3 + t_4);
float t_5 = v0.f2;
float t_6 = v0.f2;
v3 = (t_5 + t_6);
float t_7 = v0.f0;
v4 = (t_7 * v1);
float t_8 = v0.f0;
v5 = (t_8 * v2);
float t_9 = v0.f0;
v6 = (t_9 * v3);
float t_10 = v0.f1;
v7 = (t_10 * v2);
float t_11 = v0.f1;
v8 = (t_11 * v3);
float t_12 = v0.f2;
v9 = (t_12 * v3);
float t_13 = v0.f3;
v10 = (t_13 * v1);
float t_14 = v0.f3;
v11 = (t_14 * v2);
float t_15 = v0.f3;
v12 = (t_15 * v3);
S_vec4 t_16 = f_shader_new_vec4_float_float_float_float(((1.0f) - (v7 + v9)), (v5 + v12), (v6 - v11), (0.0f));
S_vec4 t_17 = f_shader_new_vec4_float_float_float_float((v5 - v12), ((1.0f) - (v4 + v9)), (v8 + v10), (0.0f));
S_vec4 t_18 = f_shader_new_vec4_float_float_float_float((v6 + v11), (v8 - v10), ((1.0f) - (v4 + v7)), (0.0f));
S_vec4 t_19 = f_shader_new_vec4_float_float_float_float((0.0f), (0.0f), (0.0f), (1.0f));
S_mat4 t_20 = f_shader_new_mat4_vec4_vec4_vec4_vec4(t_16, t_17, t_18, t_19);
return t_20;
}
static inline S_vec4 f_quat_mul(S_vec4 v0, S_vec4 v1) {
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
static inline S_vec4 f_shader_sub_vec4_vec4(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
float t_7 = v0.f3;
float t_8 = v1.f3;
return ((S_vec4){ .f0 = (t_1 - t_2), .f1 = (t_3 - t_4), .f2 = (t_5 - t_6), .f3 = (t_7 - t_8) });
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
static inline S_vec4 f_shader_new_vec4_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec4){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = v1 });
}
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3) {
return ((S_vec4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_mat4 f_shader_new_mat4_vec4_vec4_vec4_vec4(S_vec4 v0, S_vec4 v1, S_vec4 v2, S_vec4 v3) {
return ((S_mat4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_mat4 f_shader_new_mat4_float(float v0) {
S_mat4 t_1 = (S_mat4){ .f0 = ((S_vec4){ .f0 = v0, .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f) }), .f1 = ((S_vec4){ .f0 = (0.0f), .f1 = v0, .f2 = (0.0f), .f3 = (0.0f) }), .f2 = ((S_vec4){ .f0 = (0.0f), .f1 = (0.0f), .f2 = v0, .f3 = (0.0f) }), .f3 = ((S_vec4){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = v0 }) };
return t_1;
}
static inline S_vec4 f_shader_neg_vec4(S_vec4 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
return ((S_vec4){ .f0 = (- t_1), .f1 = (- t_2), .f2 = (- t_3), .f3 = (- t_4) });
}
static inline S_vec4 f_shader_mul_vec4_float(S_vec4 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
return ((S_vec4){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1), .f3 = (t_4 * v1) });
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
static inline S_mat4 f_shader_mul_mat4_mat4(S_mat4 v0, S_mat4 v1) {
S_vec4 t_1 = v1.f0;
S_vec4 t_2 = f_shader_mul_mat4_vec4(v0, t_1);
S_vec4 t_3 = v1.f1;
S_vec4 t_4 = f_shader_mul_mat4_vec4(v0, t_3);
S_vec4 t_5 = v1.f2;
S_vec4 t_6 = f_shader_mul_mat4_vec4(v0, t_5);
S_vec4 t_7 = v1.f3;
S_vec4 t_8 = f_shader_mul_mat4_vec4(v0, t_7);
return ((S_mat4){ .f0 = t_2, .f1 = t_4, .f2 = t_6, .f3 = t_8 });
}
static inline float f_shader_fn_sin_float(float v0) { return x_sinf(v0); }
static inline float f_shader_fn_dot_vec4_vec4(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
float t_7 = v0.f3;
float t_8 = v1.f3;
return ((((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6)) + (t_7 * t_8));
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
static inline float f_shader_fn_cos_float(float v0) { return x_cosf(v0); }
static inline float f_shader_fn_clamp_float_float_float(float v0, float v1, float v2) {
float t_1 = tn_max_f32(v0, v1);
float t_2 = tn_min_f32(t_1, v2);
return t_2;
}
static inline S_vec4 f_shader_div_vec4_float(S_vec4 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
return ((S_vec4){ .f0 = (t_1 / v1), .f1 = (t_2 / v1), .f2 = (t_3 / v1), .f3 = (t_4 / v1) });
}
static inline float f_shader_at_vec4(S_vec4 v0, int32_t v1) {
if ((v1 == 0)) {
float t_1 = v0.f0;
return t_1;
}
if ((v1 == 1)) {
float t_2 = v0.f1;
return t_2;
}
if ((v1 == 2)) {
float t_3 = v0.f2;
return t_3;
}
float t_4 = v0.f3;
return t_4;
}
static inline S_vec4 f_shader_at_mat4(S_mat4 v0, int32_t v1) {
if ((v1 == 0)) {
S_vec4 t_1 = v0.f0;
return t_1;
}
if ((v1 == 1)) {
S_vec4 t_2 = v0.f1;
return t_2;
}
if ((v1 == 2)) {
S_vec4 t_3 = v0.f2;
return t_3;
}
S_vec4 t_4 = v0.f3;
return t_4;
}
static inline S_vec4 f_shader_add_vec4_vec4(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
float t_7 = v0.f3;
float t_8 = v1.f3;
return ((S_vec4){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6), .f3 = (t_7 + t_8) });
}
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
static inline uint8_t f____sculpt_sent_n(S_sculpt_sent_SculptAsk v0, S_sculpt_sent_SculptAsk v1) {
uint8_t t_1 = f____sculpt_sent(v0, v1);
return (!t_1);
}
static void f_people_walk_parts_lambda(void * v0, S_people_walk_WalkPart * v1) {
void * t_1 = *(void * *)((char *)v0 + 8);
tn_str * t_2 = v1->f0;
int32_t t_3 = v1->f1;
tn_str * t_4 = v1->f2;
int32_t t_5 = v1->f3;
tn_str * t_6 = v1->f4;
int32_t t_7 = v1->f6;
tn_str * t_8 = v1->f5;
int32_t t_9 = v1->f7;
((void (*)(void *, tn_str *, int32_t, tn_str *, int32_t, tn_str *, int32_t, tn_str *, int32_t))*(void **)t_1)(t_1, t_2, t_3, t_4, t_5, t_6, t_7, t_8, t_9);
}
static inline S_people_studio_StudioLamp f_set_up_lambda(void * v0, S_people_studio_StudioLamp v1) {
S_vec3 t_1 = **(S_vec3* *)((char *)v0 + 8);
S_vec3 t_2 = v1.f0;
#if __SIZEOF_POINTER__ == 8
float t_3 = *(float *)((char *)v0 + 16);
#else
float t_3 = *(float *)((char *)v0 + 12);
#endif
S_vec3 t_4 = f_turned_people_studio(t_2, t_3);
#if __SIZEOF_POINTER__ == 8
float t_5 = *(float *)((char *)v0 + 20);
#else
float t_5 = *(float *)((char *)v0 + 16);
#endif
S_vec3 t_6 = f_shader_mul_vec3_float(t_4, t_5);
S_vec3 t_7 = f_shader_add_vec3_vec3(t_1, t_6);
float t_8 = v1.f1;
#if __SIZEOF_POINTER__ == 8
float t_9 = *(float *)((char *)v0 + 20);
#else
float t_9 = *(float *)((char *)v0 + 16);
#endif
S_vec3 t_10 = v1.f2;
float t_11 = v1.f3;
#if __SIZEOF_POINTER__ == 8
float t_12 = *(float *)((char *)v0 + 24);
#else
float t_12 = *(float *)((char *)v0 + 20);
#endif
return ((S_people_studio_StudioLamp){ .f0 = t_7, .f1 = (t_8 * t_9), .f2 = t_10, .f3 = (t_11 * t_12) });
}
typedef uint8_t Path;
enum { Path_Place = 0, Path_Turn = 1, Path_Size = 2, Path_Bend = 3 };
typedef uint8_t Join;
enum { Join_Steps = 0, Join_Lines = 1, Join_Curves = 2 };
typedef uint8_t SeenAs;
enum { SeenAs_Good = 0, SeenAs_WrongFrame = 1, SeenAs_NoModel = 2, SeenAs_Unsupported = 3, SeenAs_NoMesh = 4, SeenAs_OtherIndices = 5, SeenAs_ManyOwners = 6, SeenAs_NoSuchMesh = 7, SeenAs_Incomplete = 8 };
typedef uint8_t SentAs;
enum { SentAs_Same = 0, SentAs_WrongFrame = 1, SentAs_NotSent = 2, SentAs_Incomplete = 3, SentAs_Missing = 4, SentAs_Other = 5 };
typedef uint8_t PickedAs;
enum { PickedAs_Fits = 0, PickedAs_NoMesh = 1, PickedAs_NoOwner = 2, PickedAs_ManyOwners = 3, PickedAs_Coarse = 4, PickedAs_WrongScene = 5 };
typedef uint8_t RouteFault;
enum { RouteFault_None = 0, RouteFault_NoChannel = 1, RouteFault_NoNode = 2, RouteFault_NoTarget = 3, RouteFault_WrongGain = 4, RouteFault_NoMesh = 5, RouteFault_NotInMesh = 6, RouteFault_Twice = 7 };
typedef struct WalkLoan { int32_t channel; int32_t node; } WalkLoan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WalkLoan) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(WalkLoan) == 4);
FL_STATIC_ASSERT(offsetof(WalkLoan, channel) == 0);
FL_STATIC_ASSERT(offsetof(WalkLoan, node) == 4);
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
typedef struct Row { vec3 place; vec4 turn; vec3 size; mat4 bends; mat4 bends2; mat4 bends3; mat4 bends4; } Row; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Row) == 296);
FL_STATIC_ASSERT(FL_ALIGNOF(Row) == 4);
FL_STATIC_ASSERT(offsetof(Row, place) == 0);
FL_STATIC_ASSERT(offsetof(Row, turn) == 12);
FL_STATIC_ASSERT(offsetof(Row, size) == 28);
FL_STATIC_ASSERT(offsetof(Row, bends) == 40);
FL_STATIC_ASSERT(offsetof(Row, bends2) == 104);
FL_STATIC_ASSERT(offsetof(Row, bends3) == 168);
FL_STATIC_ASSERT(offsetof(Row, bends4) == 232);
typedef struct ClipTrack { int32_t node; int32_t width; int32_t keys; int32_t times; int32_t values; Path path; Join join; } ClipTrack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClipTrack) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ClipTrack) == 4);
FL_STATIC_ASSERT(offsetof(ClipTrack, node) == 0);
FL_STATIC_ASSERT(offsetof(ClipTrack, width) == 4);
FL_STATIC_ASSERT(offsetof(ClipTrack, keys) == 8);
FL_STATIC_ASSERT(offsetof(ClipTrack, times) == 12);
FL_STATIC_ASSERT(offsetof(ClipTrack, values) == 16);
FL_STATIC_ASSERT(offsetof(ClipTrack, path) == 20);
FL_STATIC_ASSERT(offsetof(ClipTrack, join) == 21);
typedef struct HallLamp { vec3 place; vec3 colour; float power; float reach; float size; } HallLamp; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HallLamp) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(HallLamp) == 4);
FL_STATIC_ASSERT(offsetof(HallLamp, place) == 0);
FL_STATIC_ASSERT(offsetof(HallLamp, colour) == 12);
FL_STATIC_ASSERT(offsetof(HallLamp, power) == 24);
FL_STATIC_ASSERT(offsetof(HallLamp, reach) == 28);
FL_STATIC_ASSERT(offsetof(HallLamp, size) == 32);
typedef struct SculptPart { int32_t first; int32_t count; int32_t palette; int32_t joints; bool holes; bool solid; bool colours; } SculptPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SculptPart) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(SculptPart) == 4);
FL_STATIC_ASSERT(offsetof(SculptPart, first) == 0);
FL_STATIC_ASSERT(offsetof(SculptPart, count) == 4);
FL_STATIC_ASSERT(offsetof(SculptPart, palette) == 8);
FL_STATIC_ASSERT(offsetof(SculptPart, joints) == 12);
FL_STATIC_ASSERT(offsetof(SculptPart, holes) == 16);
FL_STATIC_ASSERT(offsetof(SculptPart, solid) == 17);
FL_STATIC_ASSERT(offsetof(SculptPart, colours) == 18);
typedef struct vectors_Vec { float x; float y; float z; } vectors_Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vectors_Vec) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vectors_Vec) == 4);
FL_STATIC_ASSERT(offsetof(vectors_Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(vectors_Vec, y) == 4);
FL_STATIC_ASSERT(offsetof(vectors_Vec, z) == 8);
typedef struct DraftVertex { float x; float y; float z; float nx; float ny; float nz; float u; float v; float tx; float ty; float tz; float tw; int32_t colour; int32_t joints; int32_t weights; } DraftVertex; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftVertex) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftVertex) == 4);
FL_STATIC_ASSERT(offsetof(DraftVertex, x) == 0);
FL_STATIC_ASSERT(offsetof(DraftVertex, y) == 4);
FL_STATIC_ASSERT(offsetof(DraftVertex, z) == 8);
FL_STATIC_ASSERT(offsetof(DraftVertex, nx) == 12);
FL_STATIC_ASSERT(offsetof(DraftVertex, ny) == 16);
FL_STATIC_ASSERT(offsetof(DraftVertex, nz) == 20);
FL_STATIC_ASSERT(offsetof(DraftVertex, u) == 24);
FL_STATIC_ASSERT(offsetof(DraftVertex, v) == 28);
FL_STATIC_ASSERT(offsetof(DraftVertex, tx) == 32);
FL_STATIC_ASSERT(offsetof(DraftVertex, ty) == 36);
FL_STATIC_ASSERT(offsetof(DraftVertex, tz) == 40);
FL_STATIC_ASSERT(offsetof(DraftVertex, tw) == 44);
FL_STATIC_ASSERT(offsetof(DraftVertex, colour) == 48);
FL_STATIC_ASSERT(offsetof(DraftVertex, joints) == 52);
FL_STATIC_ASSERT(offsetof(DraftVertex, weights) == 56);
typedef struct SculptCorner { float x; float y; float z; int32_t id; } SculptCorner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SculptCorner) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SculptCorner) == 4);
FL_STATIC_ASSERT(offsetof(SculptCorner, x) == 0);
FL_STATIC_ASSERT(offsetof(SculptCorner, y) == 4);
FL_STATIC_ASSERT(offsetof(SculptCorner, z) == 8);
FL_STATIC_ASSERT(offsetof(SculptCorner, id) == 12);
typedef struct SculptHoleCorner { float x; float y; float z; int32_t id; float u; float v; float alpha; float zero; } SculptHoleCorner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SculptHoleCorner) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(SculptHoleCorner) == 4);
FL_STATIC_ASSERT(offsetof(SculptHoleCorner, x) == 0);
FL_STATIC_ASSERT(offsetof(SculptHoleCorner, y) == 4);
FL_STATIC_ASSERT(offsetof(SculptHoleCorner, z) == 8);
FL_STATIC_ASSERT(offsetof(SculptHoleCorner, id) == 12);
FL_STATIC_ASSERT(offsetof(SculptHoleCorner, u) == 16);
FL_STATIC_ASSERT(offsetof(SculptHoleCorner, v) == 20);
FL_STATIC_ASSERT(offsetof(SculptHoleCorner, alpha) == 24);
FL_STATIC_ASSERT(offsetof(SculptHoleCorner, zero) == 28);
typedef struct SculptSkin { int32_t a; int32_t b; int32_t c; int32_t d; float wa; float wb; float wc; float wd; } SculptSkin; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SculptSkin) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(SculptSkin) == 4);
FL_STATIC_ASSERT(offsetof(SculptSkin, a) == 0);
FL_STATIC_ASSERT(offsetof(SculptSkin, b) == 4);
FL_STATIC_ASSERT(offsetof(SculptSkin, c) == 8);
FL_STATIC_ASSERT(offsetof(SculptSkin, d) == 12);
FL_STATIC_ASSERT(offsetof(SculptSkin, wa) == 16);
FL_STATIC_ASSERT(offsetof(SculptSkin, wb) == 20);
FL_STATIC_ASSERT(offsetof(SculptSkin, wc) == 24);
FL_STATIC_ASSERT(offsetof(SculptSkin, wd) == 28);
typedef struct SculptIndex { int32_t vertex; int32_t id; } SculptIndex; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SculptIndex) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(SculptIndex) == 4);
FL_STATIC_ASSERT(offsetof(SculptIndex, vertex) == 0);
FL_STATIC_ASSERT(offsetof(SculptIndex, id) == 4);
typedef struct SculptHole { float u; float v; float alpha; float zero; } SculptHole; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SculptHole) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SculptHole) == 4);
FL_STATIC_ASSERT(offsetof(SculptHole, u) == 0);
FL_STATIC_ASSERT(offsetof(SculptHole, v) == 4);
FL_STATIC_ASSERT(offsetof(SculptHole, alpha) == 8);
FL_STATIC_ASSERT(offsetof(SculptHole, zero) == 12);
typedef struct SculptSeen { int64_t draw; int32_t node; int32_t mesh; int32_t part; int32_t first; int32_t count; bool ours; bool plain; bool stream; bool whole_stream; } SculptSeen; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SculptSeen) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(SculptSeen) == 8);
FL_STATIC_ASSERT(offsetof(SculptSeen, draw) == 0);
FL_STATIC_ASSERT(offsetof(SculptSeen, node) == 8);
FL_STATIC_ASSERT(offsetof(SculptSeen, mesh) == 12);
FL_STATIC_ASSERT(offsetof(SculptSeen, part) == 16);
FL_STATIC_ASSERT(offsetof(SculptSeen, first) == 20);
FL_STATIC_ASSERT(offsetof(SculptSeen, count) == 24);
FL_STATIC_ASSERT(offsetof(SculptSeen, ours) == 28);
FL_STATIC_ASSERT(offsetof(SculptSeen, plain) == 29);
FL_STATIC_ASSERT(offsetof(SculptSeen, stream) == 30);
FL_STATIC_ASSERT(offsetof(SculptSeen, whole_stream) == 31);
typedef struct SculptOrder { int64_t draw; int32_t node; int32_t mesh; int32_t part; int32_t first; int32_t count; int32_t stream; int32_t vertices; int32_t picture; int32_t kind; float alpha; float cutoff; float left; float top; float wide; float high; float turn; bool good; } SculptOrder; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SculptOrder) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(SculptOrder) == 8);
FL_STATIC_ASSERT(offsetof(SculptOrder, draw) == 0);
FL_STATIC_ASSERT(offsetof(SculptOrder, node) == 8);
FL_STATIC_ASSERT(offsetof(SculptOrder, mesh) == 12);
FL_STATIC_ASSERT(offsetof(SculptOrder, part) == 16);
FL_STATIC_ASSERT(offsetof(SculptOrder, first) == 20);
FL_STATIC_ASSERT(offsetof(SculptOrder, count) == 24);
FL_STATIC_ASSERT(offsetof(SculptOrder, stream) == 28);
FL_STATIC_ASSERT(offsetof(SculptOrder, vertices) == 32);
FL_STATIC_ASSERT(offsetof(SculptOrder, picture) == 36);
FL_STATIC_ASSERT(offsetof(SculptOrder, kind) == 40);
FL_STATIC_ASSERT(offsetof(SculptOrder, alpha) == 44);
FL_STATIC_ASSERT(offsetof(SculptOrder, cutoff) == 48);
FL_STATIC_ASSERT(offsetof(SculptOrder, left) == 52);
FL_STATIC_ASSERT(offsetof(SculptOrder, top) == 56);
FL_STATIC_ASSERT(offsetof(SculptOrder, wide) == 60);
FL_STATIC_ASSERT(offsetof(SculptOrder, high) == 64);
FL_STATIC_ASSERT(offsetof(SculptOrder, turn) == 68);
FL_STATIC_ASSERT(offsetof(SculptOrder, good) == 72);
typedef struct SculptAsk { int64_t generation; int64_t revision; int64_t frame; int64_t mesh; int64_t width; int64_t height; int64_t x; int64_t y; } SculptAsk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SculptAsk) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(SculptAsk) == 8);
FL_STATIC_ASSERT(offsetof(SculptAsk, generation) == 0);
FL_STATIC_ASSERT(offsetof(SculptAsk, revision) == 8);
FL_STATIC_ASSERT(offsetof(SculptAsk, frame) == 16);
FL_STATIC_ASSERT(offsetof(SculptAsk, mesh) == 24);
FL_STATIC_ASSERT(offsetof(SculptAsk, width) == 32);
FL_STATIC_ASSERT(offsetof(SculptAsk, height) == 40);
FL_STATIC_ASSERT(offsetof(SculptAsk, x) == 48);
FL_STATIC_ASSERT(offsetof(SculptAsk, y) == 56);
typedef struct ShapePoint { float px; float py; float pz; float nx; float ny; float nz; float tx; float ty; float tz; } ShapePoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShapePoint) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(ShapePoint) == 4);
FL_STATIC_ASSERT(offsetof(ShapePoint, px) == 0);
FL_STATIC_ASSERT(offsetof(ShapePoint, py) == 4);
FL_STATIC_ASSERT(offsetof(ShapePoint, pz) == 8);
FL_STATIC_ASSERT(offsetof(ShapePoint, nx) == 12);
FL_STATIC_ASSERT(offsetof(ShapePoint, ny) == 16);
FL_STATIC_ASSERT(offsetof(ShapePoint, nz) == 20);
FL_STATIC_ASSERT(offsetof(ShapePoint, tx) == 24);
FL_STATIC_ASSERT(offsetof(ShapePoint, ty) == 28);
FL_STATIC_ASSERT(offsetof(ShapePoint, tz) == 32);
typedef struct MorphRow { float px; float py; float pz; float pw; float nx; float ny; float nz; float nw; float tx; float ty; float tz; float tw; } MorphRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MorphRow) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(MorphRow) == 4);
FL_STATIC_ASSERT(offsetof(MorphRow, px) == 0);
FL_STATIC_ASSERT(offsetof(MorphRow, py) == 4);
FL_STATIC_ASSERT(offsetof(MorphRow, pz) == 8);
FL_STATIC_ASSERT(offsetof(MorphRow, pw) == 12);
FL_STATIC_ASSERT(offsetof(MorphRow, nx) == 16);
FL_STATIC_ASSERT(offsetof(MorphRow, ny) == 20);
FL_STATIC_ASSERT(offsetof(MorphRow, nz) == 24);
FL_STATIC_ASSERT(offsetof(MorphRow, nw) == 28);
FL_STATIC_ASSERT(offsetof(MorphRow, tx) == 32);
FL_STATIC_ASSERT(offsetof(MorphRow, ty) == 36);
FL_STATIC_ASSERT(offsetof(MorphRow, tz) == 40);
FL_STATIC_ASSERT(offsetof(MorphRow, tw) == 44);
typedef struct ShapeLink { int32_t shape; int32_t row; } ShapeLink; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShapeLink) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(ShapeLink) == 4);
FL_STATIC_ASSERT(offsetof(ShapeLink, shape) == 0);
FL_STATIC_ASSERT(offsetof(ShapeLink, row) == 4);
typedef struct ShapeRow { int32_t vertex; int32_t unused1; int32_t unused2; int32_t unused3; float px; float py; float pz; float pw; float nx; float ny; float nz; float nw; float tx; float ty; float tz; float tw; } ShapeRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShapeRow) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(ShapeRow) == 4);
FL_STATIC_ASSERT(offsetof(ShapeRow, vertex) == 0);
FL_STATIC_ASSERT(offsetof(ShapeRow, unused1) == 4);
FL_STATIC_ASSERT(offsetof(ShapeRow, unused2) == 8);
FL_STATIC_ASSERT(offsetof(ShapeRow, unused3) == 12);
FL_STATIC_ASSERT(offsetof(ShapeRow, px) == 16);
FL_STATIC_ASSERT(offsetof(ShapeRow, py) == 20);
FL_STATIC_ASSERT(offsetof(ShapeRow, pz) == 24);
FL_STATIC_ASSERT(offsetof(ShapeRow, pw) == 28);
FL_STATIC_ASSERT(offsetof(ShapeRow, nx) == 32);
FL_STATIC_ASSERT(offsetof(ShapeRow, ny) == 36);
FL_STATIC_ASSERT(offsetof(ShapeRow, nz) == 40);
FL_STATIC_ASSERT(offsetof(ShapeRow, nw) == 44);
FL_STATIC_ASSERT(offsetof(ShapeRow, tx) == 48);
FL_STATIC_ASSERT(offsetof(ShapeRow, ty) == 52);
FL_STATIC_ASSERT(offsetof(ShapeRow, tz) == 56);
FL_STATIC_ASSERT(offsetof(ShapeRow, tw) == 60);
typedef struct BoundPart { float lx; float ly; float lz; float hx; float hy; float hz; int32_t first; int32_t count; int32_t slots; bool skinned; } BoundPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BoundPart) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BoundPart) == 4);
FL_STATIC_ASSERT(offsetof(BoundPart, lx) == 0);
FL_STATIC_ASSERT(offsetof(BoundPart, ly) == 4);
FL_STATIC_ASSERT(offsetof(BoundPart, lz) == 8);
FL_STATIC_ASSERT(offsetof(BoundPart, hx) == 12);
FL_STATIC_ASSERT(offsetof(BoundPart, hy) == 16);
FL_STATIC_ASSERT(offsetof(BoundPart, hz) == 20);
FL_STATIC_ASSERT(offsetof(BoundPart, first) == 24);
FL_STATIC_ASSERT(offsetof(BoundPart, count) == 28);
FL_STATIC_ASSERT(offsetof(BoundPart, slots) == 32);
FL_STATIC_ASSERT(offsetof(BoundPart, skinned) == 36);
typedef struct FaceRoute { int32_t channel; int32_t node; int32_t target; float gain; } FaceRoute; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FaceRoute) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(FaceRoute) == 4);
FL_STATIC_ASSERT(offsetof(FaceRoute, channel) == 0);
FL_STATIC_ASSERT(offsetof(FaceRoute, node) == 4);
FL_STATIC_ASSERT(offsetof(FaceRoute, target) == 8);
FL_STATIC_ASSERT(offsetof(FaceRoute, gain) == 12);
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
#ifndef FL_TYPE_fl_fn_str_int__void
#define FL_TYPE_fl_fn_str_int__void
typedef struct { void (*fn)(void *ctx, fl_str, int32_t); void *ctx; } fl_fn_str_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_WalkLoan
#define FL_TYPE_fl_arr_WalkLoan
typedef struct { WalkLoan *ptr; int64_t len; } fl_arr_WalkLoan;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WalkLoan) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_int_str_int_str_int_str_int__void
#define FL_TYPE_fl_fn_str_int_str_int_str_int_str_int__void
typedef struct { void (*fn)(void *ctx, fl_str, int32_t, fl_str, int32_t, fl_str, int32_t, fl_str, int32_t); void *ctx; } fl_fn_str_int_str_int_str_int_str_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int_str_int_str_int_str_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_Row
#define FL_TYPE_fl_arr_Row
typedef struct { Row *ptr; int64_t len; } fl_arr_Row;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Row) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_mat4
#define FL_TYPE_fl_arr_mat4
typedef struct { mat4 *ptr; int64_t len; } fl_arr_mat4;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_mat4) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ClipTrack
#define FL_TYPE_fl_arr_ClipTrack
typedef struct { ClipTrack *ptr; int64_t len; } fl_arr_ClipTrack;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ClipTrack) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vec3
#define FL_TYPE_fl_arr_vec3
typedef struct { vec3 *ptr; int64_t len; } fl_arr_vec3;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec3) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vec4
#define FL_TYPE_fl_arr_vec4
typedef struct { vec4 *ptr; int64_t len; } fl_arr_vec4;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec4) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HallLamp
#define FL_TYPE_fl_arr_HallLamp
typedef struct { HallLamp *ptr; int64_t len; } fl_arr_HallLamp;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HallLamp) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SculptPart
#define FL_TYPE_fl_arr_SculptPart
typedef struct { SculptPart *ptr; int64_t len; } fl_arr_SculptPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SculptPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vectors_Vec
#define FL_TYPE_fl_arr_vectors_Vec
typedef struct { vectors_Vec *ptr; int64_t len; } fl_arr_vectors_Vec;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vectors_Vec) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_DraftVertex
#define FL_TYPE_fl_arr_DraftVertex
typedef struct { DraftVertex *ptr; int64_t len; } fl_arr_DraftVertex;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DraftVertex) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SculptCorner
#define FL_TYPE_fl_arr_SculptCorner
typedef struct { SculptCorner *ptr; int64_t len; } fl_arr_SculptCorner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SculptCorner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SculptHoleCorner
#define FL_TYPE_fl_arr_SculptHoleCorner
typedef struct { SculptHoleCorner *ptr; int64_t len; } fl_arr_SculptHoleCorner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SculptHoleCorner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SculptSkin
#define FL_TYPE_fl_arr_SculptSkin
typedef struct { SculptSkin *ptr; int64_t len; } fl_arr_SculptSkin;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SculptSkin) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SculptIndex
#define FL_TYPE_fl_arr_SculptIndex
typedef struct { SculptIndex *ptr; int64_t len; } fl_arr_SculptIndex;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SculptIndex) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SculptHole
#define FL_TYPE_fl_arr_SculptHole
typedef struct { SculptHole *ptr; int64_t len; } fl_arr_SculptHole;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SculptHole) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SculptSeen
#define FL_TYPE_fl_arr_SculptSeen
typedef struct { SculptSeen *ptr; int64_t len; } fl_arr_SculptSeen;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SculptSeen) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SculptOrder
#define FL_TYPE_fl_arr_SculptOrder
typedef struct { SculptOrder *ptr; int64_t len; } fl_arr_SculptOrder;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SculptOrder) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShapePoint
#define FL_TYPE_fl_arr_ShapePoint
typedef struct { ShapePoint *ptr; int64_t len; } fl_arr_ShapePoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShapePoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MorphRow
#define FL_TYPE_fl_arr_MorphRow
typedef struct { MorphRow *ptr; int64_t len; } fl_arr_MorphRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MorphRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShapeLink
#define FL_TYPE_fl_arr_ShapeLink
typedef struct { ShapeLink *ptr; int64_t len; } fl_arr_ShapeLink;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShapeLink) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShapeRow
#define FL_TYPE_fl_arr_ShapeRow
typedef struct { ShapeRow *ptr; int64_t len; } fl_arr_ShapeRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShapeRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BoundPart
#define FL_TYPE_fl_arr_BoundPart
typedef struct { BoundPart *ptr; int64_t len; } fl_arr_BoundPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BoundPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u64
#define FL_TYPE_fl_arr_u64
typedef struct { uint64_t *ptr; int64_t len; } fl_arr_u64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FaceRoute
#define FL_TYPE_fl_arr_FaceRoute
typedef struct { FaceRoute *ptr; int64_t len; } fl_arr_FaceRoute;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FaceRoute) == FL_ALIGNOF(int64_t));
#endif
fl_arr_int nemi_fdg_people_walk_roots(fl_arr_str names);
bool nemi_fdg_people_walkers(fl_arr_str names, fl_arr_int parents, int32_t root, fl_arr_int a3);
void nemi_fdg_people_captured(fl_arr_str names, fl_arr_int parents, int32_t root, fl_fn_str_int__void joint);
fl_arr_WalkLoan nemi_fdg_people_walk_partial(fl_arr_str names, fl_arr_int parents, int32_t root, fl_arr_int nodes, fl_arr_int paths);
bool nemi_fdg_people_holds_head(fl_str name);
bool nemi_fdg_people_walk_parts(fl_arr_str names, fl_arr_int parents, int32_t root, fl_arr_int spots, fl_fn_str_int_str_int_str_int_str_int__void part);
bool nemi_fdg_people_walk_twins(fl_arr_str names, fl_arr_int parents, fl_arr_Row bind, int32_t root, int32_t reference, fl_arr_int nodes, fl_arr_int a6);
fl_arr_f32 nemi_fdg_people_walk_beside(fl_arr_str names, fl_arr_Row bind, fl_arr_int parents, fl_arr_int order, fl_arr_mat4 world, int32_t root, int32_t reference, fl_arr_ClipTrack clip, fl_arr_f32 numbers, fl_arr_vec3 threes, fl_arr_vec4 fours, float length, fl_arr_f32 times, fl_arr_int members);
fl_arr_f32 nemi_fdg_people_walk_arms(fl_arr_Row bind, fl_arr_ClipTrack clip, fl_arr_f32 numbers, fl_arr_vec3 threes, fl_arr_vec4 fours, float length, float step, int32_t frames);
fl_arr_str nemi_fdg_people_studio_ids(void);
fl_arr_str nemi_fdg_people_studio_labels(void);
bool nemi_fdg_people_studio_rig(fl_str id, fl_arr_f32 a1);
bool nemi_fdg_people_studio_set_up(fl_str id, float degrees, float gain, vec3 foot, float height, fl_arr_f32 a5);
bool nemi_fdg_people_studio_in_hall(fl_str id, float degrees, float gain, vec3 foot, float height, float yaw, float away, fl_arr_HallLamp a7);
void nemi_fdg_people_studio_wall(vec3 foot, float height, fl_arr_f32 a2, fl_arr_int corners);
int32_t nemi_fdg_people_card_picture(fl_arr_u8 rgba);
int32_t nemi_fdg_sculpt_triangles(fl_arr_SculptPart parts, int32_t indices, int32_t before, int32_t most);
bool nemi_fdg_sculpt_corners(fl_arr_vectors_Vec world, fl_arr_u8 used, fl_arr_DraftVertex vertices, fl_arr_int indices, fl_arr_SculptPart parts, fl_arr_int ids, int32_t sources, bool choose, fl_arr_SculptCorner a8, fl_arr_SculptHoleCorner holes);
int32_t nemi_fdg_sculpt_hiding(fl_arr_vectors_Vec points, fl_arr_DraftVertex vertices, fl_arr_int indices, mat4 world, fl_arr_SculptCorner a4);
bool nemi_fdg_sculpt_skin(fl_arr_DraftVertex vertices, fl_arr_int indices, fl_arr_SculptPart parts, fl_arr_int palettes, int32_t joints, fl_arr_SculptSkin a5);
bool nemi_fdg_sculpt_joints(fl_arr_mat4 world, fl_arr_mat4 back, fl_arr_int nodes, fl_arr_mat4 a3);
bool nemi_fdg_sculpt_numbered(fl_arr_int indices, fl_arr_SculptPart parts, int32_t vertices, fl_arr_int ids, int32_t sources, fl_arr_SculptIndex a5);
bool nemi_fdg_sculpt_holes(fl_arr_DraftVertex vertices, SculptPart part, fl_arr_SculptHole a2);
bool nemi_fdg_sculpt_usable(fl_arr_mat4 matrices, fl_arr_SculptHole places, fl_arr_SculptIndex indices, fl_arr_SculptSkin skins, int32_t joints, int32_t vertices);
bool nemi_fdg_sculpt_sure(fl_arr_mat4 matrices);
void nemi_fdg_sculpt_rows(fl_arr_mat4 matrices, fl_arr_f32 a1);
SeenAs nemi_fdg_sculpt_seen(fl_arr_SculptSeen list, fl_arr_int node_meshes, fl_arr_SculptPart parts, int32_t mesh, fl_arr_int owners, fl_arr_int found);
SentAs nemi_fdg_sculpt_sent(fl_arr_SculptOrder staged, fl_arr_mat4 staged_at, fl_arr_SculptOrder orders, fl_arr_mat4 orders_at, int32_t mesh, fl_arr_int checked);
fl_str nemi_fdg_sculpt_sent_text(SentAs as);
int32_t nemi_fdg_sculpt_stream(fl_arr_SculptOrder staged, int32_t mesh);
int32_t nemi_fdg_sculpt_blocker(fl_arr_SculptOrder staged, fl_arr_mat4 at, int32_t mesh, int32_t vertices, int32_t chosen);
bool nemi_fdg_sculpt_same_holes(SculptOrder made, SculptOrder seen);
PickedAs nemi_fdg_sculpt_pickable(fl_arr_int node_meshes, fl_arr_bool coarse, int32_t mesh);
fl_str nemi_fdg_sculpt_pickable_text(PickedAs as);
int32_t nemi_fdg_sculpt_colour(int32_t triangle);
int32_t nemi_fdg_sculpt_triangle(int32_t colour);
int32_t nemi_fdg_sculpt_covers(int32_t screen, int32_t id, int32_t empty, int32_t most, fl_arr_int a4);
float nemi_fdg_sculpt_depths(float scene, float id, float tolerance);
bool nemi_fdg_sculpt_ask_valid(SculptAsk a);
int32_t nemi_fdg_sculpt_answer(SculptAsk waiting, SculptAsk asked, int64_t revision, uint64_t frame, int64_t width, int64_t height, int32_t colour, float depth, bool has_depth);
bool nemi_fdg_sculpt_sources(int32_t vertices, int32_t authored, fl_arr_int from, fl_arr_int to, fl_arr_int a4);
bool nemi_fdg_morph_pack(fl_arr_ShapePoint points, fl_arr_MorphRow a1);
void nemi_fdg_morph_unpack(fl_arr_MorphRow rows, fl_arr_ShapePoint a1);
bool nemi_fdg_morph_pack_model(fl_arr_DraftVertex vertices, fl_arr_MorphRow a1);
void nemi_fdg_morph_points(fl_arr_DraftVertex vertices, fl_arr_ShapePoint a1);
void nemi_fdg_morph_moved(fl_arr_DraftVertex base, fl_arr_ShapePoint points, fl_arr_DraftVertex a2);
int32_t nemi_fdg_morph_slots(fl_arr_DraftVertex vertices);
bool nemi_fdg_morph_envelope(fl_arr_DraftVertex vertices, fl_arr_int offsets, fl_arr_ShapeLink links, fl_arr_ShapeRow rows, int32_t shapes, fl_arr_f32 a5);
float nemi_fdg_morph_reach(fl_arr_BoundPart parts, fl_arr_f32 box, int32_t vertices, int32_t needed, int32_t most);
bool nemi_fdg_morph_skinned(fl_arr_mat4 world, fl_arr_int nodes, fl_arr_mat4 back, fl_arr_f32 box, fl_arr_f32 a4);
int64_t nemi_fdg_morph_bytes(fl_arr_long counts, fl_arr_long sizes, int64_t most);
void nemi_fdg_morph_mark(fl_arr_u64 state, fl_arr_int words);
bool nemi_fdg_morph_weights(fl_arr_f32 list);
RouteFault nemi_fdg_face_routes_fault(fl_arr_FaceRoute routes, fl_arr_int meshes, fl_arr_int shapes);
RouteFault nemi_fdg_face_route_usable(int32_t channel, float gain);
bool nemi_fdg_face_bend(fl_arr_FaceRoute routes, fl_arr_f32 face, fl_arr_f32 numbers, float influence, bool adds);
bool nemi_fdg_face_weigh(fl_arr_FaceRoute routes, fl_arr_f32 face, float influence, fl_arr_f32 a3);
float nemi_fdg_bust_time(int32_t key);
void nemi_fdg_bust_look_around(vec4 rest, uint64_t seed, fl_arr_f32 a2);
void nemi_fdg_bust_breathe(vec3 rest, bool grows, float amount, fl_arr_f32 a3);
static inline S_vec3 fl_in_vec3(vec3 v) { S_vec3 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec3) == sizeof(S_vec3));
static inline S_vec4 fl_in_vec4(vec4 v) { S_vec4 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec4) == sizeof(S_vec4));
static inline S_mat4 fl_in_mat4(mat4 v) { S_mat4 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(mat4) == sizeof(S_mat4));
static inline S_sculpt_draw_SculptPart fl_in_SculptPart(SculptPart v) { S_sculpt_draw_SculptPart r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SculptPart) == sizeof(S_sculpt_draw_SculptPart));
static inline S_sculpt_sent_SculptOrder fl_in_SculptOrder(SculptOrder v) { S_sculpt_sent_SculptOrder r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SculptOrder) == sizeof(S_sculpt_sent_SculptOrder));
static inline S_sculpt_sent_SculptAsk fl_in_SculptAsk(SculptAsk v) { S_sculpt_sent_SculptAsk r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SculptAsk) == sizeof(S_sculpt_sent_SculptAsk));
static void fl_tramp_3ff88bf6(void *self, tn_str * b0, int32_t b1) {
	((void (*)(void *, fl_str, int32_t))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len }, (int32_t)(b1));
}
static void fl_tramp_28e40860(void *self, tn_str * b0, int32_t b1, tn_str * b2, int32_t b3, tn_str * b4, int32_t b5, tn_str * b6, int32_t b7) {
	((void (*)(void *, fl_str, int32_t, fl_str, int32_t, fl_str, int32_t, fl_str, int32_t))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len }, (int32_t)(b1), (fl_str){ tn_lib_cstr(b2), (b2)->len }, (int32_t)(b3), (fl_str){ tn_lib_cstr(b4), (b4)->len }, (int32_t)(b5), (fl_str){ tn_lib_cstr(b6), (b6)->len }, (int32_t)(b7));
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_people_walk_roots(fl_arr_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_arr * x = f_people_walk_roots(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_people_walkers(fl_arr_str fl_a0, fl_arr_int fl_a1, int32_t fl_a2, fl_arr_int fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		uint8_t x = f_people_walkers(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) void nemi_fdg_people_captured(fl_arr_str fl_a0, fl_arr_int fl_a1, int32_t fl_a2, fl_fn_str_int__void fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int32_t q2 = (int32_t)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp_3ff88bf6, (void *)(fl_a3).fn, (fl_a3).ctx);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		f_people_captured(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_WalkLoan nemi_fdg_people_walk_partial(fl_arr_str fl_a0, fl_arr_int fl_a1, int32_t fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * x = f_people_walk_partial(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_WalkLoan r = (fl_arr_WalkLoan){ (WalkLoan *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_WalkLoan r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_people_holds_head(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_people_holds_head(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_people_walk_parts(fl_arr_str fl_a0, fl_arr_int fl_a1, int32_t fl_a2, fl_arr_int fl_a3, fl_fn_str_int_str_int_str_int_str_int__void fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int32_t q2 = (int32_t)(fl_a2);
		void * q4 = tn_lib_closure((void *)fl_tramp_28e40860, (void *)(fl_a4).fn, (fl_a4).ctx);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		uint8_t x = f_people_walk_parts(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_people_walk_twins(fl_arr_str fl_a0, fl_arr_int fl_a1, fl_arr_Row fl_a2, int32_t fl_a3, int32_t fl_a4, fl_arr_int fl_a5, fl_arr_int fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(4);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_pose_Row));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		uint8_t x = f_people_walk_twins(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) fl_arr_f32 nemi_fdg_people_walk_beside(fl_arr_str fl_a0, fl_arr_Row fl_a1, fl_arr_int fl_a2, fl_arr_int fl_a3, fl_arr_mat4 fl_a4, int32_t fl_a5, int32_t fl_a6, fl_arr_ClipTrack fl_a7, fl_arr_f32 fl_a8, fl_arr_vec3 fl_a9, fl_arr_vec4 fl_a10, float fl_a11, fl_arr_f32 fl_a12, fl_arr_int fl_a13) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		float q11 = (float)(fl_a11);
		int room = tn_lib_room(10);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_pose_Row));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_mat4));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_pose_ClipTrack));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(float));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(S_vec3));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(S_vec4));
		tn_arr * q12 = tn_lib_view_in(&room, (fl_a12).ptr, (fl_a12).len, sizeof(float));
		tn_arr * q13 = tn_lib_view_in(&room, (fl_a13).ptr, (fl_a13).len, sizeof(int32_t));
		tn_arr * x = f_people_walk_beside(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13);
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
__attribute__((visibility("default"))) fl_arr_f32 nemi_fdg_people_walk_arms(fl_arr_Row fl_a0, fl_arr_ClipTrack fl_a1, fl_arr_f32 fl_a2, fl_arr_vec3 fl_a3, fl_arr_vec4 fl_a4, float fl_a5, float fl_a6, int32_t fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_pose_Row));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_pose_ClipTrack));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_vec3));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_vec4));
		tn_arr * x = f_people_walk_arms(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_people_studio_ids(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_people_studio_ids();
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
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_people_studio_labels(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_people_studio_labels();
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
__attribute__((visibility("default"))) bool nemi_fdg_people_studio_rig(fl_str fl_a0, fl_arr_f32 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(float));
		uint8_t x = f_people_studio_rig(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_people_studio_set_up(fl_str fl_a0, float fl_a1, float fl_a2, vec3 fl_a3, float fl_a4, fl_arr_f32 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		S_vec3 q3 = fl_in_vec3(fl_a3);
		float q4 = (float)(fl_a4);
		tn_arr * q5 = tn_lib_view((fl_a5).ptr, (fl_a5).len, sizeof(float));
		uint8_t x = f_people_studio_set_up(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_people_studio_in_hall(fl_str fl_a0, float fl_a1, float fl_a2, vec3 fl_a3, float fl_a4, float fl_a5, float fl_a6, fl_arr_HallLamp fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		S_vec3 q3 = fl_in_vec3(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		tn_arr * q7 = tn_lib_view((fl_a7).ptr, (fl_a7).len, sizeof(S_people_studio_HallLamp));
		uint8_t x = f_people_studio_in_hall(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) void nemi_fdg_people_studio_wall(vec3 fl_a0, float fl_a1, fl_arr_f32 fl_a2, fl_arr_int fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec3 q0 = fl_in_vec3(fl_a0);
		float q1 = (float)(fl_a1);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		f_people_studio_wall(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_people_card_picture(fl_arr_u8 fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		int32_t x = f_people_card_picture(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sculpt_triangles(fl_arr_SculptPart fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_sculpt_draw_SculptPart));
		int32_t x = f_sculpt_triangles(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_corners(fl_arr_vectors_Vec fl_a0, fl_arr_u8 fl_a1, fl_arr_DraftVertex fl_a2, fl_arr_int fl_a3, fl_arr_SculptPart fl_a4, fl_arr_int fl_a5, int32_t fl_a6, bool fl_a7, fl_arr_SculptCorner fl_a8, fl_arr_SculptHoleCorner fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q6 = (int32_t)(fl_a6);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		int room = tn_lib_room(8);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_vectors_Vec));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_model_draft_DraftVertex));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_sculpt_draw_SculptPart));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(S_sculpt_draw_SculptCorner));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(S_sculpt_draw_SculptHoleCorner));
		uint8_t x = f_sculpt_corners(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sculpt_hiding(fl_arr_vectors_Vec fl_a0, fl_arr_DraftVertex fl_a1, fl_arr_int fl_a2, mat4 fl_a3, fl_arr_SculptCorner fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_mat4 q3 = fl_in_mat4(fl_a3);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_vectors_Vec));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_model_draft_DraftVertex));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_sculpt_draw_SculptCorner));
		int32_t x = f_sculpt_hiding(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_skin(fl_arr_DraftVertex fl_a0, fl_arr_int fl_a1, fl_arr_SculptPart fl_a2, fl_arr_int fl_a3, int32_t fl_a4, fl_arr_SculptSkin fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_model_draft_DraftVertex));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_sculpt_draw_SculptPart));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_sculpt_draw_SculptSkin));
		uint8_t x = f_sculpt_skin(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_joints(fl_arr_mat4 fl_a0, fl_arr_mat4 fl_a1, fl_arr_int fl_a2, fl_arr_mat4 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_mat4));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_mat4));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_mat4));
		uint8_t x = f_sculpt_joints(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_numbered(fl_arr_int fl_a0, fl_arr_SculptPart fl_a1, int32_t fl_a2, fl_arr_int fl_a3, int32_t fl_a4, fl_arr_SculptIndex fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_sculpt_draw_SculptPart));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_sculpt_draw_SculptIndex));
		uint8_t x = f_sculpt_numbered(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_holes(fl_arr_DraftVertex fl_a0, SculptPart fl_a1, fl_arr_SculptHole fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_sculpt_draw_SculptPart q1 = fl_in_SculptPart(fl_a1);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_model_draft_DraftVertex));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_sculpt_draw_SculptHole));
		uint8_t x = f_sculpt_holes(q0, q1, q2);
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
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_usable(fl_arr_mat4 fl_a0, fl_arr_SculptHole fl_a1, fl_arr_SculptIndex fl_a2, fl_arr_SculptSkin fl_a3, int32_t fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_mat4));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_sculpt_draw_SculptHole));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_sculpt_draw_SculptIndex));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_sculpt_draw_SculptSkin));
		uint8_t x = f_sculpt_usable(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_sure(fl_arr_mat4 fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_mat4));
		uint8_t x = f_sculpt_sure(q0);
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
__attribute__((visibility("default"))) void nemi_fdg_sculpt_rows(fl_arr_mat4 fl_a0, fl_arr_f32 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_mat4));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		f_sculpt_rows(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) SeenAs nemi_fdg_sculpt_seen(fl_arr_SculptSeen fl_a0, fl_arr_int fl_a1, fl_arr_SculptPart fl_a2, int32_t fl_a3, fl_arr_int fl_a4, fl_arr_int fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q3 = (int32_t)(fl_a3);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_sculpt_draw_SculptSeen));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_sculpt_draw_SculptPart));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		uint8_t x = f_sculpt_seen(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		SeenAs r = (SeenAs)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	SeenAs r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) SentAs nemi_fdg_sculpt_sent(fl_arr_SculptOrder fl_a0, fl_arr_mat4 fl_a1, fl_arr_SculptOrder fl_a2, fl_arr_mat4 fl_a3, int32_t fl_a4, fl_arr_int fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_sculpt_sent_SculptOrder));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_mat4));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_sculpt_sent_SculptOrder));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_mat4));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		uint8_t x = f_sculpt_was_sent(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		SentAs r = (SentAs)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	SentAs r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_sculpt_sent_text(SentAs fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)(fl_a0);
		tn_str * x = f_sculpt_sent_text(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sculpt_stream(fl_arr_SculptOrder fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_sculpt_sent_SculptOrder));
		int32_t x = f_sculpt_stream(q0, q1);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sculpt_blocker(fl_arr_SculptOrder fl_a0, fl_arr_mat4 fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_sculpt_sent_SculptOrder));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_mat4));
		int32_t x = f_sculpt_blocker(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_same_holes(SculptOrder fl_a0, SculptOrder fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_sculpt_sent_SculptOrder q0 = fl_in_SculptOrder(fl_a0);
		S_sculpt_sent_SculptOrder q1 = fl_in_SculptOrder(fl_a1);
		uint8_t x = f_sculpt_same_holes(q0, q1);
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
__attribute__((visibility("default"))) PickedAs nemi_fdg_sculpt_pickable(fl_arr_int fl_a0, fl_arr_bool fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(bool));
		uint8_t x = f_sculpt_pickable(q0, q1, q2);
		tn_lib_ok();
		PickedAs r = (PickedAs)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	PickedAs r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_sculpt_pickable_text(PickedAs fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)(fl_a0);
		tn_str * x = f_sculpt_pickable_text(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sculpt_colour(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t x = f_sculpt_colour(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sculpt_triangle(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t x = f_sculpt_triangle(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sculpt_covers(int32_t fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3, fl_arr_int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		tn_arr * q4 = tn_lib_view((fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		int32_t x = f_sculpt_covers(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) float nemi_fdg_sculpt_depths(float fl_a0, float fl_a1, float fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float x = f_sculpt_depths(q0, q1, q2);
		tn_lib_ok();
		float r = (float)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	float r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_ask_valid(SculptAsk fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_sculpt_sent_SculptAsk q0 = fl_in_SculptAsk(fl_a0);
		uint8_t x = f_sculpt_ask_valid(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_sculpt_answer(SculptAsk fl_a0, SculptAsk fl_a1, int64_t fl_a2, uint64_t fl_a3, int64_t fl_a4, int64_t fl_a5, int32_t fl_a6, float fl_a7, bool fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_sculpt_sent_SculptAsk q0 = fl_in_SculptAsk(fl_a0);
		S_sculpt_sent_SculptAsk q1 = fl_in_SculptAsk(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		int64_t q5 = (int64_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		float q7 = (float)(fl_a7);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		int32_t x = f_sculpt_answer(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) bool nemi_fdg_sculpt_sources(int32_t fl_a0, int32_t fl_a1, fl_arr_int fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		uint8_t x = f_sculpt_sources(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_morph_pack(fl_arr_ShapePoint fl_a0, fl_arr_MorphRow fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_face_shapes_ShapePoint));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_morph_bounds_MorphRow));
		uint8_t x = f_morph_pack(q0, q1);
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
__attribute__((visibility("default"))) void nemi_fdg_morph_unpack(fl_arr_MorphRow fl_a0, fl_arr_ShapePoint fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_morph_bounds_MorphRow));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_face_shapes_ShapePoint));
		f_morph_unpack(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_morph_pack_model(fl_arr_DraftVertex fl_a0, fl_arr_MorphRow fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_model_draft_DraftVertex));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_morph_bounds_MorphRow));
		uint8_t x = f_morph_pack_model(q0, q1);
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
__attribute__((visibility("default"))) void nemi_fdg_morph_points(fl_arr_DraftVertex fl_a0, fl_arr_ShapePoint fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_model_draft_DraftVertex));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_face_shapes_ShapePoint));
		f_morph_points(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_morph_moved(fl_arr_DraftVertex fl_a0, fl_arr_ShapePoint fl_a1, fl_arr_DraftVertex fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_model_draft_DraftVertex));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_face_shapes_ShapePoint));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_model_draft_DraftVertex));
		f_morph_moved(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_morph_slots(fl_arr_DraftVertex fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_model_draft_DraftVertex));
		int32_t x = f_morph_slots(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_morph_envelope(fl_arr_DraftVertex fl_a0, fl_arr_int fl_a1, fl_arr_ShapeLink fl_a2, fl_arr_ShapeRow fl_a3, int32_t fl_a4, fl_arr_f32 fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_model_draft_DraftVertex));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_face_shapes_ShapeLink));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_face_shapes_ShapeRow));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		uint8_t x = f_morph_envelope(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) float nemi_fdg_morph_reach(fl_arr_BoundPart fl_a0, fl_arr_f32 fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_morph_bounds_BoundPart));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		float x = f_morph_reach(q0, q1, q2, q3, q4);
		tn_lib_ok();
		float r = (float)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	float r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_morph_skinned(fl_arr_mat4 fl_a0, fl_arr_int fl_a1, fl_arr_mat4 fl_a2, fl_arr_f32 fl_a3, fl_arr_f32 fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_mat4));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_mat4));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		uint8_t x = f_morph_skinned(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_morph_bytes(fl_arr_long fl_a0, fl_arr_long fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		int64_t x = f_morph_bytes(q0, q1, q2);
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
__attribute__((visibility("default"))) void nemi_fdg_morph_mark(fl_arr_u64 fl_a0, fl_arr_int fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		f_morph_mark(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_morph_weights(fl_arr_f32 fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(float));
		uint8_t x = f_morph_weights(q0);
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
__attribute__((visibility("default"))) RouteFault nemi_fdg_face_routes_fault(fl_arr_FaceRoute fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_face_routes_FaceRoute));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		uint8_t x = f_face_routes_fault(q0, q1, q2);
		tn_lib_ok();
		RouteFault r = (RouteFault)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	RouteFault r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) RouteFault nemi_fdg_face_route_usable(int32_t fl_a0, float fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		float q1 = (float)(fl_a1);
		uint8_t x = f_face_route_usable(q0, q1);
		tn_lib_ok();
		RouteFault r = (RouteFault)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	RouteFault r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_face_bend(fl_arr_FaceRoute fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2, float fl_a3, bool fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q3 = (float)(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_face_routes_FaceRoute));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		uint8_t x = f_face_bend(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_face_weigh(fl_arr_FaceRoute fl_a0, fl_arr_f32 fl_a1, float fl_a2, fl_arr_f32 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q2 = (float)(fl_a2);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_face_routes_FaceRoute));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		uint8_t x = f_face_weigh(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) float nemi_fdg_bust_time(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		float x = f_bust_time(q0);
		tn_lib_ok();
		float r = (float)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	float r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_bust_look_around(vec4 fl_a0, uint64_t fl_a1, fl_arr_f32 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec4 q0 = fl_in_vec4(fl_a0);
		uint64_t q1 = (uint64_t)(fl_a1);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(float));
		f_bust_look_around(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_bust_breathe(vec3 fl_a0, bool fl_a1, float fl_a2, fl_arr_f32 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec3 q0 = fl_in_vec3(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		float q2 = (float)(fl_a2);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(float));
		f_bust_breathe(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
