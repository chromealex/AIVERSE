/* nemi_fdg.h: the C interface of the Fledge library nemi_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_fdg_keep() keeps it until nemi_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_FDG_H
#define FLEDGE_NEMI_FDG_H
#include <stdint.h>
#include <stddef.h>
#ifndef __cplusplus
#include <stdbool.h>
#endif
#ifdef __cplusplus
extern "C" {
#endif

#ifndef FL_STATIC_ASSERT
#ifdef __cplusplus
#define FL_STATIC_ASSERT(x) static_assert(x, #x)
#else
#define FL_STATIC_ASSERT(x) _Static_assert(x, #x)
#endif
#endif

#ifndef FL_ALIGNOF
#ifdef __cplusplus
#define FL_ALIGNOF(T) alignof(T)
#else
#define FL_ALIGNOF(T) _Alignof(T)
#endif
#endif
#ifndef FL_TYPE_fl_str
#define FL_TYPE_fl_str
/* a text: len bytes at ptr, then a zero byte. Given to Fledge, len -1 means up to the zero byte. */
typedef struct { const char *ptr; int64_t len; } fl_str;
static inline fl_str fl_cstr(const char *s) { fl_str r; r.ptr = s; r.len = -1; return r; }
#endif
FL_STATIC_ASSERT(FL_ALIGNOF(fl_str) == FL_ALIGNOF(int64_t));
typedef uint8_t Wave;
enum { Wave_Sine = 0, Wave_Square = 1, Wave_Saw = 2, Wave_Triangle = 3, Wave_Noise = 4 };
typedef uint8_t FrameKind;
enum { FrameKind_Silence = 0, FrameKind_Decoded = 1, FrameKind_Fec = 2, FrameKind_Concealed = 3 };
typedef uint8_t MovieKind;
enum { MovieKind_Video = 0, MovieKind_Audio = 1, MovieKind_Other = 2 };
typedef uint8_t MovieCodec;
enum { MovieCodec_Unknown = 0, MovieCodec_H264 = 1, MovieCodec_Hevc = 2, MovieCodec_Vp9 = 3, MovieCodec_Av1 = 4, MovieCodec_Mjpeg = 5, MovieCodec_Aac = 6, MovieCodec_PcmS16LE = 7, MovieCodec_PcmS16BE = 8, MovieCodec_PcmF32LE = 9, MovieCodec_Opus = 10 };
typedef uint8_t NetNews;
enum { NetNews_Damaged = 0, NetNews_Old = 1, NetNews_Partly = 2, NetNews_Whole = 3, NetNews_NoRoom = 4 };
typedef uint8_t WebFrameKind;
enum { WebFrameKind_More = 0, WebFrameKind_Text = 1, WebFrameKind_Bytes = 2, WebFrameKind_Close = 3, WebFrameKind_Ping = 4, WebFrameKind_Pong = 5, WebFrameKind_Other = 6 };
typedef uint8_t ContactKind;
enum { ContactKind_Box = 0, ContactKind_Sphere = 1, ContactKind_Capsule = 2, ContactKind_Cylinder = 3, ContactKind_Mesh = 4 };
typedef uint8_t ContactProblem;
enum { ContactProblem_None = 0, ContactProblem_Empty = 1, ContactProblem_NothingSolid = 2, ContactProblem_Failed = 3, ContactProblem_Silent = 4 };
typedef uint8_t LinkEvent;
enum { LinkEvent_Nothing = 0, LinkEvent_Room = 1, LinkEvent_Said = 2, LinkEvent_Data = 3, LinkEvent_HeadsPart = 4, LinkEvent_Heads = 5, LinkEvent_Reset = 6, LinkEvent_Away = 7, LinkEvent_Fault = 8 };
typedef uint8_t PieceKind;
enum { PieceKind_Message = 0, PieceKind_Block = 1, PieceKind_TooLarge = 2, PieceKind_Packed = 3 };
typedef uint8_t HttpStage;
enum { HttpStage_Head = 0, HttpStage_Body = 1, HttpStage_Chunks = 2, HttpStage_Ready = 3 };
typedef uint8_t Format;
enum { Format_Plain = 0, Format_Etc2Rgb = 1, Format_Etc2Rgba = 2, Format_EacR11 = 3, Format_Bc1 = 4, Format_Bc3 = 5, Format_Bc4 = 6, Format_Bc7 = 7, Format_Astc4 = 8, Format_Astc6 = 9, Format_Bc5 = 10, Format_Bc6Unsigned = 11, Format_Bc6Signed = 12, Format_Bc2 = 13 };
typedef uint8_t ModelFormat;
enum { ModelFormat_Obj = 0, ModelFormat_Ply = 1, ModelFormat_Stl = 2, ModelFormat_Max3ds = 3, ModelFormat_Vox = 4, ModelFormat_Vxl = 5, ModelFormat_Mdx = 6, ModelFormat_Mdl = 7, ModelFormat_Ta3do = 8, ModelFormat_W3d = 9, ModelFormat_Bsp = 10, ModelFormat_Dae = 11, ModelFormat_Gltf = 12 };
typedef uint8_t More;
enum { More_Planes = 0, More_Branches = 1, More_Leaves = 2, More_Clusters = 3, More_Rows = 4, More_RowBytes = 5, More_Baked = 6, More_Variant = 7, More_LightName = 8, More_Light = 9, More_NodeBends = 10, More_MeshBends = 11, More_BendName = 12, More_Simpler = 13, More_Looks = 14, More_Moves = 15, More_Scatter = 16 };
typedef uint8_t MacroMode;
enum { MacroMode_Off = 0, MacroMode_Normal = 1, MacroMode_Height = 2, MacroMode_Granular = 3 };
typedef uint8_t GrainRoute;
enum { GrainRoute_Planned = 0, GrainRoute_Missing = 1, GrainRoute_Off = 2, GrainRoute_Limit = 3 };
typedef uint8_t GrainFound;
enum { GrainFound_Wrong = 0, GrainFound_Absent = 1, GrainFound_Present = 2 };
typedef uint8_t Path;
enum { Path_Place = 0, Path_Turn = 1, Path_Size = 2, Path_Bend = 3 };
typedef uint8_t Join;
enum { Join_Steps = 0, Join_Lines = 1, Join_Curves = 2 };
typedef uint8_t RuleKind;
enum { RuleKind_Wave = 0, RuleKind_Lean = 1, RuleKind_Aim = 2, RuleKind_AimUp = 3, RuleKind_Fall = 4, RuleKind_Ground = 5, RuleKind_Steer = 6, RuleKind_Wheel = 7 };
typedef uint8_t RuleMove;
enum { RuleMove_Place = 0, RuleMove_Turn = 1, RuleMove_Size = 2 };
typedef uint8_t RuleWave;
enum { RuleWave_Sine = 0, RuleWave_Bounce = 1, RuleWave_Saw = 2, RuleWave_Triangle = 3, RuleWave_Square = 4, RuleWave_Steady = 5 };
typedef uint8_t Move;
enum { Move_Set = 0, Move_Copy = 1, Move_Look = 2, Move_Reach = 3, Move_Limit = 4, Move_Body = 5, Move_LimitTurn = 6, Move_Walk = 7 };
typedef uint8_t Shape;
enum { Shape_Plane = 0, Shape_Ball = 1, Shape_Box = 2 };
typedef uint8_t ClipMix;
enum { ClipMix_Clip = 0, ClipMix_Line = 1, ClipMix_Around = 2, ClipMix_Flat = 3, ClipMix_Direct = 4 };
typedef uint8_t ControlBreak;
enum { ControlBreak_Never = 0, ControlBreak_Source = 1, ControlBreak_Target = 2, ControlBreak_SourceFirst = 3, ControlBreak_TargetFirst = 4 };
typedef uint8_t ControlTest;
enum { ControlTest_Yes = 0, ControlTest_No = 1, ControlTest_More = 2, ControlTest_Less = 3, ControlTest_Same = 4, ControlTest_Other = 5 };
typedef uint8_t ControlDo;
enum { ControlDo_Rest = 0, ControlDo_Copy = 1, ControlDo_Clip = 2, ControlDo_Mix = 3, ControlDo_Kept = 4, ControlDo_Lay = 5 };
typedef uint8_t GraphKind;
enum { GraphKind_Bind = 0, GraphKind_Clip = 1, GraphKind_Blend = 2, GraphKind_Add = 3, GraphKind_Reach = 4, GraphKind_Own = 5, GraphKind_Stack = 6, GraphKind_Child = 7, GraphKind_Rig = 8, GraphKind_Search = 9, GraphKind_Control = 10 };
typedef uint8_t GraphTest;
enum { GraphTest_Same = 0, GraphTest_Other = 1, GraphTest_More = 2, GraphTest_Least = 3, GraphTest_Less = 4, GraphTest_Most = 5 };
typedef uint8_t SplatKind;
enum { SplatKind_Unknown = 0, SplatKind_Ply = 1, SplatKind_Splat = 2, SplatKind_Spz = 3, SplatKind_Aspl = 4, SplatKind_Gltf = 5 };
typedef uint8_t SplatFrame;
enum { SplatFrame_RUB = 0, SplatFrame_RDF = 1, SplatFrame_LUF = 2, SplatFrame_RUF = 3 };
typedef uint8_t CaptureChannel;
enum { CaptureChannel_PlaceX = 0, CaptureChannel_PlaceY = 1, CaptureChannel_PlaceZ = 2, CaptureChannel_TurnX = 3, CaptureChannel_TurnY = 4, CaptureChannel_TurnZ = 5, CaptureChannel_Other = 6 };
typedef uint8_t ArmRest;
enum { ArmRest_Unknown = 0, ArmRest_Relaxed = 1, ArmRest_Half = 2, ArmRest_Level = 3 };
typedef uint8_t CardKind;
enum { CardKind_Front = 0, CardKind_Side = 1, CardKind_Tree = 2, CardKind_Relief = 3 };
typedef uint8_t CardFit;
enum { CardFit_Auto = 0, CardFit_Full = 1, CardFit_Trim = 2 };
typedef uint8_t GrainGround;
enum { GrainGround_Flat = 0, GrainGround_Picture = 1, GrainGround_Asked = 2 };
typedef uint8_t ReliefEnd;
enum { ReliefEnd_Invalid = 0, ReliefEnd_Miss = 1, ReliefEnd_Hit = 2, ReliefEnd_Limited = 3 };
typedef uint8_t FieldEnd;
enum { FieldEnd_Unsupported = 0, FieldEnd_Incomplete = 1, FieldEnd_Miss = 2, FieldEnd_Hit = 3 };
typedef uint8_t FollowFault;
enum { FollowFault_None = 0, FollowFault_NoGeneration = 1, FollowFault_Shape = 2, FollowFault_Scale = 3, FollowFault_NoNodes = 4, FollowFault_Source = 5, FollowFault_Twice = 6, FollowFault_Circle = 7, FollowFault_Parent = 8, FollowFault_Family = 9, FollowFault_Bends = 10, FollowFault_NotFinite = 11, FollowFault_NoSize = 12, FollowFault_Other = 13 };
typedef uint8_t Mouth;
enum { Mouth_Rest = 0, Mouth_Aa = 1, Mouth_Ee = 2, Mouth_Oh = 3, Mouth_Fv = 4, Mouth_Mbp = 5 };
typedef uint8_t Pen;
enum { Pen_Move = 0, Pen_Line = 1, Pen_Curve = 2, Pen_Cubic = 3 };
typedef struct decimate_Point { float x; float y; float z; } decimate_Point; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(decimate_Point) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(decimate_Point) == 4);
FL_STATIC_ASSERT(offsetof(decimate_Point, x) == 0);
FL_STATIC_ASSERT(offsetof(decimate_Point, y) == 4);
FL_STATIC_ASSERT(offsetof(decimate_Point, z) == 8);
typedef struct unwrap_Point { int32_t from; int32_t chart; int32_t sheet; float x; float y; } unwrap_Point; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(unwrap_Point) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(unwrap_Point) == 4);
FL_STATIC_ASSERT(offsetof(unwrap_Point, from) == 0);
FL_STATIC_ASSERT(offsetof(unwrap_Point, chart) == 4);
FL_STATIC_ASSERT(offsetof(unwrap_Point, sheet) == 8);
FL_STATIC_ASSERT(offsetof(unwrap_Point, x) == 12);
FL_STATIC_ASSERT(offsetof(unwrap_Point, y) == 16);
typedef struct unwrap_Vec { float x; float y; float z; } unwrap_Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(unwrap_Vec) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(unwrap_Vec) == 4);
FL_STATIC_ASSERT(offsetof(unwrap_Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(unwrap_Vec, y) == 4);
FL_STATIC_ASSERT(offsetof(unwrap_Vec, z) == 8);
typedef struct geodesic_Point { int32_t x; int32_t y; int32_t z; } geodesic_Point; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(geodesic_Point) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(geodesic_Point) == 4);
FL_STATIC_ASSERT(offsetof(geodesic_Point, x) == 0);
FL_STATIC_ASSERT(offsetof(geodesic_Point, y) == 4);
FL_STATIC_ASSERT(offsetof(geodesic_Point, z) == 8);
typedef struct Vec3 { float x; float y; float z; } Vec3; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Vec3) == 4);
FL_STATIC_ASSERT(offsetof(Vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(Vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(Vec3, z) == 8);
typedef struct Corner { Vec3 at; Vec3 normal; float u; float v; int32_t source; } Corner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Corner) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(Corner) == 4);
FL_STATIC_ASSERT(offsetof(Corner, at) == 0);
FL_STATIC_ASSERT(offsetof(Corner, normal) == 12);
FL_STATIC_ASSERT(offsetof(Corner, u) == 24);
FL_STATIC_ASSERT(offsetof(Corner, v) == 28);
FL_STATIC_ASSERT(offsetof(Corner, source) == 32);
typedef struct Spot { double x; double y; double z; } Spot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Spot) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Spot) == 8);
FL_STATIC_ASSERT(offsetof(Spot, x) == 0);
FL_STATIC_ASSERT(offsetof(Spot, y) == 8);
FL_STATIC_ASSERT(offsetof(Spot, z) == 16);
typedef struct Rim { Spot at; double area; int32_t cell; int32_t side; int32_t neighbour; } Rim; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Rim) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Rim) == 8);
FL_STATIC_ASSERT(offsetof(Rim, at) == 0);
FL_STATIC_ASSERT(offsetof(Rim, area) == 24);
FL_STATIC_ASSERT(offsetof(Rim, cell) == 32);
FL_STATIC_ASSERT(offsetof(Rim, side) == 36);
FL_STATIC_ASSERT(offsetof(Rim, neighbour) == 40);
typedef struct Fix { int64_t raw; } Fix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fix) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Fix) == 8);
FL_STATIC_ASSERT(offsetof(Fix, raw) == 0);
typedef struct Stop__1962 { Fix x; Fix y; Fix z; int32_t part; } Stop__1962; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__1962) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__1962) == 8);
FL_STATIC_ASSERT(offsetof(Stop__1962, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__1962, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__1962, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__1962, part) == 24);
typedef struct Room { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t area; int32_t first; } Room; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Room) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Room) == 4);
FL_STATIC_ASSERT(offsetof(Room, x0) == 0);
FL_STATIC_ASSERT(offsetof(Room, z0) == 4);
FL_STATIC_ASSERT(offsetof(Room, x1) == 8);
FL_STATIC_ASSERT(offsetof(Room, z1) == 12);
FL_STATIC_ASSERT(offsetof(Room, area) == 16);
FL_STATIC_ASSERT(offsetof(Room, first) == 20);
typedef struct Door__1963 { Fix line; Fix low; Fix high; Fix y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__1963; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__1963) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__1963) == 8);
FL_STATIC_ASSERT(offsetof(Door__1963, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__1963, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__1963, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__1963, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__1963, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__1963, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__1963, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__1963, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__1963, push_high) == 48);
typedef struct Hop__1964 { Fix x; Fix y; Fix z; Fix to_x; Fix to_y; Fix to_z; Fix cost; int32_t room; int32_t land; } Hop__1964; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__1964) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__1964) == 8);
FL_STATIC_ASSERT(offsetof(Hop__1964, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__1964, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__1964, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__1964, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__1964, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__1964, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__1964, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__1964, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__1964, land) == 60);
typedef struct Flat__1966 { Fix x; Fix y; } Flat__1966; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__1966) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__1966) == 8);
FL_STATIC_ASSERT(offsetof(Flat__1966, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__1966, y) == 8);
typedef struct Mark__1965 { Fix cost; Flat__1966 at; int32_t from; int32_t by; } Mark__1965; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__1965) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__1965) == 8);
FL_STATIC_ASSERT(offsetof(Mark__1965, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__1965, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__1965, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__1965, by) == 28);
typedef struct Answer__1967 { Fix cost; int32_t rooms; int32_t visits; } Answer__1967; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__1967) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__1967) == 8);
FL_STATIC_ASSERT(offsetof(Answer__1967, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__1967, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__1967, visits) == 12);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct Stop__1968 { Float x; Float y; Float z; int32_t part; } Stop__1968; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__1968) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__1968) == 8);
FL_STATIC_ASSERT(offsetof(Stop__1968, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__1968, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__1968, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__1968, part) == 24);
typedef struct Door__1969 { Float line; Float low; Float high; Float y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__1969; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__1969) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__1969) == 8);
FL_STATIC_ASSERT(offsetof(Door__1969, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__1969, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__1969, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__1969, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__1969, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__1969, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__1969, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__1969, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__1969, push_high) == 48);
typedef struct Hop__1970 { Float x; Float y; Float z; Float to_x; Float to_y; Float to_z; Float cost; int32_t room; int32_t land; } Hop__1970; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__1970) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__1970) == 8);
FL_STATIC_ASSERT(offsetof(Hop__1970, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__1970, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__1970, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__1970, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__1970, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__1970, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__1970, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__1970, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__1970, land) == 60);
typedef struct Flat__1972 { Float x; Float y; } Flat__1972; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__1972) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__1972) == 8);
FL_STATIC_ASSERT(offsetof(Flat__1972, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__1972, y) == 8);
typedef struct Mark__1971 { Float cost; Flat__1972 at; int32_t from; int32_t by; } Mark__1971; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__1971) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__1971) == 8);
FL_STATIC_ASSERT(offsetof(Mark__1971, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__1971, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__1971, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__1971, by) == 28);
typedef struct Answer__1973 { Float cost; int32_t rooms; int32_t visits; } Answer__1973; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__1973) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__1973) == 8);
FL_STATIC_ASSERT(offsetof(Answer__1973, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__1973, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__1973, visits) == 12);
typedef struct nav_rooms_Rect { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t span; } nav_rooms_Rect; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(nav_rooms_Rect) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(nav_rooms_Rect) == 4);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, x0) == 0);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, z0) == 4);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, x1) == 8);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, z1) == 12);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, span) == 16);
typedef struct Way__1974 { Fix y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__1974; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__1974) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__1974) == 8);
FL_STATIC_ASSERT(offsetof(Way__1974, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__1974, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__1974, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__1974, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__1974, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__1974, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__1974, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__1974, push_high) == 32);
typedef struct Way__1975 { Float y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__1975; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__1975) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__1975) == 8);
FL_STATIC_ASSERT(offsetof(Way__1975, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__1975, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__1975, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__1975, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__1975, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__1975, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__1975, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__1975, push_high) == 32);
typedef struct Gate__1976 { Flat__1966 left; Flat__1966 right; } Gate__1976; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__1976) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__1976) == 8);
FL_STATIC_ASSERT(offsetof(Gate__1976, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__1976, right) == 16);
typedef struct Gate__1977 { Flat__1972 left; Flat__1972 right; } Gate__1977; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__1977) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__1977) == 8);
FL_STATIC_ASSERT(offsetof(Gate__1977, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__1977, right) == 16);
typedef struct Vertex { Vec3 at; Vec3 normal; float u; float v; } Vertex; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Vertex) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Vertex) == 4);
FL_STATIC_ASSERT(offsetof(Vertex, at) == 0);
FL_STATIC_ASSERT(offsetof(Vertex, normal) == 12);
FL_STATIC_ASSERT(offsetof(Vertex, u) == 24);
FL_STATIC_ASSERT(offsetof(Vertex, v) == 28);
typedef struct Style { float amount; float sharp; int32_t segments; int32_t convex; int32_t concave; Vec3 low; Vec3 high; } Style; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Style) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(Style) == 4);
FL_STATIC_ASSERT(offsetof(Style, amount) == 0);
FL_STATIC_ASSERT(offsetof(Style, sharp) == 4);
FL_STATIC_ASSERT(offsetof(Style, segments) == 8);
FL_STATIC_ASSERT(offsetof(Style, convex) == 12);
FL_STATIC_ASSERT(offsetof(Style, concave) == 16);
FL_STATIC_ASSERT(offsetof(Style, low) == 20);
FL_STATIC_ASSERT(offsetof(Style, high) == 32);
typedef struct Choice { Vec3 axis; float cosine; int32_t facing; int32_t inside; Vec3 low; Vec3 high; } Choice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Choice) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Choice) == 4);
FL_STATIC_ASSERT(offsetof(Choice, axis) == 0);
FL_STATIC_ASSERT(offsetof(Choice, cosine) == 12);
FL_STATIC_ASSERT(offsetof(Choice, facing) == 16);
FL_STATIC_ASSERT(offsetof(Choice, inside) == 20);
FL_STATIC_ASSERT(offsetof(Choice, low) == 24);
FL_STATIC_ASSERT(offsetof(Choice, high) == 36);
typedef struct Laid { Vec3 at; Vec3 normal; int32_t source; } Laid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Laid) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Laid) == 4);
FL_STATIC_ASSERT(offsetof(Laid, at) == 0);
FL_STATIC_ASSERT(offsetof(Laid, normal) == 12);
FL_STATIC_ASSERT(offsetof(Laid, source) == 24);
typedef struct Pull { Vec3 along; float distance; float scale; int32_t fixed; } Pull; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Pull) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Pull) == 4);
FL_STATIC_ASSERT(offsetof(Pull, along) == 0);
FL_STATIC_ASSERT(offsetof(Pull, distance) == 12);
FL_STATIC_ASSERT(offsetof(Pull, scale) == 16);
FL_STATIC_ASSERT(offsetof(Pull, fixed) == 20);
typedef struct CurveStyle { int32_t kind; int32_t closed; int32_t flat; int32_t steps; float radius; float arc; Vec3 centre; int32_t mirrored; int32_t resample; float offset; int32_t moved; } CurveStyle; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CurveStyle) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(CurveStyle) == 4);
FL_STATIC_ASSERT(offsetof(CurveStyle, kind) == 0);
FL_STATIC_ASSERT(offsetof(CurveStyle, closed) == 4);
FL_STATIC_ASSERT(offsetof(CurveStyle, flat) == 8);
FL_STATIC_ASSERT(offsetof(CurveStyle, steps) == 12);
FL_STATIC_ASSERT(offsetof(CurveStyle, radius) == 16);
FL_STATIC_ASSERT(offsetof(CurveStyle, arc) == 20);
FL_STATIC_ASSERT(offsetof(CurveStyle, centre) == 24);
FL_STATIC_ASSERT(offsetof(CurveStyle, mirrored) == 36);
FL_STATIC_ASSERT(offsetof(CurveStyle, resample) == 40);
FL_STATIC_ASSERT(offsetof(CurveStyle, offset) == 44);
FL_STATIC_ASSERT(offsetof(CurveStyle, moved) == 48);
typedef struct Flat { float x; float y; } Flat; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat) == 4);
FL_STATIC_ASSERT(offsetof(Flat, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat, y) == 4);
typedef struct Sweep { float twist; Flat first; Flat last; Vec3 up; int32_t fixed; int32_t open_outline; int32_t closed_path; int32_t smooth; int32_t caps; } Sweep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Sweep) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(Sweep) == 4);
FL_STATIC_ASSERT(offsetof(Sweep, twist) == 0);
FL_STATIC_ASSERT(offsetof(Sweep, first) == 4);
FL_STATIC_ASSERT(offsetof(Sweep, last) == 12);
FL_STATIC_ASSERT(offsetof(Sweep, up) == 20);
FL_STATIC_ASSERT(offsetof(Sweep, fixed) == 32);
FL_STATIC_ASSERT(offsetof(Sweep, open_outline) == 36);
FL_STATIC_ASSERT(offsetof(Sweep, closed_path) == 40);
FL_STATIC_ASSERT(offsetof(Sweep, smooth) == 44);
FL_STATIC_ASSERT(offsetof(Sweep, caps) == 48);
typedef struct Section { Vec3 at; float x; float y; float z; float w; Flat size; int32_t points; } Section; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Section) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Section) == 4);
FL_STATIC_ASSERT(offsetof(Section, at) == 0);
FL_STATIC_ASSERT(offsetof(Section, x) == 12);
FL_STATIC_ASSERT(offsetof(Section, y) == 16);
FL_STATIC_ASSERT(offsetof(Section, z) == 20);
FL_STATIC_ASSERT(offsetof(Section, w) == 24);
FL_STATIC_ASSERT(offsetof(Section, size) == 28);
FL_STATIC_ASSERT(offsetof(Section, points) == 36);
typedef struct Loft { int32_t samples; int32_t steps; int32_t open_outline; int32_t smooth; int32_t caps; } Loft; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Loft) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Loft) == 4);
FL_STATIC_ASSERT(offsetof(Loft, samples) == 0);
FL_STATIC_ASSERT(offsetof(Loft, steps) == 4);
FL_STATIC_ASSERT(offsetof(Loft, open_outline) == 8);
FL_STATIC_ASSERT(offsetof(Loft, smooth) == 12);
FL_STATIC_ASSERT(offsetof(Loft, caps) == 16);
typedef struct Lathe { int32_t segments; float angle; int32_t full; int32_t open_outline; int32_t smooth; int32_t caps; } Lathe; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Lathe) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Lathe) == 4);
FL_STATIC_ASSERT(offsetof(Lathe, segments) == 0);
FL_STATIC_ASSERT(offsetof(Lathe, angle) == 4);
FL_STATIC_ASSERT(offsetof(Lathe, full) == 8);
FL_STATIC_ASSERT(offsetof(Lathe, open_outline) == 12);
FL_STATIC_ASSERT(offsetof(Lathe, smooth) == 16);
FL_STATIC_ASSERT(offsetof(Lathe, caps) == 20);
typedef struct Full { Vec3 at; Vec3 normal; float u; float v; Vec3 tangent; float hand; int32_t color; int32_t joints; int32_t weights; } Full; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Full) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(Full) == 4);
FL_STATIC_ASSERT(offsetof(Full, at) == 0);
FL_STATIC_ASSERT(offsetof(Full, normal) == 12);
FL_STATIC_ASSERT(offsetof(Full, u) == 24);
FL_STATIC_ASSERT(offsetof(Full, v) == 28);
FL_STATIC_ASSERT(offsetof(Full, tangent) == 32);
FL_STATIC_ASSERT(offsetof(Full, hand) == 44);
FL_STATIC_ASSERT(offsetof(Full, color) == 48);
FL_STATIC_ASSERT(offsetof(Full, joints) == 52);
FL_STATIC_ASSERT(offsetof(Full, weights) == 56);
typedef struct Copies { Vec3 step; int32_t mirror; } Copies; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Copies) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Copies) == 4);
FL_STATIC_ASSERT(offsetof(Copies, step) == 0);
FL_STATIC_ASSERT(offsetof(Copies, mirror) == 12);
typedef struct shapes_Turn { float x; float y; float z; float w; } shapes_Turn; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(shapes_Turn) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(shapes_Turn) == 4);
FL_STATIC_ASSERT(offsetof(shapes_Turn, x) == 0);
FL_STATIC_ASSERT(offsetof(shapes_Turn, y) == 4);
FL_STATIC_ASSERT(offsetof(shapes_Turn, z) == 8);
FL_STATIC_ASSERT(offsetof(shapes_Turn, w) == 12);
typedef struct Fit { int32_t kind; Vec3 at; Vec3 size; shapes_Turn turn; float radius; float half; float volume; } Fit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fit) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Fit) == 4);
FL_STATIC_ASSERT(offsetof(Fit, kind) == 0);
FL_STATIC_ASSERT(offsetof(Fit, at) == 4);
FL_STATIC_ASSERT(offsetof(Fit, size) == 16);
FL_STATIC_ASSERT(offsetof(Fit, turn) == 28);
FL_STATIC_ASSERT(offsetof(Fit, radius) == 44);
FL_STATIC_ASSERT(offsetof(Fit, half) == 48);
FL_STATIC_ASSERT(offsetof(Fit, volume) == 52);
typedef struct Rimmed { Flat point; Flat target; Flat before; Flat after; int32_t smooth; } Rimmed; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Rimmed) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(Rimmed) == 4);
FL_STATIC_ASSERT(offsetof(Rimmed, point) == 0);
FL_STATIC_ASSERT(offsetof(Rimmed, target) == 8);
FL_STATIC_ASSERT(offsetof(Rimmed, before) == 16);
FL_STATIC_ASSERT(offsetof(Rimmed, after) == 24);
FL_STATIC_ASSERT(offsetof(Rimmed, smooth) == 32);
typedef struct Index { int32_t first; int32_t count; int32_t size; } Index; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Index) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Index) == 4);
FL_STATIC_ASSERT(offsetof(Index, first) == 0);
FL_STATIC_ASSERT(offsetof(Index, count) == 4);
FL_STATIC_ASSERT(offsetof(Index, size) == 8);
typedef struct Cff { int32_t start; Index glyphs; Index global; Index local; Index fonts; int32_t choice; } Cff; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Cff) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Cff) == 4);
FL_STATIC_ASSERT(offsetof(Cff, start) == 0);
FL_STATIC_ASSERT(offsetof(Cff, glyphs) == 4);
FL_STATIC_ASSERT(offsetof(Cff, global) == 16);
FL_STATIC_ASSERT(offsetof(Cff, local) == 28);
FL_STATIC_ASSERT(offsetof(Cff, fonts) == 40);
FL_STATIC_ASSERT(offsetof(Cff, choice) == 52);
typedef struct Tables { int32_t start; int32_t map; int32_t glyf; int32_t loca; int32_t metrics; int32_t hhea; int32_t head; int32_t kern; int32_t gpos; int32_t count; Cff cff; bool wide; } Tables; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Tables) == 100);
FL_STATIC_ASSERT(FL_ALIGNOF(Tables) == 4);
FL_STATIC_ASSERT(offsetof(Tables, start) == 0);
FL_STATIC_ASSERT(offsetof(Tables, map) == 4);
FL_STATIC_ASSERT(offsetof(Tables, glyf) == 8);
FL_STATIC_ASSERT(offsetof(Tables, loca) == 12);
FL_STATIC_ASSERT(offsetof(Tables, metrics) == 16);
FL_STATIC_ASSERT(offsetof(Tables, hhea) == 20);
FL_STATIC_ASSERT(offsetof(Tables, head) == 24);
FL_STATIC_ASSERT(offsetof(Tables, kern) == 28);
FL_STATIC_ASSERT(offsetof(Tables, gpos) == 32);
FL_STATIC_ASSERT(offsetof(Tables, count) == 36);
FL_STATIC_ASSERT(offsetof(Tables, cff) == 40);
FL_STATIC_ASSERT(offsetof(Tables, wide) == 96);
typedef struct Layout { float size; float spacing; float leading; int32_t side; float tolerance; } Layout; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Layout) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Layout) == 4);
FL_STATIC_ASSERT(offsetof(Layout, size) == 0);
FL_STATIC_ASSERT(offsetof(Layout, spacing) == 4);
FL_STATIC_ASSERT(offsetof(Layout, leading) == 8);
FL_STATIC_ASSERT(offsetof(Layout, side) == 12);
FL_STATIC_ASSERT(offsetof(Layout, tolerance) == 16);
typedef struct Bounds { int32_t left; int32_t top; int32_t right; int32_t bottom; int32_t count; } Bounds; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Bounds) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Bounds) == 4);
FL_STATIC_ASSERT(offsetof(Bounds, left) == 0);
FL_STATIC_ASSERT(offsetof(Bounds, top) == 4);
FL_STATIC_ASSERT(offsetof(Bounds, right) == 8);
FL_STATIC_ASSERT(offsetof(Bounds, bottom) == 12);
FL_STATIC_ASSERT(offsetof(Bounds, count) == 16);
typedef struct Turned { double radius; double height; } Turned; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Turned) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Turned) == 8);
FL_STATIC_ASSERT(offsetof(Turned, radius) == 0);
FL_STATIC_ASSERT(offsetof(Turned, height) == 8);
typedef struct Corners { int32_t a; int32_t b; int32_t c; } Corners; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Corners) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Corners) == 4);
FL_STATIC_ASSERT(offsetof(Corners, a) == 0);
FL_STATIC_ASSERT(offsetof(Corners, b) == 4);
FL_STATIC_ASSERT(offsetof(Corners, c) == 8);
typedef struct Dot { int32_t x; int32_t y; } Dot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Dot) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Dot) == 4);
FL_STATIC_ASSERT(offsetof(Dot, x) == 0);
FL_STATIC_ASSERT(offsetof(Dot, y) == 4);
typedef struct delaunay_Cell { int32_t a; int32_t b; int32_t c; int32_t d; int32_t na; int32_t nb; int32_t nc; int32_t nd; } delaunay_Cell; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(delaunay_Cell) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(delaunay_Cell) == 4);
FL_STATIC_ASSERT(offsetof(delaunay_Cell, a) == 0);
FL_STATIC_ASSERT(offsetof(delaunay_Cell, b) == 4);
FL_STATIC_ASSERT(offsetof(delaunay_Cell, c) == 8);
FL_STATIC_ASSERT(offsetof(delaunay_Cell, d) == 12);
FL_STATIC_ASSERT(offsetof(delaunay_Cell, na) == 16);
FL_STATIC_ASSERT(offsetof(delaunay_Cell, nb) == 20);
FL_STATIC_ASSERT(offsetof(delaunay_Cell, nc) == 24);
FL_STATIC_ASSERT(offsetof(delaunay_Cell, nd) == 28);
typedef struct Found { int32_t inside; int32_t cell; int32_t a; int32_t b; int32_t c; int32_t d; float wa; float wb; float wc; float wd; float distance; int32_t steps; } Found; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Found) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Found) == 4);
FL_STATIC_ASSERT(offsetof(Found, inside) == 0);
FL_STATIC_ASSERT(offsetof(Found, cell) == 4);
FL_STATIC_ASSERT(offsetof(Found, a) == 8);
FL_STATIC_ASSERT(offsetof(Found, b) == 12);
FL_STATIC_ASSERT(offsetof(Found, c) == 16);
FL_STATIC_ASSERT(offsetof(Found, d) == 20);
FL_STATIC_ASSERT(offsetof(Found, wa) == 24);
FL_STATIC_ASSERT(offsetof(Found, wb) == 28);
FL_STATIC_ASSERT(offsetof(Found, wc) == 32);
FL_STATIC_ASSERT(offsetof(Found, wd) == 36);
FL_STATIC_ASSERT(offsetof(Found, distance) == 40);
FL_STATIC_ASSERT(offsetof(Found, steps) == 44);
typedef struct Side { int32_t cell; int32_t slot; } Side; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Side) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Side) == 4);
FL_STATIC_ASSERT(offsetof(Side, cell) == 0);
FL_STATIC_ASSERT(offsetof(Side, slot) == 4);
typedef struct noise_Vec { int64_t x; int64_t y; int64_t z; } noise_Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(noise_Vec) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(noise_Vec) == 8);
FL_STATIC_ASSERT(offsetof(noise_Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(noise_Vec, y) == 8);
FL_STATIC_ASSERT(offsetof(noise_Vec, z) == 16);
typedef struct Huge { uint64_t digits; int64_t exponent; bool negative; } Huge; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Huge) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Huge) == 8);
FL_STATIC_ASSERT(offsetof(Huge, digits) == 0);
FL_STATIC_ASSERT(offsetof(Huge, exponent) == 8);
FL_STATIC_ASSERT(offsetof(Huge, negative) == 16);
typedef struct TextSpot { int32_t kind; int32_t from; int32_t to; int32_t count; } TextSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TextSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TextSpot) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, kind) == 0);
FL_STATIC_ASSERT(offsetof(TextSpot, from) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, to) == 8);
FL_STATIC_ASSERT(offsetof(TextSpot, count) == 12);
typedef struct ShortRow { int32_t kind; int32_t size; } ShortRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShortRow) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(ShortRow) == 4);
FL_STATIC_ASSERT(offsetof(ShortRow, kind) == 0);
FL_STATIC_ASSERT(offsetof(ShortRow, size) == 4);
typedef struct MatchRules { int64_t limit; int32_t mode; int32_t key_loses; int32_t any_key; int32_t has_territory; int32_t by_team; int32_t wave_team; } MatchRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MatchRules) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(MatchRules) == 8);
FL_STATIC_ASSERT(offsetof(MatchRules, limit) == 0);
FL_STATIC_ASSERT(offsetof(MatchRules, mode) == 8);
FL_STATIC_ASSERT(offsetof(MatchRules, key_loses) == 12);
FL_STATIC_ASSERT(offsetof(MatchRules, any_key) == 16);
FL_STATIC_ASSERT(offsetof(MatchRules, has_territory) == 20);
FL_STATIC_ASSERT(offsetof(MatchRules, by_team) == 24);
FL_STATIC_ASSERT(offsetof(MatchRules, wave_team) == 28);
typedef struct MatchSide { int64_t land; int32_t slot; int32_t team; int32_t alive; int32_t waves; int32_t has_tickets; int32_t owns; } MatchSide; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MatchSide) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(MatchSide) == 8);
FL_STATIC_ASSERT(offsetof(MatchSide, land) == 0);
FL_STATIC_ASSERT(offsetof(MatchSide, slot) == 8);
FL_STATIC_ASSERT(offsetof(MatchSide, team) == 12);
FL_STATIC_ASSERT(offsetof(MatchSide, alive) == 16);
FL_STATIC_ASSERT(offsetof(MatchSide, waves) == 20);
FL_STATIC_ASSERT(offsetof(MatchSide, has_tickets) == 24);
FL_STATIC_ASSERT(offsetof(MatchSide, owns) == 28);
typedef struct WaveStep { int64_t count; int32_t wave; int32_t kind; } WaveStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WaveStep) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(WaveStep) == 8);
FL_STATIC_ASSERT(offsetof(WaveStep, count) == 0);
FL_STATIC_ASSERT(offsetof(WaveStep, wave) == 8);
FL_STATIC_ASSERT(offsetof(WaveStep, kind) == 12);
typedef struct MatchWave { int64_t tick; int64_t every; int32_t repeats; int32_t done; int32_t first; int32_t last; } MatchWave; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MatchWave) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(MatchWave) == 8);
FL_STATIC_ASSERT(offsetof(MatchWave, tick) == 0);
FL_STATIC_ASSERT(offsetof(MatchWave, every) == 8);
FL_STATIC_ASSERT(offsetof(MatchWave, repeats) == 16);
FL_STATIC_ASSERT(offsetof(MatchWave, done) == 20);
FL_STATIC_ASSERT(offsetof(MatchWave, first) == 24);
FL_STATIC_ASSERT(offsetof(MatchWave, last) == 28);
typedef struct WaveGroup { int32_t kind; int32_t count; } WaveGroup; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WaveGroup) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(WaveGroup) == 4);
FL_STATIC_ASSERT(offsetof(WaveGroup, kind) == 0);
FL_STATIC_ASSERT(offsetof(WaveGroup, count) == 4);
#ifndef FLEDGE_vec3
#define FLEDGE_vec3
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
#endif
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
typedef struct MapBody { vec3 center; float radius; float orbit; int32_t parent; int32_t look; int32_t surface; } MapBody; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapBody) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(MapBody) == 4);
FL_STATIC_ASSERT(offsetof(MapBody, center) == 0);
FL_STATIC_ASSERT(offsetof(MapBody, radius) == 12);
FL_STATIC_ASSERT(offsetof(MapBody, orbit) == 16);
FL_STATIC_ASSERT(offsetof(MapBody, parent) == 20);
FL_STATIC_ASSERT(offsetof(MapBody, look) == 24);
FL_STATIC_ASSERT(offsetof(MapBody, surface) == 28);
typedef struct MapGlobe { vec3 d; vec3 f; } MapGlobe; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapGlobe) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(MapGlobe) == 4);
FL_STATIC_ASSERT(offsetof(MapGlobe, d) == 0);
FL_STATIC_ASSERT(offsetof(MapGlobe, f) == 12);
typedef struct MapDot { vec3 at; float radius; int32_t color; } MapDot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapDot) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(MapDot) == 4);
FL_STATIC_ASSERT(offsetof(MapDot, at) == 0);
FL_STATIC_ASSERT(offsetof(MapDot, radius) == 12);
FL_STATIC_ASSERT(offsetof(MapDot, color) == 16);
typedef struct Attitude { float x; float y; float z; float w; } Attitude; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Attitude) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Attitude) == 4);
FL_STATIC_ASSERT(offsetof(Attitude, x) == 0);
FL_STATIC_ASSERT(offsetof(Attitude, y) == 4);
FL_STATIC_ASSERT(offsetof(Attitude, z) == 8);
FL_STATIC_ASSERT(offsetof(Attitude, w) == 12);
typedef struct Stand { vec3 at; Attitude turn; } Stand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stand) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Stand) == 4);
FL_STATIC_ASSERT(offsetof(Stand, at) == 0);
FL_STATIC_ASSERT(offsetof(Stand, turn) == 12);
typedef struct Bulk { float mass; float extent; } Bulk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Bulk) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Bulk) == 4);
FL_STATIC_ASSERT(offsetof(Bulk, mass) == 0);
FL_STATIC_ASSERT(offsetof(Bulk, extent) == 4);
typedef struct Steps { float right; float ahead; int32_t run; } Steps; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Steps) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Steps) == 4);
FL_STATIC_ASSERT(offsetof(Steps, right) == 0);
FL_STATIC_ASSERT(offsetof(Steps, ahead) == 4);
FL_STATIC_ASSERT(offsetof(Steps, run) == 8);
typedef struct Slip { Stand off; int32_t wrong; } Slip; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Slip) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Slip) == 4);
FL_STATIC_ASSERT(offsetof(Slip, off) == 0);
FL_STATIC_ASSERT(offsetof(Slip, wrong) == 28);
typedef struct Sight { Stand stand; int32_t seen; } Sight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Sight) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Sight) == 4);
FL_STATIC_ASSERT(offsetof(Sight, stand) == 0);
FL_STATIC_ASSERT(offsetof(Sight, seen) == 28);
typedef struct Shove { vec3 centre; vec3 ahead; vec3 way; } Shove; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Shove) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(Shove) == 4);
FL_STATIC_ASSERT(offsetof(Shove, centre) == 0);
FL_STATIC_ASSERT(offsetof(Shove, ahead) == 12);
FL_STATIC_ASSERT(offsetof(Shove, way) == 24);
typedef struct PlaytestMover { int64_t id; double x; double z; int64_t since; bool told; } PlaytestMover; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaytestMover) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaytestMover) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestMover, id) == 0);
FL_STATIC_ASSERT(offsetof(PlaytestMover, x) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestMover, z) == 16);
FL_STATIC_ASSERT(offsetof(PlaytestMover, since) == 24);
FL_STATIC_ASSERT(offsetof(PlaytestMover, told) == 32);
typedef struct PlaytestLimits { int64_t ticks; double distance; double arrived; } PlaytestLimits; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaytestLimits) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaytestLimits) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestLimits, ticks) == 0);
FL_STATIC_ASSERT(offsetof(PlaytestLimits, distance) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestLimits, arrived) == 16);
typedef struct PlaytestStuck { int64_t cell_x; int64_t cell_z; double x; double z; int32_t first; int32_t count; } PlaytestStuck; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaytestStuck) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaytestStuck) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestStuck, cell_x) == 0);
FL_STATIC_ASSERT(offsetof(PlaytestStuck, cell_z) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestStuck, x) == 16);
FL_STATIC_ASSERT(offsetof(PlaytestStuck, z) == 24);
FL_STATIC_ASSERT(offsetof(PlaytestStuck, first) == 32);
FL_STATIC_ASSERT(offsetof(PlaytestStuck, count) == 36);
typedef struct PlaytestWatch { int64_t progress; int64_t command; int32_t objects; int32_t found; bool dead_end; bool idle; } PlaytestWatch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaytestWatch) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaytestWatch) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestWatch, progress) == 0);
FL_STATIC_ASSERT(offsetof(PlaytestWatch, command) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestWatch, objects) == 16);
FL_STATIC_ASSERT(offsetof(PlaytestWatch, found) == 20);
FL_STATIC_ASSERT(offsetof(PlaytestWatch, dead_end) == 24);
FL_STATIC_ASSERT(offsetof(PlaytestWatch, idle) == 25);
typedef struct PlaytestView { double x0; double z0; double x1; double z1; double scale; int32_t width; int32_t height; int32_t side; } PlaytestView; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaytestView) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaytestView) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestView, x0) == 0);
FL_STATIC_ASSERT(offsetof(PlaytestView, z0) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestView, x1) == 16);
FL_STATIC_ASSERT(offsetof(PlaytestView, z1) == 24);
FL_STATIC_ASSERT(offsetof(PlaytestView, scale) == 32);
FL_STATIC_ASSERT(offsetof(PlaytestView, width) == 40);
FL_STATIC_ASSERT(offsetof(PlaytestView, height) == 44);
FL_STATIC_ASSERT(offsetof(PlaytestView, side) == 48);
typedef struct PlaytestFocus { double x; double z; double goal_x; double goal_z; bool given; bool placed; bool aimed; } PlaytestFocus; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaytestFocus) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaytestFocus) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestFocus, x) == 0);
FL_STATIC_ASSERT(offsetof(PlaytestFocus, z) == 8);
FL_STATIC_ASSERT(offsetof(PlaytestFocus, goal_x) == 16);
FL_STATIC_ASSERT(offsetof(PlaytestFocus, goal_z) == 24);
FL_STATIC_ASSERT(offsetof(PlaytestFocus, given) == 32);
FL_STATIC_ASSERT(offsetof(PlaytestFocus, placed) == 33);
FL_STATIC_ASSERT(offsetof(PlaytestFocus, aimed) == 34);
typedef struct PlaceHello { int32_t name; int32_t ticket; int32_t ticket_size; bool good; } PlaceHello; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceHello) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceHello) == 4);
FL_STATIC_ASSERT(offsetof(PlaceHello, name) == 0);
FL_STATIC_ASSERT(offsetof(PlaceHello, ticket) == 4);
FL_STATIC_ASSERT(offsetof(PlaceHello, ticket_size) == 8);
FL_STATIC_ASSERT(offsetof(PlaceHello, good) == 12);
typedef struct PlaceReply { int32_t kind; int32_t reason; } PlaceReply; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceReply) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceReply) == 4);
FL_STATIC_ASSERT(offsetof(PlaceReply, kind) == 0);
FL_STATIC_ASSERT(offsetof(PlaceReply, reason) == 4);
typedef struct PlaceSource { int32_t at; int32_t size; } PlaceSource; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceSource) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceSource) == 4);
FL_STATIC_ASSERT(offsetof(PlaceSource, at) == 0);
FL_STATIC_ASSERT(offsetof(PlaceSource, size) == 4);
typedef struct PlaceBucket { double left; uint64_t at; } PlaceBucket; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceBucket) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceBucket) == 8);
FL_STATIC_ASSERT(offsetof(PlaceBucket, left) == 0);
FL_STATIC_ASSERT(offsetof(PlaceBucket, at) == 8);
typedef struct PlaceTrip { uint64_t attempt_at; uint64_t snapshot_at; uint64_t snapshots; uint64_t retry_at; uint64_t suspended_at; uint64_t ping_at; uint64_t chance; uint32_t backoff; uint32_t attempts; uint32_t reconnects; uint32_t pings; uint32_t ping0; uint32_t ping1; uint32_t ping2; uint32_t ping3; uint32_t ping4; int32_t status; bool ever; bool was; } PlaceTrip; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceTrip) == 104);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceTrip) == 8);
FL_STATIC_ASSERT(offsetof(PlaceTrip, attempt_at) == 0);
FL_STATIC_ASSERT(offsetof(PlaceTrip, snapshot_at) == 8);
FL_STATIC_ASSERT(offsetof(PlaceTrip, snapshots) == 16);
FL_STATIC_ASSERT(offsetof(PlaceTrip, retry_at) == 24);
FL_STATIC_ASSERT(offsetof(PlaceTrip, suspended_at) == 32);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping_at) == 40);
FL_STATIC_ASSERT(offsetof(PlaceTrip, chance) == 48);
FL_STATIC_ASSERT(offsetof(PlaceTrip, backoff) == 56);
FL_STATIC_ASSERT(offsetof(PlaceTrip, attempts) == 60);
FL_STATIC_ASSERT(offsetof(PlaceTrip, reconnects) == 64);
FL_STATIC_ASSERT(offsetof(PlaceTrip, pings) == 68);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping0) == 72);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping1) == 76);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping2) == 80);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping3) == 84);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping4) == 88);
FL_STATIC_ASSERT(offsetof(PlaceTrip, status) == 92);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ever) == 96);
FL_STATIC_ASSERT(offsetof(PlaceTrip, was) == 97);
typedef struct PlacePatience { uint32_t unstable; uint32_t stale; uint32_t attempt; uint32_t backoff; uint32_t backoff_most; uint32_t resume; } PlacePatience; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlacePatience) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PlacePatience) == 4);
FL_STATIC_ASSERT(offsetof(PlacePatience, unstable) == 0);
FL_STATIC_ASSERT(offsetof(PlacePatience, stale) == 4);
FL_STATIC_ASSERT(offsetof(PlacePatience, attempt) == 8);
FL_STATIC_ASSERT(offsetof(PlacePatience, backoff) == 12);
FL_STATIC_ASSERT(offsetof(PlacePatience, backoff_most) == 16);
FL_STATIC_ASSERT(offsetof(PlacePatience, resume) == 20);
typedef struct PlaceSight { uint64_t snapshots; uint32_t ping; bool ready; bool connected; bool seated; } PlaceSight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceSight) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceSight) == 8);
FL_STATIC_ASSERT(offsetof(PlaceSight, snapshots) == 0);
FL_STATIC_ASSERT(offsetof(PlaceSight, ping) == 8);
FL_STATIC_ASSERT(offsetof(PlaceSight, ready) == 12);
FL_STATIC_ASSERT(offsetof(PlaceSight, connected) == 13);
FL_STATIC_ASSERT(offsetof(PlaceSight, seated) == 14);
typedef struct PlaceBot { uint64_t state; uint64_t step; uint64_t ticks; uint64_t aim_at; uint64_t spawn_at; float yaw; float wander; bool run; } PlaceBot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceBot) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceBot) == 8);
FL_STATIC_ASSERT(offsetof(PlaceBot, state) == 0);
FL_STATIC_ASSERT(offsetof(PlaceBot, step) == 8);
FL_STATIC_ASSERT(offsetof(PlaceBot, ticks) == 16);
FL_STATIC_ASSERT(offsetof(PlaceBot, aim_at) == 24);
FL_STATIC_ASSERT(offsetof(PlaceBot, spawn_at) == 32);
FL_STATIC_ASSERT(offsetof(PlaceBot, yaw) == 40);
FL_STATIC_ASSERT(offsetof(PlaceBot, wander) == 44);
FL_STATIC_ASSERT(offsetof(PlaceBot, run) == 48);
typedef struct PlaceBotMove { float yaw; bool run; bool jump; bool push; bool spawn; bool reached; } PlaceBotMove; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceBotMove) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceBotMove) == 4);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, yaw) == 0);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, run) == 4);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, jump) == 5);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, push) == 6);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, spawn) == 7);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, reached) == 8);
typedef struct PlaceBotView { vec3 at; vec3 goal; bool has_goal; bool walks; bool push; bool jump; bool spawn; } PlaceBotView; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceBotView) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceBotView) == 4);
FL_STATIC_ASSERT(offsetof(PlaceBotView, at) == 0);
FL_STATIC_ASSERT(offsetof(PlaceBotView, goal) == 12);
FL_STATIC_ASSERT(offsetof(PlaceBotView, has_goal) == 24);
FL_STATIC_ASSERT(offsetof(PlaceBotView, walks) == 25);
FL_STATIC_ASSERT(offsetof(PlaceBotView, push) == 26);
FL_STATIC_ASSERT(offsetof(PlaceBotView, jump) == 27);
FL_STATIC_ASSERT(offsetof(PlaceBotView, spawn) == 28);
typedef struct ScreenMark { int32_t kind; int32_t text; uint32_t color; uint32_t back; int32_t a; int32_t b; int32_t c; int32_t d; float x0; float y0; float x1; float y1; float x2; float y2; float w; float z; } ScreenMark; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenMark) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenMark) == 4);
FL_STATIC_ASSERT(offsetof(ScreenMark, kind) == 0);
FL_STATIC_ASSERT(offsetof(ScreenMark, text) == 4);
FL_STATIC_ASSERT(offsetof(ScreenMark, color) == 8);
FL_STATIC_ASSERT(offsetof(ScreenMark, back) == 12);
FL_STATIC_ASSERT(offsetof(ScreenMark, a) == 16);
FL_STATIC_ASSERT(offsetof(ScreenMark, b) == 20);
FL_STATIC_ASSERT(offsetof(ScreenMark, c) == 24);
FL_STATIC_ASSERT(offsetof(ScreenMark, d) == 28);
FL_STATIC_ASSERT(offsetof(ScreenMark, x0) == 32);
FL_STATIC_ASSERT(offsetof(ScreenMark, y0) == 36);
FL_STATIC_ASSERT(offsetof(ScreenMark, x1) == 40);
FL_STATIC_ASSERT(offsetof(ScreenMark, y1) == 44);
FL_STATIC_ASSERT(offsetof(ScreenMark, x2) == 48);
FL_STATIC_ASSERT(offsetof(ScreenMark, y2) == 52);
FL_STATIC_ASSERT(offsetof(ScreenMark, w) == 56);
FL_STATIC_ASSERT(offsetof(ScreenMark, z) == 60);
typedef struct ScreenHand { double time; float flash; float barrel; float blind; bool riding; bool hit; bool aim; bool scope; bool moving; bool reloading; bool smoke; } ScreenHand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenHand) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenHand) == 8);
FL_STATIC_ASSERT(offsetof(ScreenHand, time) == 0);
FL_STATIC_ASSERT(offsetof(ScreenHand, flash) == 8);
FL_STATIC_ASSERT(offsetof(ScreenHand, barrel) == 12);
FL_STATIC_ASSERT(offsetof(ScreenHand, blind) == 16);
FL_STATIC_ASSERT(offsetof(ScreenHand, riding) == 20);
FL_STATIC_ASSERT(offsetof(ScreenHand, hit) == 21);
FL_STATIC_ASSERT(offsetof(ScreenHand, aim) == 22);
FL_STATIC_ASSERT(offsetof(ScreenHand, scope) == 23);
FL_STATIC_ASSERT(offsetof(ScreenHand, moving) == 24);
FL_STATIC_ASSERT(offsetof(ScreenHand, reloading) == 25);
FL_STATIC_ASSERT(offsetof(ScreenHand, smoke) == 26);
typedef struct ScreenCircle { double x; double z; double r; } ScreenCircle; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenCircle) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenCircle) == 8);
FL_STATIC_ASSERT(offsetof(ScreenCircle, x) == 0);
FL_STATIC_ASSERT(offsetof(ScreenCircle, z) == 8);
FL_STATIC_ASSERT(offsetof(ScreenCircle, r) == 16);
typedef struct ScreenZone { double min_x; double min_z; double max_x; double max_z; ScreenCircle circle; ScreenCircle target; ScreenCircle bombs; double carrier_x; double carrier_z; double x; double z; double yaw; int32_t health; int32_t slot; int32_t stage; int32_t phase; int32_t dive; int32_t seconds; int32_t alive; int32_t teams_in; int32_t kills; int32_t place; int32_t teams; bool enabled; bool bombing; bool door; bool outside; bool finished; } ScreenZone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenZone) == 200);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenZone) == 8);
FL_STATIC_ASSERT(offsetof(ScreenZone, min_x) == 0);
FL_STATIC_ASSERT(offsetof(ScreenZone, min_z) == 8);
FL_STATIC_ASSERT(offsetof(ScreenZone, max_x) == 16);
FL_STATIC_ASSERT(offsetof(ScreenZone, max_z) == 24);
FL_STATIC_ASSERT(offsetof(ScreenZone, circle) == 32);
FL_STATIC_ASSERT(offsetof(ScreenZone, target) == 56);
FL_STATIC_ASSERT(offsetof(ScreenZone, bombs) == 80);
FL_STATIC_ASSERT(offsetof(ScreenZone, carrier_x) == 104);
FL_STATIC_ASSERT(offsetof(ScreenZone, carrier_z) == 112);
FL_STATIC_ASSERT(offsetof(ScreenZone, x) == 120);
FL_STATIC_ASSERT(offsetof(ScreenZone, z) == 128);
FL_STATIC_ASSERT(offsetof(ScreenZone, yaw) == 136);
FL_STATIC_ASSERT(offsetof(ScreenZone, health) == 144);
FL_STATIC_ASSERT(offsetof(ScreenZone, slot) == 148);
FL_STATIC_ASSERT(offsetof(ScreenZone, stage) == 152);
FL_STATIC_ASSERT(offsetof(ScreenZone, phase) == 156);
FL_STATIC_ASSERT(offsetof(ScreenZone, dive) == 160);
FL_STATIC_ASSERT(offsetof(ScreenZone, seconds) == 164);
FL_STATIC_ASSERT(offsetof(ScreenZone, alive) == 168);
FL_STATIC_ASSERT(offsetof(ScreenZone, teams_in) == 172);
FL_STATIC_ASSERT(offsetof(ScreenZone, kills) == 176);
FL_STATIC_ASSERT(offsetof(ScreenZone, place) == 180);
FL_STATIC_ASSERT(offsetof(ScreenZone, teams) == 184);
FL_STATIC_ASSERT(offsetof(ScreenZone, enabled) == 188);
FL_STATIC_ASSERT(offsetof(ScreenZone, bombing) == 189);
FL_STATIC_ASSERT(offsetof(ScreenZone, door) == 190);
FL_STATIC_ASSERT(offsetof(ScreenZone, outside) == 191);
FL_STATIC_ASSERT(offsetof(ScreenZone, finished) == 192);
typedef struct ScreenEvent { int32_t kind; int32_t subject; int32_t actor; int32_t value; } ScreenEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenEvent) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenEvent) == 4);
FL_STATIC_ASSERT(offsetof(ScreenEvent, kind) == 0);
FL_STATIC_ASSERT(offsetof(ScreenEvent, subject) == 4);
FL_STATIC_ASSERT(offsetof(ScreenEvent, actor) == 8);
FL_STATIC_ASSERT(offsetof(ScreenEvent, value) == 12);
typedef struct ScreenPanel { int32_t health; int32_t ammo; int32_t reserve; int32_t tick; int32_t weapon; int32_t weapons; int32_t armor; int32_t money; int32_t action; int32_t round; int32_t score_a; int32_t score_b; int32_t bomb; bool race; bool touch; bool ready; bool connected; bool won; bool loading; bool reloading; bool systems; bool downed; bool bag; bool bombs; } ScreenPanel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenPanel) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenPanel) == 4);
FL_STATIC_ASSERT(offsetof(ScreenPanel, health) == 0);
FL_STATIC_ASSERT(offsetof(ScreenPanel, ammo) == 4);
FL_STATIC_ASSERT(offsetof(ScreenPanel, reserve) == 8);
FL_STATIC_ASSERT(offsetof(ScreenPanel, tick) == 12);
FL_STATIC_ASSERT(offsetof(ScreenPanel, weapon) == 16);
FL_STATIC_ASSERT(offsetof(ScreenPanel, weapons) == 20);
FL_STATIC_ASSERT(offsetof(ScreenPanel, armor) == 24);
FL_STATIC_ASSERT(offsetof(ScreenPanel, money) == 28);
FL_STATIC_ASSERT(offsetof(ScreenPanel, action) == 32);
FL_STATIC_ASSERT(offsetof(ScreenPanel, round) == 36);
FL_STATIC_ASSERT(offsetof(ScreenPanel, score_a) == 40);
FL_STATIC_ASSERT(offsetof(ScreenPanel, score_b) == 44);
FL_STATIC_ASSERT(offsetof(ScreenPanel, bomb) == 48);
FL_STATIC_ASSERT(offsetof(ScreenPanel, race) == 52);
FL_STATIC_ASSERT(offsetof(ScreenPanel, touch) == 53);
FL_STATIC_ASSERT(offsetof(ScreenPanel, ready) == 54);
FL_STATIC_ASSERT(offsetof(ScreenPanel, connected) == 55);
FL_STATIC_ASSERT(offsetof(ScreenPanel, won) == 56);
FL_STATIC_ASSERT(offsetof(ScreenPanel, loading) == 57);
FL_STATIC_ASSERT(offsetof(ScreenPanel, reloading) == 58);
FL_STATIC_ASSERT(offsetof(ScreenPanel, systems) == 59);
FL_STATIC_ASSERT(offsetof(ScreenPanel, downed) == 60);
FL_STATIC_ASSERT(offsetof(ScreenPanel, bag) == 61);
FL_STATIC_ASSERT(offsetof(ScreenPanel, bombs) == 62);
typedef struct ScreenWall { double x; double z; float turn; float length; } ScreenWall; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenWall) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenWall) == 8);
FL_STATIC_ASSERT(offsetof(ScreenWall, x) == 0);
FL_STATIC_ASSERT(offsetof(ScreenWall, z) == 8);
FL_STATIC_ASSERT(offsetof(ScreenWall, turn) == 16);
FL_STATIC_ASSERT(offsetof(ScreenWall, length) == 20);
typedef struct ScreenFeel { double flash; double hit; double step; uint32_t shots; uint32_t hits; uint32_t life; uint32_t reload; } ScreenFeel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenFeel) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenFeel) == 8);
FL_STATIC_ASSERT(offsetof(ScreenFeel, flash) == 0);
FL_STATIC_ASSERT(offsetof(ScreenFeel, hit) == 8);
FL_STATIC_ASSERT(offsetof(ScreenFeel, step) == 16);
FL_STATIC_ASSERT(offsetof(ScreenFeel, shots) == 24);
FL_STATIC_ASSERT(offsetof(ScreenFeel, hits) == 28);
FL_STATIC_ASSERT(offsetof(ScreenFeel, life) == 32);
FL_STATIC_ASSERT(offsetof(ScreenFeel, reload) == 36);
typedef struct TouchSpot { int32_t name; float anchor_x; float anchor_y; float x; float y; float radius; float throttle; bool toggle; bool look; } TouchSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchSpot) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchSpot) == 4);
FL_STATIC_ASSERT(offsetof(TouchSpot, name) == 0);
FL_STATIC_ASSERT(offsetof(TouchSpot, anchor_x) == 4);
FL_STATIC_ASSERT(offsetof(TouchSpot, anchor_y) == 8);
FL_STATIC_ASSERT(offsetof(TouchSpot, x) == 12);
FL_STATIC_ASSERT(offsetof(TouchSpot, y) == 16);
FL_STATIC_ASSERT(offsetof(TouchSpot, radius) == 20);
FL_STATIC_ASSERT(offsetof(TouchSpot, throttle) == 24);
FL_STATIC_ASSERT(offsetof(TouchSpot, toggle) == 28);
FL_STATIC_ASSERT(offsetof(TouchSpot, look) == 29);
typedef struct TouchPlayer { int32_t weapons; float minimap; bool drives; bool race; bool systems; bool bombs; bool melee; bool moves; } TouchPlayer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchPlayer) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchPlayer) == 4);
FL_STATIC_ASSERT(offsetof(TouchPlayer, weapons) == 0);
FL_STATIC_ASSERT(offsetof(TouchPlayer, minimap) == 4);
FL_STATIC_ASSERT(offsetof(TouchPlayer, drives) == 8);
FL_STATIC_ASSERT(offsetof(TouchPlayer, race) == 9);
FL_STATIC_ASSERT(offsetof(TouchPlayer, systems) == 10);
FL_STATIC_ASSERT(offsetof(TouchPlayer, bombs) == 11);
FL_STATIC_ASSERT(offsetof(TouchPlayer, melee) == 12);
FL_STATIC_ASSERT(offsetof(TouchPlayer, moves) == 13);
typedef struct spatial_Point { int64_t x; int64_t y; int64_t z; } spatial_Point; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(spatial_Point) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(spatial_Point) == 8);
FL_STATIC_ASSERT(offsetof(spatial_Point, x) == 0);
FL_STATIC_ASSERT(offsetof(spatial_Point, y) == 8);
FL_STATIC_ASSERT(offsetof(spatial_Point, z) == 16);
typedef struct spatial_Box { spatial_Point low; spatial_Point high; } spatial_Box; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(spatial_Box) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(spatial_Box) == 8);
FL_STATIC_ASSERT(offsetof(spatial_Box, low) == 0);
FL_STATIC_ASSERT(offsetof(spatial_Box, high) == 24);
typedef struct spatial_Item { int64_t id; spatial_Box box; } spatial_Item; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(spatial_Item) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(spatial_Item) == 8);
FL_STATIC_ASSERT(offsetof(spatial_Item, id) == 0);
FL_STATIC_ASSERT(offsetof(spatial_Item, box) == 8);
typedef struct kd_Vec { double x; double y; double z; } kd_Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(kd_Vec) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(kd_Vec) == 8);
FL_STATIC_ASSERT(offsetof(kd_Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(kd_Vec, y) == 8);
FL_STATIC_ASSERT(offsetof(kd_Vec, z) == 16);
typedef struct Neighbor { double square; int32_t id; } Neighbor; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Neighbor) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Neighbor) == 8);
FL_STATIC_ASSERT(offsetof(Neighbor, square) == 0);
FL_STATIC_ASSERT(offsetof(Neighbor, id) == 8);
typedef struct Time { uint64_t above; uint64_t below; bool negative; } Time; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Time) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Time) == 8);
FL_STATIC_ASSERT(offsetof(Time, above) == 0);
FL_STATIC_ASSERT(offsetof(Time, below) == 8);
FL_STATIC_ASSERT(offsetof(Time, negative) == 16);
typedef struct Contact { int64_t a; int64_t b; Time time; bool still; } Contact; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Contact) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Contact) == 8);
FL_STATIC_ASSERT(offsetof(Contact, a) == 0);
FL_STATIC_ASSERT(offsetof(Contact, b) == 8);
FL_STATIC_ASSERT(offsetof(Contact, time) == 16);
FL_STATIC_ASSERT(offsetof(Contact, still) == 40);
typedef struct Mover { int64_t id; spatial_Box box; spatial_Point by; } Mover; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mover) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(Mover) == 8);
FL_STATIC_ASSERT(offsetof(Mover, id) == 0);
FL_STATIC_ASSERT(offsetof(Mover, box) == 8);
FL_STATIC_ASSERT(offsetof(Mover, by) == 56);
typedef struct PackHead { int64_t toc_at; int64_t toc_stored; int64_t toc_raw; int64_t toc_hash; int64_t content; int64_t chunk_table; int64_t version; int64_t flags; int64_t count; } PackHead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PackHead) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(PackHead) == 8);
FL_STATIC_ASSERT(offsetof(PackHead, toc_at) == 0);
FL_STATIC_ASSERT(offsetof(PackHead, toc_stored) == 8);
FL_STATIC_ASSERT(offsetof(PackHead, toc_raw) == 16);
FL_STATIC_ASSERT(offsetof(PackHead, toc_hash) == 24);
FL_STATIC_ASSERT(offsetof(PackHead, content) == 32);
FL_STATIC_ASSERT(offsetof(PackHead, chunk_table) == 40);
FL_STATIC_ASSERT(offsetof(PackHead, version) == 48);
FL_STATIC_ASSERT(offsetof(PackHead, flags) == 56);
FL_STATIC_ASSERT(offsetof(PackHead, count) == 64);
typedef struct PackEntry { int64_t offset; int64_t stored; int64_t size; int64_t content; int32_t path_at; int32_t path_size; int32_t codec; int32_t chunk; } PackEntry; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PackEntry) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(PackEntry) == 8);
FL_STATIC_ASSERT(offsetof(PackEntry, offset) == 0);
FL_STATIC_ASSERT(offsetof(PackEntry, stored) == 8);
FL_STATIC_ASSERT(offsetof(PackEntry, size) == 16);
FL_STATIC_ASSERT(offsetof(PackEntry, content) == 24);
FL_STATIC_ASSERT(offsetof(PackEntry, path_at) == 32);
FL_STATIC_ASSERT(offsetof(PackEntry, path_size) == 36);
FL_STATIC_ASSERT(offsetof(PackEntry, codec) == 40);
FL_STATIC_ASSERT(offsetof(PackEntry, chunk) == 44);
typedef struct PackChunk { int64_t size; int32_t name_at; int32_t name_size; int32_t digest_at; } PackChunk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PackChunk) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PackChunk) == 8);
FL_STATIC_ASSERT(offsetof(PackChunk, size) == 0);
FL_STATIC_ASSERT(offsetof(PackChunk, name_at) == 8);
FL_STATIC_ASSERT(offsetof(PackChunk, name_size) == 12);
FL_STATIC_ASSERT(offsetof(PackChunk, digest_at) == 16);
typedef struct PackBlob { int64_t stored; int32_t same; int32_t chunk; } PackBlob; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PackBlob) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PackBlob) == 8);
FL_STATIC_ASSERT(offsetof(PackBlob, stored) == 0);
FL_STATIC_ASSERT(offsetof(PackBlob, same) == 8);
FL_STATIC_ASSERT(offsetof(PackBlob, chunk) == 12);
typedef struct vectors_Vec { float x; float y; float z; } vectors_Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vectors_Vec) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vectors_Vec) == 4);
FL_STATIC_ASSERT(offsetof(vectors_Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(vectors_Vec, y) == 4);
FL_STATIC_ASSERT(offsetof(vectors_Vec, z) == 8);
typedef struct RayNode { vectors_Vec low; vectors_Vec high; int32_t first; int32_t count; } RayNode; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RayNode) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(RayNode) == 4);
FL_STATIC_ASSERT(offsetof(RayNode, low) == 0);
FL_STATIC_ASSERT(offsetof(RayNode, high) == 12);
FL_STATIC_ASSERT(offsetof(RayNode, first) == 24);
FL_STATIC_ASSERT(offsetof(RayNode, count) == 28);
typedef struct RayTri { vectors_Vec v0; vectors_Vec e1; vectors_Vec e2; int32_t id; } RayTri; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RayTri) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(RayTri) == 4);
FL_STATIC_ASSERT(offsetof(RayTri, v0) == 0);
FL_STATIC_ASSERT(offsetof(RayTri, e1) == 12);
FL_STATIC_ASSERT(offsetof(RayTri, e2) == 24);
FL_STATIC_ASSERT(offsetof(RayTri, id) == 36);
typedef struct RayHit { float t; float u; float v; int32_t id; bool back; } RayHit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RayHit) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(RayHit) == 4);
FL_STATIC_ASSERT(offsetof(RayHit, t) == 0);
FL_STATIC_ASSERT(offsetof(RayHit, u) == 4);
FL_STATIC_ASSERT(offsetof(RayHit, v) == 8);
FL_STATIC_ASSERT(offsetof(RayHit, id) == 12);
FL_STATIC_ASSERT(offsetof(RayHit, back) == 16);
typedef struct Uv { float u; float v; } Uv; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Uv) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Uv) == 4);
FL_STATIC_ASSERT(offsetof(Uv, u) == 0);
FL_STATIC_ASSERT(offsetof(Uv, v) == 4);
typedef struct BakeTri { vectors_Vec v0; vectors_Vec e1; vectors_Vec e2; vectors_Vec n0; vectors_Vec n1; vectors_Vec n2; vectors_Vec face; Uv t0; Uv t1; Uv t2; uint32_t c0; uint32_t c1; uint32_t c2; int32_t matter; int32_t instance; } BakeTri; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BakeTri) == 128);
FL_STATIC_ASSERT(FL_ALIGNOF(BakeTri) == 4);
FL_STATIC_ASSERT(offsetof(BakeTri, v0) == 0);
FL_STATIC_ASSERT(offsetof(BakeTri, e1) == 12);
FL_STATIC_ASSERT(offsetof(BakeTri, e2) == 24);
FL_STATIC_ASSERT(offsetof(BakeTri, n0) == 36);
FL_STATIC_ASSERT(offsetof(BakeTri, n1) == 48);
FL_STATIC_ASSERT(offsetof(BakeTri, n2) == 60);
FL_STATIC_ASSERT(offsetof(BakeTri, face) == 72);
FL_STATIC_ASSERT(offsetof(BakeTri, t0) == 84);
FL_STATIC_ASSERT(offsetof(BakeTri, t1) == 92);
FL_STATIC_ASSERT(offsetof(BakeTri, t2) == 100);
FL_STATIC_ASSERT(offsetof(BakeTri, c0) == 108);
FL_STATIC_ASSERT(offsetof(BakeTri, c1) == 112);
FL_STATIC_ASSERT(offsetof(BakeTri, c2) == 116);
FL_STATIC_ASSERT(offsetof(BakeTri, matter) == 120);
FL_STATIC_ASSERT(offsetof(BakeTri, instance) == 124);
typedef struct BakeRegion { int32_t item; int32_t w; int32_t h; int32_t page; int32_t x; int32_t y; } BakeRegion; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BakeRegion) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BakeRegion) == 4);
FL_STATIC_ASSERT(offsetof(BakeRegion, item) == 0);
FL_STATIC_ASSERT(offsetof(BakeRegion, w) == 4);
FL_STATIC_ASSERT(offsetof(BakeRegion, h) == 8);
FL_STATIC_ASSERT(offsetof(BakeRegion, page) == 12);
FL_STATIC_ASSERT(offsetof(BakeRegion, x) == 16);
FL_STATIC_ASSERT(offsetof(BakeRegion, y) == 20);
typedef struct BakeTexel { vectors_Vec pos; vectors_Vec normal; vectors_Vec face; int32_t region; } BakeTexel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BakeTexel) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BakeTexel) == 4);
FL_STATIC_ASSERT(offsetof(BakeTexel, pos) == 0);
FL_STATIC_ASSERT(offsetof(BakeTexel, normal) == 12);
FL_STATIC_ASSERT(offsetof(BakeTexel, face) == 24);
FL_STATIC_ASSERT(offsetof(BakeTexel, region) == 36);
typedef struct BakeWork { vectors_Vec sun; vectors_Vec sun_color; vectors_Vec sky; vectors_Vec ground; float sun_cos; float sky_strength; float small; float texel; float strength; float ao_distance; float ao_strength; int32_t samples; int32_t bounces; int32_t sun_rays; int32_t flags; uint32_t seed; } BakeWork; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BakeWork) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(BakeWork) == 4);
FL_STATIC_ASSERT(offsetof(BakeWork, sun) == 0);
FL_STATIC_ASSERT(offsetof(BakeWork, sun_color) == 12);
FL_STATIC_ASSERT(offsetof(BakeWork, sky) == 24);
FL_STATIC_ASSERT(offsetof(BakeWork, ground) == 36);
FL_STATIC_ASSERT(offsetof(BakeWork, sun_cos) == 48);
FL_STATIC_ASSERT(offsetof(BakeWork, sky_strength) == 52);
FL_STATIC_ASSERT(offsetof(BakeWork, small) == 56);
FL_STATIC_ASSERT(offsetof(BakeWork, texel) == 60);
FL_STATIC_ASSERT(offsetof(BakeWork, strength) == 64);
FL_STATIC_ASSERT(offsetof(BakeWork, ao_distance) == 68);
FL_STATIC_ASSERT(offsetof(BakeWork, ao_strength) == 72);
FL_STATIC_ASSERT(offsetof(BakeWork, samples) == 76);
FL_STATIC_ASSERT(offsetof(BakeWork, bounces) == 80);
FL_STATIC_ASSERT(offsetof(BakeWork, sun_rays) == 84);
FL_STATIC_ASSERT(offsetof(BakeWork, flags) == 88);
FL_STATIC_ASSERT(offsetof(BakeWork, seed) == 92);
typedef struct BakeMatter { vectors_Vec albedo; vectors_Vec emissive; float cutoff; int32_t texels; int32_t width; int32_t height; int32_t flags; } BakeMatter; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BakeMatter) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(BakeMatter) == 4);
FL_STATIC_ASSERT(offsetof(BakeMatter, albedo) == 0);
FL_STATIC_ASSERT(offsetof(BakeMatter, emissive) == 12);
FL_STATIC_ASSERT(offsetof(BakeMatter, cutoff) == 24);
FL_STATIC_ASSERT(offsetof(BakeMatter, texels) == 28);
FL_STATIC_ASSERT(offsetof(BakeMatter, width) == 32);
FL_STATIC_ASSERT(offsetof(BakeMatter, height) == 36);
FL_STATIC_ASSERT(offsetof(BakeMatter, flags) == 40);
typedef struct BakeLamp { vectors_Vec pos; vectors_Vec color; vectors_Vec dir; float radius; float outer; float inner; int32_t baked_only; } BakeLamp; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BakeLamp) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(BakeLamp) == 4);
FL_STATIC_ASSERT(offsetof(BakeLamp, pos) == 0);
FL_STATIC_ASSERT(offsetof(BakeLamp, color) == 12);
FL_STATIC_ASSERT(offsetof(BakeLamp, dir) == 24);
FL_STATIC_ASSERT(offsetof(BakeLamp, radius) == 36);
FL_STATIC_ASSERT(offsetof(BakeLamp, outer) == 40);
FL_STATIC_ASSERT(offsetof(BakeLamp, inner) == 44);
FL_STATIC_ASSERT(offsetof(BakeLamp, baked_only) == 48);
typedef struct BakeLit { vectors_Vec indirect; vectors_Vec direct; vectors_Vec way; float sun; int32_t valid; } BakeLit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BakeLit) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(BakeLit) == 4);
FL_STATIC_ASSERT(offsetof(BakeLit, indirect) == 0);
FL_STATIC_ASSERT(offsetof(BakeLit, direct) == 12);
FL_STATIC_ASSERT(offsetof(BakeLit, way) == 24);
FL_STATIC_ASSERT(offsetof(BakeLit, sun) == 36);
FL_STATIC_ASSERT(offsetof(BakeLit, valid) == 40);
typedef struct BakeGrid { vectors_Vec origin; vectors_Vec cell; int32_t nx; int32_t ny; int32_t nz; } BakeGrid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BakeGrid) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(BakeGrid) == 4);
FL_STATIC_ASSERT(offsetof(BakeGrid, origin) == 0);
FL_STATIC_ASSERT(offsetof(BakeGrid, cell) == 12);
FL_STATIC_ASSERT(offsetof(BakeGrid, nx) == 24);
FL_STATIC_ASSERT(offsetof(BakeGrid, ny) == 28);
FL_STATIC_ASSERT(offsetof(BakeGrid, nz) == 32);
typedef struct msgpack_Item { int64_t bits; int64_t size; int32_t kind; int32_t extra; } msgpack_Item; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(msgpack_Item) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(msgpack_Item) == 8);
FL_STATIC_ASSERT(offsetof(msgpack_Item, bits) == 0);
FL_STATIC_ASSERT(offsetof(msgpack_Item, size) == 8);
FL_STATIC_ASSERT(offsetof(msgpack_Item, kind) == 16);
FL_STATIC_ASSERT(offsetof(msgpack_Item, extra) == 20);
typedef struct GroundFloor { double height; int32_t area; int32_t east; int32_t north; } GroundFloor; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundFloor) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundFloor) == 8);
FL_STATIC_ASSERT(offsetof(GroundFloor, height) == 0);
FL_STATIC_ASSERT(offsetof(GroundFloor, area) == 8);
FL_STATIC_ASSERT(offsetof(GroundFloor, east) == 12);
FL_STATIC_ASSERT(offsetof(GroundFloor, north) == 16);
typedef struct mesh_Vec { double x; double y; double z; } mesh_Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(mesh_Vec) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(mesh_Vec) == 8);
FL_STATIC_ASSERT(offsetof(mesh_Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(mesh_Vec, y) == 8);
FL_STATIC_ASSERT(offsetof(mesh_Vec, z) == 16);
typedef struct Triangle { mesh_Vec a; mesh_Vec b; mesh_Vec c; int32_t area; } Triangle; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Triangle) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(Triangle) == 8);
FL_STATIC_ASSERT(offsetof(Triangle, a) == 0);
FL_STATIC_ASSERT(offsetof(Triangle, b) == 24);
FL_STATIC_ASSERT(offsetof(Triangle, c) == 48);
FL_STATIC_ASSERT(offsetof(Triangle, area) == 72);
typedef struct ground_Box { mesh_Vec low; mesh_Vec high; int32_t area; } ground_Box; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ground_Box) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(ground_Box) == 8);
FL_STATIC_ASSERT(offsetof(ground_Box, low) == 0);
FL_STATIC_ASSERT(offsetof(ground_Box, high) == 24);
FL_STATIC_ASSERT(offsetof(ground_Box, area) == 48);
typedef struct BreakCorner { float x; float y; float z; float nx; float ny; float nz; float u; float v; float tx; float ty; float tz; float side; int32_t color; int32_t seam; int32_t joints; int32_t weights; } BreakCorner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BreakCorner) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BreakCorner) == 4);
FL_STATIC_ASSERT(offsetof(BreakCorner, x) == 0);
FL_STATIC_ASSERT(offsetof(BreakCorner, y) == 4);
FL_STATIC_ASSERT(offsetof(BreakCorner, z) == 8);
FL_STATIC_ASSERT(offsetof(BreakCorner, nx) == 12);
FL_STATIC_ASSERT(offsetof(BreakCorner, ny) == 16);
FL_STATIC_ASSERT(offsetof(BreakCorner, nz) == 20);
FL_STATIC_ASSERT(offsetof(BreakCorner, u) == 24);
FL_STATIC_ASSERT(offsetof(BreakCorner, v) == 28);
FL_STATIC_ASSERT(offsetof(BreakCorner, tx) == 32);
FL_STATIC_ASSERT(offsetof(BreakCorner, ty) == 36);
FL_STATIC_ASSERT(offsetof(BreakCorner, tz) == 40);
FL_STATIC_ASSERT(offsetof(BreakCorner, side) == 44);
FL_STATIC_ASSERT(offsetof(BreakCorner, color) == 48);
FL_STATIC_ASSERT(offsetof(BreakCorner, seam) == 52);
FL_STATIC_ASSERT(offsetof(BreakCorner, joints) == 56);
FL_STATIC_ASSERT(offsetof(BreakCorner, weights) == 60);
typedef struct Blow { uint64_t seed; float x; float y; float z; float share; float reach; float jitter; float rim; float uv; int32_t count; int32_t rings; int32_t spokes; } Blow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Blow) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Blow) == 8);
FL_STATIC_ASSERT(offsetof(Blow, seed) == 0);
FL_STATIC_ASSERT(offsetof(Blow, x) == 8);
FL_STATIC_ASSERT(offsetof(Blow, y) == 12);
FL_STATIC_ASSERT(offsetof(Blow, z) == 16);
FL_STATIC_ASSERT(offsetof(Blow, share) == 20);
FL_STATIC_ASSERT(offsetof(Blow, reach) == 24);
FL_STATIC_ASSERT(offsetof(Blow, jitter) == 28);
FL_STATIC_ASSERT(offsetof(Blow, rim) == 32);
FL_STATIC_ASSERT(offsetof(Blow, uv) == 36);
FL_STATIC_ASSERT(offsetof(Blow, count) == 40);
FL_STATIC_ASSERT(offsetof(Blow, rings) == 44);
FL_STATIC_ASSERT(offsetof(Blow, spokes) == 48);
typedef struct BreakPiece { double volume; double area; float xx; float yy; float zz; float xy; float xz; float yz; float x; float y; float z; float low_x; float low_y; float low_z; float high_x; float high_y; float high_z; int32_t corners; int32_t triangles; int32_t site; int32_t border; } BreakPiece; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BreakPiece) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(BreakPiece) == 8);
FL_STATIC_ASSERT(offsetof(BreakPiece, volume) == 0);
FL_STATIC_ASSERT(offsetof(BreakPiece, area) == 8);
FL_STATIC_ASSERT(offsetof(BreakPiece, xx) == 16);
FL_STATIC_ASSERT(offsetof(BreakPiece, yy) == 20);
FL_STATIC_ASSERT(offsetof(BreakPiece, zz) == 24);
FL_STATIC_ASSERT(offsetof(BreakPiece, xy) == 28);
FL_STATIC_ASSERT(offsetof(BreakPiece, xz) == 32);
FL_STATIC_ASSERT(offsetof(BreakPiece, yz) == 36);
FL_STATIC_ASSERT(offsetof(BreakPiece, x) == 40);
FL_STATIC_ASSERT(offsetof(BreakPiece, y) == 44);
FL_STATIC_ASSERT(offsetof(BreakPiece, z) == 48);
FL_STATIC_ASSERT(offsetof(BreakPiece, low_x) == 52);
FL_STATIC_ASSERT(offsetof(BreakPiece, low_y) == 56);
FL_STATIC_ASSERT(offsetof(BreakPiece, low_z) == 60);
FL_STATIC_ASSERT(offsetof(BreakPiece, high_x) == 64);
FL_STATIC_ASSERT(offsetof(BreakPiece, high_y) == 68);
FL_STATIC_ASSERT(offsetof(BreakPiece, high_z) == 72);
FL_STATIC_ASSERT(offsetof(BreakPiece, corners) == 76);
FL_STATIC_ASSERT(offsetof(BreakPiece, triangles) == 80);
FL_STATIC_ASSERT(offsetof(BreakPiece, site) == 84);
FL_STATIC_ASSERT(offsetof(BreakPiece, border) == 88);
typedef struct PageSlot { int64_t key; int64_t generation; int64_t used; bool ready; bool pinned; } PageSlot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PageSlot) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(PageSlot) == 8);
FL_STATIC_ASSERT(offsetof(PageSlot, key) == 0);
FL_STATIC_ASSERT(offsetof(PageSlot, generation) == 8);
FL_STATIC_ASSERT(offsetof(PageSlot, used) == 16);
FL_STATIC_ASSERT(offsetof(PageSlot, ready) == 24);
FL_STATIC_ASSERT(offsetof(PageSlot, pinned) == 25);
typedef struct Allocation { int64_t generation; int32_t slot; bool ready; bool upload; } Allocation; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Allocation) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Allocation) == 8);
FL_STATIC_ASSERT(offsetof(Allocation, generation) == 0);
FL_STATIC_ASSERT(offsetof(Allocation, slot) == 8);
FL_STATIC_ASSERT(offsetof(Allocation, ready) == 12);
FL_STATIC_ASSERT(offsetof(Allocation, upload) == 13);
typedef struct Request { int32_t level; int32_t x; int32_t y; int32_t layer; int32_t priority; bool pin; } Request; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Request) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Request) == 4);
FL_STATIC_ASSERT(offsetof(Request, level) == 0);
FL_STATIC_ASSERT(offsetof(Request, x) == 4);
FL_STATIC_ASSERT(offsetof(Request, y) == 8);
FL_STATIC_ASSERT(offsetof(Request, layer) == 12);
FL_STATIC_ASSERT(offsetof(Request, priority) == 16);
FL_STATIC_ASSERT(offsetof(Request, pin) == 20);
typedef struct Region { double u0; double v0; double u1; double v1; int32_t layer; int32_t level; int32_t priority; } Region; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Region) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Region) == 8);
FL_STATIC_ASSERT(offsetof(Region, u0) == 0);
FL_STATIC_ASSERT(offsetof(Region, v0) == 8);
FL_STATIC_ASSERT(offsetof(Region, u1) == 16);
FL_STATIC_ASSERT(offsetof(Region, v1) == 24);
FL_STATIC_ASSERT(offsetof(Region, layer) == 32);
FL_STATIC_ASSERT(offsetof(Region, level) == 36);
FL_STATIC_ASSERT(offsetof(Region, priority) == 40);
typedef struct Layer { float from; float to; float duration; float attack; float release; float volume; float duty; float shake_rate; float shake_depth; float lowpass; int32_t crush; float delay; Wave wave; } Layer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Layer) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(Layer) == 4);
FL_STATIC_ASSERT(offsetof(Layer, from) == 0);
FL_STATIC_ASSERT(offsetof(Layer, to) == 4);
FL_STATIC_ASSERT(offsetof(Layer, duration) == 8);
FL_STATIC_ASSERT(offsetof(Layer, attack) == 12);
FL_STATIC_ASSERT(offsetof(Layer, release) == 16);
FL_STATIC_ASSERT(offsetof(Layer, volume) == 20);
FL_STATIC_ASSERT(offsetof(Layer, duty) == 24);
FL_STATIC_ASSERT(offsetof(Layer, shake_rate) == 28);
FL_STATIC_ASSERT(offsetof(Layer, shake_depth) == 32);
FL_STATIC_ASSERT(offsetof(Layer, lowpass) == 36);
FL_STATIC_ASSERT(offsetof(Layer, crush) == 40);
FL_STATIC_ASSERT(offsetof(Layer, delay) == 44);
FL_STATIC_ASSERT(offsetof(Layer, wave) == 48);
typedef struct Instrument { uint32_t parts; uint32_t odd_only; float rolloff; float noise; float attack; float decay; float sustain; float release; float drop; float drop_time; float shake_rate; float shake_depth; float volume; } Instrument; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Instrument) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(Instrument) == 4);
FL_STATIC_ASSERT(offsetof(Instrument, parts) == 0);
FL_STATIC_ASSERT(offsetof(Instrument, odd_only) == 4);
FL_STATIC_ASSERT(offsetof(Instrument, rolloff) == 8);
FL_STATIC_ASSERT(offsetof(Instrument, noise) == 12);
FL_STATIC_ASSERT(offsetof(Instrument, attack) == 16);
FL_STATIC_ASSERT(offsetof(Instrument, decay) == 20);
FL_STATIC_ASSERT(offsetof(Instrument, sustain) == 24);
FL_STATIC_ASSERT(offsetof(Instrument, release) == 28);
FL_STATIC_ASSERT(offsetof(Instrument, drop) == 32);
FL_STATIC_ASSERT(offsetof(Instrument, drop_time) == 36);
FL_STATIC_ASSERT(offsetof(Instrument, shake_rate) == 40);
FL_STATIC_ASSERT(offsetof(Instrument, shake_depth) == 44);
FL_STATIC_ASSERT(offsetof(Instrument, volume) == 48);
typedef struct Note { uint32_t start; uint32_t gate; uint32_t instrument; uint32_t seed; float freq; float velocity; float pan; } Note; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Note) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Note) == 4);
FL_STATIC_ASSERT(offsetof(Note, start) == 0);
FL_STATIC_ASSERT(offsetof(Note, gate) == 4);
FL_STATIC_ASSERT(offsetof(Note, instrument) == 8);
FL_STATIC_ASSERT(offsetof(Note, seed) == 12);
FL_STATIC_ASSERT(offsetof(Note, freq) == 16);
FL_STATIC_ASSERT(offsetof(Note, velocity) == 20);
FL_STATIC_ASSERT(offsetof(Note, pan) == 24);
typedef struct Numbers { float pace; int32_t beats; int32_t bars; int32_t root; float swing; int32_t known; bool drums; } Numbers; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Numbers) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Numbers) == 4);
FL_STATIC_ASSERT(offsetof(Numbers, pace) == 0);
FL_STATIC_ASSERT(offsetof(Numbers, beats) == 4);
FL_STATIC_ASSERT(offsetof(Numbers, bars) == 8);
FL_STATIC_ASSERT(offsetof(Numbers, root) == 12);
FL_STATIC_ASSERT(offsetof(Numbers, swing) == 16);
FL_STATIC_ASSERT(offsetof(Numbers, known) == 20);
FL_STATIC_ASSERT(offsetof(Numbers, drums) == 24);
typedef struct StemSize { float intensity; int32_t tools; int32_t notes; } StemSize; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StemSize) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(StemSize) == 4);
FL_STATIC_ASSERT(offsetof(StemSize, intensity) == 0);
FL_STATIC_ASSERT(offsetof(StemSize, tools) == 4);
FL_STATIC_ASSERT(offsetof(StemSize, notes) == 8);
typedef struct Bin { float noise; float smooth; float gain; float ratio; } Bin; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Bin) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Bin) == 4);
FL_STATIC_ASSERT(offsetof(Bin, noise) == 0);
FL_STATIC_ASSERT(offsetof(Bin, smooth) == 4);
FL_STATIC_ASSERT(offsetof(Bin, gain) == 8);
FL_STATIC_ASSERT(offsetof(Bin, ratio) == 12);
typedef struct Quiet { float strength; float keep; float smooth; float rise; float bias; float floor; int32_t fill; } Quiet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Quiet) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Quiet) == 4);
FL_STATIC_ASSERT(offsetof(Quiet, strength) == 0);
FL_STATIC_ASSERT(offsetof(Quiet, keep) == 4);
FL_STATIC_ASSERT(offsetof(Quiet, smooth) == 8);
FL_STATIC_ASSERT(offsetof(Quiet, rise) == 12);
FL_STATIC_ASSERT(offsetof(Quiet, bias) == 16);
FL_STATIC_ASSERT(offsetof(Quiet, floor) == 20);
FL_STATIC_ASSERT(offsetof(Quiet, fill) == 24);
typedef struct Chain { float rumble_x; float rumble_y; float threshold; int32_t attack; int32_t hangover; float background; float level; int32_t run; int32_t hang; float target; float most; float least; float slew; float limit; float gain; bool open; bool known; bool cut_rumble; bool cut_noise; bool even; } Chain; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Chain) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(Chain) == 4);
FL_STATIC_ASSERT(offsetof(Chain, rumble_x) == 0);
FL_STATIC_ASSERT(offsetof(Chain, rumble_y) == 4);
FL_STATIC_ASSERT(offsetof(Chain, threshold) == 8);
FL_STATIC_ASSERT(offsetof(Chain, attack) == 12);
FL_STATIC_ASSERT(offsetof(Chain, hangover) == 16);
FL_STATIC_ASSERT(offsetof(Chain, background) == 20);
FL_STATIC_ASSERT(offsetof(Chain, level) == 24);
FL_STATIC_ASSERT(offsetof(Chain, run) == 28);
FL_STATIC_ASSERT(offsetof(Chain, hang) == 32);
FL_STATIC_ASSERT(offsetof(Chain, target) == 36);
FL_STATIC_ASSERT(offsetof(Chain, most) == 40);
FL_STATIC_ASSERT(offsetof(Chain, least) == 44);
FL_STATIC_ASSERT(offsetof(Chain, slew) == 48);
FL_STATIC_ASSERT(offsetof(Chain, limit) == 52);
FL_STATIC_ASSERT(offsetof(Chain, gain) == 56);
FL_STATIC_ASSERT(offsetof(Chain, open) == 60);
FL_STATIC_ASSERT(offsetof(Chain, known) == 61);
FL_STATIC_ASSERT(offsetof(Chain, cut_rumble) == 62);
FL_STATIC_ASSERT(offsetof(Chain, cut_noise) == 63);
FL_STATIC_ASSERT(offsetof(Chain, even) == 64);
typedef struct PacketHead { uint32_t speaker; uint16_t seq; uint16_t size; uint8_t channel; uint8_t flags; } PacketHead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PacketHead) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(PacketHead) == 4);
FL_STATIC_ASSERT(offsetof(PacketHead, speaker) == 0);
FL_STATIC_ASSERT(offsetof(PacketHead, seq) == 4);
FL_STATIC_ASSERT(offsetof(PacketHead, size) == 6);
FL_STATIC_ASSERT(offsetof(PacketHead, channel) == 8);
FL_STATIC_ASSERT(offsetof(PacketHead, flags) == 9);
typedef struct JitterBuffer { int64_t last_ms; float jitter; int32_t least; int32_t most; int32_t missing; int32_t boost; int32_t calm; int32_t next; int32_t first; int32_t last; bool playing; bool has_first; bool has_last; } JitterBuffer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(JitterBuffer) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(JitterBuffer) == 8);
FL_STATIC_ASSERT(offsetof(JitterBuffer, last_ms) == 0);
FL_STATIC_ASSERT(offsetof(JitterBuffer, jitter) == 8);
FL_STATIC_ASSERT(offsetof(JitterBuffer, least) == 12);
FL_STATIC_ASSERT(offsetof(JitterBuffer, most) == 16);
FL_STATIC_ASSERT(offsetof(JitterBuffer, missing) == 20);
FL_STATIC_ASSERT(offsetof(JitterBuffer, boost) == 24);
FL_STATIC_ASSERT(offsetof(JitterBuffer, calm) == 28);
FL_STATIC_ASSERT(offsetof(JitterBuffer, next) == 32);
FL_STATIC_ASSERT(offsetof(JitterBuffer, first) == 36);
FL_STATIC_ASSERT(offsetof(JitterBuffer, last) == 40);
FL_STATIC_ASSERT(offsetof(JitterBuffer, playing) == 44);
FL_STATIC_ASSERT(offsetof(JitterBuffer, has_first) == 45);
FL_STATIC_ASSERT(offsetof(JitterBuffer, has_last) == 46);
typedef struct JitterSlot { uint16_t seq; uint16_t size; uint8_t flags; bool full; } JitterSlot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(JitterSlot) == 6);
FL_STATIC_ASSERT(FL_ALIGNOF(JitterSlot) == 2);
FL_STATIC_ASSERT(offsetof(JitterSlot, seq) == 0);
FL_STATIC_ASSERT(offsetof(JitterSlot, size) == 2);
FL_STATIC_ASSERT(offsetof(JitterSlot, flags) == 4);
FL_STATIC_ASSERT(offsetof(JitterSlot, full) == 5);
typedef struct JitterCounts { uint32_t received; uint32_t decoded; uint32_t fec; uint32_t concealed; uint32_t late; uint32_t twice; uint32_t dropped; uint32_t spurts; uint32_t held; float jitter; int32_t target; int32_t queued; } JitterCounts; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(JitterCounts) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(JitterCounts) == 4);
FL_STATIC_ASSERT(offsetof(JitterCounts, received) == 0);
FL_STATIC_ASSERT(offsetof(JitterCounts, decoded) == 4);
FL_STATIC_ASSERT(offsetof(JitterCounts, fec) == 8);
FL_STATIC_ASSERT(offsetof(JitterCounts, concealed) == 12);
FL_STATIC_ASSERT(offsetof(JitterCounts, late) == 16);
FL_STATIC_ASSERT(offsetof(JitterCounts, twice) == 20);
FL_STATIC_ASSERT(offsetof(JitterCounts, dropped) == 24);
FL_STATIC_ASSERT(offsetof(JitterCounts, spurts) == 28);
FL_STATIC_ASSERT(offsetof(JitterCounts, held) == 32);
FL_STATIC_ASSERT(offsetof(JitterCounts, jitter) == 36);
FL_STATIC_ASSERT(offsetof(JitterCounts, target) == 40);
FL_STATIC_ASSERT(offsetof(JitterCounts, queued) == 44);
typedef struct JitterStep { int32_t slot; FrameKind kind; } JitterStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(JitterStep) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(JitterStep) == 4);
FL_STATIC_ASSERT(offsetof(JitterStep, slot) == 0);
FL_STATIC_ASSERT(offsetof(JitterStep, kind) == 4);
typedef struct RelayRules { float radius; uint32_t rate; uint32_t burst; bool watchers_talk; bool watchers_hear; } RelayRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RelayRules) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(RelayRules) == 4);
FL_STATIC_ASSERT(offsetof(RelayRules, radius) == 0);
FL_STATIC_ASSERT(offsetof(RelayRules, rate) == 4);
FL_STATIC_ASSERT(offsetof(RelayRules, burst) == 8);
FL_STATIC_ASSERT(offsetof(RelayRules, watchers_talk) == 12);
FL_STATIC_ASSERT(offsetof(RelayRules, watchers_hear) == 13);
typedef struct RelayMember { double tokens; int64_t refilled; uint32_t id; uint32_t group; uint32_t whisper; float x; float y; float z; uint8_t team; bool watches; bool silenced; bool placed; bool primed; } RelayMember; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RelayMember) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(RelayMember) == 8);
FL_STATIC_ASSERT(offsetof(RelayMember, tokens) == 0);
FL_STATIC_ASSERT(offsetof(RelayMember, refilled) == 8);
FL_STATIC_ASSERT(offsetof(RelayMember, id) == 16);
FL_STATIC_ASSERT(offsetof(RelayMember, group) == 20);
FL_STATIC_ASSERT(offsetof(RelayMember, whisper) == 24);
FL_STATIC_ASSERT(offsetof(RelayMember, x) == 28);
FL_STATIC_ASSERT(offsetof(RelayMember, y) == 32);
FL_STATIC_ASSERT(offsetof(RelayMember, z) == 36);
FL_STATIC_ASSERT(offsetof(RelayMember, team) == 40);
FL_STATIC_ASSERT(offsetof(RelayMember, watches) == 41);
FL_STATIC_ASSERT(offsetof(RelayMember, silenced) == 42);
FL_STATIC_ASSERT(offsetof(RelayMember, placed) == 43);
FL_STATIC_ASSERT(offsetof(RelayMember, primed) == 44);
typedef struct RelayTraffic { int64_t received; int64_t forwarded; int64_t malformed; int64_t limited; int64_t refused; int64_t unknown; } RelayTraffic; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RelayTraffic) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(RelayTraffic) == 8);
FL_STATIC_ASSERT(offsetof(RelayTraffic, received) == 0);
FL_STATIC_ASSERT(offsetof(RelayTraffic, forwarded) == 8);
FL_STATIC_ASSERT(offsetof(RelayTraffic, malformed) == 16);
FL_STATIC_ASSERT(offsetof(RelayTraffic, limited) == 24);
FL_STATIC_ASSERT(offsetof(RelayTraffic, refused) == 32);
FL_STATIC_ASSERT(offsetof(RelayTraffic, unknown) == 40);
typedef struct CodedPicture { int32_t width; int32_t height; int32_t coded_width; int32_t coded_height; int32_t profile; int32_t level; int32_t chroma; int32_t depth; int32_t primaries; int32_t transfer; int32_t matrix; bool coloured; bool full; } CodedPicture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CodedPicture) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CodedPicture) == 4);
FL_STATIC_ASSERT(offsetof(CodedPicture, width) == 0);
FL_STATIC_ASSERT(offsetof(CodedPicture, height) == 4);
FL_STATIC_ASSERT(offsetof(CodedPicture, coded_width) == 8);
FL_STATIC_ASSERT(offsetof(CodedPicture, coded_height) == 12);
FL_STATIC_ASSERT(offsetof(CodedPicture, profile) == 16);
FL_STATIC_ASSERT(offsetof(CodedPicture, level) == 20);
FL_STATIC_ASSERT(offsetof(CodedPicture, chroma) == 24);
FL_STATIC_ASSERT(offsetof(CodedPicture, depth) == 28);
FL_STATIC_ASSERT(offsetof(CodedPicture, primaries) == 32);
FL_STATIC_ASSERT(offsetof(CodedPicture, transfer) == 36);
FL_STATIC_ASSERT(offsetof(CodedPicture, matrix) == 40);
FL_STATIC_ASSERT(offsetof(CodedPicture, coloured) == 44);
FL_STATIC_ASSERT(offsetof(CodedPicture, full) == 45);
typedef struct AacSound { int32_t kind; int32_t rate; int32_t channels; } AacSound; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AacSound) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(AacSound) == 4);
FL_STATIC_ASSERT(offsetof(AacSound, kind) == 0);
FL_STATIC_ASSERT(offsetof(AacSound, rate) == 4);
FL_STATIC_ASSERT(offsetof(AacSound, channels) == 8);
typedef struct MovieHead { int64_t duration; uint32_t timescale; int32_t tracks; bool good; } MovieHead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MovieHead) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(MovieHead) == 8);
FL_STATIC_ASSERT(offsetof(MovieHead, duration) == 0);
FL_STATIC_ASSERT(offsetof(MovieHead, timescale) == 8);
FL_STATIC_ASSERT(offsetof(MovieHead, tracks) == 12);
FL_STATIC_ASSERT(offsetof(MovieHead, good) == 16);
typedef struct MovieTrack { int64_t duration; int64_t shift; uint32_t id; uint32_t four; uint32_t timescale; uint32_t rate; int32_t turned; int32_t config; int32_t config_size; int32_t samples; uint16_t width; uint16_t height; uint16_t channels; uint16_t bits; MovieKind kind; MovieCodec codec; } MovieTrack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MovieTrack) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(MovieTrack) == 8);
FL_STATIC_ASSERT(offsetof(MovieTrack, duration) == 0);
FL_STATIC_ASSERT(offsetof(MovieTrack, shift) == 8);
FL_STATIC_ASSERT(offsetof(MovieTrack, id) == 16);
FL_STATIC_ASSERT(offsetof(MovieTrack, four) == 20);
FL_STATIC_ASSERT(offsetof(MovieTrack, timescale) == 24);
FL_STATIC_ASSERT(offsetof(MovieTrack, rate) == 28);
FL_STATIC_ASSERT(offsetof(MovieTrack, turned) == 32);
FL_STATIC_ASSERT(offsetof(MovieTrack, config) == 36);
FL_STATIC_ASSERT(offsetof(MovieTrack, config_size) == 40);
FL_STATIC_ASSERT(offsetof(MovieTrack, samples) == 44);
FL_STATIC_ASSERT(offsetof(MovieTrack, width) == 48);
FL_STATIC_ASSERT(offsetof(MovieTrack, height) == 50);
FL_STATIC_ASSERT(offsetof(MovieTrack, channels) == 52);
FL_STATIC_ASSERT(offsetof(MovieTrack, bits) == 54);
FL_STATIC_ASSERT(offsetof(MovieTrack, kind) == 56);
FL_STATIC_ASSERT(offsetof(MovieTrack, codec) == 57);
typedef struct MovieSample { int64_t offset; int64_t dts; int64_t pts; uint32_t size; uint32_t duration; bool sync; } MovieSample; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MovieSample) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(MovieSample) == 8);
FL_STATIC_ASSERT(offsetof(MovieSample, offset) == 0);
FL_STATIC_ASSERT(offsetof(MovieSample, dts) == 8);
FL_STATIC_ASSERT(offsetof(MovieSample, pts) == 16);
FL_STATIC_ASSERT(offsetof(MovieSample, size) == 24);
FL_STATIC_ASSERT(offsetof(MovieSample, duration) == 28);
FL_STATIC_ASSERT(offsetof(MovieSample, sync) == 32);
typedef struct MovieOut { int64_t next; uint32_t start; uint32_t timescale; uint32_t rate; int32_t turned; uint16_t width; uint16_t height; uint16_t channels; MovieKind kind; MovieCodec codec; bool shifted; bool all_keys; } MovieOut; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MovieOut) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(MovieOut) == 8);
FL_STATIC_ASSERT(offsetof(MovieOut, next) == 0);
FL_STATIC_ASSERT(offsetof(MovieOut, start) == 8);
FL_STATIC_ASSERT(offsetof(MovieOut, timescale) == 12);
FL_STATIC_ASSERT(offsetof(MovieOut, rate) == 16);
FL_STATIC_ASSERT(offsetof(MovieOut, turned) == 20);
FL_STATIC_ASSERT(offsetof(MovieOut, width) == 24);
FL_STATIC_ASSERT(offsetof(MovieOut, height) == 26);
FL_STATIC_ASSERT(offsetof(MovieOut, channels) == 28);
FL_STATIC_ASSERT(offsetof(MovieOut, kind) == 30);
FL_STATIC_ASSERT(offsetof(MovieOut, codec) == 31);
FL_STATIC_ASSERT(offsetof(MovieOut, shifted) == 32);
FL_STATIC_ASSERT(offsetof(MovieOut, all_keys) == 33);
typedef struct MovieWritten { int64_t place; uint32_t size; uint32_t duration; int32_t shift; bool key; } MovieWritten; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MovieWritten) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(MovieWritten) == 8);
FL_STATIC_ASSERT(offsetof(MovieWritten, place) == 0);
FL_STATIC_ASSERT(offsetof(MovieWritten, size) == 8);
FL_STATIC_ASSERT(offsetof(MovieWritten, duration) == 12);
FL_STATIC_ASSERT(offsetof(MovieWritten, shift) == 16);
FL_STATIC_ASSERT(offsetof(MovieWritten, key) == 20);
typedef struct NetLink { int64_t last_sent; int64_t base; uint32_t next; uint32_t expect; uint32_t round; uint32_t uneven; uint32_t repeat_ms; int32_t partial; int32_t waiting; int32_t held; bool owes; bool failed; bool damaged; } NetLink; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(NetLink) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(NetLink) == 8);
FL_STATIC_ASSERT(offsetof(NetLink, last_sent) == 0);
FL_STATIC_ASSERT(offsetof(NetLink, base) == 8);
FL_STATIC_ASSERT(offsetof(NetLink, next) == 16);
FL_STATIC_ASSERT(offsetof(NetLink, expect) == 20);
FL_STATIC_ASSERT(offsetof(NetLink, round) == 24);
FL_STATIC_ASSERT(offsetof(NetLink, uneven) == 28);
FL_STATIC_ASSERT(offsetof(NetLink, repeat_ms) == 32);
FL_STATIC_ASSERT(offsetof(NetLink, partial) == 36);
FL_STATIC_ASSERT(offsetof(NetLink, waiting) == 40);
FL_STATIC_ASSERT(offsetof(NetLink, held) == 44);
FL_STATIC_ASSERT(offsetof(NetLink, owes) == 48);
FL_STATIC_ASSERT(offsetof(NetLink, failed) == 49);
FL_STATIC_ASSERT(offsetof(NetLink, damaged) == 50);
typedef struct NetPiece { int64_t start; int64_t first_sent; int64_t last_sent; uint32_t number; uint32_t sends; uint16_t size; bool more; } NetPiece; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(NetPiece) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(NetPiece) == 8);
FL_STATIC_ASSERT(offsetof(NetPiece, start) == 0);
FL_STATIC_ASSERT(offsetof(NetPiece, first_sent) == 8);
FL_STATIC_ASSERT(offsetof(NetPiece, last_sent) == 16);
FL_STATIC_ASSERT(offsetof(NetPiece, number) == 24);
FL_STATIC_ASSERT(offsetof(NetPiece, sends) == 28);
FL_STATIC_ASSERT(offsetof(NetPiece, size) == 32);
FL_STATIC_ASSERT(offsetof(NetPiece, more) == 34);
typedef struct NetPart { uint32_t number; int32_t start; uint16_t size; bool more; } NetPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(NetPart) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(NetPart) == 4);
FL_STATIC_ASSERT(offsetof(NetPart, number) == 0);
FL_STATIC_ASSERT(offsetof(NetPart, start) == 4);
FL_STATIC_ASSERT(offsetof(NetPart, size) == 8);
FL_STATIC_ASSERT(offsetof(NetPart, more) == 10);
typedef struct NetRound { int32_t at; int32_t packets; bool done; } NetRound; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(NetRound) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(NetRound) == 4);
FL_STATIC_ASSERT(offsetof(NetRound, at) == 0);
FL_STATIC_ASSERT(offsetof(NetRound, packets) == 4);
FL_STATIC_ASSERT(offsetof(NetRound, done) == 8);
typedef struct NetLatest { uint32_t sent; uint32_t coming; uint32_t delivered; int32_t slices; int32_t missing; int32_t last; int32_t wanted; } NetLatest; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(NetLatest) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(NetLatest) == 4);
FL_STATIC_ASSERT(offsetof(NetLatest, sent) == 0);
FL_STATIC_ASSERT(offsetof(NetLatest, coming) == 4);
FL_STATIC_ASSERT(offsetof(NetLatest, delivered) == 8);
FL_STATIC_ASSERT(offsetof(NetLatest, slices) == 12);
FL_STATIC_ASSERT(offsetof(NetLatest, missing) == 16);
FL_STATIC_ASSERT(offsetof(NetLatest, last) == 20);
FL_STATIC_ASSERT(offsetof(NetLatest, wanted) == 24);
typedef struct WebFrame { int32_t start; int32_t size; WebFrameKind kind; bool last; } WebFrame; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WebFrame) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(WebFrame) == 4);
FL_STATIC_ASSERT(offsetof(WebFrame, start) == 0);
FL_STATIC_ASSERT(offsetof(WebFrame, size) == 4);
FL_STATIC_ASSERT(offsetof(WebFrame, kind) == 8);
FL_STATIC_ASSERT(offsetof(WebFrame, last) == 9);
typedef struct WebReading { int32_t used; int32_t partial; bool damaged; } WebReading; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WebReading) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(WebReading) == 4);
FL_STATIC_ASSERT(offsetof(WebReading, used) == 0);
FL_STATIC_ASSERT(offsetof(WebReading, partial) == 4);
FL_STATIC_ASSERT(offsetof(WebReading, damaged) == 8);
typedef struct ContactShape { float x; float y; float z; float radius; float height; float wall; ContactKind kind; } ContactShape; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ContactShape) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ContactShape) == 4);
FL_STATIC_ASSERT(offsetof(ContactShape, x) == 0);
FL_STATIC_ASSERT(offsetof(ContactShape, y) == 4);
FL_STATIC_ASSERT(offsetof(ContactShape, z) == 8);
FL_STATIC_ASSERT(offsetof(ContactShape, radius) == 12);
FL_STATIC_ASSERT(offsetof(ContactShape, height) == 16);
FL_STATIC_ASSERT(offsetof(ContactShape, wall) == 20);
FL_STATIC_ASSERT(offsetof(ContactShape, kind) == 24);
typedef struct ContactModel { int32_t nx; int32_t ny; int32_t nz; float hx; float hy; float hz; int32_t modes; ContactProblem problem; } ContactModel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ContactModel) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ContactModel) == 4);
FL_STATIC_ASSERT(offsetof(ContactModel, nx) == 0);
FL_STATIC_ASSERT(offsetof(ContactModel, ny) == 4);
FL_STATIC_ASSERT(offsetof(ContactModel, nz) == 8);
FL_STATIC_ASSERT(offsetof(ContactModel, hx) == 12);
FL_STATIC_ASSERT(offsetof(ContactModel, hy) == 16);
FL_STATIC_ASSERT(offsetof(ContactModel, hz) == 20);
FL_STATIC_ASSERT(offsetof(ContactModel, modes) == 24);
FL_STATIC_ASSERT(offsetof(ContactModel, problem) == 28);
typedef struct ContactStuff { float density; float young; float poisson; float loss; float grain; float rough; float friction; } ContactStuff; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ContactStuff) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ContactStuff) == 4);
FL_STATIC_ASSERT(offsetof(ContactStuff, density) == 0);
FL_STATIC_ASSERT(offsetof(ContactStuff, young) == 4);
FL_STATIC_ASSERT(offsetof(ContactStuff, poisson) == 8);
FL_STATIC_ASSERT(offsetof(ContactStuff, loss) == 12);
FL_STATIC_ASSERT(offsetof(ContactStuff, grain) == 16);
FL_STATIC_ASSERT(offsetof(ContactStuff, rough) == 20);
FL_STATIC_ASSERT(offsetof(ContactStuff, friction) == 24);
typedef struct ContactBody { float mass; float extent; float scale; float diffuse; float outer; int32_t modes; bool endless; } ContactBody; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ContactBody) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ContactBody) == 4);
FL_STATIC_ASSERT(offsetof(ContactBody, mass) == 0);
FL_STATIC_ASSERT(offsetof(ContactBody, extent) == 4);
FL_STATIC_ASSERT(offsetof(ContactBody, scale) == 8);
FL_STATIC_ASSERT(offsetof(ContactBody, diffuse) == 12);
FL_STATIC_ASSERT(offsetof(ContactBody, outer) == 16);
FL_STATIC_ASSERT(offsetof(ContactBody, modes) == 20);
FL_STATIC_ASSERT(offsetof(ContactBody, endless) == 24);
typedef struct ContactPulse { float seconds; float impulse; } ContactPulse; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ContactPulse) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(ContactPulse) == 4);
FL_STATIC_ASSERT(offsetof(ContactPulse, seconds) == 0);
FL_STATIC_ASSERT(offsetof(ContactPulse, impulse) == 4);
typedef struct ContactRub { double travel; float grain; float rough; float click; float rate; float speed; float force; float next_speed; float next_force; float level; float last; float smooth; uint32_t seed; int32_t modes_a; int32_t modes_b; bool rolling; } ContactRub; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ContactRub) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(ContactRub) == 8);
FL_STATIC_ASSERT(offsetof(ContactRub, travel) == 0);
FL_STATIC_ASSERT(offsetof(ContactRub, grain) == 8);
FL_STATIC_ASSERT(offsetof(ContactRub, rough) == 12);
FL_STATIC_ASSERT(offsetof(ContactRub, click) == 16);
FL_STATIC_ASSERT(offsetof(ContactRub, rate) == 20);
FL_STATIC_ASSERT(offsetof(ContactRub, speed) == 24);
FL_STATIC_ASSERT(offsetof(ContactRub, force) == 28);
FL_STATIC_ASSERT(offsetof(ContactRub, next_speed) == 32);
FL_STATIC_ASSERT(offsetof(ContactRub, next_force) == 36);
FL_STATIC_ASSERT(offsetof(ContactRub, level) == 40);
FL_STATIC_ASSERT(offsetof(ContactRub, last) == 44);
FL_STATIC_ASSERT(offsetof(ContactRub, smooth) == 48);
FL_STATIC_ASSERT(offsetof(ContactRub, seed) == 52);
FL_STATIC_ASSERT(offsetof(ContactRub, modes_a) == 56);
FL_STATIC_ASSERT(offsetof(ContactRub, modes_b) == 60);
FL_STATIC_ASSERT(offsetof(ContactRub, rolling) == 64);
typedef struct SpeechPhone { float start; float seconds; float pitch; float amp; int32_t word; uint8_t sound; bool stressed; bool soft; } SpeechPhone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpeechPhone) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SpeechPhone) == 4);
FL_STATIC_ASSERT(offsetof(SpeechPhone, start) == 0);
FL_STATIC_ASSERT(offsetof(SpeechPhone, seconds) == 4);
FL_STATIC_ASSERT(offsetof(SpeechPhone, pitch) == 8);
FL_STATIC_ASSERT(offsetof(SpeechPhone, amp) == 12);
FL_STATIC_ASSERT(offsetof(SpeechPhone, word) == 16);
FL_STATIC_ASSERT(offsetof(SpeechPhone, sound) == 20);
FL_STATIC_ASSERT(offsetof(SpeechPhone, stressed) == 21);
FL_STATIC_ASSERT(offsetof(SpeechPhone, soft) == 22);
typedef struct SpeechWord { float start; float end; int32_t from; int32_t to; int32_t letters; bool russian; } SpeechWord; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpeechWord) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SpeechWord) == 4);
FL_STATIC_ASSERT(offsetof(SpeechWord, start) == 0);
FL_STATIC_ASSERT(offsetof(SpeechWord, end) == 4);
FL_STATIC_ASSERT(offsetof(SpeechWord, from) == 8);
FL_STATIC_ASSERT(offsetof(SpeechWord, to) == 12);
FL_STATIC_ASSERT(offsetof(SpeechWord, letters) == 16);
FL_STATIC_ASSERT(offsetof(SpeechWord, russian) == 20);
typedef struct SpeechMade { float seconds; int32_t words; } SpeechMade; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpeechMade) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(SpeechMade) == 4);
FL_STATIC_ASSERT(offsetof(SpeechMade, seconds) == 0);
FL_STATIC_ASSERT(offsetof(SpeechMade, words) == 4);
typedef struct SpeechMouth { float time; float weight; uint8_t shape; } SpeechMouth; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpeechMouth) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SpeechMouth) == 4);
FL_STATIC_ASSERT(offsetof(SpeechMouth, time) == 0);
FL_STATIC_ASSERT(offsetof(SpeechMouth, weight) == 4);
FL_STATIC_ASSERT(offsetof(SpeechMouth, shape) == 8);
typedef struct SpeechVoice { float pitch; float range; float formant; float rate; float breath; float rough; float tilt; float volume; uint32_t seed; bool whisper; bool robot; } SpeechVoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpeechVoice) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(SpeechVoice) == 4);
FL_STATIC_ASSERT(offsetof(SpeechVoice, pitch) == 0);
FL_STATIC_ASSERT(offsetof(SpeechVoice, range) == 4);
FL_STATIC_ASSERT(offsetof(SpeechVoice, formant) == 8);
FL_STATIC_ASSERT(offsetof(SpeechVoice, rate) == 12);
FL_STATIC_ASSERT(offsetof(SpeechVoice, breath) == 16);
FL_STATIC_ASSERT(offsetof(SpeechVoice, rough) == 20);
FL_STATIC_ASSERT(offsetof(SpeechVoice, tilt) == 24);
FL_STATIC_ASSERT(offsetof(SpeechVoice, volume) == 28);
FL_STATIC_ASSERT(offsetof(SpeechVoice, seed) == 32);
FL_STATIC_ASSERT(offsetof(SpeechVoice, whisper) == 36);
FL_STATIC_ASSERT(offsetof(SpeechVoice, robot) == 37);
typedef struct SpeechTable { int64_t samples; int32_t frames; int32_t rate; int32_t frame; int32_t harmonics; int32_t taps; uint32_t seed; } SpeechTable; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpeechTable) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(SpeechTable) == 8);
FL_STATIC_ASSERT(offsetof(SpeechTable, samples) == 0);
FL_STATIC_ASSERT(offsetof(SpeechTable, frames) == 8);
FL_STATIC_ASSERT(offsetof(SpeechTable, rate) == 12);
FL_STATIC_ASSERT(offsetof(SpeechTable, frame) == 16);
FL_STATIC_ASSERT(offsetof(SpeechTable, harmonics) == 20);
FL_STATIC_ASSERT(offsetof(SpeechTable, taps) == 24);
FL_STATIC_ASSERT(offsetof(SpeechTable, seed) == 28);
typedef struct SecureWindow { uint64_t highest; uint64_t last0; uint64_t last1; uint64_t last2; uint64_t last3; bool any; } SecureWindow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SecureWindow) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(SecureWindow) == 8);
FL_STATIC_ASSERT(offsetof(SecureWindow, highest) == 0);
FL_STATIC_ASSERT(offsetof(SecureWindow, last0) == 8);
FL_STATIC_ASSERT(offsetof(SecureWindow, last1) == 16);
FL_STATIC_ASSERT(offsetof(SecureWindow, last2) == 24);
FL_STATIC_ASSERT(offsetof(SecureWindow, last3) == 32);
FL_STATIC_ASSERT(offsetof(SecureWindow, any) == 40);
typedef struct SecureTicket { uint64_t game; uint64_t until; uint64_t build; int32_t server; int32_t server_size; int32_t player; int32_t player_size; int32_t keys; int32_t sealed; int32_t sealed_size; int32_t slot; bool good; } SecureTicket; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SecureTicket) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(SecureTicket) == 8);
FL_STATIC_ASSERT(offsetof(SecureTicket, game) == 0);
FL_STATIC_ASSERT(offsetof(SecureTicket, until) == 8);
FL_STATIC_ASSERT(offsetof(SecureTicket, build) == 16);
FL_STATIC_ASSERT(offsetof(SecureTicket, server) == 24);
FL_STATIC_ASSERT(offsetof(SecureTicket, server_size) == 28);
FL_STATIC_ASSERT(offsetof(SecureTicket, player) == 32);
FL_STATIC_ASSERT(offsetof(SecureTicket, player_size) == 36);
FL_STATIC_ASSERT(offsetof(SecureTicket, keys) == 40);
FL_STATIC_ASSERT(offsetof(SecureTicket, sealed) == 44);
FL_STATIC_ASSERT(offsetof(SecureTicket, sealed_size) == 48);
FL_STATIC_ASSERT(offsetof(SecureTicket, slot) == 52);
FL_STATIC_ASSERT(offsetof(SecureTicket, good) == 56);
typedef struct AirLink { uint32_t loss; uint32_t burst; uint32_t burst_length; uint32_t delay; uint32_t uneven; uint32_t twice; } AirLink; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AirLink) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(AirLink) == 4);
FL_STATIC_ASSERT(offsetof(AirLink, loss) == 0);
FL_STATIC_ASSERT(offsetof(AirLink, burst) == 4);
FL_STATIC_ASSERT(offsetof(AirLink, burst_length) == 8);
FL_STATIC_ASSERT(offsetof(AirLink, delay) == 12);
FL_STATIC_ASSERT(offsetof(AirLink, uneven) == 16);
FL_STATIC_ASSERT(offsetof(AirLink, twice) == 20);
typedef struct AirFate { int64_t delay; int32_t again; bool lost; } AirFate; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AirFate) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(AirFate) == 8);
FL_STATIC_ASSERT(offsetof(AirFate, delay) == 0);
FL_STATIC_ASSERT(offsetof(AirFate, again) == 8);
FL_STATIC_ASSERT(offsetof(AirFate, lost) == 12);
typedef struct AirChance { uint64_t state; uint64_t step; } AirChance; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AirChance) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(AirChance) == 8);
FL_STATIC_ASSERT(offsetof(AirChance, state) == 0);
FL_STATIC_ASSERT(offsetof(AirChance, step) == 8);
typedef struct LanWord { uint64_t call; int32_t kind; int32_t port; int32_t label_size; } LanWord; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LanWord) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(LanWord) == 8);
FL_STATIC_ASSERT(offsetof(LanWord, call) == 0);
FL_STATIC_ASSERT(offsetof(LanWord, kind) == 8);
FL_STATIC_ASSERT(offsetof(LanWord, port) == 12);
FL_STATIC_ASSERT(offsetof(LanWord, label_size) == 16);
typedef struct ReplicaDef { double low; double high; double precision; int32_t kind; int32_t bits; bool reliable; bool smooth; bool patched; } ReplicaDef; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaDef) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaDef) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaDef, low) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaDef, high) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaDef, precision) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaDef, kind) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaDef, bits) == 28);
FL_STATIC_ASSERT(offsetof(ReplicaDef, reliable) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaDef, smooth) == 33);
FL_STATIC_ASSERT(offsetof(ReplicaDef, patched) == 34);
typedef struct ReplicaClass { uint64_t reliable; int32_t first; int32_t fields; int32_t sent; int32_t snaps; int32_t slots; int32_t full; } ReplicaClass; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaClass) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaClass) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaClass, reliable) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaClass, first) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaClass, fields) == 12);
FL_STATIC_ASSERT(offsetof(ReplicaClass, sent) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaClass, snaps) == 20);
FL_STATIC_ASSERT(offsetof(ReplicaClass, slots) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaClass, full) == 28);
typedef struct ReplicaField { double low; double high; double precision; int64_t from; uint64_t steps; int32_t kind; int32_t parts; int32_t bits; int32_t slot; int32_t snap; bool smooth; bool differs; } ReplicaField; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaField) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaField) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaField, low) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaField, high) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaField, precision) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaField, from) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaField, steps) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaField, kind) == 40);
FL_STATIC_ASSERT(offsetof(ReplicaField, parts) == 44);
FL_STATIC_ASSERT(offsetof(ReplicaField, bits) == 48);
FL_STATIC_ASSERT(offsetof(ReplicaField, slot) == 52);
FL_STATIC_ASSERT(offsetof(ReplicaField, snap) == 56);
FL_STATIC_ASSERT(offsetof(ReplicaField, smooth) == 60);
FL_STATIC_ASSERT(offsetof(ReplicaField, differs) == 61);
typedef struct ReplicaValue { int64_t whole; float x; float y; float z; float w; int32_t field; int32_t thing; } ReplicaValue; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaValue) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaValue) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaValue, whole) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaValue, x) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaValue, y) == 12);
FL_STATIC_ASSERT(offsetof(ReplicaValue, z) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaValue, w) == 20);
FL_STATIC_ASSERT(offsetof(ReplicaValue, field) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaValue, thing) == 28);
typedef struct ReplicaThing { uint64_t changed; float x; float y; float z; float radius; float priority; int32_t at; int32_t kind; int32_t position; int32_t sight; uint8_t owner; uint8_t age; bool alive; } ReplicaThing; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaThing) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaThing) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaThing, changed) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaThing, x) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaThing, y) == 12);
FL_STATIC_ASSERT(offsetof(ReplicaThing, z) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaThing, radius) == 20);
FL_STATIC_ASSERT(offsetof(ReplicaThing, priority) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaThing, at) == 28);
FL_STATIC_ASSERT(offsetof(ReplicaThing, kind) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaThing, position) == 36);
FL_STATIC_ASSERT(offsetof(ReplicaThing, sight) == 40);
FL_STATIC_ASSERT(offsetof(ReplicaThing, owner) == 44);
FL_STATIC_ASSERT(offsetof(ReplicaThing, age) == 45);
FL_STATIC_ASSERT(offsetof(ReplicaThing, alive) == 46);
typedef struct ReplicaCells { float reach; float slack; int32_t lowest; int32_t highest; int32_t spots; int32_t always; int32_t forced; int32_t kinds; } ReplicaCells; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaCells) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaCells) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaCells, reach) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaCells, slack) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaCells, lowest) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaCells, highest) == 12);
FL_STATIC_ASSERT(offsetof(ReplicaCells, spots) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaCells, always) == 20);
FL_STATIC_ASSERT(offsetof(ReplicaCells, forced) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaCells, kinds) == 28);
typedef struct ReplicaSpot { float x; float y; float z; float radius; int32_t thing; int32_t column; int32_t level; int32_t row; } ReplicaSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaSpot) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaSpot) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaSpot, x) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaSpot, y) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaSpot, z) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaSpot, radius) == 12);
FL_STATIC_ASSERT(offsetof(ReplicaSpot, thing) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaSpot, column) == 20);
FL_STATIC_ASSERT(offsetof(ReplicaSpot, level) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaSpot, row) == 28);
typedef struct ReplicaSight { int32_t thing; int32_t slot; bool on; } ReplicaSight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaSight) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaSight) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaSight, thing) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaSight, slot) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaSight, on) == 8);
typedef struct ReplicaTrack { uint64_t late; uint64_t synced; float order; float dist; int32_t stamp; int32_t made_in; uint32_t made_bits; int32_t gone_in; int32_t at; int32_t listed; uint8_t made; uint8_t gone; bool on; bool seen; bool settled; bool works; bool leaves; } ReplicaTrack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaTrack) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaTrack) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, late) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, synced) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, order) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, dist) == 20);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, stamp) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, made_in) == 28);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, made_bits) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, gone_in) == 36);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, at) == 40);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, listed) == 44);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, made) == 48);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, gone) == 49);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, on) == 50);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, seen) == 51);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, settled) == 52);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, works) == 53);
FL_STATIC_ASSERT(offsetof(ReplicaTrack, leaves) == 54);
typedef struct ReplicaPeer { int32_t seq; int32_t newest; int32_t stamp; int32_t slot; int32_t listed; int32_t works; int32_t leaves; int32_t taken; int32_t used; } ReplicaPeer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaPeer) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaPeer) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaPeer, seq) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaPeer, newest) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaPeer, stamp) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaPeer, slot) == 12);
FL_STATIC_ASSERT(offsetof(ReplicaPeer, listed) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaPeer, works) == 20);
FL_STATIC_ASSERT(offsetof(ReplicaPeer, leaves) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaPeer, taken) == 28);
FL_STATIC_ASSERT(offsetof(ReplicaPeer, used) == 32);
typedef struct ReplicaSent { uint64_t at; int32_t seq; bool arrived; } ReplicaSent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaSent) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaSent) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaSent, at) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaSent, seq) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaSent, arrived) == 12);
typedef struct ReplicaTurn { uint64_t now; uint64_t epoch; uint64_t order; int64_t tick; int64_t input; int32_t history; int32_t most; int32_t class_bits; bool pass; } ReplicaTurn; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaTurn) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaTurn) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaTurn, now) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaTurn, epoch) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaTurn, order) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaTurn, tick) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaTurn, input) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaTurn, history) == 40);
FL_STATIC_ASSERT(offsetof(ReplicaTurn, most) == 44);
FL_STATIC_ASSERT(offsetof(ReplicaTurn, class_bits) == 48);
FL_STATIC_ASSERT(offsetof(ReplicaTurn, pass) == 52);
typedef struct ReplicaPick { uint64_t fields; uint64_t differs; uint64_t widths; float order; int32_t thing; int32_t bits; bool whole; } ReplicaPick; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaPick) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaPick) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaPick, fields) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaPick, differs) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaPick, widths) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaPick, order) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaPick, thing) == 28);
FL_STATIC_ASSERT(offsetof(ReplicaPick, bits) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaPick, whole) == 36);
typedef struct ReplicaRank { float order; int32_t thing; int32_t pick; } ReplicaRank; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaRank) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaRank) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaRank, order) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaRank, thing) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaRank, pick) == 8);
typedef struct ReplicaEvent { uint64_t fields; int32_t thing; int32_t kind; } ReplicaEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaEvent) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaEvent) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaEvent, fields) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaEvent, thing) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaEvent, kind) == 12);
typedef struct ReplicaMade { int64_t starved; int64_t looked; int64_t checks; int64_t differences; int64_t whole; int32_t relevant; int32_t entries; int32_t events; int32_t bytes; } ReplicaMade; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaMade) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaMade) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaMade, starved) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaMade, looked) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaMade, checks) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaMade, differences) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaMade, whole) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaMade, relevant) == 40);
FL_STATIC_ASSERT(offsetof(ReplicaMade, entries) == 44);
FL_STATIC_ASSERT(offsetof(ReplicaMade, events) == 48);
FL_STATIC_ASSERT(offsetof(ReplicaMade, bytes) == 52);
typedef struct ReplicaHead { int64_t seq; int64_t tick; int64_t input; int32_t removed; int32_t entries; int32_t numbers; int32_t fate; } ReplicaHead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaHead) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaHead) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaHead, seq) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaHead, tick) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaHead, input) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaHead, removed) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaHead, entries) == 28);
FL_STATIC_ASSERT(offsetof(ReplicaHead, numbers) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaHead, fate) == 36);
typedef struct ReplicaKnown { int32_t thing; int32_t row; } ReplicaKnown; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaKnown) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaKnown) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaKnown, thing) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaKnown, row) == 4);
typedef struct ReplicaHeld { int32_t kind; int32_t age; int32_t at; int32_t moments; int32_t room; int32_t times; int32_t past; } ReplicaHeld; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaHeld) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaHeld) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaHeld, kind) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaHeld, age) == 4);
FL_STATIC_ASSERT(offsetof(ReplicaHeld, at) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaHeld, moments) == 12);
FL_STATIC_ASSERT(offsetof(ReplicaHeld, room) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaHeld, times) == 20);
FL_STATIC_ASSERT(offsetof(ReplicaHeld, past) == 24);
typedef struct ReplicaEntry { uint64_t fields; int32_t thing; int32_t kind; int32_t age; int32_t at; int32_t row; bool whole; } ReplicaEntry; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaEntry) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaEntry) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaEntry, fields) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaEntry, thing) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaEntry, kind) == 12);
FL_STATIC_ASSERT(offsetof(ReplicaEntry, age) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaEntry, at) == 20);
FL_STATIC_ASSERT(offsetof(ReplicaEntry, row) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaEntry, whole) == 28);
typedef struct ReplicaClock { double way; double way_at; double last_way; double jitter; double shown; double late; double sum; double seen; double lost; double newest; uint64_t at; bool runs; bool ran_out; } ReplicaClock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaClock) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaClock) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaClock, way) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaClock, way_at) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaClock, last_way) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaClock, jitter) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaClock, shown) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaClock, late) == 40);
FL_STATIC_ASSERT(offsetof(ReplicaClock, sum) == 48);
FL_STATIC_ASSERT(offsetof(ReplicaClock, seen) == 56);
FL_STATIC_ASSERT(offsetof(ReplicaClock, lost) == 64);
FL_STATIC_ASSERT(offsetof(ReplicaClock, newest) == 72);
FL_STATIC_ASSERT(offsetof(ReplicaClock, at) == 80);
FL_STATIC_ASSERT(offsetof(ReplicaClock, runs) == 88);
FL_STATIC_ASSERT(offsetof(ReplicaClock, ran_out) == 89);
typedef struct ReplicaPace { double delay; double least; double most; double interval; double bend; double jump; bool adapts; } ReplicaPace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplicaPace) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplicaPace) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaPace, delay) == 0);
FL_STATIC_ASSERT(offsetof(ReplicaPace, least) == 8);
FL_STATIC_ASSERT(offsetof(ReplicaPace, most) == 16);
FL_STATIC_ASSERT(offsetof(ReplicaPace, interval) == 24);
FL_STATIC_ASSERT(offsetof(ReplicaPace, bend) == 32);
FL_STATIC_ASSERT(offsetof(ReplicaPace, jump) == 40);
FL_STATIC_ASSERT(offsetof(ReplicaPace, adapts) == 48);
typedef struct DesyncHead { uint64_t checksum; uint64_t data_hash; uint64_t seed; int64_t tick; int32_t fate; int32_t detail; int32_t build; int32_t build_size; int32_t label; int32_t label_size; int32_t state; int32_t state_size; int32_t entries; int32_t labels; int32_t values; bool has_values; } DesyncHead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DesyncHead) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(DesyncHead) == 8);
FL_STATIC_ASSERT(offsetof(DesyncHead, checksum) == 0);
FL_STATIC_ASSERT(offsetof(DesyncHead, data_hash) == 8);
FL_STATIC_ASSERT(offsetof(DesyncHead, seed) == 16);
FL_STATIC_ASSERT(offsetof(DesyncHead, tick) == 24);
FL_STATIC_ASSERT(offsetof(DesyncHead, fate) == 32);
FL_STATIC_ASSERT(offsetof(DesyncHead, detail) == 36);
FL_STATIC_ASSERT(offsetof(DesyncHead, build) == 40);
FL_STATIC_ASSERT(offsetof(DesyncHead, build_size) == 44);
FL_STATIC_ASSERT(offsetof(DesyncHead, label) == 48);
FL_STATIC_ASSERT(offsetof(DesyncHead, label_size) == 52);
FL_STATIC_ASSERT(offsetof(DesyncHead, state) == 56);
FL_STATIC_ASSERT(offsetof(DesyncHead, state_size) == 60);
FL_STATIC_ASSERT(offsetof(DesyncHead, entries) == 64);
FL_STATIC_ASSERT(offsetof(DesyncHead, labels) == 68);
FL_STATIC_ASSERT(offsetof(DesyncHead, values) == 72);
FL_STATIC_ASSERT(offsetof(DesyncHead, has_values) == 76);
typedef struct DesyncPart { uint64_t id; uint64_t hash; int32_t name; int32_t size; int32_t first; int32_t count; int32_t level; } DesyncPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DesyncPart) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(DesyncPart) == 8);
FL_STATIC_ASSERT(offsetof(DesyncPart, id) == 0);
FL_STATIC_ASSERT(offsetof(DesyncPart, hash) == 8);
FL_STATIC_ASSERT(offsetof(DesyncPart, name) == 16);
FL_STATIC_ASSERT(offsetof(DesyncPart, size) == 20);
FL_STATIC_ASSERT(offsetof(DesyncPart, first) == 24);
FL_STATIC_ASSERT(offsetof(DesyncPart, count) == 28);
FL_STATIC_ASSERT(offsetof(DesyncPart, level) == 32);
typedef struct DesyncLabel { int32_t at; int32_t size; } DesyncLabel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DesyncLabel) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(DesyncLabel) == 4);
FL_STATIC_ASSERT(offsetof(DesyncLabel, at) == 0);
FL_STATIC_ASSERT(offsetof(DesyncLabel, size) == 4);
typedef struct DesyncValue { uint64_t bits; uint64_t number; int32_t label; int32_t kind; } DesyncValue; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DesyncValue) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(DesyncValue) == 8);
FL_STATIC_ASSERT(offsetof(DesyncValue, bits) == 0);
FL_STATIC_ASSERT(offsetof(DesyncValue, number) == 8);
FL_STATIC_ASSERT(offsetof(DesyncValue, label) == 16);
FL_STATIC_ASSERT(offsetof(DesyncValue, kind) == 20);
typedef struct DesyncFound { int32_t a; int32_t b; int32_t number; } DesyncFound; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DesyncFound) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(DesyncFound) == 4);
FL_STATIC_ASSERT(offsetof(DesyncFound, a) == 0);
FL_STATIC_ASSERT(offsetof(DesyncFound, b) == 4);
FL_STATIC_ASSERT(offsetof(DesyncFound, number) == 8);
typedef struct DesyncSearch { int64_t next; int64_t equal; int64_t last; int64_t step; int32_t state; } DesyncSearch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DesyncSearch) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(DesyncSearch) == 8);
FL_STATIC_ASSERT(offsetof(DesyncSearch, next) == 0);
FL_STATIC_ASSERT(offsetof(DesyncSearch, equal) == 8);
FL_STATIC_ASSERT(offsetof(DesyncSearch, last) == 16);
FL_STATIC_ASSERT(offsetof(DesyncSearch, step) == 24);
FL_STATIC_ASSERT(offsetof(DesyncSearch, state) == 32);
typedef struct ShownOffset { uint64_t id; float x; float y; } ShownOffset; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShownOffset) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ShownOffset) == 8);
FL_STATIC_ASSERT(offsetof(ShownOffset, id) == 0);
FL_STATIC_ASSERT(offsetof(ShownOffset, x) == 8);
FL_STATIC_ASSERT(offsetof(ShownOffset, y) == 12);
typedef struct SoundGrid { float x; float y; float z; float cell; int32_t nx; int32_t ny; int32_t nz; } SoundGrid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundGrid) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundGrid) == 4);
FL_STATIC_ASSERT(offsetof(SoundGrid, x) == 0);
FL_STATIC_ASSERT(offsetof(SoundGrid, y) == 4);
FL_STATIC_ASSERT(offsetof(SoundGrid, z) == 8);
FL_STATIC_ASSERT(offsetof(SoundGrid, cell) == 12);
FL_STATIC_ASSERT(offsetof(SoundGrid, nx) == 16);
FL_STATIC_ASSERT(offsetof(SoundGrid, ny) == 20);
FL_STATIC_ASSERT(offsetof(SoundGrid, nz) == 24);
typedef struct SoundSpot { float x; float y; float z; } SoundSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundSpot) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundSpot) == 4);
FL_STATIC_ASSERT(offsetof(SoundSpot, x) == 0);
FL_STATIC_ASSERT(offsetof(SoundSpot, y) == 4);
FL_STATIC_ASSERT(offsetof(SoundSpot, z) == 8);
typedef struct SoundPlace { float seconds; float enclosed; float size; } SoundPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundPlace) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundPlace) == 4);
FL_STATIC_ASSERT(offsetof(SoundPlace, seconds) == 0);
FL_STATIC_ASSERT(offsetof(SoundPlace, enclosed) == 4);
FL_STATIC_ASSERT(offsetof(SoundPlace, size) == 8);
typedef struct SoundWay { SoundSpot from; float gain; float cutoff; float distance; float hidden; } SoundWay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoundWay) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(SoundWay) == 4);
FL_STATIC_ASSERT(offsetof(SoundWay, from) == 0);
FL_STATIC_ASSERT(offsetof(SoundWay, gain) == 12);
FL_STATIC_ASSERT(offsetof(SoundWay, cutoff) == 16);
FL_STATIC_ASSERT(offsetof(SoundWay, distance) == 20);
FL_STATIC_ASSERT(offsetof(SoundWay, hidden) == 24);
typedef struct MixDistance { float least; float most; float rolloff; float air; float reverb; int32_t model; } MixDistance; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixDistance) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(MixDistance) == 4);
FL_STATIC_ASSERT(offsetof(MixDistance, least) == 0);
FL_STATIC_ASSERT(offsetof(MixDistance, most) == 4);
FL_STATIC_ASSERT(offsetof(MixDistance, rolloff) == 8);
FL_STATIC_ASSERT(offsetof(MixDistance, air) == 12);
FL_STATIC_ASSERT(offsetof(MixDistance, reverb) == 16);
FL_STATIC_ASSERT(offsetof(MixDistance, model) == 20);
typedef struct MixPlaced { float gain; float pan; float t; float cutoff; float send; float distance; float late; float left; float right; } MixPlaced; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixPlaced) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(MixPlaced) == 4);
FL_STATIC_ASSERT(offsetof(MixPlaced, gain) == 0);
FL_STATIC_ASSERT(offsetof(MixPlaced, pan) == 4);
FL_STATIC_ASSERT(offsetof(MixPlaced, t) == 8);
FL_STATIC_ASSERT(offsetof(MixPlaced, cutoff) == 12);
FL_STATIC_ASSERT(offsetof(MixPlaced, send) == 16);
FL_STATIC_ASSERT(offsetof(MixPlaced, distance) == 20);
FL_STATIC_ASSERT(offsetof(MixPlaced, late) == 24);
FL_STATIC_ASSERT(offsetof(MixPlaced, left) == 28);
FL_STATIC_ASSERT(offsetof(MixPlaced, right) == 32);
typedef struct MixEar { SoundSpot at; SoundSpot ahead; SoundSpot up; float hearing; } MixEar; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixEar) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(MixEar) == 4);
FL_STATIC_ASSERT(offsetof(MixEar, at) == 0);
FL_STATIC_ASSERT(offsetof(MixEar, ahead) == 12);
FL_STATIC_ASSERT(offsetof(MixEar, up) == 24);
FL_STATIC_ASSERT(offsetof(MixEar, hearing) == 36);
typedef struct MixAir { float cutoff; float rear; float sound; float size; float damping; float wet; float send_near; float send_far; float doppler; bool reverb; bool binaural; } MixAir; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixAir) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(MixAir) == 4);
FL_STATIC_ASSERT(offsetof(MixAir, cutoff) == 0);
FL_STATIC_ASSERT(offsetof(MixAir, rear) == 4);
FL_STATIC_ASSERT(offsetof(MixAir, sound) == 8);
FL_STATIC_ASSERT(offsetof(MixAir, size) == 12);
FL_STATIC_ASSERT(offsetof(MixAir, damping) == 16);
FL_STATIC_ASSERT(offsetof(MixAir, wet) == 20);
FL_STATIC_ASSERT(offsetof(MixAir, send_near) == 24);
FL_STATIC_ASSERT(offsetof(MixAir, send_far) == 28);
FL_STATIC_ASSERT(offsetof(MixAir, doppler) == 32);
FL_STATIC_ASSERT(offsetof(MixAir, reverb) == 36);
FL_STATIC_ASSERT(offsetof(MixAir, binaural) == 37);
typedef struct MixState { int64_t serial; int64_t wait; MixEar ear; MixAir air; float master; float master_now; float music; float music_now; float duck; float intensity; float intensity_to; float peak; float limit; float room; int32_t rate; int32_t voices; uint32_t random; int32_t now; bool field; bool echo; bool waiting; } MixState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixState) == 160);
FL_STATIC_ASSERT(FL_ALIGNOF(MixState) == 8);
FL_STATIC_ASSERT(offsetof(MixState, serial) == 0);
FL_STATIC_ASSERT(offsetof(MixState, wait) == 8);
FL_STATIC_ASSERT(offsetof(MixState, ear) == 16);
FL_STATIC_ASSERT(offsetof(MixState, air) == 56);
FL_STATIC_ASSERT(offsetof(MixState, master) == 96);
FL_STATIC_ASSERT(offsetof(MixState, master_now) == 100);
FL_STATIC_ASSERT(offsetof(MixState, music) == 104);
FL_STATIC_ASSERT(offsetof(MixState, music_now) == 108);
FL_STATIC_ASSERT(offsetof(MixState, duck) == 112);
FL_STATIC_ASSERT(offsetof(MixState, intensity) == 116);
FL_STATIC_ASSERT(offsetof(MixState, intensity_to) == 120);
FL_STATIC_ASSERT(offsetof(MixState, peak) == 124);
FL_STATIC_ASSERT(offsetof(MixState, limit) == 128);
FL_STATIC_ASSERT(offsetof(MixState, room) == 132);
FL_STATIC_ASSERT(offsetof(MixState, rate) == 136);
FL_STATIC_ASSERT(offsetof(MixState, voices) == 140);
FL_STATIC_ASSERT(offsetof(MixState, random) == 144);
FL_STATIC_ASSERT(offsetof(MixState, now) == 148);
FL_STATIC_ASSERT(offsetof(MixState, field) == 152);
FL_STATIC_ASSERT(offsetof(MixState, echo) == 153);
FL_STATIC_ASSERT(offsetof(MixState, waiting) == 154);
typedef struct MixVoice { int64_t serial; int64_t frames; int64_t delay; int64_t still; double pos; double step; uint32_t id; int32_t sound; int32_t bus; int32_t priority; int32_t role; int32_t rate; int32_t g0; int32_t g1; int32_t g2; int32_t g3; float volume; float x; float y; float z; float pair_from; float duck; float own; float pan; float rms; float before; float after; float gl; float gr; float lp; float lpr; float send; float late; float last; float shift; float shift_to; float f1l; float f2l; float f1r; float f2r; float fade; float fading; SoundWay way; SoundWay way_to; SoundSpot asked; SoundSpot asked_ear; MixDistance distance; MixDistance pair; int32_t taken; int32_t missed; bool active; bool stopping; bool loop; bool spatial; bool stereo; bool fed; bool fresh; bool paused; bool known; bool ask; } MixVoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixVoice) == 344);
FL_STATIC_ASSERT(FL_ALIGNOF(MixVoice) == 8);
FL_STATIC_ASSERT(offsetof(MixVoice, serial) == 0);
FL_STATIC_ASSERT(offsetof(MixVoice, frames) == 8);
FL_STATIC_ASSERT(offsetof(MixVoice, delay) == 16);
FL_STATIC_ASSERT(offsetof(MixVoice, still) == 24);
FL_STATIC_ASSERT(offsetof(MixVoice, pos) == 32);
FL_STATIC_ASSERT(offsetof(MixVoice, step) == 40);
FL_STATIC_ASSERT(offsetof(MixVoice, id) == 48);
FL_STATIC_ASSERT(offsetof(MixVoice, sound) == 52);
FL_STATIC_ASSERT(offsetof(MixVoice, bus) == 56);
FL_STATIC_ASSERT(offsetof(MixVoice, priority) == 60);
FL_STATIC_ASSERT(offsetof(MixVoice, role) == 64);
FL_STATIC_ASSERT(offsetof(MixVoice, rate) == 68);
FL_STATIC_ASSERT(offsetof(MixVoice, g0) == 72);
FL_STATIC_ASSERT(offsetof(MixVoice, g1) == 76);
FL_STATIC_ASSERT(offsetof(MixVoice, g2) == 80);
FL_STATIC_ASSERT(offsetof(MixVoice, g3) == 84);
FL_STATIC_ASSERT(offsetof(MixVoice, volume) == 88);
FL_STATIC_ASSERT(offsetof(MixVoice, x) == 92);
FL_STATIC_ASSERT(offsetof(MixVoice, y) == 96);
FL_STATIC_ASSERT(offsetof(MixVoice, z) == 100);
FL_STATIC_ASSERT(offsetof(MixVoice, pair_from) == 104);
FL_STATIC_ASSERT(offsetof(MixVoice, duck) == 108);
FL_STATIC_ASSERT(offsetof(MixVoice, own) == 112);
FL_STATIC_ASSERT(offsetof(MixVoice, pan) == 116);
FL_STATIC_ASSERT(offsetof(MixVoice, rms) == 120);
FL_STATIC_ASSERT(offsetof(MixVoice, before) == 124);
FL_STATIC_ASSERT(offsetof(MixVoice, after) == 128);
FL_STATIC_ASSERT(offsetof(MixVoice, gl) == 132);
FL_STATIC_ASSERT(offsetof(MixVoice, gr) == 136);
FL_STATIC_ASSERT(offsetof(MixVoice, lp) == 140);
FL_STATIC_ASSERT(offsetof(MixVoice, lpr) == 144);
FL_STATIC_ASSERT(offsetof(MixVoice, send) == 148);
FL_STATIC_ASSERT(offsetof(MixVoice, late) == 152);
FL_STATIC_ASSERT(offsetof(MixVoice, last) == 156);
FL_STATIC_ASSERT(offsetof(MixVoice, shift) == 160);
FL_STATIC_ASSERT(offsetof(MixVoice, shift_to) == 164);
FL_STATIC_ASSERT(offsetof(MixVoice, f1l) == 168);
FL_STATIC_ASSERT(offsetof(MixVoice, f2l) == 172);
FL_STATIC_ASSERT(offsetof(MixVoice, f1r) == 176);
FL_STATIC_ASSERT(offsetof(MixVoice, f2r) == 180);
FL_STATIC_ASSERT(offsetof(MixVoice, fade) == 184);
FL_STATIC_ASSERT(offsetof(MixVoice, fading) == 188);
FL_STATIC_ASSERT(offsetof(MixVoice, way) == 192);
FL_STATIC_ASSERT(offsetof(MixVoice, way_to) == 220);
FL_STATIC_ASSERT(offsetof(MixVoice, asked) == 248);
FL_STATIC_ASSERT(offsetof(MixVoice, asked_ear) == 260);
FL_STATIC_ASSERT(offsetof(MixVoice, distance) == 272);
FL_STATIC_ASSERT(offsetof(MixVoice, pair) == 296);
FL_STATIC_ASSERT(offsetof(MixVoice, taken) == 320);
FL_STATIC_ASSERT(offsetof(MixVoice, missed) == 324);
FL_STATIC_ASSERT(offsetof(MixVoice, active) == 328);
FL_STATIC_ASSERT(offsetof(MixVoice, stopping) == 329);
FL_STATIC_ASSERT(offsetof(MixVoice, loop) == 330);
FL_STATIC_ASSERT(offsetof(MixVoice, spatial) == 331);
FL_STATIC_ASSERT(offsetof(MixVoice, stereo) == 332);
FL_STATIC_ASSERT(offsetof(MixVoice, fed) == 333);
FL_STATIC_ASSERT(offsetof(MixVoice, fresh) == 334);
FL_STATIC_ASSERT(offsetof(MixVoice, paused) == 335);
FL_STATIC_ASSERT(offsetof(MixVoice, known) == 336);
FL_STATIC_ASSERT(offsetof(MixVoice, ask) == 337);
typedef struct MixGroup { int32_t most; int32_t steal; } MixGroup; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixGroup) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(MixGroup) == 4);
FL_STATIC_ASSERT(offsetof(MixGroup, most) == 0);
FL_STATIC_ASSERT(offsetof(MixGroup, steal) == 4);
typedef struct MixMusic { int64_t pos; int64_t loop_start; int64_t loop_end; int64_t to; float volume; float bpm; float offset; float stems_from; float stems_to; float gain; float target; float step; float fade; int32_t beats; int32_t transition; int32_t tracks; int32_t stems; int32_t index; int32_t layers; int32_t from; int32_t count; int32_t want; int32_t phase; int32_t done; int32_t part; int32_t whole; int32_t jumps; int32_t reopened; int32_t attempt; bool shuffle; bool loop; bool active; bool starting; } MixMusic; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixMusic) == 136);
FL_STATIC_ASSERT(FL_ALIGNOF(MixMusic) == 8);
FL_STATIC_ASSERT(offsetof(MixMusic, pos) == 0);
FL_STATIC_ASSERT(offsetof(MixMusic, loop_start) == 8);
FL_STATIC_ASSERT(offsetof(MixMusic, loop_end) == 16);
FL_STATIC_ASSERT(offsetof(MixMusic, to) == 24);
FL_STATIC_ASSERT(offsetof(MixMusic, volume) == 32);
FL_STATIC_ASSERT(offsetof(MixMusic, bpm) == 36);
FL_STATIC_ASSERT(offsetof(MixMusic, offset) == 40);
FL_STATIC_ASSERT(offsetof(MixMusic, stems_from) == 44);
FL_STATIC_ASSERT(offsetof(MixMusic, stems_to) == 48);
FL_STATIC_ASSERT(offsetof(MixMusic, gain) == 52);
FL_STATIC_ASSERT(offsetof(MixMusic, target) == 56);
FL_STATIC_ASSERT(offsetof(MixMusic, step) == 60);
FL_STATIC_ASSERT(offsetof(MixMusic, fade) == 64);
FL_STATIC_ASSERT(offsetof(MixMusic, beats) == 68);
FL_STATIC_ASSERT(offsetof(MixMusic, transition) == 72);
FL_STATIC_ASSERT(offsetof(MixMusic, tracks) == 76);
FL_STATIC_ASSERT(offsetof(MixMusic, stems) == 80);
FL_STATIC_ASSERT(offsetof(MixMusic, index) == 84);
FL_STATIC_ASSERT(offsetof(MixMusic, layers) == 88);
FL_STATIC_ASSERT(offsetof(MixMusic, from) == 92);
FL_STATIC_ASSERT(offsetof(MixMusic, count) == 96);
FL_STATIC_ASSERT(offsetof(MixMusic, want) == 100);
FL_STATIC_ASSERT(offsetof(MixMusic, phase) == 104);
FL_STATIC_ASSERT(offsetof(MixMusic, done) == 108);
FL_STATIC_ASSERT(offsetof(MixMusic, part) == 112);
FL_STATIC_ASSERT(offsetof(MixMusic, whole) == 116);
FL_STATIC_ASSERT(offsetof(MixMusic, jumps) == 120);
FL_STATIC_ASSERT(offsetof(MixMusic, reopened) == 124);
FL_STATIC_ASSERT(offsetof(MixMusic, attempt) == 128);
FL_STATIC_ASSERT(offsetof(MixMusic, shuffle) == 132);
FL_STATIC_ASSERT(offsetof(MixMusic, loop) == 133);
FL_STATIC_ASSERT(offsetof(MixMusic, active) == 134);
FL_STATIC_ASSERT(offsetof(MixMusic, starting) == 135);
typedef struct MixPlay { int64_t frames; int64_t delay; uint32_t id; int32_t sound; int32_t bus; int32_t priority; int32_t most; int32_t steal; int32_t g0; int32_t g1; int32_t g2; int32_t g3; int32_t role; int32_t sync; int32_t rate; float x; float y; float z; float volume; float pitch; float fade; float pair_from; float duck; float own; float pan; float start; float rms; MixDistance distance; MixDistance pair; bool loop; bool spatial; bool stereo; bool fed; } MixPlay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixPlay) == 168);
FL_STATIC_ASSERT(FL_ALIGNOF(MixPlay) == 8);
FL_STATIC_ASSERT(offsetof(MixPlay, frames) == 0);
FL_STATIC_ASSERT(offsetof(MixPlay, delay) == 8);
FL_STATIC_ASSERT(offsetof(MixPlay, id) == 16);
FL_STATIC_ASSERT(offsetof(MixPlay, sound) == 20);
FL_STATIC_ASSERT(offsetof(MixPlay, bus) == 24);
FL_STATIC_ASSERT(offsetof(MixPlay, priority) == 28);
FL_STATIC_ASSERT(offsetof(MixPlay, most) == 32);
FL_STATIC_ASSERT(offsetof(MixPlay, steal) == 36);
FL_STATIC_ASSERT(offsetof(MixPlay, g0) == 40);
FL_STATIC_ASSERT(offsetof(MixPlay, g1) == 44);
FL_STATIC_ASSERT(offsetof(MixPlay, g2) == 48);
FL_STATIC_ASSERT(offsetof(MixPlay, g3) == 52);
FL_STATIC_ASSERT(offsetof(MixPlay, role) == 56);
FL_STATIC_ASSERT(offsetof(MixPlay, sync) == 60);
FL_STATIC_ASSERT(offsetof(MixPlay, rate) == 64);
FL_STATIC_ASSERT(offsetof(MixPlay, x) == 68);
FL_STATIC_ASSERT(offsetof(MixPlay, y) == 72);
FL_STATIC_ASSERT(offsetof(MixPlay, z) == 76);
FL_STATIC_ASSERT(offsetof(MixPlay, volume) == 80);
FL_STATIC_ASSERT(offsetof(MixPlay, pitch) == 84);
FL_STATIC_ASSERT(offsetof(MixPlay, fade) == 88);
FL_STATIC_ASSERT(offsetof(MixPlay, pair_from) == 92);
FL_STATIC_ASSERT(offsetof(MixPlay, duck) == 96);
FL_STATIC_ASSERT(offsetof(MixPlay, own) == 100);
FL_STATIC_ASSERT(offsetof(MixPlay, pan) == 104);
FL_STATIC_ASSERT(offsetof(MixPlay, start) == 108);
FL_STATIC_ASSERT(offsetof(MixPlay, rms) == 112);
FL_STATIC_ASSERT(offsetof(MixPlay, distance) == 116);
FL_STATIC_ASSERT(offsetof(MixPlay, pair) == 140);
FL_STATIC_ASSERT(offsetof(MixPlay, loop) == 164);
FL_STATIC_ASSERT(offsetof(MixPlay, spatial) == 165);
FL_STATIC_ASSERT(offsetof(MixPlay, stereo) == 166);
FL_STATIC_ASSERT(offsetof(MixPlay, fed) == 167);
typedef struct MixTrack { float start; float end; } MixTrack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixTrack) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(MixTrack) == 4);
FL_STATIC_ASSERT(offsetof(MixTrack, start) == 0);
FL_STATIC_ASSERT(offsetof(MixTrack, end) == 4);
typedef struct MixLayer { float threshold; float gain; int32_t got; } MixLayer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixLayer) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(MixLayer) == 4);
FL_STATIC_ASSERT(offsetof(MixLayer, threshold) == 0);
FL_STATIC_ASSERT(offsetof(MixLayer, gain) == 4);
FL_STATIC_ASSERT(offsetof(MixLayer, got) == 8);
typedef struct MixEcho { int32_t at; int32_t size; int32_t pos; float kept; } MixEcho; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MixEcho) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(MixEcho) == 4);
FL_STATIC_ASSERT(offsetof(MixEcho, at) == 0);
FL_STATIC_ASSERT(offsetof(MixEcho, size) == 4);
FL_STATIC_ASSERT(offsetof(MixEcho, pos) == 8);
FL_STATIC_ASSERT(offsetof(MixEcho, kept) == 12);
typedef struct HapSample { float intensity; float sharpness; } HapSample; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapSample) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(HapSample) == 4);
FL_STATIC_ASSERT(offsetof(HapSample, intensity) == 0);
FL_STATIC_ASSERT(offsetof(HapSample, sharpness) == 4);
typedef struct HapKey { float time; float intensity; float sharpness; } HapKey; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapKey) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(HapKey) == 4);
FL_STATIC_ASSERT(offsetof(HapKey, time) == 0);
FL_STATIC_ASSERT(offsetof(HapKey, intensity) == 4);
FL_STATIC_ASSERT(offsetof(HapKey, sharpness) == 8);
typedef struct HapMotors { float low; float high; } HapMotors; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapMotors) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(HapMotors) == 4);
FL_STATIC_ASSERT(offsetof(HapMotors, low) == 0);
FL_STATIC_ASSERT(offsetof(HapMotors, high) == 4);
typedef struct HapRule { double last; float low; float high; float curve; float gain; float threshold; float cooldown; int32_t event; bool held; } HapRule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapRule) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(HapRule) == 8);
FL_STATIC_ASSERT(offsetof(HapRule, last) == 0);
FL_STATIC_ASSERT(offsetof(HapRule, low) == 8);
FL_STATIC_ASSERT(offsetof(HapRule, high) == 12);
FL_STATIC_ASSERT(offsetof(HapRule, curve) == 16);
FL_STATIC_ASSERT(offsetof(HapRule, gain) == 20);
FL_STATIC_ASSERT(offsetof(HapRule, threshold) == 24);
FL_STATIC_ASSERT(offsetof(HapRule, cooldown) == 28);
FL_STATIC_ASSERT(offsetof(HapRule, event) == 32);
FL_STATIC_ASSERT(offsetof(HapRule, held) == 36);
typedef struct HapVoice { int64_t id; float time; float scale; float duration; float intensity; float sharpness; int32_t keys; int32_t target; int32_t priority; } HapVoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapVoice) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(HapVoice) == 8);
FL_STATIC_ASSERT(offsetof(HapVoice, id) == 0);
FL_STATIC_ASSERT(offsetof(HapVoice, time) == 8);
FL_STATIC_ASSERT(offsetof(HapVoice, scale) == 12);
FL_STATIC_ASSERT(offsetof(HapVoice, duration) == 16);
FL_STATIC_ASSERT(offsetof(HapVoice, intensity) == 20);
FL_STATIC_ASSERT(offsetof(HapVoice, sharpness) == 24);
FL_STATIC_ASSERT(offsetof(HapVoice, keys) == 28);
FL_STATIC_ASSERT(offsetof(HapVoice, target) == 32);
FL_STATIC_ASSERT(offsetof(HapVoice, priority) == 36);
typedef struct HapMix { float low; float high; float phone_low; float phone_high; } HapMix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapMix) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HapMix) == 4);
FL_STATIC_ASSERT(offsetof(HapMix, low) == 0);
FL_STATIC_ASSERT(offsetof(HapMix, high) == 4);
FL_STATIC_ASSERT(offsetof(HapMix, phone_low) == 8);
FL_STATIC_ASSERT(offsetof(HapMix, phone_high) == 12);
typedef struct HapChannel { float intensity; float sharpness; float hold; int32_t target; } HapChannel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapChannel) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HapChannel) == 4);
FL_STATIC_ASSERT(offsetof(HapChannel, intensity) == 0);
FL_STATIC_ASSERT(offsetof(HapChannel, sharpness) == 4);
FL_STATIC_ASSERT(offsetof(HapChannel, hold) == 8);
FL_STATIC_ASSERT(offsetof(HapChannel, target) == 12);
typedef struct HapState { double clock; float low; float high; float since; float slice; float strength; bool enabled; bool gamepad; bool phone; } HapState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapState) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(HapState) == 8);
FL_STATIC_ASSERT(offsetof(HapState, clock) == 0);
FL_STATIC_ASSERT(offsetof(HapState, low) == 8);
FL_STATIC_ASSERT(offsetof(HapState, high) == 12);
FL_STATIC_ASSERT(offsetof(HapState, since) == 16);
FL_STATIC_ASSERT(offsetof(HapState, slice) == 20);
FL_STATIC_ASSERT(offsetof(HapState, strength) == 24);
FL_STATIC_ASSERT(offsetof(HapState, enabled) == 28);
FL_STATIC_ASSERT(offsetof(HapState, gamepad) == 29);
FL_STATIC_ASSERT(offsetof(HapState, phone) == 30);
typedef struct HapStep { float low; float high; float phone; float sharpness; bool send; bool slice; } HapStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapStep) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(HapStep) == 4);
FL_STATIC_ASSERT(offsetof(HapStep, low) == 0);
FL_STATIC_ASSERT(offsetof(HapStep, high) == 4);
FL_STATIC_ASSERT(offsetof(HapStep, phone) == 8);
FL_STATIC_ASSERT(offsetof(HapStep, sharpness) == 12);
FL_STATIC_ASSERT(offsetof(HapStep, send) == 16);
FL_STATIC_ASSERT(offsetof(HapStep, slice) == 17);
typedef struct HapRide { float road; float kerb; float landing; float surface; float skid; int32_t given; bool seen; bool airborne; } HapRide; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapRide) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(HapRide) == 4);
FL_STATIC_ASSERT(offsetof(HapRide, road) == 0);
FL_STATIC_ASSERT(offsetof(HapRide, kerb) == 4);
FL_STATIC_ASSERT(offsetof(HapRide, landing) == 8);
FL_STATIC_ASSERT(offsetof(HapRide, surface) == 12);
FL_STATIC_ASSERT(offsetof(HapRide, skid) == 16);
FL_STATIC_ASSERT(offsetof(HapRide, given) == 20);
FL_STATIC_ASSERT(offsetof(HapRide, seen) == 24);
FL_STATIC_ASSERT(offsetof(HapRide, airborne) == 25);
typedef struct HapWheel { int64_t surface; float compression; bool grounded; bool slips; } HapWheel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapWheel) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HapWheel) == 8);
FL_STATIC_ASSERT(offsetof(HapWheel, surface) == 0);
FL_STATIC_ASSERT(offsetof(HapWheel, compression) == 8);
FL_STATIC_ASSERT(offsetof(HapWheel, grounded) == 12);
FL_STATIC_ASSERT(offsetof(HapWheel, slips) == 13);
typedef struct HapHurt { float damage; float shots; } HapHurt; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapHurt) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(HapHurt) == 4);
FL_STATIC_ASSERT(offsetof(HapHurt, damage) == 0);
FL_STATIC_ASSERT(offsetof(HapHurt, shots) == 4);
typedef struct HapBody { int64_t health; int64_t shots; int64_t life; bool seen; } HapBody; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapBody) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(HapBody) == 8);
FL_STATIC_ASSERT(offsetof(HapBody, health) == 0);
FL_STATIC_ASSERT(offsetof(HapBody, shots) == 8);
FL_STATIC_ASSERT(offsetof(HapBody, life) == 16);
FL_STATIC_ASSERT(offsetof(HapBody, seen) == 24);
typedef struct HapWish { float strength; bool enabled; bool gamepad; bool phone; } HapWish; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HapWish) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(HapWish) == 4);
FL_STATIC_ASSERT(offsetof(HapWish, strength) == 0);
FL_STATIC_ASSERT(offsetof(HapWish, enabled) == 4);
FL_STATIC_ASSERT(offsetof(HapWish, gamepad) == 5);
FL_STATIC_ASSERT(offsetof(HapWish, phone) == 6);
typedef struct InputAmount { float x; float y; float z; } InputAmount; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputAmount) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(InputAmount) == 4);
FL_STATIC_ASSERT(offsetof(InputAmount, x) == 0);
FL_STATIC_ASSERT(offsetof(InputAmount, y) == 4);
FL_STATIC_ASSERT(offsetof(InputAmount, z) == 8);
typedef struct InputModifier { float x; float y; float z; float threshold; int32_t kind; int32_t from_x; int32_t from_y; int32_t from_z; } InputModifier; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputModifier) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(InputModifier) == 4);
FL_STATIC_ASSERT(offsetof(InputModifier, x) == 0);
FL_STATIC_ASSERT(offsetof(InputModifier, y) == 4);
FL_STATIC_ASSERT(offsetof(InputModifier, z) == 8);
FL_STATIC_ASSERT(offsetof(InputModifier, threshold) == 12);
FL_STATIC_ASSERT(offsetof(InputModifier, kind) == 16);
FL_STATIC_ASSERT(offsetof(InputModifier, from_x) == 20);
FL_STATIC_ASSERT(offsetof(InputModifier, from_y) == 24);
FL_STATIC_ASSERT(offsetof(InputModifier, from_z) == 28);
typedef struct InputAction { int32_t type; int32_t modifiers; int32_t modifier_count; int32_t triggers; int32_t trigger_count; } InputAction; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputAction) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(InputAction) == 4);
FL_STATIC_ASSERT(offsetof(InputAction, type) == 0);
FL_STATIC_ASSERT(offsetof(InputAction, modifiers) == 4);
FL_STATIC_ASSERT(offsetof(InputAction, modifier_count) == 8);
FL_STATIC_ASSERT(offsetof(InputAction, triggers) == 12);
FL_STATIC_ASSERT(offsetof(InputAction, trigger_count) == 16);
typedef struct InputContext { int32_t first; int32_t count; int32_t priority; bool active; } InputContext; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputContext) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(InputContext) == 4);
FL_STATIC_ASSERT(offsetof(InputContext, first) == 0);
FL_STATIC_ASSERT(offsetof(InputContext, count) == 4);
FL_STATIC_ASSERT(offsetof(InputContext, priority) == 8);
FL_STATIC_ASSERT(offsetof(InputContext, active) == 12);
typedef struct InputBinding { uint64_t id; int32_t action; int32_t control; int32_t modifiers; int32_t modifier_count; int32_t triggers; int32_t trigger_count; bool consume; } InputBinding; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputBinding) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(InputBinding) == 8);
FL_STATIC_ASSERT(offsetof(InputBinding, id) == 0);
FL_STATIC_ASSERT(offsetof(InputBinding, action) == 8);
FL_STATIC_ASSERT(offsetof(InputBinding, control) == 12);
FL_STATIC_ASSERT(offsetof(InputBinding, modifiers) == 16);
FL_STATIC_ASSERT(offsetof(InputBinding, modifier_count) == 20);
FL_STATIC_ASSERT(offsetof(InputBinding, triggers) == 24);
FL_STATIC_ASSERT(offsetof(InputBinding, trigger_count) == 28);
FL_STATIC_ASSERT(offsetof(InputBinding, consume) == 32);
typedef struct InputTrigger { int32_t kind; float seconds; int32_t action; } InputTrigger; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputTrigger) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(InputTrigger) == 4);
FL_STATIC_ASSERT(offsetof(InputTrigger, kind) == 0);
FL_STATIC_ASSERT(offsetof(InputTrigger, seconds) == 4);
FL_STATIC_ASSERT(offsetof(InputTrigger, action) == 8);
typedef struct InputControl { float amount; bool pressed; bool released; bool once; } InputControl; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputControl) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(InputControl) == 4);
FL_STATIC_ASSERT(offsetof(InputControl, amount) == 0);
FL_STATIC_ASSERT(offsetof(InputControl, pressed) == 4);
FL_STATIC_ASSERT(offsetof(InputControl, released) == 5);
FL_STATIC_ASSERT(offsetof(InputControl, once) == 6);
typedef struct InputRun { float seconds; float since; float pulse; bool down; bool held; bool armed; bool skip; bool wait; bool cut; bool known; } InputRun; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputRun) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(InputRun) == 4);
FL_STATIC_ASSERT(offsetof(InputRun, seconds) == 0);
FL_STATIC_ASSERT(offsetof(InputRun, since) == 4);
FL_STATIC_ASSERT(offsetof(InputRun, pulse) == 8);
FL_STATIC_ASSERT(offsetof(InputRun, down) == 12);
FL_STATIC_ASSERT(offsetof(InputRun, held) == 13);
FL_STATIC_ASSERT(offsetof(InputRun, armed) == 14);
FL_STATIC_ASSERT(offsetof(InputRun, skip) == 15);
FL_STATIC_ASSERT(offsetof(InputRun, wait) == 16);
FL_STATIC_ASSERT(offsetof(InputRun, cut) == 17);
FL_STATIC_ASSERT(offsetof(InputRun, known) == 18);
typedef struct InputState { float x; float y; float z; bool active; bool triggered; } InputState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputState) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(InputState) == 4);
FL_STATIC_ASSERT(offsetof(InputState, x) == 0);
FL_STATIC_ASSERT(offsetof(InputState, y) == 4);
FL_STATIC_ASSERT(offsetof(InputState, z) == 8);
FL_STATIC_ASSERT(offsetof(InputState, active) == 12);
FL_STATIC_ASSERT(offsetof(InputState, triggered) == 13);
typedef struct InputEvent { float x; float y; float z; int32_t action; int32_t phase; } InputEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(InputEvent) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(InputEvent) == 4);
FL_STATIC_ASSERT(offsetof(InputEvent, x) == 0);
FL_STATIC_ASSERT(offsetof(InputEvent, y) == 4);
FL_STATIC_ASSERT(offsetof(InputEvent, z) == 8);
FL_STATIC_ASSERT(offsetof(InputEvent, action) == 12);
FL_STATIC_ASSERT(offsetof(InputEvent, phase) == 16);
typedef struct TouchStep { float x; float y; float pinch; float pair_x; float pair_y; float twist; int32_t place; } TouchStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchStep) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchStep) == 4);
FL_STATIC_ASSERT(offsetof(TouchStep, x) == 0);
FL_STATIC_ASSERT(offsetof(TouchStep, y) == 4);
FL_STATIC_ASSERT(offsetof(TouchStep, pinch) == 8);
FL_STATIC_ASSERT(offsetof(TouchStep, pair_x) == 12);
FL_STATIC_ASSERT(offsetof(TouchStep, pair_y) == 16);
FL_STATIC_ASSERT(offsetof(TouchStep, twist) == 20);
FL_STATIC_ASSERT(offsetof(TouchStep, place) == 24);
typedef struct TouchFinger { int64_t id; float x; float y; bool down; } TouchFinger; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchFinger) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchFinger) == 8);
FL_STATIC_ASSERT(offsetof(TouchFinger, id) == 0);
FL_STATIC_ASSERT(offsetof(TouchFinger, x) == 8);
FL_STATIC_ASSERT(offsetof(TouchFinger, y) == 12);
FL_STATIC_ASSERT(offsetof(TouchFinger, down) == 16);
typedef struct TouchPair { float distance; float x; float y; float angle; bool known; } TouchPair; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchPair) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchPair) == 4);
FL_STATIC_ASSERT(offsetof(TouchPair, distance) == 0);
FL_STATIC_ASSERT(offsetof(TouchPair, x) == 4);
FL_STATIC_ASSERT(offsetof(TouchPair, y) == 8);
FL_STATIC_ASSERT(offsetof(TouchPair, angle) == 12);
FL_STATIC_ASSERT(offsetof(TouchPair, known) == 16);
typedef struct VoiceNumber { int32_t value; int32_t words; } VoiceNumber; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(VoiceNumber) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(VoiceNumber) == 4);
FL_STATIC_ASSERT(offsetof(VoiceNumber, value) == 0);
FL_STATIC_ASSERT(offsetof(VoiceNumber, words) == 4);
typedef struct HandState { float pinch_strength; float grab_strength; float thumb; float index; float middle; float ring; float little; bool pinch; bool grab; bool point; } HandState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HandState) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(HandState) == 4);
FL_STATIC_ASSERT(offsetof(HandState, pinch_strength) == 0);
FL_STATIC_ASSERT(offsetof(HandState, grab_strength) == 4);
FL_STATIC_ASSERT(offsetof(HandState, thumb) == 8);
FL_STATIC_ASSERT(offsetof(HandState, index) == 12);
FL_STATIC_ASSERT(offsetof(HandState, middle) == 16);
FL_STATIC_ASSERT(offsetof(HandState, ring) == 20);
FL_STATIC_ASSERT(offsetof(HandState, little) == 24);
FL_STATIC_ASSERT(offsetof(HandState, pinch) == 28);
FL_STATIC_ASSERT(offsetof(HandState, grab) == 29);
FL_STATIC_ASSERT(offsetof(HandState, point) == 30);
typedef struct HandRules { float pinch_closed; float pinch_open; float curl_closed; float curl_open; float start; float stop; } HandRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HandRules) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(HandRules) == 4);
FL_STATIC_ASSERT(offsetof(HandRules, pinch_closed) == 0);
FL_STATIC_ASSERT(offsetof(HandRules, pinch_open) == 4);
FL_STATIC_ASSERT(offsetof(HandRules, curl_closed) == 8);
FL_STATIC_ASSERT(offsetof(HandRules, curl_open) == 12);
FL_STATIC_ASSERT(offsetof(HandRules, start) == 16);
FL_STATIC_ASSERT(offsetof(HandRules, stop) == 20);
typedef struct ChoiceSound { float cooldown; float chance; float pitch_low; float pitch_high; int32_t far; int32_t clips; int32_t g0; int32_t g1; int32_t g2; int32_t g3; MixDistance distance; bool loop; bool spatial; } ChoiceSound; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ChoiceSound) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(ChoiceSound) == 4);
FL_STATIC_ASSERT(offsetof(ChoiceSound, cooldown) == 0);
FL_STATIC_ASSERT(offsetof(ChoiceSound, chance) == 4);
FL_STATIC_ASSERT(offsetof(ChoiceSound, pitch_low) == 8);
FL_STATIC_ASSERT(offsetof(ChoiceSound, pitch_high) == 12);
FL_STATIC_ASSERT(offsetof(ChoiceSound, far) == 16);
FL_STATIC_ASSERT(offsetof(ChoiceSound, clips) == 20);
FL_STATIC_ASSERT(offsetof(ChoiceSound, g0) == 24);
FL_STATIC_ASSERT(offsetof(ChoiceSound, g1) == 28);
FL_STATIC_ASSERT(offsetof(ChoiceSound, g2) == 32);
FL_STATIC_ASSERT(offsetof(ChoiceSound, g3) == 36);
FL_STATIC_ASSERT(offsetof(ChoiceSound, distance) == 40);
FL_STATIC_ASSERT(offsetof(ChoiceSound, loop) == 64);
FL_STATIC_ASSERT(offsetof(ChoiceSound, spatial) == 65);
typedef struct ChoiceSpot { float x; float y; float z; float way; float open; bool field; } ChoiceSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ChoiceSpot) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ChoiceSpot) == 4);
FL_STATIC_ASSERT(offsetof(ChoiceSpot, x) == 0);
FL_STATIC_ASSERT(offsetof(ChoiceSpot, y) == 4);
FL_STATIC_ASSERT(offsetof(ChoiceSpot, z) == 8);
FL_STATIC_ASSERT(offsetof(ChoiceSpot, way) == 12);
FL_STATIC_ASSERT(offsetof(ChoiceSpot, open) == 16);
FL_STATIC_ASSERT(offsetof(ChoiceSpot, field) == 20);
typedef struct ChoiceMade { int64_t delay; float pitch; float far_pitch; int32_t variant; int32_t far_variant; bool plays; bool spatial; bool paired; } ChoiceMade; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ChoiceMade) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ChoiceMade) == 8);
FL_STATIC_ASSERT(offsetof(ChoiceMade, delay) == 0);
FL_STATIC_ASSERT(offsetof(ChoiceMade, pitch) == 8);
FL_STATIC_ASSERT(offsetof(ChoiceMade, far_pitch) == 12);
FL_STATIC_ASSERT(offsetof(ChoiceMade, variant) == 16);
FL_STATIC_ASSERT(offsetof(ChoiceMade, far_variant) == 20);
FL_STATIC_ASSERT(offsetof(ChoiceMade, plays) == 24);
FL_STATIC_ASSERT(offsetof(ChoiceMade, spatial) == 25);
FL_STATIC_ASSERT(offsetof(ChoiceMade, paired) == 26);
typedef struct ChoiceAsk { double time; ChoiceSpot spot; float speed; float pitch; int32_t sound; int32_t variant; int32_t rate; bool placed; bool own; } ChoiceAsk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ChoiceAsk) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(ChoiceAsk) == 8);
FL_STATIC_ASSERT(offsetof(ChoiceAsk, time) == 0);
FL_STATIC_ASSERT(offsetof(ChoiceAsk, spot) == 8);
FL_STATIC_ASSERT(offsetof(ChoiceAsk, speed) == 32);
FL_STATIC_ASSERT(offsetof(ChoiceAsk, pitch) == 36);
FL_STATIC_ASSERT(offsetof(ChoiceAsk, sound) == 40);
FL_STATIC_ASSERT(offsetof(ChoiceAsk, variant) == 44);
FL_STATIC_ASSERT(offsetof(ChoiceAsk, rate) == 48);
FL_STATIC_ASSERT(offsetof(ChoiceAsk, placed) == 52);
FL_STATIC_ASSERT(offsetof(ChoiceAsk, own) == 53);
typedef struct ChoiceMix { float master; int32_t headphones; bool muted; } ChoiceMix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ChoiceMix) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(ChoiceMix) == 4);
FL_STATIC_ASSERT(offsetof(ChoiceMix, master) == 0);
FL_STATIC_ASSERT(offsetof(ChoiceMix, headphones) == 4);
FL_STATIC_ASSERT(offsetof(ChoiceMix, muted) == 8);
typedef struct RigStep { float x; float z; float turn; int32_t snap; } RigStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigStep) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(RigStep) == 4);
FL_STATIC_ASSERT(offsetof(RigStep, x) == 0);
FL_STATIC_ASSERT(offsetof(RigStep, z) == 4);
FL_STATIC_ASSERT(offsetof(RigStep, turn) == 8);
FL_STATIC_ASSERT(offsetof(RigStep, snap) == 12);
typedef struct XrStand { float x; float y; float z; float qx; float qy; float qz; float qw; bool valid; } XrStand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(XrStand) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(XrStand) == 4);
FL_STATIC_ASSERT(offsetof(XrStand, x) == 0);
FL_STATIC_ASSERT(offsetof(XrStand, y) == 4);
FL_STATIC_ASSERT(offsetof(XrStand, z) == 8);
FL_STATIC_ASSERT(offsetof(XrStand, qx) == 12);
FL_STATIC_ASSERT(offsetof(XrStand, qy) == 16);
FL_STATIC_ASSERT(offsetof(XrStand, qz) == 20);
FL_STATIC_ASSERT(offsetof(XrStand, qw) == 24);
FL_STATIC_ASSERT(offsetof(XrStand, valid) == 28);
typedef struct RigDrive { float yaw; float x; float z; float vignette; bool armed; } RigDrive; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigDrive) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(RigDrive) == 4);
FL_STATIC_ASSERT(offsetof(RigDrive, yaw) == 0);
FL_STATIC_ASSERT(offsetof(RigDrive, x) == 4);
FL_STATIC_ASSERT(offsetof(RigDrive, z) == 8);
FL_STATIC_ASSERT(offsetof(RigDrive, vignette) == 12);
FL_STATIC_ASSERT(offsetof(RigDrive, armed) == 16);
typedef struct RigRules { float snap; float rearm; float dark_move; float dark_turn; float dark_fade; } RigRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigRules) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(RigRules) == 4);
FL_STATIC_ASSERT(offsetof(RigRules, snap) == 0);
FL_STATIC_ASSERT(offsetof(RigRules, rearm) == 4);
FL_STATIC_ASSERT(offsetof(RigRules, dark_move) == 8);
FL_STATIC_ASSERT(offsetof(RigRules, dark_turn) == 12);
FL_STATIC_ASSERT(offsetof(RigRules, dark_fade) == 16);
typedef struct RigStick { float move_x; float move_y; float turn; float speed; float smooth; float yaw; float seconds; int32_t mode; bool moves; bool turns; } RigStick; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigStick) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(RigStick) == 4);
FL_STATIC_ASSERT(offsetof(RigStick, move_x) == 0);
FL_STATIC_ASSERT(offsetof(RigStick, move_y) == 4);
FL_STATIC_ASSERT(offsetof(RigStick, turn) == 8);
FL_STATIC_ASSERT(offsetof(RigStick, speed) == 12);
FL_STATIC_ASSERT(offsetof(RigStick, smooth) == 16);
FL_STATIC_ASSERT(offsetof(RigStick, yaw) == 20);
FL_STATIC_ASSERT(offsetof(RigStick, seconds) == 24);
FL_STATIC_ASSERT(offsetof(RigStick, mode) == 28);
FL_STATIC_ASSERT(offsetof(RigStick, moves) == 32);
FL_STATIC_ASSERT(offsetof(RigStick, turns) == 33);
typedef struct XrMotion { float x; float y; float z; float wx; float wy; float wz; } XrMotion; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(XrMotion) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(XrMotion) == 4);
FL_STATIC_ASSERT(offsetof(XrMotion, x) == 0);
FL_STATIC_ASSERT(offsetof(XrMotion, y) == 4);
FL_STATIC_ASSERT(offsetof(XrMotion, z) == 8);
FL_STATIC_ASSERT(offsetof(XrMotion, wx) == 12);
FL_STATIC_ASSERT(offsetof(XrMotion, wy) == 16);
FL_STATIC_ASSERT(offsetof(XrMotion, wz) == 20);
typedef struct XrSample { double time; XrStand at; } XrSample; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(XrSample) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(XrSample) == 8);
FL_STATIC_ASSERT(offsetof(XrSample, time) == 0);
FL_STATIC_ASSERT(offsetof(XrSample, at) == 8);
typedef struct ArcRules { float launch; float gravity; float step; float slope; float most; float drop; int32_t count; } ArcRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ArcRules) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ArcRules) == 4);
FL_STATIC_ASSERT(offsetof(ArcRules, launch) == 0);
FL_STATIC_ASSERT(offsetof(ArcRules, gravity) == 4);
FL_STATIC_ASSERT(offsetof(ArcRules, step) == 8);
FL_STATIC_ASSERT(offsetof(ArcRules, slope) == 12);
FL_STATIC_ASSERT(offsetof(ArcRules, most) == 16);
FL_STATIC_ASSERT(offsetof(ArcRules, drop) == 20);
FL_STATIC_ASSERT(offsetof(ArcRules, count) == 24);
typedef struct ArcEnd { float x; float y; float z; int32_t status; } ArcEnd; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ArcEnd) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ArcEnd) == 4);
FL_STATIC_ASSERT(offsetof(ArcEnd, x) == 0);
FL_STATIC_ASSERT(offsetof(ArcEnd, y) == 4);
FL_STATIC_ASSERT(offsetof(ArcEnd, z) == 8);
FL_STATIC_ASSERT(offsetof(ArcEnd, status) == 12);
typedef struct PanelFrame { uint32_t index; uint32_t gen; float cx; float cy; float cz; float rx; float ry; float rz; float ux; float uy; float uz; float nx; float ny; float nz; float half_width; float half_height; float points_wide; float points_high; bool ray; bool poke; } PanelFrame; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PanelFrame) == 76);
FL_STATIC_ASSERT(FL_ALIGNOF(PanelFrame) == 4);
FL_STATIC_ASSERT(offsetof(PanelFrame, index) == 0);
FL_STATIC_ASSERT(offsetof(PanelFrame, gen) == 4);
FL_STATIC_ASSERT(offsetof(PanelFrame, cx) == 8);
FL_STATIC_ASSERT(offsetof(PanelFrame, cy) == 12);
FL_STATIC_ASSERT(offsetof(PanelFrame, cz) == 16);
FL_STATIC_ASSERT(offsetof(PanelFrame, rx) == 20);
FL_STATIC_ASSERT(offsetof(PanelFrame, ry) == 24);
FL_STATIC_ASSERT(offsetof(PanelFrame, rz) == 28);
FL_STATIC_ASSERT(offsetof(PanelFrame, ux) == 32);
FL_STATIC_ASSERT(offsetof(PanelFrame, uy) == 36);
FL_STATIC_ASSERT(offsetof(PanelFrame, uz) == 40);
FL_STATIC_ASSERT(offsetof(PanelFrame, nx) == 44);
FL_STATIC_ASSERT(offsetof(PanelFrame, ny) == 48);
FL_STATIC_ASSERT(offsetof(PanelFrame, nz) == 52);
FL_STATIC_ASSERT(offsetof(PanelFrame, half_width) == 56);
FL_STATIC_ASSERT(offsetof(PanelFrame, half_height) == 60);
FL_STATIC_ASSERT(offsetof(PanelFrame, points_wide) == 64);
FL_STATIC_ASSERT(offsetof(PanelFrame, points_high) == 68);
FL_STATIC_ASSERT(offsetof(PanelFrame, ray) == 72);
FL_STATIC_ASSERT(offsetof(PanelFrame, poke) == 73);
typedef struct PanelHit { uint32_t index; uint32_t gen; float distance; float u; float v; float x; float y; float px; float py; float pz; bool inside; } PanelHit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PanelHit) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(PanelHit) == 4);
FL_STATIC_ASSERT(offsetof(PanelHit, index) == 0);
FL_STATIC_ASSERT(offsetof(PanelHit, gen) == 4);
FL_STATIC_ASSERT(offsetof(PanelHit, distance) == 8);
FL_STATIC_ASSERT(offsetof(PanelHit, u) == 12);
FL_STATIC_ASSERT(offsetof(PanelHit, v) == 16);
FL_STATIC_ASSERT(offsetof(PanelHit, x) == 20);
FL_STATIC_ASSERT(offsetof(PanelHit, y) == 24);
FL_STATIC_ASSERT(offsetof(PanelHit, px) == 28);
FL_STATIC_ASSERT(offsetof(PanelHit, py) == 32);
FL_STATIC_ASSERT(offsetof(PanelHit, pz) == 36);
FL_STATIC_ASSERT(offsetof(PanelHit, inside) == 40);
typedef struct PanelHand { uint32_t index; uint32_t gen; int32_t mode; PanelHit hit; bool pressed; bool entered; bool began; } PanelHand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PanelHand) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(PanelHand) == 4);
FL_STATIC_ASSERT(offsetof(PanelHand, index) == 0);
FL_STATIC_ASSERT(offsetof(PanelHand, gen) == 4);
FL_STATIC_ASSERT(offsetof(PanelHand, mode) == 8);
FL_STATIC_ASSERT(offsetof(PanelHand, hit) == 12);
FL_STATIC_ASSERT(offsetof(PanelHand, pressed) == 56);
FL_STATIC_ASSERT(offsetof(PanelHand, entered) == 57);
FL_STATIC_ASSERT(offsetof(PanelHand, began) == 58);
typedef struct PanelRules { float ray; float hover; float press; float release; float behind; } PanelRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PanelRules) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(PanelRules) == 4);
FL_STATIC_ASSERT(offsetof(PanelRules, ray) == 0);
FL_STATIC_ASSERT(offsetof(PanelRules, hover) == 4);
FL_STATIC_ASSERT(offsetof(PanelRules, press) == 8);
FL_STATIC_ASSERT(offsetof(PanelRules, release) == 12);
FL_STATIC_ASSERT(offsetof(PanelRules, behind) == 16);
typedef struct PanelEvent { uint32_t index; uint32_t gen; float x; float y; int32_t kind; } PanelEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PanelEvent) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(PanelEvent) == 4);
FL_STATIC_ASSERT(offsetof(PanelEvent, index) == 0);
FL_STATIC_ASSERT(offsetof(PanelEvent, gen) == 4);
FL_STATIC_ASSERT(offsetof(PanelEvent, x) == 8);
FL_STATIC_ASSERT(offsetof(PanelEvent, y) == 12);
FL_STATIC_ASSERT(offsetof(PanelEvent, kind) == 16);
typedef struct Three__1945 { Fix x; Fix y; Fix z; } Three__1945; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Three__1945) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Three__1945) == 8);
FL_STATIC_ASSERT(offsetof(Three__1945, x) == 0);
FL_STATIC_ASSERT(offsetof(Three__1945, y) == 8);
FL_STATIC_ASSERT(offsetof(Three__1945, z) == 16);
typedef struct Three__1947 { Float x; Float y; Float z; } Three__1947; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Three__1947) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Three__1947) == 8);
FL_STATIC_ASSERT(offsetof(Three__1947, x) == 0);
FL_STATIC_ASSERT(offsetof(Three__1947, y) == 8);
FL_STATIC_ASSERT(offsetof(Three__1947, z) == 16);
typedef struct ArSheet { uint64_t id; uint64_t into; XrStand at; float wide; float deep; int32_t sort; int32_t seen; int32_t first; int32_t count; } ArSheet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ArSheet) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(ArSheet) == 8);
FL_STATIC_ASSERT(offsetof(ArSheet, id) == 0);
FL_STATIC_ASSERT(offsetof(ArSheet, into) == 8);
FL_STATIC_ASSERT(offsetof(ArSheet, at) == 16);
FL_STATIC_ASSERT(offsetof(ArSheet, wide) == 48);
FL_STATIC_ASSERT(offsetof(ArSheet, deep) == 52);
FL_STATIC_ASSERT(offsetof(ArSheet, sort) == 56);
FL_STATIC_ASSERT(offsetof(ArSheet, seen) == 60);
FL_STATIC_ASSERT(offsetof(ArSheet, first) == 64);
FL_STATIC_ASSERT(offsetof(ArSheet, count) == 68);
typedef struct ArTouch { XrStand at; float far; int32_t sheet; } ArTouch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ArTouch) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ArTouch) == 4);
FL_STATIC_ASSERT(offsetof(ArTouch, at) == 0);
FL_STATIC_ASSERT(offsetof(ArTouch, far) == 32);
FL_STATIC_ASSERT(offsetof(ArTouch, sheet) == 36);
typedef struct ArPin { uint64_t id; XrStand at; int32_t seen; bool fresh; } ArPin; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ArPin) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(ArPin) == 8);
FL_STATIC_ASSERT(offsetof(ArPin, id) == 0);
FL_STATIC_ASSERT(offsetof(ArPin, at) == 8);
FL_STATIC_ASSERT(offsetof(ArPin, seen) == 40);
FL_STATIC_ASSERT(offsetof(ArPin, fresh) == 44);
typedef struct ArSpot { float x; float y; float z; float yaw; } ArSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ArSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ArSpot) == 4);
FL_STATIC_ASSERT(offsetof(ArSpot, x) == 0);
FL_STATIC_ASSERT(offsetof(ArSpot, y) == 4);
FL_STATIC_ASSERT(offsetof(ArSpot, z) == 8);
FL_STATIC_ASSERT(offsetof(ArSpot, yaw) == 12);
typedef struct ArGlow { float power; float red; float green; float blue; float x; float y; float z; bool valid; } ArGlow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ArGlow) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ArGlow) == 4);
FL_STATIC_ASSERT(offsetof(ArGlow, power) == 0);
FL_STATIC_ASSERT(offsetof(ArGlow, red) == 4);
FL_STATIC_ASSERT(offsetof(ArGlow, green) == 8);
FL_STATIC_ASSERT(offsetof(ArGlow, blue) == 12);
FL_STATIC_ASSERT(offsetof(ArGlow, x) == 16);
FL_STATIC_ASSERT(offsetof(ArGlow, y) == 20);
FL_STATIC_ASSERT(offsetof(ArGlow, z) == 24);
FL_STATIC_ASSERT(offsetof(ArGlow, valid) == 28);
typedef struct ArMap { float a; float b; float c; float d; float tx; float ty; } ArMap; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ArMap) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ArMap) == 4);
FL_STATIC_ASSERT(offsetof(ArMap, a) == 0);
FL_STATIC_ASSERT(offsetof(ArMap, b) == 4);
FL_STATIC_ASSERT(offsetof(ArMap, c) == 8);
FL_STATIC_ASSERT(offsetof(ArMap, d) == 12);
FL_STATIC_ASSERT(offsetof(ArMap, tx) == 16);
FL_STATIC_ASSERT(offsetof(ArMap, ty) == 20);
typedef struct ArSight { float left; float right; float down; float up; bool valid; } ArSight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ArSight) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(ArSight) == 4);
FL_STATIC_ASSERT(offsetof(ArSight, left) == 0);
FL_STATIC_ASSERT(offsetof(ArSight, right) == 4);
FL_STATIC_ASSERT(offsetof(ArSight, down) == 8);
FL_STATIC_ASSERT(offsetof(ArSight, up) == 12);
FL_STATIC_ASSERT(offsetof(ArSight, valid) == 16);
typedef struct ProbeCount { int32_t floors; int32_t walls; int32_t seen; int32_t pins; int32_t wide; int32_t high; } ProbeCount; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ProbeCount) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ProbeCount) == 4);
FL_STATIC_ASSERT(offsetof(ProbeCount, floors) == 0);
FL_STATIC_ASSERT(offsetof(ProbeCount, walls) == 4);
FL_STATIC_ASSERT(offsetof(ProbeCount, seen) == 8);
FL_STATIC_ASSERT(offsetof(ProbeCount, pins) == 12);
FL_STATIC_ASSERT(offsetof(ProbeCount, wide) == 16);
FL_STATIC_ASSERT(offsetof(ProbeCount, high) == 20);
typedef struct XrWebFrame { double time; ArGlow light; int32_t kind; int32_t seen; int32_t rays; int32_t sheets; int32_t points; int32_t held; int32_t hands; int32_t tracked; bool good; bool room; } XrWebFrame; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(XrWebFrame) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(XrWebFrame) == 8);
FL_STATIC_ASSERT(offsetof(XrWebFrame, time) == 0);
FL_STATIC_ASSERT(offsetof(XrWebFrame, light) == 8);
FL_STATIC_ASSERT(offsetof(XrWebFrame, kind) == 40);
FL_STATIC_ASSERT(offsetof(XrWebFrame, seen) == 44);
FL_STATIC_ASSERT(offsetof(XrWebFrame, rays) == 48);
FL_STATIC_ASSERT(offsetof(XrWebFrame, sheets) == 52);
FL_STATIC_ASSERT(offsetof(XrWebFrame, points) == 56);
FL_STATIC_ASSERT(offsetof(XrWebFrame, held) == 60);
FL_STATIC_ASSERT(offsetof(XrWebFrame, hands) == 64);
FL_STATIC_ASSERT(offsetof(XrWebFrame, tracked) == 68);
FL_STATIC_ASSERT(offsetof(XrWebFrame, good) == 72);
FL_STATIC_ASSERT(offsetof(XrWebFrame, room) == 73);
typedef struct XrKnot { XrStand at; float radius; } XrKnot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(XrKnot) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(XrKnot) == 4);
FL_STATIC_ASSERT(offsetof(XrKnot, at) == 0);
FL_STATIC_ASSERT(offsetof(XrKnot, radius) == 32);
typedef struct ScreenRay { XrStand ray; bool pressed; } ScreenRay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenRay) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenRay) == 4);
FL_STATIC_ASSERT(offsetof(ScreenRay, ray) == 0);
FL_STATIC_ASSERT(offsetof(ScreenRay, pressed) == 32);
typedef struct WebView { XrStand eye; int32_t x; int32_t y; int32_t wide; int32_t high; float left; float right; float down; float up; } WebView; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WebView) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(WebView) == 4);
FL_STATIC_ASSERT(offsetof(WebView, eye) == 0);
FL_STATIC_ASSERT(offsetof(WebView, x) == 32);
FL_STATIC_ASSERT(offsetof(WebView, y) == 36);
FL_STATIC_ASSERT(offsetof(WebView, wide) == 40);
FL_STATIC_ASSERT(offsetof(WebView, high) == 44);
FL_STATIC_ASSERT(offsetof(WebView, left) == 48);
FL_STATIC_ASSERT(offsetof(WebView, right) == 52);
FL_STATIC_ASSERT(offsetof(WebView, down) == 56);
FL_STATIC_ASSERT(offsetof(WebView, up) == 60);
typedef struct HandBuzz { int64_t nanos; float strength; float pitch; } HandBuzz; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HandBuzz) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HandBuzz) == 8);
FL_STATIC_ASSERT(offsetof(HandBuzz, nanos) == 0);
FL_STATIC_ASSERT(offsetof(HandBuzz, strength) == 8);
FL_STATIC_ASSERT(offsetof(HandBuzz, pitch) == 12);
#ifndef FLEDGE_vec2
#define FLEDGE_vec2
typedef struct vec2 { float x; float y; } vec2; /* fields: largest first, as Fledge keeps them */
#endif
FL_STATIC_ASSERT(sizeof(vec2) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(vec2) == 4);
FL_STATIC_ASSERT(offsetof(vec2, x) == 0);
FL_STATIC_ASSERT(offsetof(vec2, y) == 4);
typedef struct PlugPart { int32_t kind; int32_t at; int32_t size; int32_t count; } PlugPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlugPart) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlugPart) == 4);
FL_STATIC_ASSERT(offsetof(PlugPart, kind) == 0);
FL_STATIC_ASSERT(offsetof(PlugPart, at) == 4);
FL_STATIC_ASSERT(offsetof(PlugPart, size) == 8);
FL_STATIC_ASSERT(offsetof(PlugPart, count) == 12);
typedef struct WindowPlan { int32_t width; int32_t height; int32_t min_width; int32_t min_height; int32_t mode; bool resizable; bool keep_aspect; bool allow_fullscreen; } WindowPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WindowPlan) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(WindowPlan) == 4);
FL_STATIC_ASSERT(offsetof(WindowPlan, width) == 0);
FL_STATIC_ASSERT(offsetof(WindowPlan, height) == 4);
FL_STATIC_ASSERT(offsetof(WindowPlan, min_width) == 8);
FL_STATIC_ASSERT(offsetof(WindowPlan, min_height) == 12);
FL_STATIC_ASSERT(offsetof(WindowPlan, mode) == 16);
FL_STATIC_ASSERT(offsetof(WindowPlan, resizable) == 20);
FL_STATIC_ASSERT(offsetof(WindowPlan, keep_aspect) == 21);
FL_STATIC_ASSERT(offsetof(WindowPlan, allow_fullscreen) == 22);
typedef struct HeldTouch { int32_t id; float x; float y; } HeldTouch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeldTouch) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(HeldTouch) == 4);
FL_STATIC_ASSERT(offsetof(HeldTouch, id) == 0);
FL_STATIC_ASSERT(offsetof(HeldTouch, x) == 4);
FL_STATIC_ASSERT(offsetof(HeldTouch, y) == 8);
typedef struct SimHeadset { double time; float x; float y; float z; float left_x; float left_y; float left_z; float right_x; float right_y; float right_z; float yaw; float pitch; int32_t active; bool bare; } SimHeadset; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SimHeadset) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(SimHeadset) == 8);
FL_STATIC_ASSERT(offsetof(SimHeadset, time) == 0);
FL_STATIC_ASSERT(offsetof(SimHeadset, x) == 8);
FL_STATIC_ASSERT(offsetof(SimHeadset, y) == 12);
FL_STATIC_ASSERT(offsetof(SimHeadset, z) == 16);
FL_STATIC_ASSERT(offsetof(SimHeadset, left_x) == 20);
FL_STATIC_ASSERT(offsetof(SimHeadset, left_y) == 24);
FL_STATIC_ASSERT(offsetof(SimHeadset, left_z) == 28);
FL_STATIC_ASSERT(offsetof(SimHeadset, right_x) == 32);
FL_STATIC_ASSERT(offsetof(SimHeadset, right_y) == 36);
FL_STATIC_ASSERT(offsetof(SimHeadset, right_z) == 40);
FL_STATIC_ASSERT(offsetof(SimHeadset, yaw) == 44);
FL_STATIC_ASSERT(offsetof(SimHeadset, pitch) == 48);
FL_STATIC_ASSERT(offsetof(SimHeadset, active) == 52);
FL_STATIC_ASSERT(offsetof(SimHeadset, bare) == 56);
typedef struct SimKeys { float seconds; float move_x; float move_y; float move_z; float hand_x; float hand_y; float hand_z; float look_x; float look_y; float stick_x; float stick_y; int32_t next_hand; int32_t other_kind; bool looks; bool trigger; bool grip; bool point; bool primary; bool secondary; bool menu; } SimKeys; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SimKeys) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(SimKeys) == 4);
FL_STATIC_ASSERT(offsetof(SimKeys, seconds) == 0);
FL_STATIC_ASSERT(offsetof(SimKeys, move_x) == 4);
FL_STATIC_ASSERT(offsetof(SimKeys, move_y) == 8);
FL_STATIC_ASSERT(offsetof(SimKeys, move_z) == 12);
FL_STATIC_ASSERT(offsetof(SimKeys, hand_x) == 16);
FL_STATIC_ASSERT(offsetof(SimKeys, hand_y) == 20);
FL_STATIC_ASSERT(offsetof(SimKeys, hand_z) == 24);
FL_STATIC_ASSERT(offsetof(SimKeys, look_x) == 28);
FL_STATIC_ASSERT(offsetof(SimKeys, look_y) == 32);
FL_STATIC_ASSERT(offsetof(SimKeys, stick_x) == 36);
FL_STATIC_ASSERT(offsetof(SimKeys, stick_y) == 40);
FL_STATIC_ASSERT(offsetof(SimKeys, next_hand) == 44);
FL_STATIC_ASSERT(offsetof(SimKeys, other_kind) == 48);
FL_STATIC_ASSERT(offsetof(SimKeys, looks) == 52);
FL_STATIC_ASSERT(offsetof(SimKeys, trigger) == 53);
FL_STATIC_ASSERT(offsetof(SimKeys, grip) == 54);
FL_STATIC_ASSERT(offsetof(SimKeys, point) == 55);
FL_STATIC_ASSERT(offsetof(SimKeys, primary) == 56);
FL_STATIC_ASSERT(offsetof(SimKeys, secondary) == 57);
FL_STATIC_ASSERT(offsetof(SimKeys, menu) == 58);
typedef struct SimRules { float eyes; float walk; float reach; float look; } SimRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SimRules) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SimRules) == 4);
FL_STATIC_ASSERT(offsetof(SimRules, eyes) == 0);
FL_STATIC_ASSERT(offsetof(SimRules, walk) == 4);
FL_STATIC_ASSERT(offsetof(SimRules, reach) == 8);
FL_STATIC_ASSERT(offsetof(SimRules, look) == 12);
typedef struct FromYuv { int32_t black; int32_t light; int32_t rv; int32_t gu; int32_t gv; int32_t bu; } FromYuv; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FromYuv) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(FromYuv) == 4);
FL_STATIC_ASSERT(offsetof(FromYuv, black) == 0);
FL_STATIC_ASSERT(offsetof(FromYuv, light) == 4);
FL_STATIC_ASSERT(offsetof(FromYuv, rv) == 8);
FL_STATIC_ASSERT(offsetof(FromYuv, gu) == 12);
FL_STATIC_ASSERT(offsetof(FromYuv, gv) == 16);
FL_STATIC_ASSERT(offsetof(FromYuv, bu) == 20);
typedef struct ToYuv { int32_t yr; int32_t yg; int32_t yb; int32_t black; int32_t ur; int32_t ug; int32_t ub; int32_t vr; int32_t vg; int32_t vb; } ToYuv; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ToYuv) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ToYuv) == 4);
FL_STATIC_ASSERT(offsetof(ToYuv, yr) == 0);
FL_STATIC_ASSERT(offsetof(ToYuv, yg) == 4);
FL_STATIC_ASSERT(offsetof(ToYuv, yb) == 8);
FL_STATIC_ASSERT(offsetof(ToYuv, black) == 12);
FL_STATIC_ASSERT(offsetof(ToYuv, ur) == 16);
FL_STATIC_ASSERT(offsetof(ToYuv, ug) == 20);
FL_STATIC_ASSERT(offsetof(ToYuv, ub) == 24);
FL_STATIC_ASSERT(offsetof(ToYuv, vr) == 28);
FL_STATIC_ASSERT(offsetof(ToYuv, vg) == 32);
FL_STATIC_ASSERT(offsetof(ToYuv, vb) == 36);
typedef struct MediaTime { int64_t duration; int64_t position; int32_t rate; int32_t loops; bool playing; bool loop; bool ended; } MediaTime; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MediaTime) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(MediaTime) == 8);
FL_STATIC_ASSERT(offsetof(MediaTime, duration) == 0);
FL_STATIC_ASSERT(offsetof(MediaTime, position) == 8);
FL_STATIC_ASSERT(offsetof(MediaTime, rate) == 16);
FL_STATIC_ASSERT(offsetof(MediaTime, loops) == 20);
FL_STATIC_ASSERT(offsetof(MediaTime, playing) == 24);
FL_STATIC_ASSERT(offsetof(MediaTime, loop) == 25);
FL_STATIC_ASSERT(offsetof(MediaTime, ended) == 26);
typedef struct FramePick { int32_t index; int32_t dropped; bool starving; } FramePick; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FramePick) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(FramePick) == 4);
FL_STATIC_ASSERT(offsetof(FramePick, index) == 0);
FL_STATIC_ASSERT(offsetof(FramePick, dropped) == 4);
FL_STATIC_ASSERT(offsetof(FramePick, starving) == 8);
typedef struct VideoVoice { int64_t stood; int64_t heard; float time; int32_t loops; bool seeking; } VideoVoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(VideoVoice) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(VideoVoice) == 8);
FL_STATIC_ASSERT(offsetof(VideoVoice, stood) == 0);
FL_STATIC_ASSERT(offsetof(VideoVoice, heard) == 8);
FL_STATIC_ASSERT(offsetof(VideoVoice, time) == 16);
FL_STATIC_ASSERT(offsetof(VideoVoice, loops) == 20);
FL_STATIC_ASSERT(offsetof(VideoVoice, seeking) == 24);
typedef struct CameraWay { int32_t width; int32_t height; int32_t fps; int32_t rank; } CameraWay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CameraWay) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(CameraWay) == 4);
FL_STATIC_ASSERT(offsetof(CameraWay, width) == 0);
FL_STATIC_ASSERT(offsetof(CameraWay, height) == 4);
FL_STATIC_ASSERT(offsetof(CameraWay, fps) == 8);
FL_STATIC_ASSERT(offsetof(CameraWay, rank) == 12);
typedef struct ClipSize { int32_t width; int32_t height; int32_t halvings; } ClipSize; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClipSize) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(ClipSize) == 4);
FL_STATIC_ASSERT(offsetof(ClipSize, width) == 0);
FL_STATIC_ASSERT(offsetof(ClipSize, height) == 4);
FL_STATIC_ASSERT(offsetof(ClipSize, halvings) == 8);
typedef struct ClipPace { int64_t last; int64_t lost_end; int64_t missed; int64_t lost; bool taken; } ClipPace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClipPace) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ClipPace) == 8);
FL_STATIC_ASSERT(offsetof(ClipPace, last) == 0);
FL_STATIC_ASSERT(offsetof(ClipPace, lost_end) == 8);
FL_STATIC_ASSERT(offsetof(ClipPace, missed) == 16);
FL_STATIC_ASSERT(offsetof(ClipPace, lost) == 24);
FL_STATIC_ASSERT(offsetof(ClipPace, taken) == 32);
typedef struct ClipCut { int64_t lasting; int32_t pictures; int32_t sounds; } ClipCut; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClipCut) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ClipCut) == 8);
FL_STATIC_ASSERT(offsetof(ClipCut, lasting) == 0);
FL_STATIC_ASSERT(offsetof(ClipCut, pictures) == 8);
FL_STATIC_ASSERT(offsetof(ClipCut, sounds) == 12);
typedef struct ClipPicture { int64_t dts; int64_t shift; bool sync; } ClipPicture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClipPicture) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ClipPicture) == 8);
FL_STATIC_ASSERT(offsetof(ClipPicture, dts) == 0);
FL_STATIC_ASSERT(offsetof(ClipPicture, shift) == 8);
FL_STATIC_ASSERT(offsetof(ClipPicture, sync) == 16);
typedef struct ClipSound { int64_t start; int64_t frames; } ClipSound; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClipSound) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ClipSound) == 8);
FL_STATIC_ASSERT(offsetof(ClipSound, start) == 0);
FL_STATIC_ASSERT(offsetof(ClipSound, frames) == 8);
typedef struct ClipPlan { int64_t lasting; int64_t priming; int32_t pictures; int32_t sounds; } ClipPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClipPlan) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ClipPlan) == 8);
FL_STATIC_ASSERT(offsetof(ClipPlan, lasting) == 0);
FL_STATIC_ASSERT(offsetof(ClipPlan, priming) == 8);
FL_STATIC_ASSERT(offsetof(ClipPlan, pictures) == 16);
FL_STATIC_ASSERT(offsetof(ClipPlan, sounds) == 20);
typedef struct ClipEntry { int64_t skip; int64_t dts; int64_t duration; int32_t piece; } ClipEntry; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClipEntry) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ClipEntry) == 8);
FL_STATIC_ASSERT(offsetof(ClipEntry, skip) == 0);
FL_STATIC_ASSERT(offsetof(ClipEntry, dts) == 8);
FL_STATIC_ASSERT(offsetof(ClipEntry, duration) == 16);
FL_STATIC_ASSERT(offsetof(ClipEntry, piece) == 24);
typedef struct HeadTable { int32_t allowed; int32_t most; int32_t size; int32_t first; int32_t last; bool broken; } HeadTable; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeadTable) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(HeadTable) == 4);
FL_STATIC_ASSERT(offsetof(HeadTable, allowed) == 0);
FL_STATIC_ASSERT(offsetof(HeadTable, most) == 4);
FL_STATIC_ASSERT(offsetof(HeadTable, size) == 8);
FL_STATIC_ASSERT(offsetof(HeadTable, first) == 12);
FL_STATIC_ASSERT(offsetof(HeadTable, last) == 16);
FL_STATIC_ASSERT(offsetof(HeadTable, broken) == 20);
typedef struct HeadKept { int32_t at; int32_t name; int32_t value; } HeadKept; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeadKept) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(HeadKept) == 4);
FL_STATIC_ASSERT(offsetof(HeadKept, at) == 0);
FL_STATIC_ASSERT(offsetof(HeadKept, name) == 4);
FL_STATIC_ASSERT(offsetof(HeadKept, value) == 8);
typedef struct LinkState { int64_t window; int64_t first_window; int64_t taken; int64_t next; int64_t last; int64_t most_open; int64_t reading; int32_t most_frame; int32_t open; int32_t heads; bool client; bool greeted; bool heads_last; bool leaving; } LinkState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LinkState) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(LinkState) == 8);
FL_STATIC_ASSERT(offsetof(LinkState, window) == 0);
FL_STATIC_ASSERT(offsetof(LinkState, first_window) == 8);
FL_STATIC_ASSERT(offsetof(LinkState, taken) == 16);
FL_STATIC_ASSERT(offsetof(LinkState, next) == 24);
FL_STATIC_ASSERT(offsetof(LinkState, last) == 32);
FL_STATIC_ASSERT(offsetof(LinkState, most_open) == 40);
FL_STATIC_ASSERT(offsetof(LinkState, reading) == 48);
FL_STATIC_ASSERT(offsetof(LinkState, most_frame) == 56);
FL_STATIC_ASSERT(offsetof(LinkState, open) == 60);
FL_STATIC_ASSERT(offsetof(LinkState, heads) == 64);
FL_STATIC_ASSERT(offsetof(LinkState, client) == 68);
FL_STATIC_ASSERT(offsetof(LinkState, greeted) == 69);
FL_STATIC_ASSERT(offsetof(LinkState, heads_last) == 70);
FL_STATIC_ASSERT(offsetof(LinkState, leaving) == 71);
typedef struct LinkStep { int64_t id; int64_t code; int32_t start; int32_t size; int32_t used; int32_t said; LinkEvent event; bool last; bool known; } LinkStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LinkStep) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(LinkStep) == 8);
FL_STATIC_ASSERT(offsetof(LinkStep, id) == 0);
FL_STATIC_ASSERT(offsetof(LinkStep, code) == 8);
FL_STATIC_ASSERT(offsetof(LinkStep, start) == 16);
FL_STATIC_ASSERT(offsetof(LinkStep, size) == 20);
FL_STATIC_ASSERT(offsetof(LinkStep, used) == 24);
FL_STATIC_ASSERT(offsetof(LinkStep, said) == 28);
FL_STATIC_ASSERT(offsetof(LinkStep, event) == 32);
FL_STATIC_ASSERT(offsetof(LinkStep, last) == 33);
FL_STATIC_ASSERT(offsetof(LinkStep, known) == 34);
typedef struct LinkStream { int64_t id; int64_t window; int64_t taken; int64_t waits; bool ends; bool said_all; bool heard_all; } LinkStream; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LinkStream) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(LinkStream) == 8);
FL_STATIC_ASSERT(offsetof(LinkStream, id) == 0);
FL_STATIC_ASSERT(offsetof(LinkStream, window) == 8);
FL_STATIC_ASSERT(offsetof(LinkStream, taken) == 16);
FL_STATIC_ASSERT(offsetof(LinkStream, waits) == 24);
FL_STATIC_ASSERT(offsetof(LinkStream, ends) == 32);
FL_STATIC_ASSERT(offsetof(LinkStream, said_all) == 33);
FL_STATIC_ASSERT(offsetof(LinkStream, heard_all) == 34);
typedef struct LinkCut { int64_t id; int32_t size; bool last; } LinkCut; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LinkCut) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(LinkCut) == 8);
FL_STATIC_ASSERT(offsetof(LinkCut, id) == 0);
FL_STATIC_ASSERT(offsetof(LinkCut, size) == 8);
FL_STATIC_ASSERT(offsetof(LinkCut, last) == 12);
typedef struct HeadLine { int32_t name; int32_t name_size; int32_t value; int32_t value_size; } HeadLine; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeadLine) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HeadLine) == 4);
FL_STATIC_ASSERT(offsetof(HeadLine, name) == 0);
FL_STATIC_ASSERT(offsetof(HeadLine, name_size) == 4);
FL_STATIC_ASSERT(offsetof(HeadLine, value) == 8);
FL_STATIC_ASSERT(offsetof(HeadLine, value_size) == 12);
typedef struct Piece { int32_t start; int32_t size; PieceKind kind; } Piece; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Piece) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Piece) == 4);
FL_STATIC_ASSERT(offsetof(Piece, start) == 0);
FL_STATIC_ASSERT(offsetof(Piece, size) == 4);
FL_STATIC_ASSERT(offsetof(Piece, kind) == 8);
typedef struct HttpRead { int64_t rest; int32_t status; HttpStage stage; bool answer; bool keep; bool gap; } HttpRead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HttpRead) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HttpRead) == 8);
FL_STATIC_ASSERT(offsetof(HttpRead, rest) == 0);
FL_STATIC_ASSERT(offsetof(HttpRead, status) == 8);
FL_STATIC_ASSERT(offsetof(HttpRead, stage) == 12);
FL_STATIC_ASSERT(offsetof(HttpRead, answer) == 13);
FL_STATIC_ASSERT(offsetof(HttpRead, keep) == 14);
FL_STATIC_ASSERT(offsetof(HttpRead, gap) == 15);
typedef struct HttpTake { int32_t start; int32_t size; int32_t used; int32_t fault; } HttpTake; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HttpTake) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HttpTake) == 4);
FL_STATIC_ASSERT(offsetof(HttpTake, start) == 0);
FL_STATIC_ASSERT(offsetof(HttpTake, size) == 4);
FL_STATIC_ASSERT(offsetof(HttpTake, used) == 8);
FL_STATIC_ASSERT(offsetof(HttpTake, fault) == 12);
typedef struct ChatSettings { int32_t mode; int32_t channel; int32_t volume; int32_t denoise_db; int32_t sensitivity; int32_t bitrate; int32_t duck; bool denoise; bool loudness; } ChatSettings; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ChatSettings) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ChatSettings) == 4);
FL_STATIC_ASSERT(offsetof(ChatSettings, mode) == 0);
FL_STATIC_ASSERT(offsetof(ChatSettings, channel) == 4);
FL_STATIC_ASSERT(offsetof(ChatSettings, volume) == 8);
FL_STATIC_ASSERT(offsetof(ChatSettings, denoise_db) == 12);
FL_STATIC_ASSERT(offsetof(ChatSettings, sensitivity) == 16);
FL_STATIC_ASSERT(offsetof(ChatSettings, bitrate) == 20);
FL_STATIC_ASSERT(offsetof(ChatSettings, duck) == 24);
FL_STATIC_ASSERT(offsetof(ChatSettings, denoise) == 28);
FL_STATIC_ASSERT(offsetof(ChatSettings, loudness) == 29);
typedef struct ChatVolume { int64_t id; int32_t percent; } ChatVolume; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ChatVolume) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ChatVolume) == 8);
FL_STATIC_ASSERT(offsetof(ChatVolume, id) == 0);
FL_STATIC_ASSERT(offsetof(ChatVolume, percent) == 8);
typedef struct CityThing { int64_t x; int64_t z; int64_t hp; int64_t most; double face_x; double face_z; int32_t id; int32_t kind; int32_t owner; int32_t flags; } CityThing; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityThing) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(CityThing) == 8);
FL_STATIC_ASSERT(offsetof(CityThing, x) == 0);
FL_STATIC_ASSERT(offsetof(CityThing, z) == 8);
FL_STATIC_ASSERT(offsetof(CityThing, hp) == 16);
FL_STATIC_ASSERT(offsetof(CityThing, most) == 24);
FL_STATIC_ASSERT(offsetof(CityThing, face_x) == 32);
FL_STATIC_ASSERT(offsetof(CityThing, face_z) == 40);
FL_STATIC_ASSERT(offsetof(CityThing, id) == 48);
FL_STATIC_ASSERT(offsetof(CityThing, kind) == 52);
FL_STATIC_ASSERT(offsetof(CityThing, owner) == 56);
FL_STATIC_ASSERT(offsetof(CityThing, flags) == 60);
typedef struct CityBook { uint64_t what; int32_t rest; int32_t seen; int32_t changed; bool moving; } CityBook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityBook) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(CityBook) == 8);
FL_STATIC_ASSERT(offsetof(CityBook, what) == 0);
FL_STATIC_ASSERT(offsetof(CityBook, rest) == 8);
FL_STATIC_ASSERT(offsetof(CityBook, seen) == 12);
FL_STATIC_ASSERT(offsetof(CityBook, changed) == 16);
FL_STATIC_ASSERT(offsetof(CityBook, moving) == 20);
typedef struct CityState { uint64_t what; int64_t x; int64_t z; int32_t id; int32_t rest; bool moving; } CityState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityState) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(CityState) == 8);
FL_STATIC_ASSERT(offsetof(CityState, what) == 0);
FL_STATIC_ASSERT(offsetof(CityState, x) == 8);
FL_STATIC_ASSERT(offsetof(CityState, z) == 16);
FL_STATIC_ASSERT(offsetof(CityState, id) == 24);
FL_STATIC_ASSERT(offsetof(CityState, rest) == 28);
FL_STATIC_ASSERT(offsetof(CityState, moving) == 32);
typedef struct CityTold { uint64_t what; int32_t id; int32_t rest; int32_t sent; int32_t stands; } CityTold; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityTold) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(CityTold) == 8);
FL_STATIC_ASSERT(offsetof(CityTold, what) == 0);
FL_STATIC_ASSERT(offsetof(CityTold, id) == 8);
FL_STATIC_ASSERT(offsetof(CityTold, rest) == 12);
FL_STATIC_ASSERT(offsetof(CityTold, sent) == 16);
FL_STATIC_ASSERT(offsetof(CityTold, stands) == 20);
typedef struct CityShot { int64_t x; int64_t y; int64_t z; int32_t id; int32_t source; } CityShot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityShot) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(CityShot) == 8);
FL_STATIC_ASSERT(offsetof(CityShot, x) == 0);
FL_STATIC_ASSERT(offsetof(CityShot, y) == 8);
FL_STATIC_ASSERT(offsetof(CityShot, z) == 16);
FL_STATIC_ASSERT(offsetof(CityShot, id) == 24);
FL_STATIC_ASSERT(offsetof(CityShot, source) == 28);
typedef struct CityEye { int64_t x; int64_t z; int32_t id; int32_t radius; int32_t tick; int32_t keep; int32_t most; int32_t told; int32_t room; int32_t units; int32_t stood; int32_t packets; } CityEye; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityEye) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(CityEye) == 8);
FL_STATIC_ASSERT(offsetof(CityEye, x) == 0);
FL_STATIC_ASSERT(offsetof(CityEye, z) == 8);
FL_STATIC_ASSERT(offsetof(CityEye, id) == 16);
FL_STATIC_ASSERT(offsetof(CityEye, radius) == 20);
FL_STATIC_ASSERT(offsetof(CityEye, tick) == 24);
FL_STATIC_ASSERT(offsetof(CityEye, keep) == 28);
FL_STATIC_ASSERT(offsetof(CityEye, most) == 32);
FL_STATIC_ASSERT(offsetof(CityEye, told) == 36);
FL_STATIC_ASSERT(offsetof(CityEye, room) == 40);
FL_STATIC_ASSERT(offsetof(CityEye, units) == 44);
FL_STATIC_ASSERT(offsetof(CityEye, stood) == 48);
FL_STATIC_ASSERT(offsetof(CityEye, packets) == 52);
typedef struct CityNews { int64_t value; int64_t key; int64_t lasts; int32_t kind; int32_t player; int32_t a; int32_t b; int32_t x; int32_t z; int32_t flags; int32_t resource; int32_t subject; int32_t owner; int32_t from_x; int32_t from_z; int32_t load; int32_t text; int32_t letters; int32_t style; bool jumps; } CityNews; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityNews) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(CityNews) == 8);
FL_STATIC_ASSERT(offsetof(CityNews, value) == 0);
FL_STATIC_ASSERT(offsetof(CityNews, key) == 8);
FL_STATIC_ASSERT(offsetof(CityNews, lasts) == 16);
FL_STATIC_ASSERT(offsetof(CityNews, kind) == 24);
FL_STATIC_ASSERT(offsetof(CityNews, player) == 28);
FL_STATIC_ASSERT(offsetof(CityNews, a) == 32);
FL_STATIC_ASSERT(offsetof(CityNews, b) == 36);
FL_STATIC_ASSERT(offsetof(CityNews, x) == 40);
FL_STATIC_ASSERT(offsetof(CityNews, z) == 44);
FL_STATIC_ASSERT(offsetof(CityNews, flags) == 48);
FL_STATIC_ASSERT(offsetof(CityNews, resource) == 52);
FL_STATIC_ASSERT(offsetof(CityNews, subject) == 56);
FL_STATIC_ASSERT(offsetof(CityNews, owner) == 60);
FL_STATIC_ASSERT(offsetof(CityNews, from_x) == 64);
FL_STATIC_ASSERT(offsetof(CityNews, from_z) == 68);
FL_STATIC_ASSERT(offsetof(CityNews, load) == 72);
FL_STATIC_ASSERT(offsetof(CityNews, text) == 76);
FL_STATIC_ASSERT(offsetof(CityNews, letters) == 80);
FL_STATIC_ASSERT(offsetof(CityNews, style) == 84);
FL_STATIC_ASSERT(offsetof(CityNews, jumps) == 88);
typedef struct CityPremise { int64_t net; int64_t total; int64_t served; int64_t cash; int32_t business; int32_t owner; int32_t tenant; int32_t staff; int32_t flags; int32_t attendance; } CityPremise; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityPremise) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(CityPremise) == 8);
FL_STATIC_ASSERT(offsetof(CityPremise, net) == 0);
FL_STATIC_ASSERT(offsetof(CityPremise, total) == 8);
FL_STATIC_ASSERT(offsetof(CityPremise, served) == 16);
FL_STATIC_ASSERT(offsetof(CityPremise, cash) == 24);
FL_STATIC_ASSERT(offsetof(CityPremise, business) == 32);
FL_STATIC_ASSERT(offsetof(CityPremise, owner) == 36);
FL_STATIC_ASSERT(offsetof(CityPremise, tenant) == 40);
FL_STATIC_ASSERT(offsetof(CityPremise, staff) == 44);
FL_STATIC_ASSERT(offsetof(CityPremise, flags) == 48);
FL_STATIC_ASSERT(offsetof(CityPremise, attendance) == 52);
typedef struct CityHead { int32_t tick; int32_t hero; int32_t units; int32_t shots; } CityHead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityHead) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(CityHead) == 4);
FL_STATIC_ASSERT(offsetof(CityHead, tick) == 0);
FL_STATIC_ASSERT(offsetof(CityHead, hero) == 4);
FL_STATIC_ASSERT(offsetof(CityHead, units) == 8);
FL_STATIC_ASSERT(offsetof(CityHead, shots) == 12);
typedef struct CityUnit { int32_t id; int32_t kind; int32_t owner; int32_t x; int32_t z; int32_t yaw; int32_t hp; int32_t flags; } CityUnit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityUnit) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(CityUnit) == 4);
FL_STATIC_ASSERT(offsetof(CityUnit, id) == 0);
FL_STATIC_ASSERT(offsetof(CityUnit, kind) == 4);
FL_STATIC_ASSERT(offsetof(CityUnit, owner) == 8);
FL_STATIC_ASSERT(offsetof(CityUnit, x) == 12);
FL_STATIC_ASSERT(offsetof(CityUnit, z) == 16);
FL_STATIC_ASSERT(offsetof(CityUnit, yaw) == 20);
FL_STATIC_ASSERT(offsetof(CityUnit, hp) == 24);
FL_STATIC_ASSERT(offsetof(CityUnit, flags) == 28);
typedef struct CityFlying { int32_t id; int32_t source; int32_t x; int32_t z; int32_t y; } CityFlying; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityFlying) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(CityFlying) == 4);
FL_STATIC_ASSERT(offsetof(CityFlying, id) == 0);
FL_STATIC_ASSERT(offsetof(CityFlying, source) == 4);
FL_STATIC_ASSERT(offsetof(CityFlying, x) == 8);
FL_STATIC_ASSERT(offsetof(CityFlying, z) == 12);
FL_STATIC_ASSERT(offsetof(CityFlying, y) == 16);
typedef struct CityHero { double from_x; double from_z; double to_x; double to_z; double lead_x; double lead_z; double speed; double grip; } CityHero; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityHero) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(CityHero) == 8);
FL_STATIC_ASSERT(offsetof(CityHero, from_x) == 0);
FL_STATIC_ASSERT(offsetof(CityHero, from_z) == 8);
FL_STATIC_ASSERT(offsetof(CityHero, to_x) == 16);
FL_STATIC_ASSERT(offsetof(CityHero, to_z) == 24);
FL_STATIC_ASSERT(offsetof(CityHero, lead_x) == 32);
FL_STATIC_ASSERT(offsetof(CityHero, lead_z) == 40);
FL_STATIC_ASSERT(offsetof(CityHero, speed) == 48);
FL_STATIC_ASSERT(offsetof(CityHero, grip) == 56);
typedef struct CityStick { double at; double x; double z; } CityStick; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityStick) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(CityStick) == 8);
FL_STATIC_ASSERT(offsetof(CityStick, at) == 0);
FL_STATIC_ASSERT(offsetof(CityStick, x) == 8);
FL_STATIC_ASSERT(offsetof(CityStick, z) == 16);
typedef struct HostClock { int64_t ms; int64_t tick; int64_t rate; int64_t ticks; bool frozen; } HostClock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HostClock) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(HostClock) == 8);
FL_STATIC_ASSERT(offsetof(HostClock, ms) == 0);
FL_STATIC_ASSERT(offsetof(HostClock, tick) == 8);
FL_STATIC_ASSERT(offsetof(HostClock, rate) == 16);
FL_STATIC_ASSERT(offsetof(HostClock, ticks) == 24);
FL_STATIC_ASSERT(offsetof(HostClock, frozen) == 32);
typedef struct QueueGuest { int64_t since; int32_t rating; int32_t game; int32_t first; int32_t maps; bool taken; } QueueGuest; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(QueueGuest) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(QueueGuest) == 8);
FL_STATIC_ASSERT(offsetof(QueueGuest, since) == 0);
FL_STATIC_ASSERT(offsetof(QueueGuest, rating) == 8);
FL_STATIC_ASSERT(offsetof(QueueGuest, game) == 12);
FL_STATIC_ASSERT(offsetof(QueueGuest, first) == 16);
FL_STATIC_ASSERT(offsetof(QueueGuest, maps) == 20);
FL_STATIC_ASSERT(offsetof(QueueGuest, taken) == 24);
typedef struct QueueRules { int32_t need; int32_t range; int32_t widen; int32_t bots_after; } QueueRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(QueueRules) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(QueueRules) == 4);
FL_STATIC_ASSERT(offsetof(QueueRules, need) == 0);
FL_STATIC_ASSERT(offsetof(QueueRules, range) == 4);
FL_STATIC_ASSERT(offsetof(QueueRules, widen) == 8);
FL_STATIC_ASSERT(offsetof(QueueRules, bots_after) == 12);
typedef struct EloRow { int32_t value; int32_t games; } EloRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(EloRow) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(EloRow) == 4);
FL_STATIC_ASSERT(offsetof(EloRow, value) == 0);
FL_STATIC_ASSERT(offsetof(EloRow, games) == 4);
typedef struct EloSeat { int32_t who; int32_t team; int32_t change; } EloSeat; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(EloSeat) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(EloSeat) == 4);
FL_STATIC_ASSERT(offsetof(EloSeat, who) == 0);
FL_STATIC_ASSERT(offsetof(EloSeat, team) == 4);
FL_STATIC_ASSERT(offsetof(EloSeat, change) == 8);
typedef struct BangHit { float weight; uint32_t a; uint32_t b; } BangHit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BangHit) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(BangHit) == 4);
FL_STATIC_ASSERT(offsetof(BangHit, weight) == 0);
FL_STATIC_ASSERT(offsetof(BangHit, a) == 4);
FL_STATIC_ASSERT(offsetof(BangHit, b) == 8);
typedef struct BangBlow { float speed; float loud; float x; float y; float z; float nx; float ny; float nz; float ox; float oy; float oz; float onx; float ony; float onz; float held; int32_t step; int32_t cell; int32_t grip; } BangBlow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BangBlow) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(BangBlow) == 4);
FL_STATIC_ASSERT(offsetof(BangBlow, speed) == 0);
FL_STATIC_ASSERT(offsetof(BangBlow, loud) == 4);
FL_STATIC_ASSERT(offsetof(BangBlow, x) == 8);
FL_STATIC_ASSERT(offsetof(BangBlow, y) == 12);
FL_STATIC_ASSERT(offsetof(BangBlow, z) == 16);
FL_STATIC_ASSERT(offsetof(BangBlow, nx) == 20);
FL_STATIC_ASSERT(offsetof(BangBlow, ny) == 24);
FL_STATIC_ASSERT(offsetof(BangBlow, nz) == 28);
FL_STATIC_ASSERT(offsetof(BangBlow, ox) == 32);
FL_STATIC_ASSERT(offsetof(BangBlow, oy) == 36);
FL_STATIC_ASSERT(offsetof(BangBlow, oz) == 40);
FL_STATIC_ASSERT(offsetof(BangBlow, onx) == 44);
FL_STATIC_ASSERT(offsetof(BangBlow, ony) == 48);
FL_STATIC_ASSERT(offsetof(BangBlow, onz) == 52);
FL_STATIC_ASSERT(offsetof(BangBlow, held) == 56);
FL_STATIC_ASSERT(offsetof(BangBlow, step) == 60);
FL_STATIC_ASSERT(offsetof(BangBlow, cell) == 64);
FL_STATIC_ASSERT(offsetof(BangBlow, grip) == 68);
typedef struct BangPlace { float x; float y; float z; float i; float j; float k; float s; float ex; float ey; float ez; bool endless; } BangPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BangPlace) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(BangPlace) == 4);
FL_STATIC_ASSERT(offsetof(BangPlace, x) == 0);
FL_STATIC_ASSERT(offsetof(BangPlace, y) == 4);
FL_STATIC_ASSERT(offsetof(BangPlace, z) == 8);
FL_STATIC_ASSERT(offsetof(BangPlace, i) == 12);
FL_STATIC_ASSERT(offsetof(BangPlace, j) == 16);
FL_STATIC_ASSERT(offsetof(BangPlace, k) == 20);
FL_STATIC_ASSERT(offsetof(BangPlace, s) == 24);
FL_STATIC_ASSERT(offsetof(BangPlace, ex) == 28);
FL_STATIC_ASSERT(offsetof(BangPlace, ey) == 32);
FL_STATIC_ASSERT(offsetof(BangPlace, ez) == 36);
FL_STATIC_ASSERT(offsetof(BangPlace, endless) == 40);
typedef struct RubBody { float vx; float vy; float vz; uint32_t body; int32_t to; } RubBody; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RubBody) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(RubBody) == 4);
FL_STATIC_ASSERT(offsetof(RubBody, vx) == 0);
FL_STATIC_ASSERT(offsetof(RubBody, vy) == 4);
FL_STATIC_ASSERT(offsetof(RubBody, vz) == 8);
FL_STATIC_ASSERT(offsetof(RubBody, body) == 12);
FL_STATIC_ASSERT(offsetof(RubBody, to) == 16);
typedef struct RubTouch { uint32_t other; float px; float py; float pz; float nx; float ny; float nz; float sx; float sy; float sz; float force; } RubTouch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RubTouch) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(RubTouch) == 4);
FL_STATIC_ASSERT(offsetof(RubTouch, other) == 0);
FL_STATIC_ASSERT(offsetof(RubTouch, px) == 4);
FL_STATIC_ASSERT(offsetof(RubTouch, py) == 8);
FL_STATIC_ASSERT(offsetof(RubTouch, pz) == 12);
FL_STATIC_ASSERT(offsetof(RubTouch, nx) == 16);
FL_STATIC_ASSERT(offsetof(RubTouch, ny) == 20);
FL_STATIC_ASSERT(offsetof(RubTouch, nz) == 24);
FL_STATIC_ASSERT(offsetof(RubTouch, sx) == 28);
FL_STATIC_ASSERT(offsetof(RubTouch, sy) == 32);
FL_STATIC_ASSERT(offsetof(RubTouch, sz) == 36);
FL_STATIC_ASSERT(offsetof(RubTouch, force) == 40);
typedef struct RubFound { float weight; float speed; float force; uint32_t body; int32_t touch; bool rolling; } RubFound; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RubFound) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(RubFound) == 4);
FL_STATIC_ASSERT(offsetof(RubFound, weight) == 0);
FL_STATIC_ASSERT(offsetof(RubFound, speed) == 4);
FL_STATIC_ASSERT(offsetof(RubFound, force) == 8);
FL_STATIC_ASSERT(offsetof(RubFound, body) == 12);
FL_STATIC_ASSERT(offsetof(RubFound, touch) == 16);
FL_STATIC_ASSERT(offsetof(RubFound, rolling) == 20);
typedef struct NeuralId { int64_t id; int32_t owner; int32_t partner; } NeuralId; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(NeuralId) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(NeuralId) == 8);
FL_STATIC_ASSERT(offsetof(NeuralId, id) == 0);
FL_STATIC_ASSERT(offsetof(NeuralId, owner) == 8);
FL_STATIC_ASSERT(offsetof(NeuralId, partner) == 12);
typedef struct VoiceLetter { int64_t letters; int32_t phone; bool english; } VoiceLetter; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(VoiceLetter) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(VoiceLetter) == 8);
FL_STATIC_ASSERT(offsetof(VoiceLetter, letters) == 0);
FL_STATIC_ASSERT(offsetof(VoiceLetter, phone) == 8);
FL_STATIC_ASSERT(offsetof(VoiceLetter, english) == 12);
typedef struct VoiceSymbol { int64_t letters; int32_t from; int32_t count; } VoiceSymbol; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(VoiceSymbol) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(VoiceSymbol) == 8);
FL_STATIC_ASSERT(offsetof(VoiceSymbol, letters) == 0);
FL_STATIC_ASSERT(offsetof(VoiceSymbol, from) == 8);
FL_STATIC_ASSERT(offsetof(VoiceSymbol, count) == 12);
typedef struct VoiceTime { double begin; double end; } VoiceTime; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(VoiceTime) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(VoiceTime) == 8);
FL_STATIC_ASSERT(offsetof(VoiceTime, begin) == 0);
FL_STATIC_ASSERT(offsetof(VoiceTime, end) == 8);
typedef struct SpokenKey { int64_t key; SpeechVoice voice; } SpokenKey; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpokenKey) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(SpokenKey) == 8);
FL_STATIC_ASSERT(offsetof(SpokenKey, key) == 0);
FL_STATIC_ASSERT(offsetof(SpokenKey, voice) == 8);
typedef struct Texture { int64_t red; int64_t green; int64_t blue; int64_t alpha; int32_t vulkan; int32_t width; int32_t height; int32_t depth; int32_t layers; int32_t faces; int32_t levels; int32_t start; int32_t bytes; Format format; Format stored; bool srgb; bool line; bool volume; bool packed; bool masked; bool grey; } Texture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Texture) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(Texture) == 8);
FL_STATIC_ASSERT(offsetof(Texture, red) == 0);
FL_STATIC_ASSERT(offsetof(Texture, green) == 8);
FL_STATIC_ASSERT(offsetof(Texture, blue) == 16);
FL_STATIC_ASSERT(offsetof(Texture, alpha) == 24);
FL_STATIC_ASSERT(offsetof(Texture, vulkan) == 32);
FL_STATIC_ASSERT(offsetof(Texture, width) == 36);
FL_STATIC_ASSERT(offsetof(Texture, height) == 40);
FL_STATIC_ASSERT(offsetof(Texture, depth) == 44);
FL_STATIC_ASSERT(offsetof(Texture, layers) == 48);
FL_STATIC_ASSERT(offsetof(Texture, faces) == 52);
FL_STATIC_ASSERT(offsetof(Texture, levels) == 56);
FL_STATIC_ASSERT(offsetof(Texture, start) == 60);
FL_STATIC_ASSERT(offsetof(Texture, bytes) == 64);
FL_STATIC_ASSERT(offsetof(Texture, format) == 68);
FL_STATIC_ASSERT(offsetof(Texture, stored) == 69);
FL_STATIC_ASSERT(offsetof(Texture, srgb) == 70);
FL_STATIC_ASSERT(offsetof(Texture, line) == 71);
FL_STATIC_ASSERT(offsetof(Texture, volume) == 72);
FL_STATIC_ASSERT(offsetof(Texture, packed) == 73);
FL_STATIC_ASSERT(offsetof(Texture, masked) == 74);
FL_STATIC_ASSERT(offsetof(Texture, grey) == 75);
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
typedef struct DraftTexture { int32_t source; bool inside; bool near; bool repeats; bool last; } DraftTexture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftTexture) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftTexture) == 4);
FL_STATIC_ASSERT(offsetof(DraftTexture, source) == 0);
FL_STATIC_ASSERT(offsetof(DraftTexture, inside) == 4);
FL_STATIC_ASSERT(offsetof(DraftTexture, near) == 5);
FL_STATIC_ASSERT(offsetof(DraftTexture, repeats) == 6);
FL_STATIC_ASSERT(offsetof(DraftTexture, last) == 7);
typedef struct DraftMaterial { float red; float green; float blue; float alpha; float metal; float rough; float cutoff; float glow_red; float glow_green; float glow_blue; float glow_strength; float u; float v; float u_size; float v_size; float uv_turn; float bumps; float occlusion; float shadow_spread; float through; float cornea_x; float cornea_y; float cornea_z; float cornea_w; float bends_light; float tears; float mix_part; float mix_cell; int32_t mix_material; int32_t mix_seed; int32_t picture; int32_t normals; int32_t glow_picture; int32_t metal_picture; int32_t occlusion_picture; int32_t team_picture; int32_t blend; int32_t team; bool both_sides; bool unlit; bool eye; bool shadow; bool vertex_colours; bool mix_by_alpha; } DraftMaterial; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftMaterial) == 160);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftMaterial) == 4);
FL_STATIC_ASSERT(offsetof(DraftMaterial, red) == 0);
FL_STATIC_ASSERT(offsetof(DraftMaterial, green) == 4);
FL_STATIC_ASSERT(offsetof(DraftMaterial, blue) == 8);
FL_STATIC_ASSERT(offsetof(DraftMaterial, alpha) == 12);
FL_STATIC_ASSERT(offsetof(DraftMaterial, metal) == 16);
FL_STATIC_ASSERT(offsetof(DraftMaterial, rough) == 20);
FL_STATIC_ASSERT(offsetof(DraftMaterial, cutoff) == 24);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_red) == 28);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_green) == 32);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_blue) == 36);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_strength) == 40);
FL_STATIC_ASSERT(offsetof(DraftMaterial, u) == 44);
FL_STATIC_ASSERT(offsetof(DraftMaterial, v) == 48);
FL_STATIC_ASSERT(offsetof(DraftMaterial, u_size) == 52);
FL_STATIC_ASSERT(offsetof(DraftMaterial, v_size) == 56);
FL_STATIC_ASSERT(offsetof(DraftMaterial, uv_turn) == 60);
FL_STATIC_ASSERT(offsetof(DraftMaterial, bumps) == 64);
FL_STATIC_ASSERT(offsetof(DraftMaterial, occlusion) == 68);
FL_STATIC_ASSERT(offsetof(DraftMaterial, shadow_spread) == 72);
FL_STATIC_ASSERT(offsetof(DraftMaterial, through) == 76);
FL_STATIC_ASSERT(offsetof(DraftMaterial, cornea_x) == 80);
FL_STATIC_ASSERT(offsetof(DraftMaterial, cornea_y) == 84);
FL_STATIC_ASSERT(offsetof(DraftMaterial, cornea_z) == 88);
FL_STATIC_ASSERT(offsetof(DraftMaterial, cornea_w) == 92);
FL_STATIC_ASSERT(offsetof(DraftMaterial, bends_light) == 96);
FL_STATIC_ASSERT(offsetof(DraftMaterial, tears) == 100);
FL_STATIC_ASSERT(offsetof(DraftMaterial, mix_part) == 104);
FL_STATIC_ASSERT(offsetof(DraftMaterial, mix_cell) == 108);
FL_STATIC_ASSERT(offsetof(DraftMaterial, mix_material) == 112);
FL_STATIC_ASSERT(offsetof(DraftMaterial, mix_seed) == 116);
FL_STATIC_ASSERT(offsetof(DraftMaterial, picture) == 120);
FL_STATIC_ASSERT(offsetof(DraftMaterial, normals) == 124);
FL_STATIC_ASSERT(offsetof(DraftMaterial, glow_picture) == 128);
FL_STATIC_ASSERT(offsetof(DraftMaterial, metal_picture) == 132);
FL_STATIC_ASSERT(offsetof(DraftMaterial, occlusion_picture) == 136);
FL_STATIC_ASSERT(offsetof(DraftMaterial, team_picture) == 140);
FL_STATIC_ASSERT(offsetof(DraftMaterial, blend) == 144);
FL_STATIC_ASSERT(offsetof(DraftMaterial, team) == 148);
FL_STATIC_ASSERT(offsetof(DraftMaterial, both_sides) == 152);
FL_STATIC_ASSERT(offsetof(DraftMaterial, unlit) == 153);
FL_STATIC_ASSERT(offsetof(DraftMaterial, eye) == 154);
FL_STATIC_ASSERT(offsetof(DraftMaterial, shadow) == 155);
FL_STATIC_ASSERT(offsetof(DraftMaterial, vertex_colours) == 156);
FL_STATIC_ASSERT(offsetof(DraftMaterial, mix_by_alpha) == 157);
typedef struct DraftCorners { int32_t count; int32_t a; int32_t b; int32_t c; int32_t d; int32_t e; int32_t f; int32_t g; int32_t h; int32_t i; int32_t j; int32_t k; int32_t l; int32_t m; int32_t n; int32_t o; int32_t p; } DraftCorners; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftCorners) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftCorners) == 4);
FL_STATIC_ASSERT(offsetof(DraftCorners, count) == 0);
FL_STATIC_ASSERT(offsetof(DraftCorners, a) == 4);
FL_STATIC_ASSERT(offsetof(DraftCorners, b) == 8);
FL_STATIC_ASSERT(offsetof(DraftCorners, c) == 12);
FL_STATIC_ASSERT(offsetof(DraftCorners, d) == 16);
FL_STATIC_ASSERT(offsetof(DraftCorners, e) == 20);
FL_STATIC_ASSERT(offsetof(DraftCorners, f) == 24);
FL_STATIC_ASSERT(offsetof(DraftCorners, g) == 28);
FL_STATIC_ASSERT(offsetof(DraftCorners, h) == 32);
FL_STATIC_ASSERT(offsetof(DraftCorners, i) == 36);
FL_STATIC_ASSERT(offsetof(DraftCorners, j) == 40);
FL_STATIC_ASSERT(offsetof(DraftCorners, k) == 44);
FL_STATIC_ASSERT(offsetof(DraftCorners, l) == 48);
FL_STATIC_ASSERT(offsetof(DraftCorners, m) == 52);
FL_STATIC_ASSERT(offsetof(DraftCorners, n) == 56);
FL_STATIC_ASSERT(offsetof(DraftCorners, o) == 60);
FL_STATIC_ASSERT(offsetof(DraftCorners, p) == 64);
typedef struct DraftPart { int32_t first_index; int32_t indices; int32_t first_vertex; int32_t vertices; int32_t material; bool baked; } DraftPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftPart) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftPart) == 4);
FL_STATIC_ASSERT(offsetof(DraftPart, first_index) == 0);
FL_STATIC_ASSERT(offsetof(DraftPart, indices) == 4);
FL_STATIC_ASSERT(offsetof(DraftPart, first_vertex) == 8);
FL_STATIC_ASSERT(offsetof(DraftPart, vertices) == 12);
FL_STATIC_ASSERT(offsetof(DraftPart, material) == 16);
FL_STATIC_ASSERT(offsetof(DraftPart, baked) == 20);
typedef struct DraftNode { int32_t parent; int32_t mesh; int32_t skin; int32_t light; float x; float y; float z; float qx; float qy; float qz; float qw; float sx; float sy; float sz; } DraftNode; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftNode) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftNode) == 4);
FL_STATIC_ASSERT(offsetof(DraftNode, parent) == 0);
FL_STATIC_ASSERT(offsetof(DraftNode, mesh) == 4);
FL_STATIC_ASSERT(offsetof(DraftNode, skin) == 8);
FL_STATIC_ASSERT(offsetof(DraftNode, light) == 12);
FL_STATIC_ASSERT(offsetof(DraftNode, x) == 16);
FL_STATIC_ASSERT(offsetof(DraftNode, y) == 20);
FL_STATIC_ASSERT(offsetof(DraftNode, z) == 24);
FL_STATIC_ASSERT(offsetof(DraftNode, qx) == 28);
FL_STATIC_ASSERT(offsetof(DraftNode, qy) == 32);
FL_STATIC_ASSERT(offsetof(DraftNode, qz) == 36);
FL_STATIC_ASSERT(offsetof(DraftNode, qw) == 40);
FL_STATIC_ASSERT(offsetof(DraftNode, sx) == 44);
FL_STATIC_ASSERT(offsetof(DraftNode, sy) == 48);
FL_STATIC_ASSERT(offsetof(DraftNode, sz) == 52);
typedef struct DraftJoint { int32_t node; float ax; float ay; float az; float aw; float bx; float by; float bz; float bw; float cx; float cy; float cz; float cw; float dx; float dy; float dz; float dw; } DraftJoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftJoint) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftJoint) == 4);
FL_STATIC_ASSERT(offsetof(DraftJoint, node) == 0);
FL_STATIC_ASSERT(offsetof(DraftJoint, ax) == 4);
FL_STATIC_ASSERT(offsetof(DraftJoint, ay) == 8);
FL_STATIC_ASSERT(offsetof(DraftJoint, az) == 12);
FL_STATIC_ASSERT(offsetof(DraftJoint, aw) == 16);
FL_STATIC_ASSERT(offsetof(DraftJoint, bx) == 20);
FL_STATIC_ASSERT(offsetof(DraftJoint, by) == 24);
FL_STATIC_ASSERT(offsetof(DraftJoint, bz) == 28);
FL_STATIC_ASSERT(offsetof(DraftJoint, bw) == 32);
FL_STATIC_ASSERT(offsetof(DraftJoint, cx) == 36);
FL_STATIC_ASSERT(offsetof(DraftJoint, cy) == 40);
FL_STATIC_ASSERT(offsetof(DraftJoint, cz) == 44);
FL_STATIC_ASSERT(offsetof(DraftJoint, cw) == 48);
FL_STATIC_ASSERT(offsetof(DraftJoint, dx) == 52);
FL_STATIC_ASSERT(offsetof(DraftJoint, dy) == 56);
FL_STATIC_ASSERT(offsetof(DraftJoint, dz) == 60);
FL_STATIC_ASSERT(offsetof(DraftJoint, dw) == 64);
typedef struct DraftChannel { int32_t node; int32_t path; int32_t times; int32_t values; int32_t join; } DraftChannel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DraftChannel) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(DraftChannel) == 4);
FL_STATIC_ASSERT(offsetof(DraftChannel, node) == 0);
FL_STATIC_ASSERT(offsetof(DraftChannel, path) == 4);
FL_STATIC_ASSERT(offsetof(DraftChannel, times) == 8);
FL_STATIC_ASSERT(offsetof(DraftChannel, values) == 12);
FL_STATIC_ASSERT(offsetof(DraftChannel, join) == 16);
typedef struct ReliefTile { double tolerance; int32_t width; int32_t height; vec2 metres; float bound; float scale; int32_t iterations; bool flat; } ReliefTile; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReliefTile) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ReliefTile) == 8);
FL_STATIC_ASSERT(offsetof(ReliefTile, tolerance) == 0);
FL_STATIC_ASSERT(offsetof(ReliefTile, width) == 8);
FL_STATIC_ASSERT(offsetof(ReliefTile, height) == 12);
FL_STATIC_ASSERT(offsetof(ReliefTile, metres) == 16);
FL_STATIC_ASSERT(offsetof(ReliefTile, bound) == 24);
FL_STATIC_ASSERT(offsetof(ReliefTile, scale) == 28);
FL_STATIC_ASSERT(offsetof(ReliefTile, iterations) == 32);
FL_STATIC_ASSERT(offsetof(ReliefTile, flat) == 36);
typedef struct StrataOptions { int32_t points; int32_t triangles; int32_t children; int32_t levels; float ratio; float error; } StrataOptions; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrataOptions) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(StrataOptions) == 4);
FL_STATIC_ASSERT(offsetof(StrataOptions, points) == 0);
FL_STATIC_ASSERT(offsetof(StrataOptions, triangles) == 4);
FL_STATIC_ASSERT(offsetof(StrataOptions, children) == 8);
FL_STATIC_ASSERT(offsetof(StrataOptions, levels) == 12);
FL_STATIC_ASSERT(offsetof(StrataOptions, ratio) == 16);
FL_STATIC_ASSERT(offsetof(StrataOptions, error) == 20);
typedef struct SubsurfaceRange { float low; float high; float usual; } SubsurfaceRange; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SubsurfaceRange) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SubsurfaceRange) == 4);
FL_STATIC_ASSERT(offsetof(SubsurfaceRange, low) == 0);
FL_STATIC_ASSERT(offsetof(SubsurfaceRange, high) == 4);
FL_STATIC_ASSERT(offsetof(SubsurfaceRange, usual) == 8);
typedef struct MacroMaterial { uint64_t seed; int32_t detail; float tile_u; float tile_v; float relief; int32_t height; float density; float cell; float small; float large; float tall; float aspect; int32_t layout; float shade; float contrast; float chroma; float first; float least; float persist; int32_t octaves; float grain_mix; float grain_tint; int32_t pattern; float roughness; float stretch; float bends; float couple; int32_t fine_u; int32_t fine_v; float fine_tall; float through; float through_bends; float through_thick; float absorb_red; float absorb_green; float absorb_blue; int32_t coat; float coat_cover; float coat_thick; float coat_scale; MacroMode mode; bool fine_both; } MacroMaterial; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MacroMaterial) == 168);
FL_STATIC_ASSERT(FL_ALIGNOF(MacroMaterial) == 8);
FL_STATIC_ASSERT(offsetof(MacroMaterial, seed) == 0);
FL_STATIC_ASSERT(offsetof(MacroMaterial, detail) == 8);
FL_STATIC_ASSERT(offsetof(MacroMaterial, tile_u) == 12);
FL_STATIC_ASSERT(offsetof(MacroMaterial, tile_v) == 16);
FL_STATIC_ASSERT(offsetof(MacroMaterial, relief) == 20);
FL_STATIC_ASSERT(offsetof(MacroMaterial, height) == 24);
FL_STATIC_ASSERT(offsetof(MacroMaterial, density) == 28);
FL_STATIC_ASSERT(offsetof(MacroMaterial, cell) == 32);
FL_STATIC_ASSERT(offsetof(MacroMaterial, small) == 36);
FL_STATIC_ASSERT(offsetof(MacroMaterial, large) == 40);
FL_STATIC_ASSERT(offsetof(MacroMaterial, tall) == 44);
FL_STATIC_ASSERT(offsetof(MacroMaterial, aspect) == 48);
FL_STATIC_ASSERT(offsetof(MacroMaterial, layout) == 52);
FL_STATIC_ASSERT(offsetof(MacroMaterial, shade) == 56);
FL_STATIC_ASSERT(offsetof(MacroMaterial, contrast) == 60);
FL_STATIC_ASSERT(offsetof(MacroMaterial, chroma) == 64);
FL_STATIC_ASSERT(offsetof(MacroMaterial, first) == 68);
FL_STATIC_ASSERT(offsetof(MacroMaterial, least) == 72);
FL_STATIC_ASSERT(offsetof(MacroMaterial, persist) == 76);
FL_STATIC_ASSERT(offsetof(MacroMaterial, octaves) == 80);
FL_STATIC_ASSERT(offsetof(MacroMaterial, grain_mix) == 84);
FL_STATIC_ASSERT(offsetof(MacroMaterial, grain_tint) == 88);
FL_STATIC_ASSERT(offsetof(MacroMaterial, pattern) == 92);
FL_STATIC_ASSERT(offsetof(MacroMaterial, roughness) == 96);
FL_STATIC_ASSERT(offsetof(MacroMaterial, stretch) == 100);
FL_STATIC_ASSERT(offsetof(MacroMaterial, bends) == 104);
FL_STATIC_ASSERT(offsetof(MacroMaterial, couple) == 108);
FL_STATIC_ASSERT(offsetof(MacroMaterial, fine_u) == 112);
FL_STATIC_ASSERT(offsetof(MacroMaterial, fine_v) == 116);
FL_STATIC_ASSERT(offsetof(MacroMaterial, fine_tall) == 120);
FL_STATIC_ASSERT(offsetof(MacroMaterial, through) == 124);
FL_STATIC_ASSERT(offsetof(MacroMaterial, through_bends) == 128);
FL_STATIC_ASSERT(offsetof(MacroMaterial, through_thick) == 132);
FL_STATIC_ASSERT(offsetof(MacroMaterial, absorb_red) == 136);
FL_STATIC_ASSERT(offsetof(MacroMaterial, absorb_green) == 140);
FL_STATIC_ASSERT(offsetof(MacroMaterial, absorb_blue) == 144);
FL_STATIC_ASSERT(offsetof(MacroMaterial, coat) == 148);
FL_STATIC_ASSERT(offsetof(MacroMaterial, coat_cover) == 152);
FL_STATIC_ASSERT(offsetof(MacroMaterial, coat_thick) == 156);
FL_STATIC_ASSERT(offsetof(MacroMaterial, coat_scale) == 160);
FL_STATIC_ASSERT(offsetof(MacroMaterial, mode) == 164);
FL_STATIC_ASSERT(offsetof(MacroMaterial, fine_both) == 165);
typedef struct GrainPatch { uint64_t surface; int64_t first_u; int64_t first_v; MacroMaterial look; int32_t side; float x; float y; float z; float ux; float uy; float uz; float vx; float vy; float vz; float lift; int32_t most; bool ready; } GrainPatch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainPatch) == 248);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainPatch) == 8);
FL_STATIC_ASSERT(offsetof(GrainPatch, surface) == 0);
FL_STATIC_ASSERT(offsetof(GrainPatch, first_u) == 8);
FL_STATIC_ASSERT(offsetof(GrainPatch, first_v) == 16);
FL_STATIC_ASSERT(offsetof(GrainPatch, look) == 24);
FL_STATIC_ASSERT(offsetof(GrainPatch, side) == 192);
FL_STATIC_ASSERT(offsetof(GrainPatch, x) == 196);
FL_STATIC_ASSERT(offsetof(GrainPatch, y) == 200);
FL_STATIC_ASSERT(offsetof(GrainPatch, z) == 204);
FL_STATIC_ASSERT(offsetof(GrainPatch, ux) == 208);
FL_STATIC_ASSERT(offsetof(GrainPatch, uy) == 212);
FL_STATIC_ASSERT(offsetof(GrainPatch, uz) == 216);
FL_STATIC_ASSERT(offsetof(GrainPatch, vx) == 220);
FL_STATIC_ASSERT(offsetof(GrainPatch, vy) == 224);
FL_STATIC_ASSERT(offsetof(GrainPatch, vz) == 228);
FL_STATIC_ASSERT(offsetof(GrainPatch, lift) == 232);
FL_STATIC_ASSERT(offsetof(GrainPatch, most) == 236);
FL_STATIC_ASSERT(offsetof(GrainPatch, ready) == 240);
typedef struct Grain { uint64_t hash; int64_t u; int64_t v; float x; float y; float z; float size; float aspect; float turn; float chance; } Grain; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Grain) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Grain) == 8);
FL_STATIC_ASSERT(offsetof(Grain, hash) == 0);
FL_STATIC_ASSERT(offsetof(Grain, u) == 8);
FL_STATIC_ASSERT(offsetof(Grain, v) == 16);
FL_STATIC_ASSERT(offsetof(Grain, x) == 24);
FL_STATIC_ASSERT(offsetof(Grain, y) == 28);
FL_STATIC_ASSERT(offsetof(Grain, z) == 32);
FL_STATIC_ASSERT(offsetof(Grain, size) == 36);
FL_STATIC_ASSERT(offsetof(Grain, aspect) == 40);
FL_STATIC_ASSERT(offsetof(Grain, turn) == 44);
FL_STATIC_ASSERT(offsetof(Grain, chance) == 48);
typedef struct GrainView { int64_t grains; float x; float y; float z; float fx; float fy; float fz; float scale; float nearest; float point; float surfel; float analytic; int32_t most; int32_t nodes; int32_t regions; bool flat; bool from_zero; bool cut; } GrainView; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainView) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainView) == 8);
FL_STATIC_ASSERT(offsetof(GrainView, grains) == 0);
FL_STATIC_ASSERT(offsetof(GrainView, x) == 8);
FL_STATIC_ASSERT(offsetof(GrainView, y) == 12);
FL_STATIC_ASSERT(offsetof(GrainView, z) == 16);
FL_STATIC_ASSERT(offsetof(GrainView, fx) == 20);
FL_STATIC_ASSERT(offsetof(GrainView, fy) == 24);
FL_STATIC_ASSERT(offsetof(GrainView, fz) == 28);
FL_STATIC_ASSERT(offsetof(GrainView, scale) == 32);
FL_STATIC_ASSERT(offsetof(GrainView, nearest) == 36);
FL_STATIC_ASSERT(offsetof(GrainView, point) == 40);
FL_STATIC_ASSERT(offsetof(GrainView, surfel) == 44);
FL_STATIC_ASSERT(offsetof(GrainView, analytic) == 48);
FL_STATIC_ASSERT(offsetof(GrainView, most) == 52);
FL_STATIC_ASSERT(offsetof(GrainView, nodes) == 56);
FL_STATIC_ASSERT(offsetof(GrainView, regions) == 60);
FL_STATIC_ASSERT(offsetof(GrainView, flat) == 64);
FL_STATIC_ASSERT(offsetof(GrainView, from_zero) == 65);
FL_STATIC_ASSERT(offsetof(GrainView, cut) == 66);
typedef struct GrainChoice { int64_t drawn; int64_t left; int64_t hidden; int32_t first; int32_t count; int32_t nodes; GrainRoute route; } GrainChoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainChoice) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainChoice) == 8);
FL_STATIC_ASSERT(offsetof(GrainChoice, drawn) == 0);
FL_STATIC_ASSERT(offsetof(GrainChoice, left) == 8);
FL_STATIC_ASSERT(offsetof(GrainChoice, hidden) == 16);
FL_STATIC_ASSERT(offsetof(GrainChoice, first) == 24);
FL_STATIC_ASSERT(offsetof(GrainChoice, count) == 28);
FL_STATIC_ASSERT(offsetof(GrainChoice, nodes) == 32);
FL_STATIC_ASSERT(offsetof(GrainChoice, route) == 36);
typedef struct SurfaceMap { double u; double v; double uu; double vu; double uv; double vv; } SurfaceMap; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SurfaceMap) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(SurfaceMap) == 8);
FL_STATIC_ASSERT(offsetof(SurfaceMap, u) == 0);
FL_STATIC_ASSERT(offsetof(SurfaceMap, v) == 8);
FL_STATIC_ASSERT(offsetof(SurfaceMap, uu) == 16);
FL_STATIC_ASSERT(offsetof(SurfaceMap, vu) == 24);
FL_STATIC_ASSERT(offsetof(SurfaceMap, uv) == 32);
FL_STATIC_ASSERT(offsetof(SurfaceMap, vv) == 40);
typedef struct SurfaceCell { int32_t u; int32_t v; float low_low; float high_low; float low_high; float high_high; float nx; float ny; float nz; float pu; float pv; } SurfaceCell; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SurfaceCell) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(SurfaceCell) == 4);
FL_STATIC_ASSERT(offsetof(SurfaceCell, u) == 0);
FL_STATIC_ASSERT(offsetof(SurfaceCell, v) == 4);
FL_STATIC_ASSERT(offsetof(SurfaceCell, low_low) == 8);
FL_STATIC_ASSERT(offsetof(SurfaceCell, high_low) == 12);
FL_STATIC_ASSERT(offsetof(SurfaceCell, low_high) == 16);
FL_STATIC_ASSERT(offsetof(SurfaceCell, high_high) == 20);
FL_STATIC_ASSERT(offsetof(SurfaceCell, nx) == 24);
FL_STATIC_ASSERT(offsetof(SurfaceCell, ny) == 28);
FL_STATIC_ASSERT(offsetof(SurfaceCell, nz) == 32);
FL_STATIC_ASSERT(offsetof(SurfaceCell, pu) == 36);
FL_STATIC_ASSERT(offsetof(SurfaceCell, pv) == 40);
typedef struct FineColour { float red; float green; float blue; int32_t bands; bool coarse; bool good; } FineColour; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FineColour) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(FineColour) == 4);
FL_STATIC_ASSERT(offsetof(FineColour, red) == 0);
FL_STATIC_ASSERT(offsetof(FineColour, green) == 4);
FL_STATIC_ASSERT(offsetof(FineColour, blue) == 8);
FL_STATIC_ASSERT(offsetof(FineColour, bands) == 12);
FL_STATIC_ASSERT(offsetof(FineColour, coarse) == 16);
FL_STATIC_ASSERT(offsetof(FineColour, good) == 17);
typedef struct ColourPlace { uint64_t domain; double u; double v; double foot; float red; float green; float blue; float mask; int32_t detail; } ColourPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ColourPlace) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(ColourPlace) == 8);
FL_STATIC_ASSERT(offsetof(ColourPlace, domain) == 0);
FL_STATIC_ASSERT(offsetof(ColourPlace, u) == 8);
FL_STATIC_ASSERT(offsetof(ColourPlace, v) == 16);
FL_STATIC_ASSERT(offsetof(ColourPlace, foot) == 24);
FL_STATIC_ASSERT(offsetof(ColourPlace, red) == 32);
FL_STATIC_ASSERT(offsetof(ColourPlace, green) == 36);
FL_STATIC_ASSERT(offsetof(ColourPlace, blue) == 40);
FL_STATIC_ASSERT(offsetof(ColourPlace, mask) == 44);
FL_STATIC_ASSERT(offsetof(ColourPlace, detail) == 48);
typedef struct GrainPlace { int32_t u; int32_t v; float x; float y; float foot; float seen; bool hit; } GrainPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainPlace) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainPlace) == 4);
FL_STATIC_ASSERT(offsetof(GrainPlace, u) == 0);
FL_STATIC_ASSERT(offsetof(GrainPlace, v) == 4);
FL_STATIC_ASSERT(offsetof(GrainPlace, x) == 8);
FL_STATIC_ASSERT(offsetof(GrainPlace, y) == 12);
FL_STATIC_ASSERT(offsetof(GrainPlace, foot) == 16);
FL_STATIC_ASSERT(offsetof(GrainPlace, seen) == 20);
FL_STATIC_ASSERT(offsetof(GrainPlace, hit) == 24);
typedef struct GrainShape { double u; double up; double v; double turn; } GrainShape; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainShape) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainShape) == 8);
FL_STATIC_ASSERT(offsetof(GrainShape, u) == 0);
FL_STATIC_ASSERT(offsetof(GrainShape, up) == 8);
FL_STATIC_ASSERT(offsetof(GrainShape, v) == 16);
FL_STATIC_ASSERT(offsetof(GrainShape, turn) == 24);
typedef struct GrainEye { double x; double y; double z; double fx; double fy; double fz; double rx; double ry; double rz; double ux; double uy; double uz; double half_x; double half_y; double nearest; double farthest; double pixels; double least; int32_t width; int32_t height; int32_t depth; int32_t points; int32_t looks; bool flat; } GrainEye; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainEye) == 168);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainEye) == 8);
FL_STATIC_ASSERT(offsetof(GrainEye, x) == 0);
FL_STATIC_ASSERT(offsetof(GrainEye, y) == 8);
FL_STATIC_ASSERT(offsetof(GrainEye, z) == 16);
FL_STATIC_ASSERT(offsetof(GrainEye, fx) == 24);
FL_STATIC_ASSERT(offsetof(GrainEye, fy) == 32);
FL_STATIC_ASSERT(offsetof(GrainEye, fz) == 40);
FL_STATIC_ASSERT(offsetof(GrainEye, rx) == 48);
FL_STATIC_ASSERT(offsetof(GrainEye, ry) == 56);
FL_STATIC_ASSERT(offsetof(GrainEye, rz) == 64);
FL_STATIC_ASSERT(offsetof(GrainEye, ux) == 72);
FL_STATIC_ASSERT(offsetof(GrainEye, uy) == 80);
FL_STATIC_ASSERT(offsetof(GrainEye, uz) == 88);
FL_STATIC_ASSERT(offsetof(GrainEye, half_x) == 96);
FL_STATIC_ASSERT(offsetof(GrainEye, half_y) == 104);
FL_STATIC_ASSERT(offsetof(GrainEye, nearest) == 112);
FL_STATIC_ASSERT(offsetof(GrainEye, farthest) == 120);
FL_STATIC_ASSERT(offsetof(GrainEye, pixels) == 128);
FL_STATIC_ASSERT(offsetof(GrainEye, least) == 136);
FL_STATIC_ASSERT(offsetof(GrainEye, width) == 144);
FL_STATIC_ASSERT(offsetof(GrainEye, height) == 148);
FL_STATIC_ASSERT(offsetof(GrainEye, depth) == 152);
FL_STATIC_ASSERT(offsetof(GrainEye, points) == 156);
FL_STATIC_ASSERT(offsetof(GrainEye, looks) == 160);
FL_STATIC_ASSERT(offsetof(GrainEye, flat) == 164);
typedef struct ScreenRaster { int64_t count; int32_t width; int32_t height; int32_t columns; int32_t rows; int32_t step; int32_t each; int32_t detail; bool limited; bool from_zero; bool good; } ScreenRaster; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenRaster) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenRaster) == 8);
FL_STATIC_ASSERT(offsetof(ScreenRaster, count) == 0);
FL_STATIC_ASSERT(offsetof(ScreenRaster, width) == 8);
FL_STATIC_ASSERT(offsetof(ScreenRaster, height) == 12);
FL_STATIC_ASSERT(offsetof(ScreenRaster, columns) == 16);
FL_STATIC_ASSERT(offsetof(ScreenRaster, rows) == 20);
FL_STATIC_ASSERT(offsetof(ScreenRaster, step) == 24);
FL_STATIC_ASSERT(offsetof(ScreenRaster, each) == 28);
FL_STATIC_ASSERT(offsetof(ScreenRaster, detail) == 32);
FL_STATIC_ASSERT(offsetof(ScreenRaster, limited) == 36);
FL_STATIC_ASSERT(offsetof(ScreenRaster, from_zero) == 37);
FL_STATIC_ASSERT(offsetof(ScreenRaster, good) == 38);
typedef struct ScreenPlace { double x; double y; double half_x; double half_y; } ScreenPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenPlace) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenPlace) == 8);
FL_STATIC_ASSERT(offsetof(ScreenPlace, x) == 0);
FL_STATIC_ASSERT(offsetof(ScreenPlace, y) == 8);
FL_STATIC_ASSERT(offsetof(ScreenPlace, half_x) == 16);
FL_STATIC_ASSERT(offsetof(ScreenPlace, half_y) == 24);
#ifndef FLEDGE_vec4
#define FLEDGE_vec4
typedef struct vec4 { float x; float y; float z; float w; } vec4; /* fields: largest first, as Fledge keeps them */
#endif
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
typedef struct KeyPart { int32_t first; int32_t count; } KeyPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(KeyPart) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(KeyPart) == 4);
FL_STATIC_ASSERT(offsetof(KeyPart, first) == 0);
FL_STATIC_ASSERT(offsetof(KeyPart, count) == 4);
typedef struct PlayTrack { int32_t clip; int32_t clip2; float time; float speed; float part; bool loop; } PlayTrack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlayTrack) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PlayTrack) == 4);
FL_STATIC_ASSERT(offsetof(PlayTrack, clip) == 0);
FL_STATIC_ASSERT(offsetof(PlayTrack, clip2) == 4);
FL_STATIC_ASSERT(offsetof(PlayTrack, time) == 8);
FL_STATIC_ASSERT(offsetof(PlayTrack, speed) == 12);
FL_STATIC_ASSERT(offsetof(PlayTrack, part) == 16);
FL_STATIC_ASSERT(offsetof(PlayTrack, loop) == 20);
typedef struct PlayLayer { PlayTrack now; PlayTrack before; float fade; float fade_time; float weight; float target; float rate; } PlayLayer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlayLayer) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(PlayLayer) == 4);
FL_STATIC_ASSERT(offsetof(PlayLayer, now) == 0);
FL_STATIC_ASSERT(offsetof(PlayLayer, before) == 24);
FL_STATIC_ASSERT(offsetof(PlayLayer, fade) == 48);
FL_STATIC_ASSERT(offsetof(PlayLayer, fade_time) == 52);
FL_STATIC_ASSERT(offsetof(PlayLayer, weight) == 56);
FL_STATIC_ASSERT(offsetof(PlayLayer, target) == 60);
FL_STATIC_ASSERT(offsetof(PlayLayer, rate) == 64);
typedef struct PlayWish { int32_t clip; float speed; float fade; float start; bool loop; bool again; } PlayWish; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlayWish) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(PlayWish) == 4);
FL_STATIC_ASSERT(offsetof(PlayWish, clip) == 0);
FL_STATIC_ASSERT(offsetof(PlayWish, speed) == 4);
FL_STATIC_ASSERT(offsetof(PlayWish, fade) == 8);
FL_STATIC_ASSERT(offsetof(PlayWish, start) == 12);
FL_STATIC_ASSERT(offsetof(PlayWish, loop) == 16);
FL_STATIC_ASSERT(offsetof(PlayWish, again) == 17);
typedef struct PlayExtra { int32_t clip; float time; float weight; float target; float rate; } PlayExtra; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlayExtra) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(PlayExtra) == 4);
FL_STATIC_ASSERT(offsetof(PlayExtra, clip) == 0);
FL_STATIC_ASSERT(offsetof(PlayExtra, time) == 4);
FL_STATIC_ASSERT(offsetof(PlayExtra, weight) == 8);
FL_STATIC_ASSERT(offsetof(PlayExtra, target) == 12);
FL_STATIC_ASSERT(offsetof(PlayExtra, rate) == 16);
typedef struct PlayStep { int32_t clip; int32_t layer; float time; float weight; bool added; } PlayStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlayStep) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(PlayStep) == 4);
FL_STATIC_ASSERT(offsetof(PlayStep, clip) == 0);
FL_STATIC_ASSERT(offsetof(PlayStep, layer) == 4);
FL_STATIC_ASSERT(offsetof(PlayStep, time) == 8);
FL_STATIC_ASSERT(offsetof(PlayStep, weight) == 12);
FL_STATIC_ASSERT(offsetof(PlayStep, added) == 16);
typedef struct PoseRule { int32_t node; int32_t event; int32_t when; int32_t wheel; float axis_x; float axis_y; float axis_z; float size; float often; float shift; float spin; float rise; float decay; float fade; float limit; float turn_speed; float usual_speed; RuleKind kind; RuleMove move; RuleWave wave; bool by_way; bool own_shift; } PoseRule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PoseRule) == 76);
FL_STATIC_ASSERT(FL_ALIGNOF(PoseRule) == 4);
FL_STATIC_ASSERT(offsetof(PoseRule, node) == 0);
FL_STATIC_ASSERT(offsetof(PoseRule, event) == 4);
FL_STATIC_ASSERT(offsetof(PoseRule, when) == 8);
FL_STATIC_ASSERT(offsetof(PoseRule, wheel) == 12);
FL_STATIC_ASSERT(offsetof(PoseRule, axis_x) == 16);
FL_STATIC_ASSERT(offsetof(PoseRule, axis_y) == 20);
FL_STATIC_ASSERT(offsetof(PoseRule, axis_z) == 24);
FL_STATIC_ASSERT(offsetof(PoseRule, size) == 28);
FL_STATIC_ASSERT(offsetof(PoseRule, often) == 32);
FL_STATIC_ASSERT(offsetof(PoseRule, shift) == 36);
FL_STATIC_ASSERT(offsetof(PoseRule, spin) == 40);
FL_STATIC_ASSERT(offsetof(PoseRule, rise) == 44);
FL_STATIC_ASSERT(offsetof(PoseRule, decay) == 48);
FL_STATIC_ASSERT(offsetof(PoseRule, fade) == 52);
FL_STATIC_ASSERT(offsetof(PoseRule, limit) == 56);
FL_STATIC_ASSERT(offsetof(PoseRule, turn_speed) == 60);
FL_STATIC_ASSERT(offsetof(PoseRule, usual_speed) == 64);
FL_STATIC_ASSERT(offsetof(PoseRule, kind) == 68);
FL_STATIC_ASSERT(offsetof(PoseRule, move) == 69);
FL_STATIC_ASSERT(offsetof(PoseRule, wave) == 70);
FL_STATIC_ASSERT(offsetof(PoseRule, by_way) == 71);
FL_STATIC_ASSERT(offsetof(PoseRule, own_shift) == 72);
typedef struct PoseNow { float time; float seconds; float speed; float way; float turning; float steering; float aim; float aim_up; float ground_x; float ground_y; float ground_z; float shift; int32_t state; bool aims; } PoseNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PoseNow) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(PoseNow) == 4);
FL_STATIC_ASSERT(offsetof(PoseNow, time) == 0);
FL_STATIC_ASSERT(offsetof(PoseNow, seconds) == 4);
FL_STATIC_ASSERT(offsetof(PoseNow, speed) == 8);
FL_STATIC_ASSERT(offsetof(PoseNow, way) == 12);
FL_STATIC_ASSERT(offsetof(PoseNow, turning) == 16);
FL_STATIC_ASSERT(offsetof(PoseNow, steering) == 20);
FL_STATIC_ASSERT(offsetof(PoseNow, aim) == 24);
FL_STATIC_ASSERT(offsetof(PoseNow, aim_up) == 28);
FL_STATIC_ASSERT(offsetof(PoseNow, ground_x) == 32);
FL_STATIC_ASSERT(offsetof(PoseNow, ground_y) == 36);
FL_STATIC_ASSERT(offsetof(PoseNow, ground_z) == 40);
FL_STATIC_ASSERT(offsetof(PoseNow, shift) == 44);
FL_STATIC_ASSERT(offsetof(PoseNow, state) == 48);
FL_STATIC_ASSERT(offsetof(PoseNow, aims) == 52);
typedef struct PoseRuleState { float weight; float aim; float aim_up; float x; float y; float z; float w; } PoseRuleState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PoseRuleState) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(PoseRuleState) == 4);
FL_STATIC_ASSERT(offsetof(PoseRuleState, weight) == 0);
FL_STATIC_ASSERT(offsetof(PoseRuleState, aim) == 4);
FL_STATIC_ASSERT(offsetof(PoseRuleState, aim_up) == 8);
FL_STATIC_ASSERT(offsetof(PoseRuleState, x) == 12);
FL_STATIC_ASSERT(offsetof(PoseRuleState, y) == 16);
FL_STATIC_ASSERT(offsetof(PoseRuleState, z) == 20);
FL_STATIC_ASSERT(offsetof(PoseRuleState, w) == 24);
typedef struct SearchRules { int32_t root; float fps; float interval; float blend; float bias; int32_t most; float ahead_x; float ahead_y; float ahead_z; bool strip; } SearchRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SearchRules) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(SearchRules) == 4);
FL_STATIC_ASSERT(offsetof(SearchRules, root) == 0);
FL_STATIC_ASSERT(offsetof(SearchRules, fps) == 4);
FL_STATIC_ASSERT(offsetof(SearchRules, interval) == 8);
FL_STATIC_ASSERT(offsetof(SearchRules, blend) == 12);
FL_STATIC_ASSERT(offsetof(SearchRules, bias) == 16);
FL_STATIC_ASSERT(offsetof(SearchRules, most) == 20);
FL_STATIC_ASSERT(offsetof(SearchRules, ahead_x) == 24);
FL_STATIC_ASSERT(offsetof(SearchRules, ahead_y) == 28);
FL_STATIC_ASSERT(offsetof(SearchRules, ahead_z) == 32);
FL_STATIC_ASSERT(offsetof(SearchRules, strip) == 36);
typedef struct TrailTime { float time; bool faces; } TrailTime; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TrailTime) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(TrailTime) == 4);
FL_STATIC_ASSERT(offsetof(TrailTime, time) == 0);
FL_STATIC_ASSERT(offsetof(TrailTime, faces) == 4);
typedef struct MotionFound { int32_t at; float cost; } MotionFound; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MotionFound) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(MotionFound) == 4);
FL_STATIC_ASSERT(offsetof(MotionFound, at) == 0);
FL_STATIC_ASSERT(offsetof(MotionFound, cost) == 4);
typedef struct Moment { int32_t clip; float time; } Moment; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Moment) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Moment) == 4);
FL_STATIC_ASSERT(offsetof(Moment, clip) == 0);
FL_STATIC_ASSERT(offsetof(Moment, time) == 4);
typedef struct MotionNow { int32_t clip; float time; float until; float fade; float cost; } MotionNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MotionNow) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(MotionNow) == 4);
FL_STATIC_ASSERT(offsetof(MotionNow, clip) == 0);
FL_STATIC_ASSERT(offsetof(MotionNow, time) == 4);
FL_STATIC_ASSERT(offsetof(MotionNow, until) == 8);
FL_STATIC_ASSERT(offsetof(MotionNow, fade) == 12);
FL_STATIC_ASSERT(offsetof(MotionNow, cost) == 16);
typedef struct RigMove { vec3 place; vec3 angles; vec3 size; vec3 axis; vec3 low; vec3 high; vec3 target; vec3 pole; int32_t bone; int32_t source; int32_t middle; int32_t end; float weight; Move move; bool model_space; bool added; } RigMove; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigMove) == 120);
FL_STATIC_ASSERT(FL_ALIGNOF(RigMove) == 4);
FL_STATIC_ASSERT(offsetof(RigMove, place) == 0);
FL_STATIC_ASSERT(offsetof(RigMove, angles) == 12);
FL_STATIC_ASSERT(offsetof(RigMove, size) == 24);
FL_STATIC_ASSERT(offsetof(RigMove, axis) == 36);
FL_STATIC_ASSERT(offsetof(RigMove, low) == 48);
FL_STATIC_ASSERT(offsetof(RigMove, high) == 60);
FL_STATIC_ASSERT(offsetof(RigMove, target) == 72);
FL_STATIC_ASSERT(offsetof(RigMove, pole) == 84);
FL_STATIC_ASSERT(offsetof(RigMove, bone) == 96);
FL_STATIC_ASSERT(offsetof(RigMove, source) == 100);
FL_STATIC_ASSERT(offsetof(RigMove, middle) == 104);
FL_STATIC_ASSERT(offsetof(RigMove, end) == 108);
FL_STATIC_ASSERT(offsetof(RigMove, weight) == 112);
FL_STATIC_ASSERT(offsetof(RigMove, move) == 116);
FL_STATIC_ASSERT(offsetof(RigMove, model_space) == 117);
FL_STATIC_ASSERT(offsetof(RigMove, added) == 118);
typedef struct BodyRules { int32_t root; int32_t rounds; float near; float damping; float root_part; } BodyRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BodyRules) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(BodyRules) == 4);
FL_STATIC_ASSERT(offsetof(BodyRules, root) == 0);
FL_STATIC_ASSERT(offsetof(BodyRules, rounds) == 4);
FL_STATIC_ASSERT(offsetof(BodyRules, near) == 8);
FL_STATIC_ASSERT(offsetof(BodyRules, damping) == 12);
FL_STATIC_ASSERT(offsetof(BodyRules, root_part) == 16);
typedef struct BodyJoint { vec4 still; vec3 low; vec3 high; vec3 liked; int32_t bone; float stiff; bool limited; } BodyJoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BodyJoint) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(BodyJoint) == 4);
FL_STATIC_ASSERT(offsetof(BodyJoint, still) == 0);
FL_STATIC_ASSERT(offsetof(BodyJoint, low) == 16);
FL_STATIC_ASSERT(offsetof(BodyJoint, high) == 28);
FL_STATIC_ASSERT(offsetof(BodyJoint, liked) == 40);
FL_STATIC_ASSERT(offsetof(BodyJoint, bone) == 52);
FL_STATIC_ASSERT(offsetof(BodyJoint, stiff) == 56);
FL_STATIC_ASSERT(offsetof(BodyJoint, limited) == 60);
typedef struct BodyWish { vec3 target; vec3 angles; int32_t bone; float weight; float turn_weight; bool aimed; } BodyWish; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BodyWish) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(BodyWish) == 4);
FL_STATIC_ASSERT(offsetof(BodyWish, target) == 0);
FL_STATIC_ASSERT(offsetof(BodyWish, angles) == 12);
FL_STATIC_ASSERT(offsetof(BodyWish, bone) == 24);
FL_STATIC_ASSERT(offsetof(BodyWish, weight) == 28);
FL_STATIC_ASSERT(offsetof(BodyWish, turn_weight) == 32);
FL_STATIC_ASSERT(offsetof(BodyWish, aimed) == 36);
typedef struct WalkRules { int32_t root; int32_t least; int32_t swinging; float clearance; float probe; float step; float step_time; float step_height; float turn_speed; float speed; float radius; bool follows; } WalkRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WalkRules) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(WalkRules) == 4);
FL_STATIC_ASSERT(offsetof(WalkRules, root) == 0);
FL_STATIC_ASSERT(offsetof(WalkRules, least) == 4);
FL_STATIC_ASSERT(offsetof(WalkRules, swinging) == 8);
FL_STATIC_ASSERT(offsetof(WalkRules, clearance) == 12);
FL_STATIC_ASSERT(offsetof(WalkRules, probe) == 16);
FL_STATIC_ASSERT(offsetof(WalkRules, step) == 20);
FL_STATIC_ASSERT(offsetof(WalkRules, step_time) == 24);
FL_STATIC_ASSERT(offsetof(WalkRules, step_height) == 28);
FL_STATIC_ASSERT(offsetof(WalkRules, turn_speed) == 32);
FL_STATIC_ASSERT(offsetof(WalkRules, speed) == 36);
FL_STATIC_ASSERT(offsetof(WalkRules, radius) == 40);
FL_STATIC_ASSERT(offsetof(WalkRules, follows) == 44);
typedef struct WalkLeg { vec3 home; vec3 pole; int32_t hip; int32_t knee; int32_t foot; float reach; bool on; } WalkLeg; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WalkLeg) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(WalkLeg) == 4);
FL_STATIC_ASSERT(offsetof(WalkLeg, home) == 0);
FL_STATIC_ASSERT(offsetof(WalkLeg, pole) == 12);
FL_STATIC_ASSERT(offsetof(WalkLeg, hip) == 24);
FL_STATIC_ASSERT(offsetof(WalkLeg, knee) == 28);
FL_STATIC_ASSERT(offsetof(WalkLeg, foot) == 32);
FL_STATIC_ASSERT(offsetof(WalkLeg, reach) == 36);
FL_STATIC_ASSERT(offsetof(WalkLeg, on) == 40);
typedef struct TouchRules { vec3 up; float root_part; float hit_weight; float most; float least_up; float balance; float margin; bool world; } TouchRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchRules) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchRules) == 4);
FL_STATIC_ASSERT(offsetof(TouchRules, up) == 0);
FL_STATIC_ASSERT(offsetof(TouchRules, root_part) == 12);
FL_STATIC_ASSERT(offsetof(TouchRules, hit_weight) == 16);
FL_STATIC_ASSERT(offsetof(TouchRules, most) == 20);
FL_STATIC_ASSERT(offsetof(TouchRules, least_up) == 24);
FL_STATIC_ASSERT(offsetof(TouchRules, balance) == 28);
FL_STATIC_ASSERT(offsetof(TouchRules, margin) == 32);
FL_STATIC_ASSERT(offsetof(TouchRules, world) == 36);
typedef struct TouchFoot { vec3 offset; vec3 up; int32_t bone; float radius; float above; float below; float release; float weight; float align; } TouchFoot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchFoot) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchFoot) == 4);
FL_STATIC_ASSERT(offsetof(TouchFoot, offset) == 0);
FL_STATIC_ASSERT(offsetof(TouchFoot, up) == 12);
FL_STATIC_ASSERT(offsetof(TouchFoot, bone) == 24);
FL_STATIC_ASSERT(offsetof(TouchFoot, radius) == 28);
FL_STATIC_ASSERT(offsetof(TouchFoot, above) == 32);
FL_STATIC_ASSERT(offsetof(TouchFoot, below) == 36);
FL_STATIC_ASSERT(offsetof(TouchFoot, release) == 40);
FL_STATIC_ASSERT(offsetof(TouchFoot, weight) == 44);
FL_STATIC_ASSERT(offsetof(TouchFoot, align) == 48);
typedef struct TouchRod { vec3 offset; int32_t bone; int32_t end; float radius; int32_t parts; } TouchRod; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchRod) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchRod) == 4);
FL_STATIC_ASSERT(offsetof(TouchRod, offset) == 0);
FL_STATIC_ASSERT(offsetof(TouchRod, bone) == 12);
FL_STATIC_ASSERT(offsetof(TouchRod, end) == 16);
FL_STATIC_ASSERT(offsetof(TouchRod, radius) == 20);
FL_STATIC_ASSERT(offsetof(TouchRod, parts) == 24);
typedef struct TouchThing { vec3 place; vec3 normal; vec3 extent; float radius; Shape kind; } TouchThing; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchThing) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchThing) == 4);
FL_STATIC_ASSERT(offsetof(TouchThing, place) == 0);
FL_STATIC_ASSERT(offsetof(TouchThing, normal) == 12);
FL_STATIC_ASSERT(offsetof(TouchThing, extent) == 24);
FL_STATIC_ASSERT(offsetof(TouchThing, radius) == 36);
FL_STATIC_ASSERT(offsetof(TouchThing, kind) == 40);
typedef struct TouchMass { vec3 offset; int32_t bone; float mass; } TouchMass; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchMass) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchMass) == 4);
FL_STATIC_ASSERT(offsetof(TouchMass, offset) == 0);
FL_STATIC_ASSERT(offsetof(TouchMass, bone) == 12);
FL_STATIC_ASSERT(offsetof(TouchMass, mass) == 16);
typedef struct TouchReport { int32_t supports; int32_t hits; float inside; float off_balance; float off_support; bool supported; bool steady; } TouchReport; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchReport) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchReport) == 4);
FL_STATIC_ASSERT(offsetof(TouchReport, supports) == 0);
FL_STATIC_ASSERT(offsetof(TouchReport, hits) == 4);
FL_STATIC_ASSERT(offsetof(TouchReport, inside) == 8);
FL_STATIC_ASSERT(offsetof(TouchReport, off_balance) == 12);
FL_STATIC_ASSERT(offsetof(TouchReport, off_support) == 16);
FL_STATIC_ASSERT(offsetof(TouchReport, supported) == 20);
FL_STATIC_ASSERT(offsetof(TouchReport, steady) == 21);
typedef struct BodyReport { int32_t rounds; float error; TouchReport touch; bool done; } BodyReport; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BodyReport) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(BodyReport) == 4);
FL_STATIC_ASSERT(offsetof(BodyReport, rounds) == 0);
FL_STATIC_ASSERT(offsetof(BodyReport, error) == 4);
FL_STATIC_ASSERT(offsetof(BodyReport, touch) == 8);
FL_STATIC_ASSERT(offsetof(BodyReport, done) == 32);
typedef struct TouchHost { mat4 host; bool known; bool sees; bool feels; bool moves; } TouchHost; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchHost) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchHost) == 4);
FL_STATIC_ASSERT(offsetof(TouchHost, host) == 0);
FL_STATIC_ASSERT(offsetof(TouchHost, known) == 64);
FL_STATIC_ASSERT(offsetof(TouchHost, sees) == 65);
FL_STATIC_ASSERT(offsetof(TouchHost, feels) == 66);
FL_STATIC_ASSERT(offsetof(TouchHost, moves) == 67);
typedef struct TouchHit { uint64_t surface; vec3 point; vec3 normal; float depth; bool found; } TouchHit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchHit) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchHit) == 8);
FL_STATIC_ASSERT(offsetof(TouchHit, surface) == 0);
FL_STATIC_ASSERT(offsetof(TouchHit, point) == 8);
FL_STATIC_ASSERT(offsetof(TouchHit, normal) == 20);
FL_STATIC_ASSERT(offsetof(TouchHit, depth) == 32);
FL_STATIC_ASSERT(offsetof(TouchHit, found) == 36);
typedef struct TouchFrame { mat4 at; bool found; } TouchFrame; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchFrame) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchFrame) == 4);
FL_STATIC_ASSERT(offsetof(TouchFrame, at) == 0);
FL_STATIC_ASSERT(offsetof(TouchFrame, found) == 64);
typedef struct Planted { uint64_t surface; vec3 anchor; vec3 normal; bool planted; } Planted; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Planted) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Planted) == 8);
FL_STATIC_ASSERT(offsetof(Planted, surface) == 0);
FL_STATIC_ASSERT(offsetof(Planted, anchor) == 8);
FL_STATIC_ASSERT(offsetof(Planted, normal) == 20);
FL_STATIC_ASSERT(offsetof(Planted, planted) == 32);
typedef struct WalkWish { vec3 velocity; vec3 tilt; float holds; float again; float height; float seconds; float weight; } WalkWish; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WalkWish) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(WalkWish) == 4);
FL_STATIC_ASSERT(offsetof(WalkWish, velocity) == 0);
FL_STATIC_ASSERT(offsetof(WalkWish, tilt) == 12);
FL_STATIC_ASSERT(offsetof(WalkWish, holds) == 24);
FL_STATIC_ASSERT(offsetof(WalkWish, again) == 28);
FL_STATIC_ASSERT(offsetof(WalkWish, height) == 32);
FL_STATIC_ASSERT(offsetof(WalkWish, seconds) == 36);
FL_STATIC_ASSERT(offsetof(WalkWish, weight) == 40);
typedef struct WalkReport { vec3 at; vec3 normal; int32_t supports; int32_t steps; float foot_error; float inside; bool active; bool attached; } WalkReport; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WalkReport) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(WalkReport) == 4);
FL_STATIC_ASSERT(offsetof(WalkReport, at) == 0);
FL_STATIC_ASSERT(offsetof(WalkReport, normal) == 12);
FL_STATIC_ASSERT(offsetof(WalkReport, supports) == 24);
FL_STATIC_ASSERT(offsetof(WalkReport, steps) == 28);
FL_STATIC_ASSERT(offsetof(WalkReport, foot_error) == 32);
FL_STATIC_ASSERT(offsetof(WalkReport, inside) == 36);
FL_STATIC_ASSERT(offsetof(WalkReport, active) == 40);
FL_STATIC_ASSERT(offsetof(WalkReport, attached) == 41);
typedef struct WalkNow { uint64_t support; vec3 at; vec3 normal; vec4 turn; mat4 host; mat4 support_frame; float again; int32_t next; WalkReport report; bool started; bool support_framed; } WalkNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WalkNow) == 232);
FL_STATIC_ASSERT(FL_ALIGNOF(WalkNow) == 8);
FL_STATIC_ASSERT(offsetof(WalkNow, support) == 0);
FL_STATIC_ASSERT(offsetof(WalkNow, at) == 8);
FL_STATIC_ASSERT(offsetof(WalkNow, normal) == 20);
FL_STATIC_ASSERT(offsetof(WalkNow, turn) == 32);
FL_STATIC_ASSERT(offsetof(WalkNow, host) == 48);
FL_STATIC_ASSERT(offsetof(WalkNow, support_frame) == 112);
FL_STATIC_ASSERT(offsetof(WalkNow, again) == 176);
FL_STATIC_ASSERT(offsetof(WalkNow, next) == 180);
FL_STATIC_ASSERT(offsetof(WalkNow, report) == 184);
FL_STATIC_ASSERT(offsetof(WalkNow, started) == 228);
FL_STATIC_ASSERT(offsetof(WalkNow, support_framed) == 229);
typedef struct WalkStep { uint64_t surface; vec3 anchor; vec3 normal; vec3 start; vec3 target; vec3 target_normal; vec3 own_anchor; vec3 own_normal; vec3 own_target; vec3 own_target_normal; float elapsed; bool planted; bool swing; bool framed; bool target_framed; } WalkStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WalkStep) == 128);
FL_STATIC_ASSERT(FL_ALIGNOF(WalkStep) == 8);
FL_STATIC_ASSERT(offsetof(WalkStep, surface) == 0);
FL_STATIC_ASSERT(offsetof(WalkStep, anchor) == 8);
FL_STATIC_ASSERT(offsetof(WalkStep, normal) == 20);
FL_STATIC_ASSERT(offsetof(WalkStep, start) == 32);
FL_STATIC_ASSERT(offsetof(WalkStep, target) == 44);
FL_STATIC_ASSERT(offsetof(WalkStep, target_normal) == 56);
FL_STATIC_ASSERT(offsetof(WalkStep, own_anchor) == 68);
FL_STATIC_ASSERT(offsetof(WalkStep, own_normal) == 80);
FL_STATIC_ASSERT(offsetof(WalkStep, own_target) == 92);
FL_STATIC_ASSERT(offsetof(WalkStep, own_target_normal) == 104);
FL_STATIC_ASSERT(offsetof(WalkStep, elapsed) == 116);
FL_STATIC_ASSERT(offsetof(WalkStep, planted) == 120);
FL_STATIC_ASSERT(offsetof(WalkStep, swing) == 121);
FL_STATIC_ASSERT(offsetof(WalkStep, framed) == 122);
FL_STATIC_ASSERT(offsetof(WalkStep, target_framed) == 123);
typedef struct ControlMotion { int32_t clip; int32_t first; int32_t count; int32_t x_by; int32_t y_by; ClipMix kind; bool loop; bool even; } ControlMotion; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlMotion) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlMotion) == 4);
FL_STATIC_ASSERT(offsetof(ControlMotion, clip) == 0);
FL_STATIC_ASSERT(offsetof(ControlMotion, first) == 4);
FL_STATIC_ASSERT(offsetof(ControlMotion, count) == 8);
FL_STATIC_ASSERT(offsetof(ControlMotion, x_by) == 12);
FL_STATIC_ASSERT(offsetof(ControlMotion, y_by) == 16);
FL_STATIC_ASSERT(offsetof(ControlMotion, kind) == 20);
FL_STATIC_ASSERT(offsetof(ControlMotion, loop) == 21);
FL_STATIC_ASSERT(offsetof(ControlMotion, even) == 22);
typedef struct ControlChild { int32_t motion; int32_t by; float threshold; float x; float y; float rate; float offset; } ControlChild; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlChild) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlChild) == 4);
FL_STATIC_ASSERT(offsetof(ControlChild, motion) == 0);
FL_STATIC_ASSERT(offsetof(ControlChild, by) == 4);
FL_STATIC_ASSERT(offsetof(ControlChild, threshold) == 8);
FL_STATIC_ASSERT(offsetof(ControlChild, x) == 12);
FL_STATIC_ASSERT(offsetof(ControlChild, y) == 16);
FL_STATIC_ASSERT(offsetof(ControlChild, rate) == 20);
FL_STATIC_ASSERT(offsetof(ControlChild, offset) == 24);
typedef struct ControlState { int32_t motion; int32_t first; int32_t count; int32_t speed_by; int32_t time_by; int32_t offset_by; float speed; float offset; } ControlState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlState) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlState) == 4);
FL_STATIC_ASSERT(offsetof(ControlState, motion) == 0);
FL_STATIC_ASSERT(offsetof(ControlState, first) == 4);
FL_STATIC_ASSERT(offsetof(ControlState, count) == 8);
FL_STATIC_ASSERT(offsetof(ControlState, speed_by) == 12);
FL_STATIC_ASSERT(offsetof(ControlState, time_by) == 16);
FL_STATIC_ASSERT(offsetof(ControlState, offset_by) == 20);
FL_STATIC_ASSERT(offsetof(ControlState, speed) == 24);
FL_STATIC_ASSERT(offsetof(ControlState, offset) == 28);
typedef struct ControlWay { int32_t to; int32_t first; int32_t count; float exit_time; float time; float offset; ControlBreak breaks; bool exits; bool seconds; bool again; } ControlWay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlWay) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlWay) == 4);
FL_STATIC_ASSERT(offsetof(ControlWay, to) == 0);
FL_STATIC_ASSERT(offsetof(ControlWay, first) == 4);
FL_STATIC_ASSERT(offsetof(ControlWay, count) == 8);
FL_STATIC_ASSERT(offsetof(ControlWay, exit_time) == 12);
FL_STATIC_ASSERT(offsetof(ControlWay, time) == 16);
FL_STATIC_ASSERT(offsetof(ControlWay, offset) == 20);
FL_STATIC_ASSERT(offsetof(ControlWay, breaks) == 24);
FL_STATIC_ASSERT(offsetof(ControlWay, exits) == 25);
FL_STATIC_ASSERT(offsetof(ControlWay, seconds) == 26);
FL_STATIC_ASSERT(offsetof(ControlWay, again) == 27);
typedef struct ControlCondition { int32_t by; int32_t trigger; float threshold; ControlTest asks; } ControlCondition; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlCondition) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlCondition) == 4);
FL_STATIC_ASSERT(offsetof(ControlCondition, by) == 0);
FL_STATIC_ASSERT(offsetof(ControlCondition, trigger) == 4);
FL_STATIC_ASSERT(offsetof(ControlCondition, threshold) == 8);
FL_STATIC_ASSERT(offsetof(ControlCondition, asks) == 12);
typedef struct ControlLayer { int32_t first; int32_t start; int32_t any; int32_t any_count; int32_t weight_by; float weight; bool added; } ControlLayer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlLayer) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlLayer) == 4);
FL_STATIC_ASSERT(offsetof(ControlLayer, first) == 0);
FL_STATIC_ASSERT(offsetof(ControlLayer, start) == 4);
FL_STATIC_ASSERT(offsetof(ControlLayer, any) == 8);
FL_STATIC_ASSERT(offsetof(ControlLayer, any_count) == 12);
FL_STATIC_ASSERT(offsetof(ControlLayer, weight_by) == 16);
FL_STATIC_ASSERT(offsetof(ControlLayer, weight) == 20);
FL_STATIC_ASSERT(offsetof(ControlLayer, added) == 24);
typedef struct ControlInput { int32_t to; int32_t from; float scale; float offset; float low; float high; } ControlInput; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlInput) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlInput) == 4);
FL_STATIC_ASSERT(offsetof(ControlInput, to) == 0);
FL_STATIC_ASSERT(offsetof(ControlInput, from) == 4);
FL_STATIC_ASSERT(offsetof(ControlInput, scale) == 8);
FL_STATIC_ASSERT(offsetof(ControlInput, offset) == 12);
FL_STATIC_ASSERT(offsetof(ControlInput, low) == 16);
FL_STATIC_ASSERT(offsetof(ControlInput, high) == 20);
typedef struct ControlMask { int32_t layer; int32_t node; float part; } ControlMask; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlMask) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlMask) == 4);
FL_STATIC_ASSERT(offsetof(ControlMask, layer) == 0);
FL_STATIC_ASSERT(offsetof(ControlMask, node) == 4);
FL_STATIC_ASSERT(offsetof(ControlMask, part) == 8);
typedef struct ControlPlay { double time; int32_t state; float speed; } ControlPlay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlPlay) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlPlay) == 8);
FL_STATIC_ASSERT(offsetof(ControlPlay, time) == 0);
FL_STATIC_ASSERT(offsetof(ControlPlay, state) == 8);
FL_STATIC_ASSERT(offsetof(ControlPlay, speed) == 12);
typedef struct ControlNow { ControlPlay now; ControlPlay next; ControlPlay cut_now; ControlPlay cut_next; float fade; float fade_time; float cut_fade; float cut_time; float cover; bool frozen; } ControlNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlNow) == 88);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlNow) == 8);
FL_STATIC_ASSERT(offsetof(ControlNow, now) == 0);
FL_STATIC_ASSERT(offsetof(ControlNow, next) == 16);
FL_STATIC_ASSERT(offsetof(ControlNow, cut_now) == 32);
FL_STATIC_ASSERT(offsetof(ControlNow, cut_next) == 48);
FL_STATIC_ASSERT(offsetof(ControlNow, fade) == 64);
FL_STATIC_ASSERT(offsetof(ControlNow, fade_time) == 68);
FL_STATIC_ASSERT(offsetof(ControlNow, cut_fade) == 72);
FL_STATIC_ASSERT(offsetof(ControlNow, cut_time) == 76);
FL_STATIC_ASSERT(offsetof(ControlNow, cover) == 80);
FL_STATIC_ASSERT(offsetof(ControlNow, frozen) == 84);
typedef struct ControlPlan { int32_t count; int32_t places; float cover; } ControlPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlPlan) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlPlan) == 4);
FL_STATIC_ASSERT(offsetof(ControlPlan, count) == 0);
FL_STATIC_ASSERT(offsetof(ControlPlan, places) == 4);
FL_STATIC_ASSERT(offsetof(ControlPlan, cover) == 8);
typedef struct ControlStep { int32_t to; int32_t from; float time; float part; ControlDo work; } ControlStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ControlStep) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(ControlStep) == 4);
FL_STATIC_ASSERT(offsetof(ControlStep, to) == 0);
FL_STATIC_ASSERT(offsetof(ControlStep, from) == 4);
FL_STATIC_ASSERT(offsetof(ControlStep, time) == 8);
FL_STATIC_ASSERT(offsetof(ControlStep, part) == 12);
FL_STATIC_ASSERT(offsetof(ControlStep, work) == 16);
typedef struct GraphNode { int32_t a; int32_t b; int32_t clip; int32_t hip; int32_t knee; int32_t foot; int32_t mask; float weight; float speed; GraphKind kind; bool loop; bool sync; } GraphNode; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GraphNode) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(GraphNode) == 4);
FL_STATIC_ASSERT(offsetof(GraphNode, a) == 0);
FL_STATIC_ASSERT(offsetof(GraphNode, b) == 4);
FL_STATIC_ASSERT(offsetof(GraphNode, clip) == 8);
FL_STATIC_ASSERT(offsetof(GraphNode, hip) == 12);
FL_STATIC_ASSERT(offsetof(GraphNode, knee) == 16);
FL_STATIC_ASSERT(offsetof(GraphNode, foot) == 20);
FL_STATIC_ASSERT(offsetof(GraphNode, mask) == 24);
FL_STATIC_ASSERT(offsetof(GraphNode, weight) == 28);
FL_STATIC_ASSERT(offsetof(GraphNode, speed) == 32);
FL_STATIC_ASSERT(offsetof(GraphNode, kind) == 36);
FL_STATIC_ASSERT(offsetof(GraphNode, loop) == 37);
FL_STATIC_ASSERT(offsetof(GraphNode, sync) == 38);
typedef struct GraphWay { int32_t to; int32_t first; int32_t count; float fade; float after; } GraphWay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GraphWay) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(GraphWay) == 4);
FL_STATIC_ASSERT(offsetof(GraphWay, to) == 0);
FL_STATIC_ASSERT(offsetof(GraphWay, first) == 4);
FL_STATIC_ASSERT(offsetof(GraphWay, count) == 8);
FL_STATIC_ASSERT(offsetof(GraphWay, fade) == 12);
FL_STATIC_ASSERT(offsetof(GraphWay, after) == 16);
typedef struct GraphCondition { int32_t parameter; float value; GraphTest test_is; } GraphCondition; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GraphCondition) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(GraphCondition) == 4);
FL_STATIC_ASSERT(offsetof(GraphCondition, parameter) == 0);
FL_STATIC_ASSERT(offsetof(GraphCondition, value) == 4);
FL_STATIC_ASSERT(offsetof(GraphCondition, test_is) == 8);
typedef struct GraphClip { int32_t clock; int32_t first; int32_t count; int32_t leader; float speed; float length; float other_speed; float other_length; float part; bool loop; bool pair; bool second; } GraphClip; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GraphClip) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(GraphClip) == 4);
FL_STATIC_ASSERT(offsetof(GraphClip, clock) == 0);
FL_STATIC_ASSERT(offsetof(GraphClip, first) == 4);
FL_STATIC_ASSERT(offsetof(GraphClip, count) == 8);
FL_STATIC_ASSERT(offsetof(GraphClip, leader) == 12);
FL_STATIC_ASSERT(offsetof(GraphClip, speed) == 16);
FL_STATIC_ASSERT(offsetof(GraphClip, length) == 20);
FL_STATIC_ASSERT(offsetof(GraphClip, other_speed) == 24);
FL_STATIC_ASSERT(offsetof(GraphClip, other_length) == 28);
FL_STATIC_ASSERT(offsetof(GraphClip, part) == 32);
FL_STATIC_ASSERT(offsetof(GraphClip, loop) == 36);
FL_STATIC_ASSERT(offsetof(GraphClip, pair) == 37);
FL_STATIC_ASSERT(offsetof(GraphClip, second) == 38);
typedef struct GraphClock { double all; double time; bool fresh; } GraphClock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GraphClock) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(GraphClock) == 8);
FL_STATIC_ASSERT(offsetof(GraphClock, all) == 0);
FL_STATIC_ASSERT(offsetof(GraphClock, time) == 8);
FL_STATIC_ASSERT(offsetof(GraphClock, fresh) == 16);
typedef struct GraphTold { int64_t round; float part; int32_t clip; int32_t note; } GraphTold; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GraphTold) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(GraphTold) == 8);
FL_STATIC_ASSERT(offsetof(GraphTold, round) == 0);
FL_STATIC_ASSERT(offsetof(GraphTold, part) == 8);
FL_STATIC_ASSERT(offsetof(GraphTold, clip) == 12);
FL_STATIC_ASSERT(offsetof(GraphTold, note) == 16);
typedef struct SplatSize { int32_t count; int32_t degree; } SplatSize; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SplatSize) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(SplatSize) == 4);
FL_STATIC_ASSERT(offsetof(SplatSize, count) == 0);
FL_STATIC_ASSERT(offsetof(SplatSize, degree) == 4);
typedef struct SplatAsk { int32_t most; int32_t degree; bool convert; bool clean; } SplatAsk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SplatAsk) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SplatAsk) == 4);
FL_STATIC_ASSERT(offsetof(SplatAsk, most) == 0);
FL_STATIC_ASSERT(offsetof(SplatAsk, degree) == 4);
FL_STATIC_ASSERT(offsetof(SplatAsk, convert) == 8);
FL_STATIC_ASSERT(offsetof(SplatAsk, clean) == 9);
typedef struct SplatAbout { int32_t declared; int32_t degree; int32_t dropped; int32_t count; int32_t room; int32_t cloud_degree; SplatKind kind; SplatFrame frame; bool smoothed; } SplatAbout; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SplatAbout) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(SplatAbout) == 4);
FL_STATIC_ASSERT(offsetof(SplatAbout, declared) == 0);
FL_STATIC_ASSERT(offsetof(SplatAbout, degree) == 4);
FL_STATIC_ASSERT(offsetof(SplatAbout, dropped) == 8);
FL_STATIC_ASSERT(offsetof(SplatAbout, count) == 12);
FL_STATIC_ASSERT(offsetof(SplatAbout, room) == 16);
FL_STATIC_ASSERT(offsetof(SplatAbout, cloud_degree) == 20);
FL_STATIC_ASSERT(offsetof(SplatAbout, kind) == 24);
FL_STATIC_ASSERT(offsetof(SplatAbout, frame) == 25);
FL_STATIC_ASSERT(offsetof(SplatAbout, smoothed) == 26);
typedef struct SplatChunk { float x; float y; float z; float radius; int32_t first; int32_t count; } SplatChunk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SplatChunk) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SplatChunk) == 4);
FL_STATIC_ASSERT(offsetof(SplatChunk, x) == 0);
FL_STATIC_ASSERT(offsetof(SplatChunk, y) == 4);
FL_STATIC_ASSERT(offsetof(SplatChunk, z) == 8);
FL_STATIC_ASSERT(offsetof(SplatChunk, radius) == 12);
FL_STATIC_ASSERT(offsetof(SplatChunk, first) == 16);
FL_STATIC_ASSERT(offsetof(SplatChunk, count) == 20);
typedef struct SplatEdit { vec3 low; vec3 high; float cover; float size; bool boxed; bool grounded; } SplatEdit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SplatEdit) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(SplatEdit) == 4);
FL_STATIC_ASSERT(offsetof(SplatEdit, low) == 0);
FL_STATIC_ASSERT(offsetof(SplatEdit, high) == 12);
FL_STATIC_ASSERT(offsetof(SplatEdit, cover) == 24);
FL_STATIC_ASSERT(offsetof(SplatEdit, size) == 28);
FL_STATIC_ASSERT(offsetof(SplatEdit, boxed) == 32);
FL_STATIC_ASSERT(offsetof(SplatEdit, grounded) == 33);
typedef struct SplatLook { vec4 right; vec4 up; vec4 back; vec4 origin; vec4 eye; vec4 focal; vec4 depth; int32_t count; int32_t degree; int32_t more; int32_t flags; } SplatLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SplatLook) == 128);
FL_STATIC_ASSERT(FL_ALIGNOF(SplatLook) == 4);
FL_STATIC_ASSERT(offsetof(SplatLook, right) == 0);
FL_STATIC_ASSERT(offsetof(SplatLook, up) == 16);
FL_STATIC_ASSERT(offsetof(SplatLook, back) == 32);
FL_STATIC_ASSERT(offsetof(SplatLook, origin) == 48);
FL_STATIC_ASSERT(offsetof(SplatLook, eye) == 64);
FL_STATIC_ASSERT(offsetof(SplatLook, focal) == 80);
FL_STATIC_ASSERT(offsetof(SplatLook, depth) == 96);
FL_STATIC_ASSERT(offsetof(SplatLook, count) == 112);
FL_STATIC_ASSERT(offsetof(SplatLook, degree) == 116);
FL_STATIC_ASSERT(offsetof(SplatLook, more) == 120);
FL_STATIC_ASSERT(offsetof(SplatLook, flags) == 124);
typedef struct SplatShot { int32_t wide; int32_t high; float yaw; float pitch; float far; float open; int32_t ground; } SplatShot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SplatShot) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(SplatShot) == 4);
FL_STATIC_ASSERT(offsetof(SplatShot, wide) == 0);
FL_STATIC_ASSERT(offsetof(SplatShot, high) == 4);
FL_STATIC_ASSERT(offsetof(SplatShot, yaw) == 8);
FL_STATIC_ASSERT(offsetof(SplatShot, pitch) == 12);
FL_STATIC_ASSERT(offsetof(SplatShot, far) == 16);
FL_STATIC_ASSERT(offsetof(SplatShot, open) == 20);
FL_STATIC_ASSERT(offsetof(SplatShot, ground) == 24);
typedef struct SplatGrid { float x; float z; float cell; float low; int32_t wide; int32_t deep; } SplatGrid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SplatGrid) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SplatGrid) == 4);
FL_STATIC_ASSERT(offsetof(SplatGrid, x) == 0);
FL_STATIC_ASSERT(offsetof(SplatGrid, z) == 4);
FL_STATIC_ASSERT(offsetof(SplatGrid, cell) == 8);
FL_STATIC_ASSERT(offsetof(SplatGrid, low) == 12);
FL_STATIC_ASSERT(offsetof(SplatGrid, wide) == 16);
FL_STATIC_ASSERT(offsetof(SplatGrid, deep) == 20);
typedef struct StrataCut { int32_t count; int32_t missing; bool good; bool past; } StrataCut; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrataCut) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(StrataCut) == 4);
FL_STATIC_ASSERT(offsetof(StrataCut, count) == 0);
FL_STATIC_ASSERT(offsetof(StrataCut, missing) == 4);
FL_STATIC_ASSERT(offsetof(StrataCut, good) == 8);
FL_STATIC_ASSERT(offsetof(StrataCut, past) == 9);
typedef struct StrataAsk { int64_t most; float pixels; float calm; bool known; } StrataAsk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrataAsk) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(StrataAsk) == 8);
FL_STATIC_ASSERT(offsetof(StrataAsk, most) == 0);
FL_STATIC_ASSERT(offsetof(StrataAsk, pixels) == 8);
FL_STATIC_ASSERT(offsetof(StrataAsk, calm) == 12);
FL_STATIC_ASSERT(offsetof(StrataAsk, known) == 16);
typedef struct StrataPlan { int64_t triangles; StrataCut cut; int32_t culled; } StrataPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrataPlan) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(StrataPlan) == 8);
FL_STATIC_ASSERT(offsetof(StrataPlan, triangles) == 0);
FL_STATIC_ASSERT(offsetof(StrataPlan, cut) == 8);
FL_STATIC_ASSERT(offsetof(StrataPlan, culled) == 20);
typedef struct StrataSight { mat4 clip; float width; float height; bool zero; bool cull; bool calm; } StrataSight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrataSight) == 76);
FL_STATIC_ASSERT(FL_ALIGNOF(StrataSight) == 4);
FL_STATIC_ASSERT(offsetof(StrataSight, clip) == 0);
FL_STATIC_ASSERT(offsetof(StrataSight, width) == 64);
FL_STATIC_ASSERT(offsetof(StrataSight, height) == 68);
FL_STATIC_ASSERT(offsetof(StrataSight, zero) == 72);
FL_STATIC_ASSERT(offsetof(StrataSight, cull) == 73);
FL_STATIC_ASSERT(offsetof(StrataSight, calm) == 74);
typedef struct ClusterDraw { int64_t indices; int32_t runs; int32_t culled; int32_t coarser; } ClusterDraw; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClusterDraw) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ClusterDraw) == 8);
FL_STATIC_ASSERT(offsetof(ClusterDraw, indices) == 0);
FL_STATIC_ASSERT(offsetof(ClusterDraw, runs) == 8);
FL_STATIC_ASSERT(offsetof(ClusterDraw, culled) == 12);
FL_STATIC_ASSERT(offsetof(ClusterDraw, coarser) == 16);
typedef struct ClusterAsk { mat4 clip; float width; float height; float error; bool coarse; bool behind; bool zero; } ClusterAsk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ClusterAsk) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(ClusterAsk) == 4);
FL_STATIC_ASSERT(offsetof(ClusterAsk, clip) == 0);
FL_STATIC_ASSERT(offsetof(ClusterAsk, width) == 64);
FL_STATIC_ASSERT(offsetof(ClusterAsk, height) == 68);
FL_STATIC_ASSERT(offsetof(ClusterAsk, error) == 72);
FL_STATIC_ASSERT(offsetof(ClusterAsk, coarse) == 76);
FL_STATIC_ASSERT(offsetof(ClusterAsk, behind) == 77);
FL_STATIC_ASSERT(offsetof(ClusterAsk, zero) == 78);
typedef struct VertexRange { int32_t low; int32_t high; } VertexRange; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(VertexRange) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(VertexRange) == 4);
FL_STATIC_ASSERT(offsetof(VertexRange, low) == 0);
FL_STATIC_ASSERT(offsetof(VertexRange, high) == 4);
typedef struct Sizes { int32_t vertices; int32_t indices; } Sizes; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Sizes) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Sizes) == 4);
FL_STATIC_ASSERT(offsetof(Sizes, vertices) == 0);
FL_STATIC_ASSERT(offsetof(Sizes, indices) == 4);
typedef struct StrataKey { uint64_t all; uint64_t builder; uint64_t options; uint64_t layout; uint64_t materials; uint64_t indices; uint64_t vertices; uint64_t points; uint64_t corners; } StrataKey; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrataKey) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(StrataKey) == 8);
FL_STATIC_ASSERT(offsetof(StrataKey, all) == 0);
FL_STATIC_ASSERT(offsetof(StrataKey, builder) == 8);
FL_STATIC_ASSERT(offsetof(StrataKey, options) == 16);
FL_STATIC_ASSERT(offsetof(StrataKey, layout) == 24);
FL_STATIC_ASSERT(offsetof(StrataKey, materials) == 32);
FL_STATIC_ASSERT(offsetof(StrataKey, indices) == 40);
FL_STATIC_ASSERT(offsetof(StrataKey, vertices) == 48);
FL_STATIC_ASSERT(offsetof(StrataKey, points) == 56);
FL_STATIC_ASSERT(offsetof(StrataKey, corners) == 64);
typedef struct StrataGrid { double x; double y; double z; double step; double u; double v; double picture; } StrataGrid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrataGrid) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(StrataGrid) == 8);
FL_STATIC_ASSERT(offsetof(StrataGrid, x) == 0);
FL_STATIC_ASSERT(offsetof(StrataGrid, y) == 8);
FL_STATIC_ASSERT(offsetof(StrataGrid, z) == 16);
FL_STATIC_ASSERT(offsetof(StrataGrid, step) == 24);
FL_STATIC_ASSERT(offsetof(StrataGrid, u) == 32);
FL_STATIC_ASSERT(offsetof(StrataGrid, v) == 40);
FL_STATIC_ASSERT(offsetof(StrataGrid, picture) == 48);
typedef struct StrataRoom { int64_t most; int64_t frame; int64_t finished; int32_t size; int32_t own_size; } StrataRoom; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrataRoom) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(StrataRoom) == 8);
FL_STATIC_ASSERT(offsetof(StrataRoom, most) == 0);
FL_STATIC_ASSERT(offsetof(StrataRoom, frame) == 8);
FL_STATIC_ASSERT(offsetof(StrataRoom, finished) == 16);
FL_STATIC_ASSERT(offsetof(StrataRoom, size) == 24);
FL_STATIC_ASSERT(offsetof(StrataRoom, own_size) == 28);
typedef struct StoneSearch { float smallest; float largest; float depth; float high; float wide; float full; } StoneSearch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StoneSearch) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(StoneSearch) == 4);
FL_STATIC_ASSERT(offsetof(StoneSearch, smallest) == 0);
FL_STATIC_ASSERT(offsetof(StoneSearch, largest) == 4);
FL_STATIC_ASSERT(offsetof(StoneSearch, depth) == 8);
FL_STATIC_ASSERT(offsetof(StoneSearch, high) == 12);
FL_STATIC_ASSERT(offsetof(StoneSearch, wide) == 16);
FL_STATIC_ASSERT(offsetof(StoneSearch, full) == 20);
typedef struct GroundPatch { double scale; double x0; double z0; double x1; double z1; uint32_t seed; bool mixed; } GroundPatch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundPatch) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundPatch) == 8);
FL_STATIC_ASSERT(offsetof(GroundPatch, scale) == 0);
FL_STATIC_ASSERT(offsetof(GroundPatch, x0) == 8);
FL_STATIC_ASSERT(offsetof(GroundPatch, z0) == 16);
FL_STATIC_ASSERT(offsetof(GroundPatch, x1) == 24);
FL_STATIC_ASSERT(offsetof(GroundPatch, z1) == 32);
FL_STATIC_ASSERT(offsetof(GroundPatch, seed) == 40);
FL_STATIC_ASSERT(offsetof(GroundPatch, mixed) == 44);
typedef struct PlacedStone { double x; double z; float turn; int32_t stone; } PlacedStone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlacedStone) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PlacedStone) == 8);
FL_STATIC_ASSERT(offsetof(PlacedStone, x) == 0);
FL_STATIC_ASSERT(offsetof(PlacedStone, z) == 8);
FL_STATIC_ASSERT(offsetof(PlacedStone, turn) == 16);
FL_STATIC_ASSERT(offsetof(PlacedStone, stone) == 20);
typedef struct CaptureHead { int32_t at; int32_t frames; int32_t channels; float step; } CaptureHead; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CaptureHead) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(CaptureHead) == 4);
FL_STATIC_ASSERT(offsetof(CaptureHead, at) == 0);
FL_STATIC_ASSERT(offsetof(CaptureHead, frames) == 4);
FL_STATIC_ASSERT(offsetof(CaptureHead, channels) == 8);
FL_STATIC_ASSERT(offsetof(CaptureHead, step) == 12);
typedef struct StrideBone { int32_t source; int32_t target; int32_t source_aim; int32_t target_aim; int32_t source_left; int32_t source_right; int32_t target_left; int32_t target_right; } StrideBone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrideBone) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(StrideBone) == 4);
FL_STATIC_ASSERT(offsetof(StrideBone, source) == 0);
FL_STATIC_ASSERT(offsetof(StrideBone, target) == 4);
FL_STATIC_ASSERT(offsetof(StrideBone, source_aim) == 8);
FL_STATIC_ASSERT(offsetof(StrideBone, target_aim) == 12);
FL_STATIC_ASSERT(offsetof(StrideBone, source_left) == 16);
FL_STATIC_ASSERT(offsetof(StrideBone, source_right) == 20);
FL_STATIC_ASSERT(offsetof(StrideBone, target_left) == 24);
FL_STATIC_ASSERT(offsetof(StrideBone, target_right) == 28);
typedef struct StrideLeg { int32_t hip; int32_t knee; int32_t ankle; int32_t ball; int32_t source_ankle; int32_t source_ball; } StrideLeg; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrideLeg) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(StrideLeg) == 4);
FL_STATIC_ASSERT(offsetof(StrideLeg, hip) == 0);
FL_STATIC_ASSERT(offsetof(StrideLeg, knee) == 4);
FL_STATIC_ASSERT(offsetof(StrideLeg, ankle) == 8);
FL_STATIC_ASSERT(offsetof(StrideLeg, ball) == 12);
FL_STATIC_ASSERT(offsetof(StrideLeg, source_ankle) == 16);
FL_STATIC_ASSERT(offsetof(StrideLeg, source_ball) == 20);
typedef struct StrideWish { float shortest; float longest; int32_t cycles; float blend; int32_t trunk_base; int32_t trunk_top; int32_t neck_base; int32_t head; float lean; float gaze; float still_speed; float window; float full_at; bool holds; bool toes; bool heels; } StrideWish; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrideWish) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(StrideWish) == 4);
FL_STATIC_ASSERT(offsetof(StrideWish, shortest) == 0);
FL_STATIC_ASSERT(offsetof(StrideWish, longest) == 4);
FL_STATIC_ASSERT(offsetof(StrideWish, cycles) == 8);
FL_STATIC_ASSERT(offsetof(StrideWish, blend) == 12);
FL_STATIC_ASSERT(offsetof(StrideWish, trunk_base) == 16);
FL_STATIC_ASSERT(offsetof(StrideWish, trunk_top) == 20);
FL_STATIC_ASSERT(offsetof(StrideWish, neck_base) == 24);
FL_STATIC_ASSERT(offsetof(StrideWish, head) == 28);
FL_STATIC_ASSERT(offsetof(StrideWish, lean) == 32);
FL_STATIC_ASSERT(offsetof(StrideWish, gaze) == 36);
FL_STATIC_ASSERT(offsetof(StrideWish, still_speed) == 40);
FL_STATIC_ASSERT(offsetof(StrideWish, window) == 44);
FL_STATIC_ASSERT(offsetof(StrideWish, full_at) == 48);
FL_STATIC_ASSERT(offsetof(StrideWish, holds) == 52);
FL_STATIC_ASSERT(offsetof(StrideWish, toes) == 53);
FL_STATIC_ASSERT(offsetof(StrideWish, heels) == 54);
typedef struct StrideFound { int32_t first; int32_t last; int32_t bones; int32_t blended; int32_t channels; float stride; float speed; float length; float mismatch; float slide; float lean; float gaze; float gaze_low; float gaze_high; int32_t left_toe; int32_t right_toe; vec3 left_toe_at; vec3 right_toe_at; bool left_toe_known; bool right_toe_known; } StrideFound; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrideFound) == 92);
FL_STATIC_ASSERT(FL_ALIGNOF(StrideFound) == 4);
FL_STATIC_ASSERT(offsetof(StrideFound, first) == 0);
FL_STATIC_ASSERT(offsetof(StrideFound, last) == 4);
FL_STATIC_ASSERT(offsetof(StrideFound, bones) == 8);
FL_STATIC_ASSERT(offsetof(StrideFound, blended) == 12);
FL_STATIC_ASSERT(offsetof(StrideFound, channels) == 16);
FL_STATIC_ASSERT(offsetof(StrideFound, stride) == 20);
FL_STATIC_ASSERT(offsetof(StrideFound, speed) == 24);
FL_STATIC_ASSERT(offsetof(StrideFound, length) == 28);
FL_STATIC_ASSERT(offsetof(StrideFound, mismatch) == 32);
FL_STATIC_ASSERT(offsetof(StrideFound, slide) == 36);
FL_STATIC_ASSERT(offsetof(StrideFound, lean) == 40);
FL_STATIC_ASSERT(offsetof(StrideFound, gaze) == 44);
FL_STATIC_ASSERT(offsetof(StrideFound, gaze_low) == 48);
FL_STATIC_ASSERT(offsetof(StrideFound, gaze_high) == 52);
FL_STATIC_ASSERT(offsetof(StrideFound, left_toe) == 56);
FL_STATIC_ASSERT(offsetof(StrideFound, right_toe) == 60);
FL_STATIC_ASSERT(offsetof(StrideFound, left_toe_at) == 64);
FL_STATIC_ASSERT(offsetof(StrideFound, right_toe_at) == 76);
FL_STATIC_ASSERT(offsetof(StrideFound, left_toe_known) == 88);
FL_STATIC_ASSERT(offsetof(StrideFound, right_toe_known) == 89);
typedef struct WalkBones { int32_t root; int32_t left_hip; int32_t left_knee; int32_t left_ankle; int32_t right_hip; int32_t right_knee; int32_t right_ankle; int32_t left_shoulder; int32_t right_shoulder; int32_t left_elbow; int32_t right_elbow; int32_t neck; int32_t head; int32_t torso; } WalkBones; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WalkBones) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(WalkBones) == 4);
FL_STATIC_ASSERT(offsetof(WalkBones, root) == 0);
FL_STATIC_ASSERT(offsetof(WalkBones, left_hip) == 4);
FL_STATIC_ASSERT(offsetof(WalkBones, left_knee) == 8);
FL_STATIC_ASSERT(offsetof(WalkBones, left_ankle) == 12);
FL_STATIC_ASSERT(offsetof(WalkBones, right_hip) == 16);
FL_STATIC_ASSERT(offsetof(WalkBones, right_knee) == 20);
FL_STATIC_ASSERT(offsetof(WalkBones, right_ankle) == 24);
FL_STATIC_ASSERT(offsetof(WalkBones, left_shoulder) == 28);
FL_STATIC_ASSERT(offsetof(WalkBones, right_shoulder) == 32);
FL_STATIC_ASSERT(offsetof(WalkBones, left_elbow) == 36);
FL_STATIC_ASSERT(offsetof(WalkBones, right_elbow) == 40);
FL_STATIC_ASSERT(offsetof(WalkBones, neck) == 44);
FL_STATIC_ASSERT(offsetof(WalkBones, head) == 48);
FL_STATIC_ASSERT(offsetof(WalkBones, torso) == 52);
typedef struct WalkMaking { float length; float hips; float knees; float arms; float bob; float speed; int32_t keys; } WalkMaking; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WalkMaking) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(WalkMaking) == 4);
FL_STATIC_ASSERT(offsetof(WalkMaking, length) == 0);
FL_STATIC_ASSERT(offsetof(WalkMaking, hips) == 4);
FL_STATIC_ASSERT(offsetof(WalkMaking, knees) == 8);
FL_STATIC_ASSERT(offsetof(WalkMaking, arms) == 12);
FL_STATIC_ASSERT(offsetof(WalkMaking, bob) == 16);
FL_STATIC_ASSERT(offsetof(WalkMaking, speed) == 20);
FL_STATIC_ASSERT(offsetof(WalkMaking, keys) == 24);
typedef struct StrideQuality { int32_t keys; float step; vec3 stride; float gap; float jump; int32_t jump_node; float ratio; int32_t ratio_node; float turn_jump; float turn_ratio; int32_t turn_node; } StrideQuality; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrideQuality) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(StrideQuality) == 4);
FL_STATIC_ASSERT(offsetof(StrideQuality, keys) == 0);
FL_STATIC_ASSERT(offsetof(StrideQuality, step) == 4);
FL_STATIC_ASSERT(offsetof(StrideQuality, stride) == 8);
FL_STATIC_ASSERT(offsetof(StrideQuality, gap) == 20);
FL_STATIC_ASSERT(offsetof(StrideQuality, jump) == 24);
FL_STATIC_ASSERT(offsetof(StrideQuality, jump_node) == 28);
FL_STATIC_ASSERT(offsetof(StrideQuality, ratio) == 32);
FL_STATIC_ASSERT(offsetof(StrideQuality, ratio_node) == 36);
FL_STATIC_ASSERT(offsetof(StrideQuality, turn_jump) == 40);
FL_STATIC_ASSERT(offsetof(StrideQuality, turn_ratio) == 44);
FL_STATIC_ASSERT(offsetof(StrideQuality, turn_node) == 48);
typedef struct StrideCheck { float contact; float floor; float stands; int32_t left_toe; int32_t right_toe; vec3 left_toe_at; vec3 right_toe_at; } StrideCheck; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrideCheck) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(StrideCheck) == 4);
FL_STATIC_ASSERT(offsetof(StrideCheck, contact) == 0);
FL_STATIC_ASSERT(offsetof(StrideCheck, floor) == 4);
FL_STATIC_ASSERT(offsetof(StrideCheck, stands) == 8);
FL_STATIC_ASSERT(offsetof(StrideCheck, left_toe) == 12);
FL_STATIC_ASSERT(offsetof(StrideCheck, right_toe) == 16);
FL_STATIC_ASSERT(offsetof(StrideCheck, left_toe_at) == 20);
FL_STATIC_ASSERT(offsetof(StrideCheck, right_toe_at) == 32);
typedef struct StrideFoot { int32_t plants; float part; float mean_speed; float top_speed; float drift; float slides; float heel_slides; float toe_slides; float sinks; float heel_sinks; float toe_sinks; float clear; float slide_speed; } StrideFoot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StrideFoot) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(StrideFoot) == 4);
FL_STATIC_ASSERT(offsetof(StrideFoot, plants) == 0);
FL_STATIC_ASSERT(offsetof(StrideFoot, part) == 4);
FL_STATIC_ASSERT(offsetof(StrideFoot, mean_speed) == 8);
FL_STATIC_ASSERT(offsetof(StrideFoot, top_speed) == 12);
FL_STATIC_ASSERT(offsetof(StrideFoot, drift) == 16);
FL_STATIC_ASSERT(offsetof(StrideFoot, slides) == 20);
FL_STATIC_ASSERT(offsetof(StrideFoot, heel_slides) == 24);
FL_STATIC_ASSERT(offsetof(StrideFoot, toe_slides) == 28);
FL_STATIC_ASSERT(offsetof(StrideFoot, sinks) == 32);
FL_STATIC_ASSERT(offsetof(StrideFoot, heel_sinks) == 36);
FL_STATIC_ASSERT(offsetof(StrideFoot, toe_sinks) == 40);
FL_STATIC_ASSERT(offsetof(StrideFoot, clear) == 44);
FL_STATIC_ASSERT(offsetof(StrideFoot, slide_speed) == 48);
typedef struct FootRules { float most; float from; float until; } FootRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FootRules) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(FootRules) == 4);
FL_STATIC_ASSERT(offsetof(FootRules, most) == 0);
FL_STATIC_ASSERT(offsetof(FootRules, from) == 4);
FL_STATIC_ASSERT(offsetof(FootRules, until) == 8);
typedef struct FootHold { vec3 at; bool on; } FootHold; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FootHold) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(FootHold) == 4);
FL_STATIC_ASSERT(offsetof(FootHold, at) == 0);
FL_STATIC_ASSERT(offsetof(FootHold, on) == 12);
typedef struct SwayWish { vec3 pivot; vec3 tip; int32_t parent; int32_t mask; float stiffness; float flex; bool own_stiffness; bool own_flex; } SwayWish; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwayWish) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(SwayWish) == 4);
FL_STATIC_ASSERT(offsetof(SwayWish, pivot) == 0);
FL_STATIC_ASSERT(offsetof(SwayWish, tip) == 12);
FL_STATIC_ASSERT(offsetof(SwayWish, parent) == 24);
FL_STATIC_ASSERT(offsetof(SwayWish, mask) == 28);
FL_STATIC_ASSERT(offsetof(SwayWish, stiffness) == 32);
FL_STATIC_ASSERT(offsetof(SwayWish, flex) == 36);
FL_STATIC_ASSERT(offsetof(SwayWish, own_stiffness) == 40);
FL_STATIC_ASSERT(offsetof(SwayWish, own_flex) == 41);
typedef struct SwayLevel { int32_t mask; float stiffness; float flex; } SwayLevel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwayLevel) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SwayLevel) == 4);
FL_STATIC_ASSERT(offsetof(SwayLevel, mask) == 0);
FL_STATIC_ASSERT(offsetof(SwayLevel, stiffness) == 4);
FL_STATIC_ASSERT(offsetof(SwayLevel, flex) == 8);
typedef struct SwayPart { vec3 pivot; vec3 axis; float length; float stiffness; float flex; float phase; uint16_t parent; uint8_t mask; uint8_t depth; } SwayPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwayPart) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(SwayPart) == 4);
FL_STATIC_ASSERT(offsetof(SwayPart, pivot) == 0);
FL_STATIC_ASSERT(offsetof(SwayPart, axis) == 12);
FL_STATIC_ASSERT(offsetof(SwayPart, length) == 24);
FL_STATIC_ASSERT(offsetof(SwayPart, stiffness) == 28);
FL_STATIC_ASSERT(offsetof(SwayPart, flex) == 32);
FL_STATIC_ASSERT(offsetof(SwayPart, phase) == 36);
FL_STATIC_ASSERT(offsetof(SwayPart, parent) == 40);
FL_STATIC_ASSERT(offsetof(SwayPart, mask) == 42);
FL_STATIC_ASSERT(offsetof(SwayPart, depth) == 43);
typedef struct SwayWind { float x; float z; float phase; float gust; } SwayWind; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwayWind) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SwayWind) == 4);
FL_STATIC_ASSERT(offsetof(SwayWind, x) == 0);
FL_STATIC_ASSERT(offsetof(SwayWind, z) == 4);
FL_STATIC_ASSERT(offsetof(SwayWind, phase) == 8);
FL_STATIC_ASSERT(offsetof(SwayWind, gust) == 12);
typedef struct SwayLine { vec3 a; vec3 b; int32_t colour; } SwayLine; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwayLine) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(SwayLine) == 4);
FL_STATIC_ASSERT(offsetof(SwayLine, a) == 0);
FL_STATIC_ASSERT(offsetof(SwayLine, b) == 12);
FL_STATIC_ASSERT(offsetof(SwayLine, colour) == 24);
typedef struct SwaySpec { int64_t seed; float flutter; } SwaySpec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwaySpec) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SwaySpec) == 8);
FL_STATIC_ASSERT(offsetof(SwaySpec, seed) == 0);
FL_STATIC_ASSERT(offsetof(SwaySpec, flutter) == 8);
typedef struct SwayRule { float stiffness; float flex; float flutter; bool own_stiffness; bool own_flex; bool own_flutter; } SwayRule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwayRule) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SwayRule) == 4);
FL_STATIC_ASSERT(offsetof(SwayRule, stiffness) == 0);
FL_STATIC_ASSERT(offsetof(SwayRule, flex) == 4);
FL_STATIC_ASSERT(offsetof(SwayRule, flutter) == 8);
FL_STATIC_ASSERT(offsetof(SwayRule, own_stiffness) == 12);
FL_STATIC_ASSERT(offsetof(SwayRule, own_flex) == 13);
FL_STATIC_ASSERT(offsetof(SwayRule, own_flutter) == 14);
typedef struct CardLook { vec4 colour; vec2 scale; vec2 offset; float cut; int32_t wide; int32_t tall; int32_t shade_wide; int32_t shade_tall; bool both_sides; } CardLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardLook) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(CardLook) == 4);
FL_STATIC_ASSERT(offsetof(CardLook, colour) == 0);
FL_STATIC_ASSERT(offsetof(CardLook, scale) == 16);
FL_STATIC_ASSERT(offsetof(CardLook, offset) == 24);
FL_STATIC_ASSERT(offsetof(CardLook, cut) == 32);
FL_STATIC_ASSERT(offsetof(CardLook, wide) == 36);
FL_STATIC_ASSERT(offsetof(CardLook, tall) == 40);
FL_STATIC_ASSERT(offsetof(CardLook, shade_wide) == 44);
FL_STATIC_ASSERT(offsetof(CardLook, shade_tall) == 48);
FL_STATIC_ASSERT(offsetof(CardLook, both_sides) == 52);
typedef struct CardShot { vec3 low; vec3 high; vec3 light; float cosine; float sine; float across; float up; float foot; int32_t wide; int32_t tall; CardKind kind; bool leaves; } CardShot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardShot) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(CardShot) == 4);
FL_STATIC_ASSERT(offsetof(CardShot, low) == 0);
FL_STATIC_ASSERT(offsetof(CardShot, high) == 12);
FL_STATIC_ASSERT(offsetof(CardShot, light) == 24);
FL_STATIC_ASSERT(offsetof(CardShot, cosine) == 36);
FL_STATIC_ASSERT(offsetof(CardShot, sine) == 40);
FL_STATIC_ASSERT(offsetof(CardShot, across) == 44);
FL_STATIC_ASSERT(offsetof(CardShot, up) == 48);
FL_STATIC_ASSERT(offsetof(CardShot, foot) == 52);
FL_STATIC_ASSERT(offsetof(CardShot, wide) == 56);
FL_STATIC_ASSERT(offsetof(CardShot, tall) == 60);
FL_STATIC_ASSERT(offsetof(CardShot, kind) == 64);
FL_STATIC_ASSERT(offsetof(CardShot, leaves) == 65);
typedef struct CardBox { int32_t x0; int32_t y0; int32_t x1; int32_t y1; } CardBox; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardBox) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(CardBox) == 4);
FL_STATIC_ASSERT(offsetof(CardBox, x0) == 0);
FL_STATIC_ASSERT(offsetof(CardBox, y0) == 4);
FL_STATIC_ASSERT(offsetof(CardBox, x1) == 8);
FL_STATIC_ASSERT(offsetof(CardBox, y1) == 12);
typedef struct Bough { int32_t x0; int32_t y0; int32_t z0; int32_t x1; int32_t y1; int32_t z1; int32_t from; int32_t to; int32_t parent; } Bough; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Bough) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(Bough) == 4);
FL_STATIC_ASSERT(offsetof(Bough, x0) == 0);
FL_STATIC_ASSERT(offsetof(Bough, y0) == 4);
FL_STATIC_ASSERT(offsetof(Bough, z0) == 8);
FL_STATIC_ASSERT(offsetof(Bough, x1) == 12);
FL_STATIC_ASSERT(offsetof(Bough, y1) == 16);
FL_STATIC_ASSERT(offsetof(Bough, z1) == 20);
FL_STATIC_ASSERT(offsetof(Bough, from) == 24);
FL_STATIC_ASSERT(offsetof(Bough, to) == 28);
FL_STATIC_ASSERT(offsetof(Bough, parent) == 32);
typedef struct Tuft { int32_t x; int32_t y; int32_t z; int32_t radius; int32_t bits; int32_t branch; } Tuft; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Tuft) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Tuft) == 4);
FL_STATIC_ASSERT(offsetof(Tuft, x) == 0);
FL_STATIC_ASSERT(offsetof(Tuft, y) == 4);
FL_STATIC_ASSERT(offsetof(Tuft, z) == 8);
FL_STATIC_ASSERT(offsetof(Tuft, radius) == 12);
FL_STATIC_ASSERT(offsetof(Tuft, bits) == 16);
FL_STATIC_ASSERT(offsetof(Tuft, branch) == 20);
typedef struct CardTree { float x; float z; float across; float up; int32_t wide; int32_t tall; int32_t edge; } CardTree; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardTree) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(CardTree) == 4);
FL_STATIC_ASSERT(offsetof(CardTree, x) == 0);
FL_STATIC_ASSERT(offsetof(CardTree, z) == 4);
FL_STATIC_ASSERT(offsetof(CardTree, across) == 8);
FL_STATIC_ASSERT(offsetof(CardTree, up) == 12);
FL_STATIC_ASSERT(offsetof(CardTree, wide) == 16);
FL_STATIC_ASSERT(offsetof(CardTree, tall) == 20);
FL_STATIC_ASSERT(offsetof(CardTree, edge) == 24);
typedef struct FarPiece { double x0; double z0; double x1; double z1; double x2; double z2; int32_t square; uint8_t half; } FarPiece; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarPiece) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(FarPiece) == 8);
FL_STATIC_ASSERT(offsetof(FarPiece, x0) == 0);
FL_STATIC_ASSERT(offsetof(FarPiece, z0) == 8);
FL_STATIC_ASSERT(offsetof(FarPiece, x1) == 16);
FL_STATIC_ASSERT(offsetof(FarPiece, z1) == 24);
FL_STATIC_ASSERT(offsetof(FarPiece, x2) == 32);
FL_STATIC_ASSERT(offsetof(FarPiece, z2) == 40);
FL_STATIC_ASSERT(offsetof(FarPiece, square) == 48);
FL_STATIC_ASSERT(offsetof(FarPiece, half) == 52);
typedef struct FarPoint { int64_t x; int64_t z; int32_t height; int32_t colour; int32_t slope_x; int32_t slope_z; } FarPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarPoint) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(FarPoint) == 8);
FL_STATIC_ASSERT(offsetof(FarPoint, x) == 0);
FL_STATIC_ASSERT(offsetof(FarPoint, z) == 8);
FL_STATIC_ASSERT(offsetof(FarPoint, height) == 16);
FL_STATIC_ASSERT(offsetof(FarPoint, colour) == 20);
FL_STATIC_ASSERT(offsetof(FarPoint, slope_x) == 24);
FL_STATIC_ASSERT(offsetof(FarPoint, slope_z) == 28);
typedef struct FarBox { int64_t x0; int64_t z0; int64_t x1; int64_t z1; } FarBox; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarBox) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(FarBox) == 8);
FL_STATIC_ASSERT(offsetof(FarBox, x0) == 0);
FL_STATIC_ASSERT(offsetof(FarBox, z0) == 8);
FL_STATIC_ASSERT(offsetof(FarBox, x1) == 16);
FL_STATIC_ASSERT(offsetof(FarBox, z1) == 24);
typedef struct FarAsk { int64_t x; int64_t z; int64_t near_x; int64_t near_z; int64_t whole_x; int64_t whole_z; int64_t x0; int64_t x1; int64_t z0; int64_t z1; } FarAsk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarAsk) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(FarAsk) == 8);
FL_STATIC_ASSERT(offsetof(FarAsk, x) == 0);
FL_STATIC_ASSERT(offsetof(FarAsk, z) == 8);
FL_STATIC_ASSERT(offsetof(FarAsk, near_x) == 16);
FL_STATIC_ASSERT(offsetof(FarAsk, near_z) == 24);
FL_STATIC_ASSERT(offsetof(FarAsk, whole_x) == 32);
FL_STATIC_ASSERT(offsetof(FarAsk, whole_z) == 40);
FL_STATIC_ASSERT(offsetof(FarAsk, x0) == 48);
FL_STATIC_ASSERT(offsetof(FarAsk, x1) == 56);
FL_STATIC_ASSERT(offsetof(FarAsk, z0) == 64);
FL_STATIC_ASSERT(offsetof(FarAsk, z1) == 72);
typedef struct FarSeam { int64_t x; int64_t z; int32_t height; int32_t slope_x; int32_t slope_z; bool sloped; } FarSeam; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarSeam) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(FarSeam) == 8);
FL_STATIC_ASSERT(offsetof(FarSeam, x) == 0);
FL_STATIC_ASSERT(offsetof(FarSeam, z) == 8);
FL_STATIC_ASSERT(offsetof(FarSeam, height) == 16);
FL_STATIC_ASSERT(offsetof(FarSeam, slope_x) == 20);
FL_STATIC_ASSERT(offsetof(FarSeam, slope_z) == 24);
FL_STATIC_ASSERT(offsetof(FarSeam, sloped) == 28);
typedef struct FarMade { int32_t ground_vertices; int32_t ground_indices; int32_t vertices; int32_t indices; int32_t sewn; int32_t moved; int32_t smoothed; int32_t matched; } FarMade; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarMade) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(FarMade) == 4);
FL_STATIC_ASSERT(offsetof(FarMade, ground_vertices) == 0);
FL_STATIC_ASSERT(offsetof(FarMade, ground_indices) == 4);
FL_STATIC_ASSERT(offsetof(FarMade, vertices) == 8);
FL_STATIC_ASSERT(offsetof(FarMade, indices) == 12);
FL_STATIC_ASSERT(offsetof(FarMade, sewn) == 16);
FL_STATIC_ASSERT(offsetof(FarMade, moved) == 20);
FL_STATIC_ASSERT(offsetof(FarMade, smoothed) == 24);
FL_STATIC_ASSERT(offsetof(FarMade, matched) == 28);
typedef struct FarGround { int64_t x; int64_t z; int64_t eye_x; int64_t eye_z; int32_t begins; int32_t skirt; int32_t lip; int32_t smooth; int32_t picture; bool cut; } FarGround; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarGround) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(FarGround) == 8);
FL_STATIC_ASSERT(offsetof(FarGround, x) == 0);
FL_STATIC_ASSERT(offsetof(FarGround, z) == 8);
FL_STATIC_ASSERT(offsetof(FarGround, eye_x) == 16);
FL_STATIC_ASSERT(offsetof(FarGround, eye_z) == 24);
FL_STATIC_ASSERT(offsetof(FarGround, begins) == 32);
FL_STATIC_ASSERT(offsetof(FarGround, skirt) == 36);
FL_STATIC_ASSERT(offsetof(FarGround, lip) == 40);
FL_STATIC_ASSERT(offsetof(FarGround, smooth) == 44);
FL_STATIC_ASSERT(offsetof(FarGround, picture) == 48);
FL_STATIC_ASSERT(offsetof(FarGround, cut) == 52);
typedef struct FarForest { int64_t x; int64_t z; int32_t side; int32_t bottom; int32_t top; int32_t u; int32_t v; int32_t side_u; int32_t side_v; int32_t size; uint8_t cover; } FarForest; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarForest) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(FarForest) == 8);
FL_STATIC_ASSERT(offsetof(FarForest, x) == 0);
FL_STATIC_ASSERT(offsetof(FarForest, z) == 8);
FL_STATIC_ASSERT(offsetof(FarForest, side) == 16);
FL_STATIC_ASSERT(offsetof(FarForest, bottom) == 20);
FL_STATIC_ASSERT(offsetof(FarForest, top) == 24);
FL_STATIC_ASSERT(offsetof(FarForest, u) == 28);
FL_STATIC_ASSERT(offsetof(FarForest, v) == 32);
FL_STATIC_ASSERT(offsetof(FarForest, side_u) == 36);
FL_STATIC_ASSERT(offsetof(FarForest, side_v) == 40);
FL_STATIC_ASSERT(offsetof(FarForest, size) == 44);
FL_STATIC_ASSERT(offsetof(FarForest, cover) == 48);
typedef struct FarRect { int32_t x; int32_t y; int32_t wide; int32_t tall; } FarRect; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarRect) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(FarRect) == 4);
FL_STATIC_ASSERT(offsetof(FarRect, x) == 0);
FL_STATIC_ASSERT(offsetof(FarRect, y) == 4);
FL_STATIC_ASSERT(offsetof(FarRect, wide) == 8);
FL_STATIC_ASSERT(offsetof(FarRect, tall) == 12);
typedef struct FarRange { int32_t first; int32_t count; } FarRange; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarRange) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(FarRange) == 4);
FL_STATIC_ASSERT(offsetof(FarRange, first) == 0);
FL_STATIC_ASSERT(offsetof(FarRange, count) == 4);
typedef struct FarWind { int32_t x; int32_t z; int32_t gust; int32_t cycle; int32_t lean; int32_t flex; } FarWind; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarWind) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(FarWind) == 4);
FL_STATIC_ASSERT(offsetof(FarWind, x) == 0);
FL_STATIC_ASSERT(offsetof(FarWind, z) == 4);
FL_STATIC_ASSERT(offsetof(FarWind, gust) == 8);
FL_STATIC_ASSERT(offsetof(FarWind, cycle) == 12);
FL_STATIC_ASSERT(offsetof(FarWind, lean) == 16);
FL_STATIC_ASSERT(offsetof(FarWind, flex) == 20);
typedef struct FarPlace { int64_t x; int64_t z; } FarPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FarPlace) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(FarPlace) == 8);
FL_STATIC_ASSERT(offsetof(FarPlace, x) == 0);
FL_STATIC_ASSERT(offsetof(FarPlace, z) == 8);
typedef struct Ring { int64_t x; int64_t z; int64_t step; int64_t size; uint8_t shape; } Ring; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Ring) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Ring) == 8);
FL_STATIC_ASSERT(offsetof(Ring, x) == 0);
FL_STATIC_ASSERT(offsetof(Ring, z) == 8);
FL_STATIC_ASSERT(offsetof(Ring, step) == 16);
FL_STATIC_ASSERT(offsetof(Ring, size) == 24);
FL_STATIC_ASSERT(offsetof(Ring, shape) == 32);
typedef struct GroundBlock { int32_t first; int32_t count; int32_t area; uint16_t x0; uint16_t z0; uint16_t x1; uint16_t z1; } GroundBlock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundBlock) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundBlock) == 4);
FL_STATIC_ASSERT(offsetof(GroundBlock, first) == 0);
FL_STATIC_ASSERT(offsetof(GroundBlock, count) == 4);
FL_STATIC_ASSERT(offsetof(GroundBlock, area) == 8);
FL_STATIC_ASSERT(offsetof(GroundBlock, x0) == 12);
FL_STATIC_ASSERT(offsetof(GroundBlock, z0) == 14);
FL_STATIC_ASSERT(offsetof(GroundBlock, x1) == 16);
FL_STATIC_ASSERT(offsetof(GroundBlock, z1) == 18);
typedef struct ivec4 { int32_t x; int32_t y; int32_t z; int32_t w; } ivec4; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ivec4) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ivec4) == 4);
FL_STATIC_ASSERT(offsetof(ivec4, x) == 0);
FL_STATIC_ASSERT(offsetof(ivec4, y) == 4);
FL_STATIC_ASSERT(offsetof(ivec4, z) == 8);
FL_STATIC_ASSERT(offsetof(ivec4, w) == 12);
typedef struct RingDraw { vec4 atlas; vec4 parent; ivec4 level; ivec4 mask; float high; } RingDraw; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RingDraw) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(RingDraw) == 4);
FL_STATIC_ASSERT(offsetof(RingDraw, atlas) == 0);
FL_STATIC_ASSERT(offsetof(RingDraw, parent) == 16);
FL_STATIC_ASSERT(offsetof(RingDraw, level) == 32);
FL_STATIC_ASSERT(offsetof(RingDraw, mask) == 48);
FL_STATIC_ASSERT(offsetof(RingDraw, high) == 64);
typedef struct ivec2 { int32_t x; int32_t y; } ivec2; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ivec2) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(ivec2) == 4);
FL_STATIC_ASSERT(offsetof(ivec2, x) == 0);
FL_STATIC_ASSERT(offsetof(ivec2, y) == 4);
typedef struct BlockDraw { int32_t level; int32_t block; int32_t low; int32_t high; } BlockDraw; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BlockDraw) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BlockDraw) == 4);
FL_STATIC_ASSERT(offsetof(BlockDraw, level) == 0);
FL_STATIC_ASSERT(offsetof(BlockDraw, block) == 4);
FL_STATIC_ASSERT(offsetof(BlockDraw, low) == 8);
FL_STATIC_ASSERT(offsetof(BlockDraw, high) == 12);
typedef struct HeightPatch { int64_t first; int32_t layer; int32_t x; int32_t z; int32_t wide; int32_t tall; } HeightPatch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HeightPatch) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(HeightPatch) == 8);
FL_STATIC_ASSERT(offsetof(HeightPatch, first) == 0);
FL_STATIC_ASSERT(offsetof(HeightPatch, layer) == 8);
FL_STATIC_ASSERT(offsetof(HeightPatch, x) == 12);
FL_STATIC_ASSERT(offsetof(HeightPatch, z) == 16);
FL_STATIC_ASSERT(offsetof(HeightPatch, wide) == 20);
FL_STATIC_ASSERT(offsetof(HeightPatch, tall) == 24);
typedef struct EdgePoint { int64_t along; int32_t height; } EdgePoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(EdgePoint) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(EdgePoint) == 8);
FL_STATIC_ASSERT(offsetof(EdgePoint, along) == 0);
FL_STATIC_ASSERT(offsetof(EdgePoint, height) == 8);
typedef struct MorphHeight { float height; bool sure; } MorphHeight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MorphHeight) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(MorphHeight) == 4);
FL_STATIC_ASSERT(offsetof(MorphHeight, height) == 0);
FL_STATIC_ASSERT(offsetof(MorphHeight, sure) == 4);
typedef struct SeamVertex { float x_high; float z_high; float x_low; float z_low; float height; float spare; } SeamVertex; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SeamVertex) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SeamVertex) == 4);
FL_STATIC_ASSERT(offsetof(SeamVertex, x_high) == 0);
FL_STATIC_ASSERT(offsetof(SeamVertex, z_high) == 4);
FL_STATIC_ASSERT(offsetof(SeamVertex, x_low) == 8);
FL_STATIC_ASSERT(offsetof(SeamVertex, z_low) == 12);
FL_STATIC_ASSERT(offsetof(SeamVertex, height) == 16);
FL_STATIC_ASSERT(offsetof(SeamVertex, spare) == 20);
typedef struct SeamPoint { int64_t x; int64_t z; float height; } SeamPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SeamPoint) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SeamPoint) == 8);
FL_STATIC_ASSERT(offsetof(SeamPoint, x) == 0);
FL_STATIC_ASSERT(offsetof(SeamPoint, z) == 8);
FL_STATIC_ASSERT(offsetof(SeamPoint, height) == 16);
typedef struct GroundTile { int64_t triangles; int64_t draws; int32_t x; int32_t z; ivec4 first; ivec4 points; uint8_t kind; bool now; } GroundTile; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundTile) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundTile) == 8);
FL_STATIC_ASSERT(offsetof(GroundTile, triangles) == 0);
FL_STATIC_ASSERT(offsetof(GroundTile, draws) == 8);
FL_STATIC_ASSERT(offsetof(GroundTile, x) == 16);
FL_STATIC_ASSERT(offsetof(GroundTile, z) == 20);
FL_STATIC_ASSERT(offsetof(GroundTile, first) == 24);
FL_STATIC_ASSERT(offsetof(GroundTile, points) == 40);
FL_STATIC_ASSERT(offsetof(GroundTile, kind) == 56);
FL_STATIC_ASSERT(offsetof(GroundTile, now) == 57);
typedef struct CoverLimits { int64_t tiles; int64_t blocks; int64_t triangles; int64_t draws; int64_t span; int32_t delta; int32_t split; float cells; bool always; bool mend; } CoverLimits; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CoverLimits) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(CoverLimits) == 8);
FL_STATIC_ASSERT(offsetof(CoverLimits, tiles) == 0);
FL_STATIC_ASSERT(offsetof(CoverLimits, blocks) == 8);
FL_STATIC_ASSERT(offsetof(CoverLimits, triangles) == 16);
FL_STATIC_ASSERT(offsetof(CoverLimits, draws) == 24);
FL_STATIC_ASSERT(offsetof(CoverLimits, span) == 32);
FL_STATIC_ASSERT(offsetof(CoverLimits, delta) == 40);
FL_STATIC_ASSERT(offsetof(CoverLimits, split) == 44);
FL_STATIC_ASSERT(offsetof(CoverLimits, cells) == 48);
FL_STATIC_ASSERT(offsetof(CoverLimits, always) == 52);
FL_STATIC_ASSERT(offsetof(CoverLimits, mend) == 53);
typedef struct MacroPack { int64_t seed; int64_t bands; int64_t tier; int64_t layer; vec4 metric; vec4 detail; vec4 grain; vec4 shape; vec4 view; vec4 pigment; bool good; } MacroPack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MacroPack) == 136);
FL_STATIC_ASSERT(FL_ALIGNOF(MacroPack) == 8);
FL_STATIC_ASSERT(offsetof(MacroPack, seed) == 0);
FL_STATIC_ASSERT(offsetof(MacroPack, bands) == 8);
FL_STATIC_ASSERT(offsetof(MacroPack, tier) == 16);
FL_STATIC_ASSERT(offsetof(MacroPack, layer) == 24);
FL_STATIC_ASSERT(offsetof(MacroPack, metric) == 32);
FL_STATIC_ASSERT(offsetof(MacroPack, detail) == 48);
FL_STATIC_ASSERT(offsetof(MacroPack, grain) == 64);
FL_STATIC_ASSERT(offsetof(MacroPack, shape) == 80);
FL_STATIC_ASSERT(offsetof(MacroPack, view) == 96);
FL_STATIC_ASSERT(offsetof(MacroPack, pigment) == 112);
FL_STATIC_ASSERT(offsetof(MacroPack, good) == 128);
typedef struct ShineField { float rougher; float stretch; } ShineField; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShineField) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(ShineField) == 4);
FL_STATIC_ASSERT(offsetof(ShineField, rougher) == 0);
FL_STATIC_ASSERT(offsetof(ShineField, stretch) == 4);
typedef struct FaceLight { float back; float cosine; bool good; bool whole; } FaceLight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FaceLight) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(FaceLight) == 4);
FL_STATIC_ASSERT(offsetof(FaceLight, back) == 0);
FL_STATIC_ASSERT(offsetof(FaceLight, cosine) == 4);
FL_STATIC_ASSERT(offsetof(FaceLight, good) == 8);
FL_STATIC_ASSERT(offsetof(FaceLight, whole) == 9);
typedef struct BendField { float bends; float weight; float couple; } BendField; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BendField) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(BendField) == 4);
FL_STATIC_ASSERT(offsetof(BendField, bends) == 0);
FL_STATIC_ASSERT(offsetof(BendField, weight) == 4);
FL_STATIC_ASSERT(offsetof(BendField, couple) == 8);
typedef struct PlateLight { vec3 offset; vec3 out; vec3 left; float back; float path; bool good; } PlateLight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlateLight) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(PlateLight) == 4);
FL_STATIC_ASSERT(offsetof(PlateLight, offset) == 0);
FL_STATIC_ASSERT(offsetof(PlateLight, out) == 12);
FL_STATIC_ASSERT(offsetof(PlateLight, left) == 24);
FL_STATIC_ASSERT(offsetof(PlateLight, back) == 36);
FL_STATIC_ASSERT(offsetof(PlateLight, path) == 40);
FL_STATIC_ASSERT(offsetof(PlateLight, good) == 44);
typedef struct CoatField { int32_t kind; float cover; float weight; } CoatField; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CoatField) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(CoatField) == 4);
FL_STATIC_ASSERT(offsetof(CoatField, kind) == 0);
FL_STATIC_ASSERT(offsetof(CoatField, cover) == 4);
FL_STATIC_ASSERT(offsetof(CoatField, weight) == 8);
typedef struct CoatSurface { vec3 colour; float rough; float metal; } CoatSurface; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CoatSurface) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(CoatSurface) == 4);
FL_STATIC_ASSERT(offsetof(CoatSurface, colour) == 0);
FL_STATIC_ASSERT(offsetof(CoatSurface, rough) == 12);
FL_STATIC_ASSERT(offsetof(CoatSurface, metal) == 16);
typedef struct GrainBody { float x; float y; float turn_x; float turn_y; float tall; float radius; float minor; } GrainBody; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainBody) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainBody) == 4);
FL_STATIC_ASSERT(offsetof(GrainBody, x) == 0);
FL_STATIC_ASSERT(offsetof(GrainBody, y) == 4);
FL_STATIC_ASSERT(offsetof(GrainBody, turn_x) == 8);
FL_STATIC_ASSERT(offsetof(GrainBody, turn_y) == 12);
FL_STATIC_ASSERT(offsetof(GrainBody, tall) == 16);
FL_STATIC_ASSERT(offsetof(GrainBody, radius) == 20);
FL_STATIC_ASSERT(offsetof(GrainBody, minor) == 24);
typedef struct CellWindow { int32_t u0; int32_t u1; int32_t v0; int32_t v1; bool good; } CellWindow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CellWindow) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(CellWindow) == 4);
FL_STATIC_ASSERT(offsetof(CellWindow, u0) == 0);
FL_STATIC_ASSERT(offsetof(CellWindow, u1) == 4);
FL_STATIC_ASSERT(offsetof(CellWindow, v0) == 8);
FL_STATIC_ASSERT(offsetof(CellWindow, v1) == 12);
FL_STATIC_ASSERT(offsetof(CellWindow, good) == 16);
typedef struct GrainStand { vec3 up; float wide; float tall; bool leans; } GrainStand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainStand) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainStand) == 4);
FL_STATIC_ASSERT(offsetof(GrainStand, up) == 0);
FL_STATIC_ASSERT(offsetof(GrainStand, wide) == 12);
FL_STATIC_ASSERT(offsetof(GrainStand, tall) == 16);
FL_STATIC_ASSERT(offsetof(GrainStand, leans) == 20);
typedef struct GrainExit { vec3 normal; float at; float chord; bool facet; bool hit; } GrainExit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainExit) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainExit) == 4);
FL_STATIC_ASSERT(offsetof(GrainExit, normal) == 0);
FL_STATIC_ASSERT(offsetof(GrainExit, at) == 12);
FL_STATIC_ASSERT(offsetof(GrainExit, chord) == 16);
FL_STATIC_ASSERT(offsetof(GrainExit, facet) == 20);
FL_STATIC_ASSERT(offsetof(GrainExit, hit) == 21);
typedef struct HoleSpan { float low; float high; bool inner; bool hit; } HoleSpan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HoleSpan) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(HoleSpan) == 4);
FL_STATIC_ASSERT(offsetof(HoleSpan, low) == 0);
FL_STATIC_ASSERT(offsetof(HoleSpan, high) == 4);
FL_STATIC_ASSERT(offsetof(HoleSpan, inner) == 8);
FL_STATIC_ASSERT(offsetof(HoleSpan, hit) == 9);
typedef struct CrystalSize { float arm; float branch; } CrystalSize; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CrystalSize) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(CrystalSize) == 4);
FL_STATIC_ASSERT(offsetof(CrystalSize, arm) == 0);
FL_STATIC_ASSERT(offsetof(CrystalSize, branch) == 4);
typedef struct CrystalSpan { vec3 normal; float low; float high; bool hit; } CrystalSpan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CrystalSpan) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(CrystalSpan) == 4);
FL_STATIC_ASSERT(offsetof(CrystalSpan, normal) == 0);
FL_STATIC_ASSERT(offsetof(CrystalSpan, low) == 12);
FL_STATIC_ASSERT(offsetof(CrystalSpan, high) == 16);
FL_STATIC_ASSERT(offsetof(CrystalSpan, hit) == 20);
typedef struct GrainMeet { vec3 normal; float at; float seen; int32_t u; int32_t v; float x; float y; float foot; bool hit; bool whole; } GrainMeet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainMeet) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainMeet) == 4);
FL_STATIC_ASSERT(offsetof(GrainMeet, normal) == 0);
FL_STATIC_ASSERT(offsetof(GrainMeet, at) == 12);
FL_STATIC_ASSERT(offsetof(GrainMeet, seen) == 16);
FL_STATIC_ASSERT(offsetof(GrainMeet, u) == 20);
FL_STATIC_ASSERT(offsetof(GrainMeet, v) == 24);
FL_STATIC_ASSERT(offsetof(GrainMeet, x) == 28);
FL_STATIC_ASSERT(offsetof(GrainMeet, y) == 32);
FL_STATIC_ASSERT(offsetof(GrainMeet, foot) == 36);
FL_STATIC_ASSERT(offsetof(GrainMeet, hit) == 40);
FL_STATIC_ASSERT(offsetof(GrainMeet, whole) == 41);
typedef struct GrainRay { vec3 way; float x; float y; float foot; float most; int32_t u; int32_t v; } GrainRay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainRay) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainRay) == 4);
FL_STATIC_ASSERT(offsetof(GrainRay, way) == 0);
FL_STATIC_ASSERT(offsetof(GrainRay, x) == 12);
FL_STATIC_ASSERT(offsetof(GrainRay, y) == 16);
FL_STATIC_ASSERT(offsetof(GrainRay, foot) == 20);
FL_STATIC_ASSERT(offsetof(GrainRay, most) == 24);
FL_STATIC_ASSERT(offsetof(GrainRay, u) == 28);
FL_STATIC_ASSERT(offsetof(GrainRay, v) == 32);
typedef struct GroundPicture { int32_t width; int32_t height; GrainGround ground; bool given; } GroundPicture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundPicture) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundPicture) == 4);
FL_STATIC_ASSERT(offsetof(GroundPicture, width) == 0);
FL_STATIC_ASSERT(offsetof(GroundPicture, height) == 4);
FL_STATIC_ASSERT(offsetof(GroundPicture, ground) == 8);
FL_STATIC_ASSERT(offsetof(GroundPicture, given) == 9);
typedef struct GrainBase { vec3 normal; float lift; bool good; } GrainBase; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainBase) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainBase) == 4);
FL_STATIC_ASSERT(offsetof(GrainBase, normal) == 0);
FL_STATIC_ASSERT(offsetof(GrainBase, lift) == 12);
FL_STATIC_ASSERT(offsetof(GrainBase, good) == 16);
typedef struct GrainShade { float light; int32_t cells; bool whole; } GrainShade; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainShade) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainShade) == 4);
FL_STATIC_ASSERT(offsetof(GrainShade, light) == 0);
FL_STATIC_ASSERT(offsetof(GrainShade, cells) == 4);
FL_STATIC_ASSERT(offsetof(GrainShade, whole) == 8);
typedef struct GrainEntry { float at; float chord; bool hit; } GrainEntry; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainEntry) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainEntry) == 4);
FL_STATIC_ASSERT(offsetof(GrainEntry, at) == 0);
FL_STATIC_ASSERT(offsetof(GrainEntry, chord) == 4);
FL_STATIC_ASSERT(offsetof(GrainEntry, hit) == 8);
typedef struct GrainAxes { vec3 u; vec3 v; vec3 normal; bool good; } GrainAxes; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrainAxes) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(GrainAxes) == 4);
FL_STATIC_ASSERT(offsetof(GrainAxes, u) == 0);
FL_STATIC_ASSERT(offsetof(GrainAxes, v) == 12);
FL_STATIC_ASSERT(offsetof(GrainAxes, normal) == 24);
FL_STATIC_ASSERT(offsetof(GrainAxes, good) == 36);
typedef struct TriangleRay { vec3 a; vec3 b; vec3 c; vec3 way; vec2 ua; vec2 ub; vec2 uc; float u; float v; float at; float most; float wide; float wide_far; } TriangleRay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TriangleRay) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(TriangleRay) == 4);
FL_STATIC_ASSERT(offsetof(TriangleRay, a) == 0);
FL_STATIC_ASSERT(offsetof(TriangleRay, b) == 12);
FL_STATIC_ASSERT(offsetof(TriangleRay, c) == 24);
FL_STATIC_ASSERT(offsetof(TriangleRay, way) == 36);
FL_STATIC_ASSERT(offsetof(TriangleRay, ua) == 48);
FL_STATIC_ASSERT(offsetof(TriangleRay, ub) == 56);
FL_STATIC_ASSERT(offsetof(TriangleRay, uc) == 64);
FL_STATIC_ASSERT(offsetof(TriangleRay, u) == 72);
FL_STATIC_ASSERT(offsetof(TriangleRay, v) == 76);
FL_STATIC_ASSERT(offsetof(TriangleRay, at) == 80);
FL_STATIC_ASSERT(offsetof(TriangleRay, most) == 84);
FL_STATIC_ASSERT(offsetof(TriangleRay, wide) == 88);
FL_STATIC_ASSERT(offsetof(TriangleRay, wide_far) == 92);
typedef struct ReliefMeet { double at; double u; double v; vec3 normal; float seen; int32_t cells; ReliefEnd end; } ReliefMeet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReliefMeet) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(ReliefMeet) == 8);
FL_STATIC_ASSERT(offsetof(ReliefMeet, at) == 0);
FL_STATIC_ASSERT(offsetof(ReliefMeet, u) == 8);
FL_STATIC_ASSERT(offsetof(ReliefMeet, v) == 16);
FL_STATIC_ASSERT(offsetof(ReliefMeet, normal) == 24);
FL_STATIC_ASSERT(offsetof(ReliefMeet, seen) == 36);
FL_STATIC_ASSERT(offsetof(ReliefMeet, cells) == 40);
FL_STATIC_ASSERT(offsetof(ReliefMeet, end) == 44);
typedef struct ReliefRay { double u; double v; double foot; double most; vec3 way; int32_t cells; } ReliefRay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReliefRay) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(ReliefRay) == 8);
FL_STATIC_ASSERT(offsetof(ReliefRay, u) == 0);
FL_STATIC_ASSERT(offsetof(ReliefRay, v) == 8);
FL_STATIC_ASSERT(offsetof(ReliefRay, foot) == 16);
FL_STATIC_ASSERT(offsetof(ReliefRay, most) == 24);
FL_STATIC_ASSERT(offsetof(ReliefRay, way) == 32);
FL_STATIC_ASSERT(offsetof(ReliefRay, cells) == 44);
typedef struct GroundMeet { double at; ReliefMeet ground; GrainMeet grain; bool limited; } GroundMeet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundMeet) == 104);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundMeet) == 8);
FL_STATIC_ASSERT(offsetof(GroundMeet, at) == 0);
FL_STATIC_ASSERT(offsetof(GroundMeet, ground) == 8);
FL_STATIC_ASSERT(offsetof(GroundMeet, grain) == 56);
FL_STATIC_ASSERT(offsetof(GroundMeet, limited) == 100);
typedef struct FieldRay { double bound; double slope; double rise; double travel; double most; } FieldRay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FieldRay) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(FieldRay) == 8);
FL_STATIC_ASSERT(offsetof(FieldRay, bound) == 0);
FL_STATIC_ASSERT(offsetof(FieldRay, slope) == 8);
FL_STATIC_ASSERT(offsetof(FieldRay, rise) == 16);
FL_STATIC_ASSERT(offsetof(FieldRay, travel) == 24);
FL_STATIC_ASSERT(offsetof(FieldRay, most) == 32);
typedef struct FieldSearch { double limit; double steep; double wrong; double near; } FieldSearch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FieldSearch) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(FieldSearch) == 8);
FL_STATIC_ASSERT(offsetof(FieldSearch, limit) == 0);
FL_STATIC_ASSERT(offsetof(FieldSearch, steep) == 8);
FL_STATIC_ASSERT(offsetof(FieldSearch, wrong) == 16);
FL_STATIC_ASSERT(offsetof(FieldSearch, near) == 24);
typedef struct FieldMeet { double at; double upper; FieldEnd end; } FieldMeet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FieldMeet) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(FieldMeet) == 8);
FL_STATIC_ASSERT(offsetof(FieldMeet, at) == 0);
FL_STATIC_ASSERT(offsetof(FieldMeet, upper) == 8);
FL_STATIC_ASSERT(offsetof(FieldMeet, end) == 16);
typedef struct ResidualRay { double bound; double slope; double strength; double left; double applied; double applied_rise; double rise; double travel; double most; double wrong; double room; } ResidualRay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ResidualRay) == 88);
FL_STATIC_ASSERT(FL_ALIGNOF(ResidualRay) == 8);
FL_STATIC_ASSERT(offsetof(ResidualRay, bound) == 0);
FL_STATIC_ASSERT(offsetof(ResidualRay, slope) == 8);
FL_STATIC_ASSERT(offsetof(ResidualRay, strength) == 16);
FL_STATIC_ASSERT(offsetof(ResidualRay, left) == 24);
FL_STATIC_ASSERT(offsetof(ResidualRay, applied) == 32);
FL_STATIC_ASSERT(offsetof(ResidualRay, applied_rise) == 40);
FL_STATIC_ASSERT(offsetof(ResidualRay, rise) == 48);
FL_STATIC_ASSERT(offsetof(ResidualRay, travel) == 56);
FL_STATIC_ASSERT(offsetof(ResidualRay, most) == 64);
FL_STATIC_ASSERT(offsetof(ResidualRay, wrong) == 72);
FL_STATIC_ASSERT(offsetof(ResidualRay, room) == 80);
typedef struct heat_Traits { float capacity; float liquid_capacity; float melts; float latent; float boils; float vapour; float conducts; float liquid_conducts; int32_t stiff; int32_t colour; int32_t liquid_colour; } heat_Traits; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(heat_Traits) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(heat_Traits) == 4);
FL_STATIC_ASSERT(offsetof(heat_Traits, capacity) == 0);
FL_STATIC_ASSERT(offsetof(heat_Traits, liquid_capacity) == 4);
FL_STATIC_ASSERT(offsetof(heat_Traits, melts) == 8);
FL_STATIC_ASSERT(offsetof(heat_Traits, latent) == 12);
FL_STATIC_ASSERT(offsetof(heat_Traits, boils) == 16);
FL_STATIC_ASSERT(offsetof(heat_Traits, vapour) == 20);
FL_STATIC_ASSERT(offsetof(heat_Traits, conducts) == 24);
FL_STATIC_ASSERT(offsetof(heat_Traits, liquid_conducts) == 28);
FL_STATIC_ASSERT(offsetof(heat_Traits, stiff) == 32);
FL_STATIC_ASSERT(offsetof(heat_Traits, colour) == 36);
FL_STATIC_ASSERT(offsetof(heat_Traits, liquid_colour) == 40);
typedef struct heat_Config { int32_t nx; int32_t ny; int32_t nz; float cell; float seconds; float speed; float ambient; float exchange; bool warm_ground; bool drains; } heat_Config; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(heat_Config) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(heat_Config) == 4);
FL_STATIC_ASSERT(offsetof(heat_Config, nx) == 0);
FL_STATIC_ASSERT(offsetof(heat_Config, ny) == 4);
FL_STATIC_ASSERT(offsetof(heat_Config, nz) == 8);
FL_STATIC_ASSERT(offsetof(heat_Config, cell) == 12);
FL_STATIC_ASSERT(offsetof(heat_Config, seconds) == 16);
FL_STATIC_ASSERT(offsetof(heat_Config, speed) == 20);
FL_STATIC_ASSERT(offsetof(heat_Config, ambient) == 24);
FL_STATIC_ASSERT(offsetof(heat_Config, exchange) == 28);
FL_STATIC_ASSERT(offsetof(heat_Config, warm_ground) == 32);
FL_STATIC_ASSERT(offsetof(heat_Config, drains) == 33);
typedef struct Law { int32_t solid_rate; int32_t liquid_rate; int32_t melts; int32_t melt_from; int32_t melt_to; int32_t boils; int32_t boil_from; int32_t boil_to; int32_t solid_flow; int32_t liquid_flow; } Law; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(Law) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Law) == 4);
FL_STATIC_ASSERT(offsetof(Law, solid_rate) == 0);
FL_STATIC_ASSERT(offsetof(Law, liquid_rate) == 4);
FL_STATIC_ASSERT(offsetof(Law, melts) == 8);
FL_STATIC_ASSERT(offsetof(Law, melt_from) == 12);
FL_STATIC_ASSERT(offsetof(Law, melt_to) == 16);
FL_STATIC_ASSERT(offsetof(Law, boils) == 20);
FL_STATIC_ASSERT(offsetof(Law, boil_from) == 24);
FL_STATIC_ASSERT(offsetof(Law, boil_to) == 28);
FL_STATIC_ASSERT(offsetof(Law, solid_flow) == 32);
FL_STATIC_ASSERT(offsetof(Law, liquid_flow) == 36);
typedef struct soft_ground_Traits { float soft; float stiff; float aside; float slope; float wall; int32_t lazy; int32_t colour; int32_t packed_colour; } soft_ground_Traits; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(soft_ground_Traits) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_ground_Traits) == 4);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, soft) == 0);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, stiff) == 4);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, aside) == 8);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, slope) == 12);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, wall) == 16);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, lazy) == 20);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, colour) == 24);
FL_STATIC_ASSERT(offsetof(soft_ground_Traits, packed_colour) == 28);
typedef struct Track { float height; float sink; int32_t cells; bool carried; } Track; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(Track) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Track) == 4);
FL_STATIC_ASSERT(offsetof(Track, height) == 0);
FL_STATIC_ASSERT(offsetof(Track, sink) == 4);
FL_STATIC_ASSERT(offsetof(Track, cells) == 8);
FL_STATIC_ASSERT(offsetof(Track, carried) == 12);
typedef struct Tool { uint8_t shape; float x; float z; float ax; float az; float width; float length; float radius; float load; float lowest; } Tool; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(Tool) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Tool) == 4);
FL_STATIC_ASSERT(offsetof(Tool, shape) == 0);
FL_STATIC_ASSERT(offsetof(Tool, x) == 4);
FL_STATIC_ASSERT(offsetof(Tool, z) == 8);
FL_STATIC_ASSERT(offsetof(Tool, ax) == 12);
FL_STATIC_ASSERT(offsetof(Tool, az) == 16);
FL_STATIC_ASSERT(offsetof(Tool, width) == 20);
FL_STATIC_ASSERT(offsetof(Tool, length) == 24);
FL_STATIC_ASSERT(offsetof(Tool, radius) == 28);
FL_STATIC_ASSERT(offsetof(Tool, load) == 32);
FL_STATIC_ASSERT(offsetof(Tool, lowest) == 36);
typedef struct soft_body_Traits { float density; float stiff; float damping; float yield; float creep; float friction; int32_t colour; } soft_body_Traits; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(soft_body_Traits) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_body_Traits) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, density) == 0);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, stiff) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, damping) == 8);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, yield) == 12);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, creep) == 16);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, friction) == 20);
FL_STATIC_ASSERT(offsetof(soft_body_Traits, colour) == 24);
typedef struct soft_body_Config { float x; float y; float z; float width; float height; float length; int32_t nx; int32_t ny; int32_t nz; float sx; float sy; float sz; } soft_body_Config; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(soft_body_Config) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_body_Config) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Config, x) == 0);
FL_STATIC_ASSERT(offsetof(soft_body_Config, y) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Config, z) == 8);
FL_STATIC_ASSERT(offsetof(soft_body_Config, width) == 12);
FL_STATIC_ASSERT(offsetof(soft_body_Config, height) == 16);
FL_STATIC_ASSERT(offsetof(soft_body_Config, length) == 20);
FL_STATIC_ASSERT(offsetof(soft_body_Config, nx) == 24);
FL_STATIC_ASSERT(offsetof(soft_body_Config, ny) == 28);
FL_STATIC_ASSERT(offsetof(soft_body_Config, nz) == 32);
FL_STATIC_ASSERT(offsetof(soft_body_Config, sx) == 36);
FL_STATIC_ASSERT(offsetof(soft_body_Config, sy) == 40);
FL_STATIC_ASSERT(offsetof(soft_body_Config, sz) == 44);
typedef struct soft_body_Link { int32_t a; int32_t b; int32_t first; int32_t rest; } soft_body_Link; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(soft_body_Link) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_body_Link) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Link, a) == 0);
FL_STATIC_ASSERT(offsetof(soft_body_Link, b) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Link, first) == 8);
FL_STATIC_ASSERT(offsetof(soft_body_Link, rest) == 12);
typedef struct soft_body_Point { int32_t x; int32_t y; int32_t z; } soft_body_Point; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(soft_body_Point) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(soft_body_Point) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Point, x) == 0);
FL_STATIC_ASSERT(offsetof(soft_body_Point, y) == 4);
FL_STATIC_ASSERT(offsetof(soft_body_Point, z) == 8);
typedef struct Press { uint8_t shape; float x; float y; float z; float a; float b; float c; } Press; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(Press) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Press) == 4);
FL_STATIC_ASSERT(offsetof(Press, shape) == 0);
FL_STATIC_ASSERT(offsetof(Press, x) == 4);
FL_STATIC_ASSERT(offsetof(Press, y) == 8);
FL_STATIC_ASSERT(offsetof(Press, z) == 12);
FL_STATIC_ASSERT(offsetof(Press, a) == 16);
FL_STATIC_ASSERT(offsetof(Press, b) == 20);
FL_STATIC_ASSERT(offsetof(Press, c) == 24);
typedef struct Samples { int32_t nx; int32_t ny; int32_t nz; float x; float y; float z; float step; float iso; } Samples; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Samples) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Samples) == 4);
FL_STATIC_ASSERT(offsetof(Samples, nx) == 0);
FL_STATIC_ASSERT(offsetof(Samples, ny) == 4);
FL_STATIC_ASSERT(offsetof(Samples, nz) == 8);
FL_STATIC_ASSERT(offsetof(Samples, x) == 12);
FL_STATIC_ASSERT(offsetof(Samples, y) == 16);
FL_STATIC_ASSERT(offsetof(Samples, z) == 20);
FL_STATIC_ASSERT(offsetof(Samples, step) == 24);
FL_STATIC_ASSERT(offsetof(Samples, iso) == 28);
typedef struct cloth_Traits { int32_t cells; int32_t substeps; int32_t rounds; float width; float height; float mass; float stretch; float bend; float damping; float thickness; } cloth_Traits; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(cloth_Traits) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(cloth_Traits) == 4);
FL_STATIC_ASSERT(offsetof(cloth_Traits, cells) == 0);
FL_STATIC_ASSERT(offsetof(cloth_Traits, substeps) == 4);
FL_STATIC_ASSERT(offsetof(cloth_Traits, rounds) == 8);
FL_STATIC_ASSERT(offsetof(cloth_Traits, width) == 12);
FL_STATIC_ASSERT(offsetof(cloth_Traits, height) == 16);
FL_STATIC_ASSERT(offsetof(cloth_Traits, mass) == 20);
FL_STATIC_ASSERT(offsetof(cloth_Traits, stretch) == 24);
FL_STATIC_ASSERT(offsetof(cloth_Traits, bend) == 28);
FL_STATIC_ASSERT(offsetof(cloth_Traits, damping) == 32);
FL_STATIC_ASSERT(offsetof(cloth_Traits, thickness) == 36);
typedef struct cloth_Link { uint32_t a; uint32_t b; float rest; float softness; bool over; } cloth_Link; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(cloth_Link) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(cloth_Link) == 4);
FL_STATIC_ASSERT(offsetof(cloth_Link, a) == 0);
FL_STATIC_ASSERT(offsetof(cloth_Link, b) == 4);
FL_STATIC_ASSERT(offsetof(cloth_Link, rest) == 8);
FL_STATIC_ASSERT(offsetof(cloth_Link, softness) == 12);
FL_STATIC_ASSERT(offsetof(cloth_Link, over) == 16);
typedef struct Air { float pull_x; float pull_y; float pull_z; float pin_x; float pin_y; float pin_z; float floor; } Air; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Air) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Air) == 4);
FL_STATIC_ASSERT(offsetof(Air, pull_x) == 0);
FL_STATIC_ASSERT(offsetof(Air, pull_y) == 4);
FL_STATIC_ASSERT(offsetof(Air, pull_z) == 8);
FL_STATIC_ASSERT(offsetof(Air, pin_x) == 12);
FL_STATIC_ASSERT(offsetof(Air, pin_y) == 16);
FL_STATIC_ASSERT(offsetof(Air, pin_z) == 20);
FL_STATIC_ASSERT(offsetof(Air, floor) == 24);
typedef struct FallRules { int32_t gravity; int32_t ground; int32_t bounce; int32_t friction; int32_t still; int32_t lifetime; int32_t bodies; int32_t boxes; int32_t topple; int32_t zero_a; int32_t zero_b; int32_t zero_c; } FallRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FallRules) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(FallRules) == 4);
FL_STATIC_ASSERT(offsetof(FallRules, gravity) == 0);
FL_STATIC_ASSERT(offsetof(FallRules, ground) == 4);
FL_STATIC_ASSERT(offsetof(FallRules, bounce) == 8);
FL_STATIC_ASSERT(offsetof(FallRules, friction) == 12);
FL_STATIC_ASSERT(offsetof(FallRules, still) == 16);
FL_STATIC_ASSERT(offsetof(FallRules, lifetime) == 20);
FL_STATIC_ASSERT(offsetof(FallRules, bodies) == 24);
FL_STATIC_ASSERT(offsetof(FallRules, boxes) == 28);
FL_STATIC_ASSERT(offsetof(FallRules, topple) == 32);
FL_STATIC_ASSERT(offsetof(FallRules, zero_a) == 36);
FL_STATIC_ASSERT(offsetof(FallRules, zero_b) == 40);
FL_STATIC_ASSERT(offsetof(FallRules, zero_c) == 44);
typedef struct RubbleAxes { int32_t xx; int32_t xy; int32_t xz; int32_t yx; int32_t yy; int32_t yz; int32_t zx; int32_t zy; int32_t zz; } RubbleAxes; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RubbleAxes) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(RubbleAxes) == 4);
FL_STATIC_ASSERT(offsetof(RubbleAxes, xx) == 0);
FL_STATIC_ASSERT(offsetof(RubbleAxes, xy) == 4);
FL_STATIC_ASSERT(offsetof(RubbleAxes, xz) == 8);
FL_STATIC_ASSERT(offsetof(RubbleAxes, yx) == 12);
FL_STATIC_ASSERT(offsetof(RubbleAxes, yy) == 16);
FL_STATIC_ASSERT(offsetof(RubbleAxes, yz) == 20);
FL_STATIC_ASSERT(offsetof(RubbleAxes, zx) == 24);
FL_STATIC_ASSERT(offsetof(RubbleAxes, zy) == 28);
FL_STATIC_ASSERT(offsetof(RubbleAxes, zz) == 32);
typedef struct WholeFactor { int32_t m; int32_t n; } WholeFactor; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WholeFactor) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(WholeFactor) == 4);
FL_STATIC_ASSERT(offsetof(WholeFactor, m) == 0);
FL_STATIC_ASSERT(offsetof(WholeFactor, n) == 4);
typedef struct BlockLattice { int32_t cells; float side; float bulk; bool held; bool apart; } BlockLattice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BlockLattice) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BlockLattice) == 4);
FL_STATIC_ASSERT(offsetof(BlockLattice, cells) == 0);
FL_STATIC_ASSERT(offsetof(BlockLattice, side) == 4);
FL_STATIC_ASSERT(offsetof(BlockLattice, bulk) == 8);
FL_STATIC_ASSERT(offsetof(BlockLattice, held) == 12);
FL_STATIC_ASSERT(offsetof(BlockLattice, apart) == 13);
typedef struct BlockLayer { float density; float young; float viscosity; float recovery; float fiber; float x; float y; float z; } BlockLayer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BlockLayer) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(BlockLayer) == 4);
FL_STATIC_ASSERT(offsetof(BlockLayer, density) == 0);
FL_STATIC_ASSERT(offsetof(BlockLayer, young) == 4);
FL_STATIC_ASSERT(offsetof(BlockLayer, viscosity) == 8);
FL_STATIC_ASSERT(offsetof(BlockLayer, recovery) == 12);
FL_STATIC_ASSERT(offsetof(BlockLayer, fiber) == 16);
FL_STATIC_ASSERT(offsetof(BlockLayer, x) == 20);
FL_STATIC_ASSERT(offsetof(BlockLayer, y) == 24);
FL_STATIC_ASSERT(offsetof(BlockLayer, z) == 28);
typedef struct BlockRule { uint32_t a; uint32_t b; uint32_t c; uint32_t d; float rest; float soft; float pull; } BlockRule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BlockRule) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(BlockRule) == 4);
FL_STATIC_ASSERT(offsetof(BlockRule, a) == 0);
FL_STATIC_ASSERT(offsetof(BlockRule, b) == 4);
FL_STATIC_ASSERT(offsetof(BlockRule, c) == 8);
FL_STATIC_ASSERT(offsetof(BlockRule, d) == 12);
FL_STATIC_ASSERT(offsetof(BlockRule, rest) == 16);
FL_STATIC_ASSERT(offsetof(BlockRule, soft) == 20);
FL_STATIC_ASSERT(offsetof(BlockRule, pull) == 24);
typedef struct BlockControl { uint32_t points; uint32_t rules; uint32_t groups; uint32_t frame; float step; float scale; float apart; float near; float x; float y; float z; float radius; } BlockControl; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BlockControl) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(BlockControl) == 4);
FL_STATIC_ASSERT(offsetof(BlockControl, points) == 0);
FL_STATIC_ASSERT(offsetof(BlockControl, rules) == 4);
FL_STATIC_ASSERT(offsetof(BlockControl, groups) == 8);
FL_STATIC_ASSERT(offsetof(BlockControl, frame) == 12);
FL_STATIC_ASSERT(offsetof(BlockControl, step) == 16);
FL_STATIC_ASSERT(offsetof(BlockControl, scale) == 20);
FL_STATIC_ASSERT(offsetof(BlockControl, apart) == 24);
FL_STATIC_ASSERT(offsetof(BlockControl, near) == 28);
FL_STATIC_ASSERT(offsetof(BlockControl, x) == 32);
FL_STATIC_ASSERT(offsetof(BlockControl, y) == 36);
FL_STATIC_ASSERT(offsetof(BlockControl, z) == 40);
FL_STATIC_ASSERT(offsetof(BlockControl, radius) == 44);
typedef struct BlockSample { float x; float y; float z; float speed; float force; uint32_t hits; uint32_t pairs; } BlockSample; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BlockSample) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(BlockSample) == 4);
FL_STATIC_ASSERT(offsetof(BlockSample, x) == 0);
FL_STATIC_ASSERT(offsetof(BlockSample, y) == 4);
FL_STATIC_ASSERT(offsetof(BlockSample, z) == 8);
FL_STATIC_ASSERT(offsetof(BlockSample, speed) == 12);
FL_STATIC_ASSERT(offsetof(BlockSample, force) == 16);
FL_STATIC_ASSERT(offsetof(BlockSample, hits) == 20);
FL_STATIC_ASSERT(offsetof(BlockSample, pairs) == 24);
typedef struct BlockFrame { float force; float volume; float least; float speed; uint32_t hits; uint32_t pairs; } BlockFrame; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BlockFrame) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BlockFrame) == 4);
FL_STATIC_ASSERT(offsetof(BlockFrame, force) == 0);
FL_STATIC_ASSERT(offsetof(BlockFrame, volume) == 4);
FL_STATIC_ASSERT(offsetof(BlockFrame, least) == 8);
FL_STATIC_ASSERT(offsetof(BlockFrame, speed) == 12);
FL_STATIC_ASSERT(offsetof(BlockFrame, hits) == 16);
FL_STATIC_ASSERT(offsetof(BlockFrame, pairs) == 20);
typedef struct CleanRules { float least; int32_t gap; float factor; float floor; float window; float cutoff; float speed; float change; float metre; float rate; bool reject; bool fill; bool smooth; bool live; bool even; } CleanRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CleanRules) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CleanRules) == 4);
FL_STATIC_ASSERT(offsetof(CleanRules, least) == 0);
FL_STATIC_ASSERT(offsetof(CleanRules, gap) == 4);
FL_STATIC_ASSERT(offsetof(CleanRules, factor) == 8);
FL_STATIC_ASSERT(offsetof(CleanRules, floor) == 12);
FL_STATIC_ASSERT(offsetof(CleanRules, window) == 16);
FL_STATIC_ASSERT(offsetof(CleanRules, cutoff) == 20);
FL_STATIC_ASSERT(offsetof(CleanRules, speed) == 24);
FL_STATIC_ASSERT(offsetof(CleanRules, change) == 28);
FL_STATIC_ASSERT(offsetof(CleanRules, metre) == 32);
FL_STATIC_ASSERT(offsetof(CleanRules, rate) == 36);
FL_STATIC_ASSERT(offsetof(CleanRules, reject) == 40);
FL_STATIC_ASSERT(offsetof(CleanRules, fill) == 41);
FL_STATIC_ASSERT(offsetof(CleanRules, smooth) == 42);
FL_STATIC_ASSERT(offsetof(CleanRules, live) == 43);
FL_STATIC_ASSERT(offsetof(CleanRules, even) == 44);
typedef struct LiftRules { float least; float height; float angle; float focal; int32_t window; int32_t wide; int32_t high; bool depth; bool measure; } LiftRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LiftRules) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(LiftRules) == 4);
FL_STATIC_ASSERT(offsetof(LiftRules, least) == 0);
FL_STATIC_ASSERT(offsetof(LiftRules, height) == 4);
FL_STATIC_ASSERT(offsetof(LiftRules, angle) == 8);
FL_STATIC_ASSERT(offsetof(LiftRules, focal) == 12);
FL_STATIC_ASSERT(offsetof(LiftRules, window) == 16);
FL_STATIC_ASSERT(offsetof(LiftRules, wide) == 20);
FL_STATIC_ASSERT(offsetof(LiftRules, high) == 24);
FL_STATIC_ASSERT(offsetof(LiftRules, depth) == 28);
FL_STATIC_ASSERT(offsetof(LiftRules, measure) == 29);
typedef struct FeetRules { float low; float high; float slow; float fast; int32_t frames; float ankle; float ease; float least; } FeetRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FeetRules) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(FeetRules) == 4);
FL_STATIC_ASSERT(offsetof(FeetRules, low) == 0);
FL_STATIC_ASSERT(offsetof(FeetRules, high) == 4);
FL_STATIC_ASSERT(offsetof(FeetRules, slow) == 8);
FL_STATIC_ASSERT(offsetof(FeetRules, fast) == 12);
FL_STATIC_ASSERT(offsetof(FeetRules, frames) == 16);
FL_STATIC_ASSERT(offsetof(FeetRules, ankle) == 20);
FL_STATIC_ASSERT(offsetof(FeetRules, ease) == 24);
FL_STATIC_ASSERT(offsetof(FeetRules, least) == 28);
typedef struct RootRules { float seconds; float more; float fixed; vec3 look; int32_t facing; bool on; } RootRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RootRules) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(RootRules) == 4);
FL_STATIC_ASSERT(offsetof(RootRules, seconds) == 0);
FL_STATIC_ASSERT(offsetof(RootRules, more) == 4);
FL_STATIC_ASSERT(offsetof(RootRules, fixed) == 8);
FL_STATIC_ASSERT(offsetof(RootRules, look) == 12);
FL_STATIC_ASSERT(offsetof(RootRules, facing) == 24);
FL_STATIC_ASSERT(offsetof(RootRules, on) == 28);
typedef struct RootSpot { vec3 place; float yaw; float far; vec3 way; } RootSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RootSpot) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(RootSpot) == 4);
FL_STATIC_ASSERT(offsetof(RootSpot, place) == 0);
FL_STATIC_ASSERT(offsetof(RootSpot, yaw) == 12);
FL_STATIC_ASSERT(offsetof(RootSpot, far) == 16);
FL_STATIC_ASSERT(offsetof(RootSpot, way) == 20);
typedef struct GoalKey { float time; float weight; vec3 place; vec4 turn; int32_t turned; int32_t planted; } GoalKey; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GoalKey) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(GoalKey) == 4);
FL_STATIC_ASSERT(offsetof(GoalKey, time) == 0);
FL_STATIC_ASSERT(offsetof(GoalKey, weight) == 4);
FL_STATIC_ASSERT(offsetof(GoalKey, place) == 8);
FL_STATIC_ASSERT(offsetof(GoalKey, turn) == 20);
FL_STATIC_ASSERT(offsetof(GoalKey, turned) == 36);
FL_STATIC_ASSERT(offsetof(GoalKey, planted) == 40);
typedef struct GoalTrack { int32_t first; int32_t count; float fade; int32_t by_root; } GoalTrack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GoalTrack) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(GoalTrack) == 4);
FL_STATIC_ASSERT(offsetof(GoalTrack, first) == 0);
FL_STATIC_ASSERT(offsetof(GoalTrack, count) == 4);
FL_STATIC_ASSERT(offsetof(GoalTrack, fade) == 8);
FL_STATIC_ASSERT(offsetof(GoalTrack, by_root) == 12);
typedef struct PoseMix { int32_t a; int32_t b; float part; } PoseMix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PoseMix) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(PoseMix) == 4);
FL_STATIC_ASSERT(offsetof(PoseMix, a) == 0);
FL_STATIC_ASSERT(offsetof(PoseMix, b) == 4);
FL_STATIC_ASSERT(offsetof(PoseMix, part) == 8);
typedef struct UnderClip { float start; float offset; float speed; float weight; float lasts; float known; int32_t loop; } UnderClip; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(UnderClip) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(UnderClip) == 4);
FL_STATIC_ASSERT(offsetof(UnderClip, start) == 0);
FL_STATIC_ASSERT(offsetof(UnderClip, offset) == 4);
FL_STATIC_ASSERT(offsetof(UnderClip, speed) == 8);
FL_STATIC_ASSERT(offsetof(UnderClip, weight) == 12);
FL_STATIC_ASSERT(offsetof(UnderClip, lasts) == 16);
FL_STATIC_ASSERT(offsetof(UnderClip, known) == 20);
FL_STATIC_ASSERT(offsetof(UnderClip, loop) == 24);
typedef struct FrameNow { PoseMix mix; RootSpot root; } FrameNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FrameNow) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(FrameNow) == 4);
FL_STATIC_ASSERT(offsetof(FrameNow, mix) == 0);
FL_STATIC_ASSERT(offsetof(FrameNow, root) == 12);
typedef struct GoalNow { vec3 place; float weight; vec4 turn; int32_t turned; } GoalNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GoalNow) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(GoalNow) == 4);
FL_STATIC_ASSERT(offsetof(GoalNow, place) == 0);
FL_STATIC_ASSERT(offsetof(GoalNow, weight) == 12);
FL_STATIC_ASSERT(offsetof(GoalNow, turn) == 16);
FL_STATIC_ASSERT(offsetof(GoalNow, turned) == 32);
typedef struct PoseNode { int32_t node; int32_t which; Row row; } PoseNode; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PoseNode) == 304);
FL_STATIC_ASSERT(FL_ALIGNOF(PoseNode) == 4);
FL_STATIC_ASSERT(offsetof(PoseNode, node) == 0);
FL_STATIC_ASSERT(offsetof(PoseNode, which) == 4);
FL_STATIC_ASSERT(offsetof(PoseNode, row) == 8);
typedef struct GoalBone { int32_t bone; int32_t middle; int32_t top; int32_t how; } GoalBone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GoalBone) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(GoalBone) == 4);
FL_STATIC_ASSERT(offsetof(GoalBone, bone) == 0);
FL_STATIC_ASSERT(offsetof(GoalBone, middle) == 4);
FL_STATIC_ASSERT(offsetof(GoalBone, top) == 8);
FL_STATIC_ASSERT(offsetof(GoalBone, how) == 12);
typedef struct PoseWish { int32_t first; int32_t count; float time; } PoseWish; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PoseWish) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(PoseWish) == 4);
FL_STATIC_ASSERT(offsetof(PoseWish, first) == 0);
FL_STATIC_ASSERT(offsetof(PoseWish, count) == 4);
FL_STATIC_ASSERT(offsetof(PoseWish, time) == 8);
typedef struct BoneTurn { int32_t node; vec4 turn; } BoneTurn; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BoneTurn) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(BoneTurn) == 4);
FL_STATIC_ASSERT(offsetof(BoneTurn, node) == 0);
FL_STATIC_ASSERT(offsetof(BoneTurn, turn) == 4);
typedef struct Miss { int32_t kind; int32_t which; float time; float far; int32_t met; } Miss; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Miss) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Miss) == 4);
FL_STATIC_ASSERT(offsetof(Miss, kind) == 0);
FL_STATIC_ASSERT(offsetof(Miss, which) == 4);
FL_STATIC_ASSERT(offsetof(Miss, time) == 8);
FL_STATIC_ASSERT(offsetof(Miss, far) == 12);
FL_STATIC_ASSERT(offsetof(Miss, met) == 16);
typedef struct FollowReport { int32_t node; int32_t mapped; int32_t unbound; FollowFault fault; } FollowReport; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FollowReport) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(FollowReport) == 4);
FL_STATIC_ASSERT(offsetof(FollowReport, node) == 0);
FL_STATIC_ASSERT(offsetof(FollowReport, mapped) == 4);
FL_STATIC_ASSERT(offsetof(FollowReport, unbound) == 8);
FL_STATIC_ASSERT(offsetof(FollowReport, fault) == 12);
typedef struct FollowStep { vec4 turn; vec4 back; vec3 place; vec3 size; vec3 from_place; vec3 from_size; int32_t source; int32_t first; int32_t count; } FollowStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FollowStep) == 92);
FL_STATIC_ASSERT(FL_ALIGNOF(FollowStep) == 4);
FL_STATIC_ASSERT(offsetof(FollowStep, turn) == 0);
FL_STATIC_ASSERT(offsetof(FollowStep, back) == 16);
FL_STATIC_ASSERT(offsetof(FollowStep, place) == 32);
FL_STATIC_ASSERT(offsetof(FollowStep, size) == 44);
FL_STATIC_ASSERT(offsetof(FollowStep, from_place) == 56);
FL_STATIC_ASSERT(offsetof(FollowStep, from_size) == 68);
FL_STATIC_ASSERT(offsetof(FollowStep, source) == 80);
FL_STATIC_ASSERT(offsetof(FollowStep, first) == 84);
FL_STATIC_ASSERT(offsetof(FollowStep, count) == 88);
typedef struct RootPlace { vec3 place; vec4 turn; } RootPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RootPlace) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(RootPlace) == 4);
FL_STATIC_ASSERT(offsetof(RootPlace, place) == 0);
FL_STATIC_ASSERT(offsetof(RootPlace, turn) == 12);
typedef struct PassedMark { double time; int64_t cycle; int32_t key; } PassedMark; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PassedMark) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PassedMark) == 8);
FL_STATIC_ASSERT(offsetof(PassedMark, time) == 0);
FL_STATIC_ASSERT(offsetof(PassedMark, cycle) == 8);
FL_STATIC_ASSERT(offsetof(PassedMark, key) == 16);
typedef struct WorkShare { int64_t begin; int64_t end; int64_t cost; } WorkShare; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WorkShare) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(WorkShare) == 8);
FL_STATIC_ASSERT(offsetof(WorkShare, begin) == 0);
FL_STATIC_ASSERT(offsetof(WorkShare, end) == 8);
FL_STATIC_ASSERT(offsetof(WorkShare, cost) == 16);
typedef struct WorkFigure { int64_t id; float matters; int32_t always; int32_t pace; int32_t at; } WorkFigure; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WorkFigure) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(WorkFigure) == 8);
FL_STATIC_ASSERT(offsetof(WorkFigure, id) == 0);
FL_STATIC_ASSERT(offsetof(WorkFigure, matters) == 8);
FL_STATIC_ASSERT(offsetof(WorkFigure, always) == 12);
FL_STATIC_ASSERT(offsetof(WorkFigure, pace) == 16);
FL_STATIC_ASSERT(offsetof(WorkFigure, at) == 20);
typedef struct FigurePair { int32_t source; int32_t target; float scale; } FigurePair; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FigurePair) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(FigurePair) == 4);
FL_STATIC_ASSERT(offsetof(FigurePair, source) == 0);
FL_STATIC_ASSERT(offsetof(FigurePair, target) == 4);
FL_STATIC_ASSERT(offsetof(FigurePair, scale) == 8);
typedef struct FigureChoice { bool places; bool sizes; } FigureChoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FigureChoice) == 2);
FL_STATIC_ASSERT(FL_ALIGNOF(FigureChoice) == 1);
FL_STATIC_ASSERT(offsetof(FigureChoice, places) == 0);
FL_STATIC_ASSERT(offsetof(FigureChoice, sizes) == 1);
typedef struct FigureLeg { int32_t hip; int32_t knee; int32_t foot; } FigureLeg; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FigureLeg) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(FigureLeg) == 4);
FL_STATIC_ASSERT(offsetof(FigureLeg, hip) == 0);
FL_STATIC_ASSERT(offsetof(FigureLeg, knee) == 4);
FL_STATIC_ASSERT(offsetof(FigureLeg, foot) == 8);
typedef struct FigureStand { float raise; float drop; } FigureStand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FigureStand) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(FigureStand) == 4);
FL_STATIC_ASSERT(offsetof(FigureStand, raise) == 0);
FL_STATIC_ASSERT(offsetof(FigureStand, drop) == 4);
typedef struct MouthKey { double time; double weight; Mouth mouth; } MouthKey; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MouthKey) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(MouthKey) == 8);
FL_STATIC_ASSERT(offsetof(MouthKey, time) == 0);
FL_STATIC_ASSERT(offsetof(MouthKey, weight) == 8);
FL_STATIC_ASSERT(offsetof(MouthKey, mouth) == 16);
typedef struct MouthSettings { double frame; double quiet; double loud; double noisy; double bright; double dark; double gap; double attack; double release; } MouthSettings; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MouthSettings) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(MouthSettings) == 8);
FL_STATIC_ASSERT(offsetof(MouthSettings, frame) == 0);
FL_STATIC_ASSERT(offsetof(MouthSettings, quiet) == 8);
FL_STATIC_ASSERT(offsetof(MouthSettings, loud) == 16);
FL_STATIC_ASSERT(offsetof(MouthSettings, noisy) == 24);
FL_STATIC_ASSERT(offsetof(MouthSettings, bright) == 32);
FL_STATIC_ASSERT(offsetof(MouthSettings, dark) == 40);
FL_STATIC_ASSERT(offsetof(MouthSettings, gap) == 48);
FL_STATIC_ASSERT(offsetof(MouthSettings, attack) == 56);
FL_STATIC_ASSERT(offsetof(MouthSettings, release) == 64);
typedef struct TraversalShow { float wall; float pull; float phase; float lift; } TraversalShow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TraversalShow) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TraversalShow) == 4);
FL_STATIC_ASSERT(offsetof(TraversalShow, wall) == 0);
FL_STATIC_ASSERT(offsetof(TraversalShow, pull) == 4);
FL_STATIC_ASSERT(offsetof(TraversalShow, phase) == 8);
FL_STATIC_ASSERT(offsetof(TraversalShow, lift) == 12);
typedef struct Match3Numbers { int64_t tile_score; int64_t score; int32_t width; int32_t height; int32_t colors; int32_t tries; int32_t moves; bool bomb_swap; bool shuffles; } Match3Numbers; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Match3Numbers) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Match3Numbers) == 8);
FL_STATIC_ASSERT(offsetof(Match3Numbers, tile_score) == 0);
FL_STATIC_ASSERT(offsetof(Match3Numbers, score) == 8);
FL_STATIC_ASSERT(offsetof(Match3Numbers, width) == 16);
FL_STATIC_ASSERT(offsetof(Match3Numbers, height) == 20);
FL_STATIC_ASSERT(offsetof(Match3Numbers, colors) == 24);
FL_STATIC_ASSERT(offsetof(Match3Numbers, tries) == 28);
FL_STATIC_ASSERT(offsetof(Match3Numbers, moves) == 32);
FL_STATIC_ASSERT(offsetof(Match3Numbers, bomb_swap) == 36);
FL_STATIC_ASSERT(offsetof(Match3Numbers, shuffles) == 37);
typedef struct PuzzleSpecialRule { uint8_t shape; uint8_t special; uint8_t across; } PuzzleSpecialRule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleSpecialRule) == 3);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleSpecialRule) == 1);
FL_STATIC_ASSERT(offsetof(PuzzleSpecialRule, shape) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleSpecialRule, special) == 1);
FL_STATIC_ASSERT(offsetof(PuzzleSpecialRule, across) == 2);
typedef struct PuzzleTile { uint8_t color; uint8_t special; } PuzzleTile; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleTile) == 2);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleTile) == 1);
FL_STATIC_ASSERT(offsetof(PuzzleTile, color) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleTile, special) == 1);
typedef struct Match3Count { int64_t score; int64_t moves; int64_t last; int64_t shuffles; int32_t rounds; int32_t status; } Match3Count; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Match3Count) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Match3Count) == 8);
FL_STATIC_ASSERT(offsetof(Match3Count, score) == 0);
FL_STATIC_ASSERT(offsetof(Match3Count, moves) == 8);
FL_STATIC_ASSERT(offsetof(Match3Count, last) == 16);
FL_STATIC_ASSERT(offsetof(Match3Count, shuffles) == 24);
FL_STATIC_ASSERT(offsetof(Match3Count, rounds) == 32);
FL_STATIC_ASSERT(offsetof(Match3Count, status) == 36);
typedef struct PuzzleSwap { int32_t from; int32_t to; } PuzzleSwap; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleSwap) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleSwap) == 4);
FL_STATIC_ASSERT(offsetof(PuzzleSwap, from) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleSwap, to) == 4);
typedef struct Match3Report { int64_t score; int32_t rounds; int32_t cleared; int32_t made; int32_t status; bool shuffled; bool ok; } Match3Report; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Match3Report) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Match3Report) == 8);
FL_STATIC_ASSERT(offsetof(Match3Report, score) == 0);
FL_STATIC_ASSERT(offsetof(Match3Report, rounds) == 8);
FL_STATIC_ASSERT(offsetof(Match3Report, cleared) == 12);
FL_STATIC_ASSERT(offsetof(Match3Report, made) == 16);
FL_STATIC_ASSERT(offsetof(Match3Report, status) == 20);
FL_STATIC_ASSERT(offsetof(Match3Report, shuffled) == 24);
FL_STATIC_ASSERT(offsetof(Match3Report, ok) == 25);
typedef struct PuzzleSkill { int64_t nodes; int32_t errs; int32_t simple; } PuzzleSkill; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleSkill) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleSkill) == 8);
FL_STATIC_ASSERT(offsetof(PuzzleSkill, nodes) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleSkill, errs) == 8);
FL_STATIC_ASSERT(offsetof(PuzzleSkill, simple) == 12);
typedef struct FloodNumbers { int32_t width; int32_t height; int32_t colors; int32_t origin; int32_t moves; } FloodNumbers; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FloodNumbers) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(FloodNumbers) == 4);
FL_STATIC_ASSERT(offsetof(FloodNumbers, width) == 0);
FL_STATIC_ASSERT(offsetof(FloodNumbers, height) == 4);
FL_STATIC_ASSERT(offsetof(FloodNumbers, colors) == 8);
FL_STATIC_ASSERT(offsetof(FloodNumbers, origin) == 12);
FL_STATIC_ASSERT(offsetof(FloodNumbers, moves) == 16);
typedef struct FloodCount { int64_t moves; int64_t last; int32_t status; } FloodCount; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FloodCount) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(FloodCount) == 8);
FL_STATIC_ASSERT(offsetof(FloodCount, moves) == 0);
FL_STATIC_ASSERT(offsetof(FloodCount, last) == 8);
FL_STATIC_ASSERT(offsetof(FloodCount, status) == 16);
typedef struct PuzzleEnd { int64_t nodes; int32_t outcome; int32_t ways; } PuzzleEnd; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleEnd) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleEnd) == 8);
FL_STATIC_ASSERT(offsetof(PuzzleEnd, nodes) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleEnd, outcome) == 8);
FL_STATIC_ASSERT(offsetof(PuzzleEnd, ways) == 12);
typedef struct PipeCount { int64_t moves; int64_t last; bool solved; } PipeCount; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PipeCount) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PipeCount) == 8);
FL_STATIC_ASSERT(offsetof(PipeCount, moves) == 0);
FL_STATIC_ASSERT(offsetof(PipeCount, last) == 8);
FL_STATIC_ASSERT(offsetof(PipeCount, solved) == 16);
typedef struct PipeTurn { int32_t cell; int32_t turns; } PipeTurn; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PipeTurn) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PipeTurn) == 4);
FL_STATIC_ASSERT(offsetof(PipeTurn, cell) == 0);
FL_STATIC_ASSERT(offsetof(PipeTurn, turns) == 4);
typedef struct TilesCount { int64_t moves; int64_t last; bool solved; } TilesCount; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TilesCount) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(TilesCount) == 8);
FL_STATIC_ASSERT(offsetof(TilesCount, moves) == 0);
FL_STATIC_ASSERT(offsetof(TilesCount, last) == 8);
FL_STATIC_ASSERT(offsetof(TilesCount, solved) == 16);
typedef struct PuzzleBlock { int32_t width; int32_t height; int32_t alike; } PuzzleBlock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleBlock) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleBlock) == 4);
FL_STATIC_ASSERT(offsetof(PuzzleBlock, width) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleBlock, height) == 4);
FL_STATIC_ASSERT(offsetof(PuzzleBlock, alike) == 8);
typedef struct BlocksCount { int64_t moves; int64_t last; bool solved; } BlocksCount; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BlocksCount) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BlocksCount) == 8);
FL_STATIC_ASSERT(offsetof(BlocksCount, moves) == 0);
FL_STATIC_ASSERT(offsetof(BlocksCount, last) == 8);
FL_STATIC_ASSERT(offsetof(BlocksCount, solved) == 16);
typedef struct PuzzleCell { int32_t x; int32_t y; } PuzzleCell; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleCell) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleCell) == 4);
FL_STATIC_ASSERT(offsetof(PuzzleCell, x) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleCell, y) == 4);
typedef struct PuzzlePiece { int32_t first; int32_t count; int32_t turns; int32_t flips; } PuzzlePiece; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzlePiece) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzlePiece) == 4);
FL_STATIC_ASSERT(offsetof(PuzzlePiece, first) == 0);
FL_STATIC_ASSERT(offsetof(PuzzlePiece, count) == 4);
FL_STATIC_ASSERT(offsetof(PuzzlePiece, turns) == 8);
FL_STATIC_ASSERT(offsetof(PuzzlePiece, flips) == 12);
typedef struct PiecePlace { int32_t piece; int32_t form; int32_t x; int32_t y; } PiecePlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PiecePlace) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PiecePlace) == 4);
FL_STATIC_ASSERT(offsetof(PiecePlace, piece) == 0);
FL_STATIC_ASSERT(offsetof(PiecePlace, form) == 4);
FL_STATIC_ASSERT(offsetof(PiecePlace, x) == 8);
FL_STATIC_ASSERT(offsetof(PiecePlace, y) == 12);
typedef struct PackCount { int64_t moves; int64_t last; bool solved; } PackCount; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PackCount) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PackCount) == 8);
FL_STATIC_ASSERT(offsetof(PackCount, moves) == 0);
FL_STATIC_ASSERT(offsetof(PackCount, last) == 8);
FL_STATIC_ASSERT(offsetof(PackCount, solved) == 16);
typedef struct PackAdvice { PiecePlace place; int32_t action; } PackAdvice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PackAdvice) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(PackAdvice) == 4);
FL_STATIC_ASSERT(offsetof(PackAdvice, place) == 0);
FL_STATIC_ASSERT(offsetof(PackAdvice, action) == 16);
typedef struct PuzzleRule { int32_t kind; int32_t value; int32_t count; int32_t first; int32_t cells; int32_t first_run; int32_t runs; } PuzzleRule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleRule) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleRule) == 4);
FL_STATIC_ASSERT(offsetof(PuzzleRule, kind) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleRule, value) == 4);
FL_STATIC_ASSERT(offsetof(PuzzleRule, count) == 8);
FL_STATIC_ASSERT(offsetof(PuzzleRule, first) == 12);
FL_STATIC_ASSERT(offsetof(PuzzleRule, cells) == 16);
FL_STATIC_ASSERT(offsetof(PuzzleRule, first_run) == 20);
FL_STATIC_ASSERT(offsetof(PuzzleRule, runs) == 24);
typedef struct RulesCount { int64_t moves; int64_t last; bool solved; } RulesCount; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RulesCount) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(RulesCount) == 8);
FL_STATIC_ASSERT(offsetof(RulesCount, moves) == 0);
FL_STATIC_ASSERT(offsetof(RulesCount, last) == 8);
FL_STATIC_ASSERT(offsetof(RulesCount, solved) == 16);
typedef struct PuzzleEntry { int32_t cell; int32_t value; } PuzzleEntry; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleEntry) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleEntry) == 4);
FL_STATIC_ASSERT(offsetof(PuzzleEntry, cell) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleEntry, value) == 4);
typedef struct BoxStep { int32_t player; int32_t box; } BoxStep; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BoxStep) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(BoxStep) == 4);
FL_STATIC_ASSERT(offsetof(BoxStep, player) == 0);
FL_STATIC_ASSERT(offsetof(BoxStep, box) == 4);
typedef struct BoxAdvice { int32_t action; int32_t direction; } BoxAdvice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BoxAdvice) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(BoxAdvice) == 4);
FL_STATIC_ASSERT(offsetof(BoxAdvice, action) == 0);
FL_STATIC_ASSERT(offsetof(BoxAdvice, direction) == 4);
typedef struct PuzzleOrder { int32_t head; int32_t n; } PuzzleOrder; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PuzzleOrder) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PuzzleOrder) == 4);
FL_STATIC_ASSERT(offsetof(PuzzleOrder, head) == 0);
FL_STATIC_ASSERT(offsetof(PuzzleOrder, n) == 4);
typedef struct MachineNow { int64_t steps; int32_t at; int32_t read; int32_t output; int32_t fault; int32_t stop; bool halted; } MachineNow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MachineNow) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(MachineNow) == 8);
FL_STATIC_ASSERT(offsetof(MachineNow, steps) == 0);
FL_STATIC_ASSERT(offsetof(MachineNow, at) == 8);
FL_STATIC_ASSERT(offsetof(MachineNow, read) == 12);
FL_STATIC_ASSERT(offsetof(MachineNow, output) == 16);
FL_STATIC_ASSERT(offsetof(MachineNow, fault) == 20);
FL_STATIC_ASSERT(offsetof(MachineNow, stop) == 24);
FL_STATIC_ASSERT(offsetof(MachineNow, halted) == 28);
typedef struct TurnRow { int64_t id; int32_t owner; int32_t initiative; int32_t most; int32_t points; bool alive; } TurnRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TurnRow) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(TurnRow) == 8);
FL_STATIC_ASSERT(offsetof(TurnRow, id) == 0);
FL_STATIC_ASSERT(offsetof(TurnRow, owner) == 8);
FL_STATIC_ASSERT(offsetof(TurnRow, initiative) == 12);
FL_STATIC_ASSERT(offsetof(TurnRow, most) == 16);
FL_STATIC_ASSERT(offsetof(TurnRow, points) == 20);
FL_STATIC_ASSERT(offsetof(TurnRow, alive) == 24);
typedef struct TurnDeed { uint64_t sequence; int64_t actor; int64_t target; int32_t kind; int32_t cost; bool reaction; } TurnDeed; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TurnDeed) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(TurnDeed) == 8);
FL_STATIC_ASSERT(offsetof(TurnDeed, sequence) == 0);
FL_STATIC_ASSERT(offsetof(TurnDeed, actor) == 8);
FL_STATIC_ASSERT(offsetof(TurnDeed, target) == 16);
FL_STATIC_ASSERT(offsetof(TurnDeed, kind) == 24);
FL_STATIC_ASSERT(offsetof(TurnDeed, cost) == 28);
FL_STATIC_ASSERT(offsetof(TurnDeed, reaction) == 32);
typedef struct TurnPlace { uint64_t round; uint64_t last; int32_t at; } TurnPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TurnPlace) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(TurnPlace) == 8);
FL_STATIC_ASSERT(offsetof(TurnPlace, round) == 0);
FL_STATIC_ASSERT(offsetof(TurnPlace, last) == 8);
FL_STATIC_ASSERT(offsetof(TurnPlace, at) == 16);
typedef struct StackRule { int32_t id; int32_t cost; int32_t effects; bool instant; bool permanent; } StackRule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StackRule) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(StackRule) == 4);
FL_STATIC_ASSERT(offsetof(StackRule, id) == 0);
FL_STATIC_ASSERT(offsetof(StackRule, cost) == 4);
FL_STATIC_ASSERT(offsetof(StackRule, effects) == 8);
FL_STATIC_ASSERT(offsetof(StackRule, instant) == 12);
FL_STATIC_ASSERT(offsetof(StackRule, permanent) == 13);
typedef struct StackEffect { int32_t kind; int32_t amount; int32_t target; } StackEffect; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StackEffect) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(StackEffect) == 4);
FL_STATIC_ASSERT(offsetof(StackEffect, kind) == 0);
FL_STATIC_ASSERT(offsetof(StackEffect, amount) == 4);
FL_STATIC_ASSERT(offsetof(StackEffect, target) == 8);
typedef struct StackCard { uint64_t id; int32_t rule; int32_t owner; } StackCard; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StackCard) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(StackCard) == 8);
FL_STATIC_ASSERT(offsetof(StackCard, id) == 0);
FL_STATIC_ASSERT(offsetof(StackCard, rule) == 8);
FL_STATIC_ASSERT(offsetof(StackCard, owner) == 12);
typedef struct StackSeat { int32_t health; int32_t guard; int32_t energy; } StackSeat; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StackSeat) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(StackSeat) == 4);
FL_STATIC_ASSERT(offsetof(StackSeat, health) == 0);
FL_STATIC_ASSERT(offsetof(StackSeat, guard) == 4);
FL_STATIC_ASSERT(offsetof(StackSeat, energy) == 8);
typedef struct StackFrame { uint64_t card; int32_t by; int32_t target; } StackFrame; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StackFrame) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(StackFrame) == 8);
FL_STATIC_ASSERT(offsetof(StackFrame, card) == 0);
FL_STATIC_ASSERT(offsetof(StackFrame, by) == 8);
FL_STATIC_ASSERT(offsetof(StackFrame, target) == 12);
typedef struct StackTurn { uint64_t turn; uint64_t last; int32_t active; int32_t priority; int32_t passes; int32_t waiting; } StackTurn; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(StackTurn) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(StackTurn) == 8);
FL_STATIC_ASSERT(offsetof(StackTurn, turn) == 0);
FL_STATIC_ASSERT(offsetof(StackTurn, last) == 8);
FL_STATIC_ASSERT(offsetof(StackTurn, active) == 16);
FL_STATIC_ASSERT(offsetof(StackTurn, priority) == 20);
FL_STATIC_ASSERT(offsetof(StackTurn, passes) == 24);
FL_STATIC_ASSERT(offsetof(StackTurn, waiting) == 28);
typedef struct FactoryGood { int64_t resource; int64_t amount; } FactoryGood; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FactoryGood) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(FactoryGood) == 8);
FL_STATIC_ASSERT(offsetof(FactoryGood, resource) == 0);
FL_STATIC_ASSERT(offsetof(FactoryGood, amount) == 8);
typedef struct FactoryMaking { int64_t node; int32_t inputs; int32_t outputs; } FactoryMaking; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FactoryMaking) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(FactoryMaking) == 8);
FL_STATIC_ASSERT(offsetof(FactoryMaking, node) == 0);
FL_STATIC_ASSERT(offsetof(FactoryMaking, inputs) == 8);
FL_STATIC_ASSERT(offsetof(FactoryMaking, outputs) == 12);
typedef struct FactoryBelt { int64_t id; int64_t from; int64_t to; int64_t resource; int64_t rate; } FactoryBelt; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FactoryBelt) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(FactoryBelt) == 8);
FL_STATIC_ASSERT(offsetof(FactoryBelt, id) == 0);
FL_STATIC_ASSERT(offsetof(FactoryBelt, from) == 8);
FL_STATIC_ASSERT(offsetof(FactoryBelt, to) == 16);
FL_STATIC_ASSERT(offsetof(FactoryBelt, resource) == 24);
FL_STATIC_ASSERT(offsetof(FactoryBelt, rate) == 32);
typedef struct RhythmTempo { int64_t pulse; int64_t quarter; } RhythmTempo; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RhythmTempo) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(RhythmTempo) == 8);
FL_STATIC_ASSERT(offsetof(RhythmTempo, pulse) == 0);
FL_STATIC_ASSERT(offsetof(RhythmTempo, quarter) == 8);
typedef struct RhythmChartRow { int64_t perfect; int64_t good; int32_t lanes; } RhythmChartRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RhythmChartRow) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(RhythmChartRow) == 8);
FL_STATIC_ASSERT(offsetof(RhythmChartRow, perfect) == 0);
FL_STATIC_ASSERT(offsetof(RhythmChartRow, good) == 8);
FL_STATIC_ASSERT(offsetof(RhythmChartRow, lanes) == 16);
typedef struct RhythmMark { int64_t lane; int64_t start; int64_t end; } RhythmMark; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RhythmMark) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(RhythmMark) == 8);
FL_STATIC_ASSERT(offsetof(RhythmMark, lane) == 0);
FL_STATIC_ASSERT(offsetof(RhythmMark, start) == 8);
FL_STATIC_ASSERT(offsetof(RhythmMark, end) == 16);
typedef struct RhythmCount { int64_t time; int64_t delay; uint64_t last; uint64_t score; int32_t combo; int32_t best; } RhythmCount; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RhythmCount) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(RhythmCount) == 8);
FL_STATIC_ASSERT(offsetof(RhythmCount, time) == 0);
FL_STATIC_ASSERT(offsetof(RhythmCount, delay) == 8);
FL_STATIC_ASSERT(offsetof(RhythmCount, last) == 16);
FL_STATIC_ASSERT(offsetof(RhythmCount, score) == 24);
FL_STATIC_ASSERT(offsetof(RhythmCount, combo) == 32);
FL_STATIC_ASSERT(offsetof(RhythmCount, best) == 36);
typedef struct RunFoe { int64_t id; int64_t weight; int32_t cost; } RunFoe; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RunFoe) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(RunFoe) == 8);
FL_STATIC_ASSERT(offsetof(RunFoe, id) == 0);
FL_STATIC_ASSERT(offsetof(RunFoe, weight) == 8);
FL_STATIC_ASSERT(offsetof(RunFoe, cost) == 16);
typedef struct RunPrize { int64_t id; int64_t weight; } RunPrize; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RunPrize) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(RunPrize) == 8);
FL_STATIC_ASSERT(offsetof(RunPrize, id) == 0);
FL_STATIC_ASSERT(offsetof(RunPrize, weight) == 8);
typedef struct RunSpot { int64_t encounter; int32_t layer; int32_t cost; int32_t offers; int32_t doors; } RunSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RunSpot) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(RunSpot) == 8);
FL_STATIC_ASSERT(offsetof(RunSpot, encounter) == 0);
FL_STATIC_ASSERT(offsetof(RunSpot, layer) == 8);
FL_STATIC_ASSERT(offsetof(RunSpot, cost) == 12);
FL_STATIC_ASSERT(offsetof(RunSpot, offers) == 16);
FL_STATIC_ASSERT(offsetof(RunSpot, doors) == 20);
typedef struct RunClaim { int64_t reward; int64_t room; } RunClaim; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RunClaim) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(RunClaim) == 8);
FL_STATIC_ASSERT(offsetof(RunClaim, reward) == 0);
FL_STATIC_ASSERT(offsetof(RunClaim, room) == 8);
typedef struct CardVariant { int32_t seats; int32_t starting_hand; int32_t max_hand; int32_t starting_health; int32_t energy_start; int32_t energy_gain; int32_t energy_max; int32_t draw_per_turn; int32_t board_limit; int32_t turn_limit; int32_t mulligan_penalty; int32_t deck_min; int32_t deck_max; int32_t mulligan; bool first_skips_draw; bool fatigue; bool separate_combat; bool attack_at_once; } CardVariant; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardVariant) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(CardVariant) == 4);
FL_STATIC_ASSERT(offsetof(CardVariant, seats) == 0);
FL_STATIC_ASSERT(offsetof(CardVariant, starting_hand) == 4);
FL_STATIC_ASSERT(offsetof(CardVariant, max_hand) == 8);
FL_STATIC_ASSERT(offsetof(CardVariant, starting_health) == 12);
FL_STATIC_ASSERT(offsetof(CardVariant, energy_start) == 16);
FL_STATIC_ASSERT(offsetof(CardVariant, energy_gain) == 20);
FL_STATIC_ASSERT(offsetof(CardVariant, energy_max) == 24);
FL_STATIC_ASSERT(offsetof(CardVariant, draw_per_turn) == 28);
FL_STATIC_ASSERT(offsetof(CardVariant, board_limit) == 32);
FL_STATIC_ASSERT(offsetof(CardVariant, turn_limit) == 36);
FL_STATIC_ASSERT(offsetof(CardVariant, mulligan_penalty) == 40);
FL_STATIC_ASSERT(offsetof(CardVariant, deck_min) == 44);
FL_STATIC_ASSERT(offsetof(CardVariant, deck_max) == 48);
FL_STATIC_ASSERT(offsetof(CardVariant, mulligan) == 52);
FL_STATIC_ASSERT(offsetof(CardVariant, first_skips_draw) == 56);
FL_STATIC_ASSERT(offsetof(CardVariant, fatigue) == 57);
FL_STATIC_ASSERT(offsetof(CardVariant, separate_combat) == 58);
FL_STATIC_ASSERT(offsetof(CardVariant, attack_at_once) == 59);
typedef struct CardLaw { int64_t id; int32_t kind; int32_t cost; int32_t power; int32_t health; int32_t target; int32_t side; int32_t from; int32_t effects; bool guard; bool rush; } CardLaw; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardLaw) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CardLaw) == 8);
FL_STATIC_ASSERT(offsetof(CardLaw, id) == 0);
FL_STATIC_ASSERT(offsetof(CardLaw, kind) == 8);
FL_STATIC_ASSERT(offsetof(CardLaw, cost) == 12);
FL_STATIC_ASSERT(offsetof(CardLaw, power) == 16);
FL_STATIC_ASSERT(offsetof(CardLaw, health) == 20);
FL_STATIC_ASSERT(offsetof(CardLaw, target) == 24);
FL_STATIC_ASSERT(offsetof(CardLaw, side) == 28);
FL_STATIC_ASSERT(offsetof(CardLaw, from) == 32);
FL_STATIC_ASSERT(offsetof(CardLaw, effects) == 36);
FL_STATIC_ASSERT(offsetof(CardLaw, guard) == 40);
FL_STATIC_ASSERT(offsetof(CardLaw, rush) == 41);
typedef struct CardWork { int32_t op; int32_t amount; int32_t to; } CardWork; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardWork) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(CardWork) == 4);
FL_STATIC_ASSERT(offsetof(CardWork, op) == 0);
FL_STATIC_ASSERT(offsetof(CardWork, amount) == 4);
FL_STATIC_ASSERT(offsetof(CardWork, to) == 8);
typedef struct CardDeed { int64_t card; int64_t target; int64_t mask; int32_t kind; int32_t to; } CardDeed; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardDeed) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(CardDeed) == 8);
FL_STATIC_ASSERT(offsetof(CardDeed, card) == 0);
FL_STATIC_ASSERT(offsetof(CardDeed, target) == 8);
FL_STATIC_ASSERT(offsetof(CardDeed, mask) == 16);
FL_STATIC_ASSERT(offsetof(CardDeed, kind) == 24);
FL_STATIC_ASSERT(offsetof(CardDeed, to) == 28);
typedef struct CardWeights { int64_t nodes; int32_t depth; int32_t health; int32_t power; int32_t toughness; int32_t hand; int32_t dear; } CardWeights; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardWeights) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(CardWeights) == 8);
FL_STATIC_ASSERT(offsetof(CardWeights, nodes) == 0);
FL_STATIC_ASSERT(offsetof(CardWeights, depth) == 8);
FL_STATIC_ASSERT(offsetof(CardWeights, health) == 12);
FL_STATIC_ASSERT(offsetof(CardWeights, power) == 16);
FL_STATIC_ASSERT(offsetof(CardWeights, toughness) == 20);
FL_STATIC_ASSERT(offsetof(CardWeights, hand) == 24);
FL_STATIC_ASSERT(offsetof(CardWeights, dear) == 28);
typedef struct CardChoice { CardDeed action; int64_t score; int64_t nodes; } CardChoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CardChoice) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CardChoice) == 8);
FL_STATIC_ASSERT(offsetof(CardChoice, action) == 0);
FL_STATIC_ASSERT(offsetof(CardChoice, score) == 32);
FL_STATIC_ASSERT(offsetof(CardChoice, nodes) == 40);
typedef struct fx_table_Turn { vectors_Vec x; vectors_Vec y; vectors_Vec z; } fx_table_Turn; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(fx_table_Turn) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(fx_table_Turn) == 4);
FL_STATIC_ASSERT(offsetof(fx_table_Turn, x) == 0);
FL_STATIC_ASSERT(offsetof(fx_table_Turn, y) == 12);
FL_STATIC_ASSERT(offsetof(fx_table_Turn, z) == 24);
typedef struct Range { float low; float high; int32_t curve; int32_t keys; int32_t lower; int32_t lower_keys; } Range; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Range) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Range) == 4);
FL_STATIC_ASSERT(offsetof(Range, low) == 0);
FL_STATIC_ASSERT(offsetof(Range, high) == 4);
FL_STATIC_ASSERT(offsetof(Range, curve) == 8);
FL_STATIC_ASSERT(offsetof(Range, keys) == 12);
FL_STATIC_ASSERT(offsetof(Range, lower) == 16);
FL_STATIC_ASSERT(offsetof(Range, lower_keys) == 20);
typedef struct Emitter { int32_t base; int32_t most_particles; float duration; int32_t min_quality; int32_t batch; int32_t program; int32_t arc_mode; float arc; float arc_spread; float arc_speed; vectors_Vec direction; fx_table_Turn turn; int32_t shape; int32_t emit_from; float thickness; float radius; vectors_Vec box_size; float donut_radius; float length; float spread; float radial; float spherical; float random_direction; float random_position; vectors_Vec offset; Range speed; Range life; Range life_speed; Range life_curve; Range size; Range rotation; Range spin; int32_t start_colours; Range aspect; Range size_y; Range size_z; Range start_frame; vectors_Vec velocity; Range rotation_x; Range rotation_y; Range gravity_scale; Range inherited; float flip_x; float flip_y; int32_t row; int32_t rows; int32_t meshes; float flip_rotation; int32_t burst; Range rate; Range per_meter; Range delay; int32_t bursts; int32_t burst_list; int32_t subs; int32_t sub_list; int32_t trail_quality; float trail_ratio; float trail_life; float trail_time; float trail_distance; vectors_Vec gravity; Range drag; Range force_x; Range force_y; Range force_z; float external; float limit_dampen; Range limit; Range limit_x; Range limit_y; Range limit_z; Range over_x; Range over_y; Range over_z; Range orbit_x; Range orbit_y; Range orbit_z; vectors_Vec orbit_offset; Range over_radial; Range over_speed; float quiet_from; float left; float left_of; Range noise_strength; vectors_Vec noise_axes; float noise_frequency; float noise_scroll; int32_t noise_octaves; float noise_multiplier; float noise_scale; float noise_position; float noise_rotation; float noise_size; Range spin_x; Range spin_y; Range spin_speed; float height; float bounce; float dampen; float life_loss; float min_kill_speed; float max_kill_speed; int32_t planes; int32_t plane_list; float body_radius; float sphere_radius; vectors_Vec sphere_centre; int32_t distances; int32_t volumes; int32_t volume_list; int32_t inside; int32_t outside; int32_t enter; int32_t leave; float trigger_radius; Range size_speed; int32_t mesh_points; int32_t mesh_corners; int32_t mesh_list; int32_t blend; int32_t facing; int32_t sorting; int32_t order; int32_t columns; int32_t sheet_rows; float fps; float cycles; Range frame_speeds; Range frame_times; int32_t pictures; int32_t picture_list; float frame_width; float frame_height; float inset_x; float inset_y; int32_t input_a; int32_t input_b; int32_t input_c; int32_t input_d; float stretch; float camera_stretch; float least_size; float most_size; vectors_Vec pivot; Range colour_speeds; int32_t meshes_at; int32_t trail_blend; int32_t trail_mode; int32_t ribbons; vectors_Vec light_colour; float light_size; float light_strength; float light_ratio; int32_t most_lights; bool ring_buffer; bool looped; bool modules; bool turned; bool life_by_speed; bool start_over_time; bool start_pair; bool size_3d; bool rotation_3d; bool inherit; bool inherit_current; bool align; bool prewarm; bool trail; bool trail_ribbon; bool trail_by_size; bool trail_dies; bool trail_colour; bool drag_by_size; bool drag_by_speed; bool force; bool force_world; bool force_random; bool limits; bool limits_world; bool local; bool over_life; bool over_world; bool drifts; bool orbits; bool orbit_moved; bool limited; bool slowed; bool slowed_evenly; bool spins; bool noise; bool noise_damping; bool noise_remap; bool spin_3d; bool spin_by_speed; bool collision; bool ground; bool scene; bool trigger; bool size_low; bool size_by_speed; bool colour_low; bool hidden; bool moved_pivot; bool coloured_by_speed; bool sized_y; bool sized_z; bool trail_width_by_size; bool trail_life_colour; bool light; bool light_by_colour; bool light_by_size; bool light_by_alpha; bool light_sizes; bool light_strengths; } Emitter; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Emitter) == 1632);
FL_STATIC_ASSERT(FL_ALIGNOF(Emitter) == 4);
FL_STATIC_ASSERT(offsetof(Emitter, base) == 0);
FL_STATIC_ASSERT(offsetof(Emitter, most_particles) == 4);
FL_STATIC_ASSERT(offsetof(Emitter, duration) == 8);
FL_STATIC_ASSERT(offsetof(Emitter, min_quality) == 12);
FL_STATIC_ASSERT(offsetof(Emitter, batch) == 16);
FL_STATIC_ASSERT(offsetof(Emitter, program) == 20);
FL_STATIC_ASSERT(offsetof(Emitter, arc_mode) == 24);
FL_STATIC_ASSERT(offsetof(Emitter, arc) == 28);
FL_STATIC_ASSERT(offsetof(Emitter, arc_spread) == 32);
FL_STATIC_ASSERT(offsetof(Emitter, arc_speed) == 36);
FL_STATIC_ASSERT(offsetof(Emitter, direction) == 40);
FL_STATIC_ASSERT(offsetof(Emitter, turn) == 52);
FL_STATIC_ASSERT(offsetof(Emitter, shape) == 88);
FL_STATIC_ASSERT(offsetof(Emitter, emit_from) == 92);
FL_STATIC_ASSERT(offsetof(Emitter, thickness) == 96);
FL_STATIC_ASSERT(offsetof(Emitter, radius) == 100);
FL_STATIC_ASSERT(offsetof(Emitter, box_size) == 104);
FL_STATIC_ASSERT(offsetof(Emitter, donut_radius) == 116);
FL_STATIC_ASSERT(offsetof(Emitter, length) == 120);
FL_STATIC_ASSERT(offsetof(Emitter, spread) == 124);
FL_STATIC_ASSERT(offsetof(Emitter, radial) == 128);
FL_STATIC_ASSERT(offsetof(Emitter, spherical) == 132);
FL_STATIC_ASSERT(offsetof(Emitter, random_direction) == 136);
FL_STATIC_ASSERT(offsetof(Emitter, random_position) == 140);
FL_STATIC_ASSERT(offsetof(Emitter, offset) == 144);
FL_STATIC_ASSERT(offsetof(Emitter, speed) == 156);
FL_STATIC_ASSERT(offsetof(Emitter, life) == 180);
FL_STATIC_ASSERT(offsetof(Emitter, life_speed) == 204);
FL_STATIC_ASSERT(offsetof(Emitter, life_curve) == 228);
FL_STATIC_ASSERT(offsetof(Emitter, size) == 252);
FL_STATIC_ASSERT(offsetof(Emitter, rotation) == 276);
FL_STATIC_ASSERT(offsetof(Emitter, spin) == 300);
FL_STATIC_ASSERT(offsetof(Emitter, start_colours) == 324);
FL_STATIC_ASSERT(offsetof(Emitter, aspect) == 328);
FL_STATIC_ASSERT(offsetof(Emitter, size_y) == 352);
FL_STATIC_ASSERT(offsetof(Emitter, size_z) == 376);
FL_STATIC_ASSERT(offsetof(Emitter, start_frame) == 400);
FL_STATIC_ASSERT(offsetof(Emitter, velocity) == 424);
FL_STATIC_ASSERT(offsetof(Emitter, rotation_x) == 436);
FL_STATIC_ASSERT(offsetof(Emitter, rotation_y) == 460);
FL_STATIC_ASSERT(offsetof(Emitter, gravity_scale) == 484);
FL_STATIC_ASSERT(offsetof(Emitter, inherited) == 508);
FL_STATIC_ASSERT(offsetof(Emitter, flip_x) == 532);
FL_STATIC_ASSERT(offsetof(Emitter, flip_y) == 536);
FL_STATIC_ASSERT(offsetof(Emitter, row) == 540);
FL_STATIC_ASSERT(offsetof(Emitter, rows) == 544);
FL_STATIC_ASSERT(offsetof(Emitter, meshes) == 548);
FL_STATIC_ASSERT(offsetof(Emitter, flip_rotation) == 552);
FL_STATIC_ASSERT(offsetof(Emitter, burst) == 556);
FL_STATIC_ASSERT(offsetof(Emitter, rate) == 560);
FL_STATIC_ASSERT(offsetof(Emitter, per_meter) == 584);
FL_STATIC_ASSERT(offsetof(Emitter, delay) == 608);
FL_STATIC_ASSERT(offsetof(Emitter, bursts) == 632);
FL_STATIC_ASSERT(offsetof(Emitter, burst_list) == 636);
FL_STATIC_ASSERT(offsetof(Emitter, subs) == 640);
FL_STATIC_ASSERT(offsetof(Emitter, sub_list) == 644);
FL_STATIC_ASSERT(offsetof(Emitter, trail_quality) == 648);
FL_STATIC_ASSERT(offsetof(Emitter, trail_ratio) == 652);
FL_STATIC_ASSERT(offsetof(Emitter, trail_life) == 656);
FL_STATIC_ASSERT(offsetof(Emitter, trail_time) == 660);
FL_STATIC_ASSERT(offsetof(Emitter, trail_distance) == 664);
FL_STATIC_ASSERT(offsetof(Emitter, gravity) == 668);
FL_STATIC_ASSERT(offsetof(Emitter, drag) == 680);
FL_STATIC_ASSERT(offsetof(Emitter, force_x) == 704);
FL_STATIC_ASSERT(offsetof(Emitter, force_y) == 728);
FL_STATIC_ASSERT(offsetof(Emitter, force_z) == 752);
FL_STATIC_ASSERT(offsetof(Emitter, external) == 776);
FL_STATIC_ASSERT(offsetof(Emitter, limit_dampen) == 780);
FL_STATIC_ASSERT(offsetof(Emitter, limit) == 784);
FL_STATIC_ASSERT(offsetof(Emitter, limit_x) == 808);
FL_STATIC_ASSERT(offsetof(Emitter, limit_y) == 832);
FL_STATIC_ASSERT(offsetof(Emitter, limit_z) == 856);
FL_STATIC_ASSERT(offsetof(Emitter, over_x) == 880);
FL_STATIC_ASSERT(offsetof(Emitter, over_y) == 904);
FL_STATIC_ASSERT(offsetof(Emitter, over_z) == 928);
FL_STATIC_ASSERT(offsetof(Emitter, orbit_x) == 952);
FL_STATIC_ASSERT(offsetof(Emitter, orbit_y) == 976);
FL_STATIC_ASSERT(offsetof(Emitter, orbit_z) == 1000);
FL_STATIC_ASSERT(offsetof(Emitter, orbit_offset) == 1024);
FL_STATIC_ASSERT(offsetof(Emitter, over_radial) == 1036);
FL_STATIC_ASSERT(offsetof(Emitter, over_speed) == 1060);
FL_STATIC_ASSERT(offsetof(Emitter, quiet_from) == 1084);
FL_STATIC_ASSERT(offsetof(Emitter, left) == 1088);
FL_STATIC_ASSERT(offsetof(Emitter, left_of) == 1092);
FL_STATIC_ASSERT(offsetof(Emitter, noise_strength) == 1096);
FL_STATIC_ASSERT(offsetof(Emitter, noise_axes) == 1120);
FL_STATIC_ASSERT(offsetof(Emitter, noise_frequency) == 1132);
FL_STATIC_ASSERT(offsetof(Emitter, noise_scroll) == 1136);
FL_STATIC_ASSERT(offsetof(Emitter, noise_octaves) == 1140);
FL_STATIC_ASSERT(offsetof(Emitter, noise_multiplier) == 1144);
FL_STATIC_ASSERT(offsetof(Emitter, noise_scale) == 1148);
FL_STATIC_ASSERT(offsetof(Emitter, noise_position) == 1152);
FL_STATIC_ASSERT(offsetof(Emitter, noise_rotation) == 1156);
FL_STATIC_ASSERT(offsetof(Emitter, noise_size) == 1160);
FL_STATIC_ASSERT(offsetof(Emitter, spin_x) == 1164);
FL_STATIC_ASSERT(offsetof(Emitter, spin_y) == 1188);
FL_STATIC_ASSERT(offsetof(Emitter, spin_speed) == 1212);
FL_STATIC_ASSERT(offsetof(Emitter, height) == 1236);
FL_STATIC_ASSERT(offsetof(Emitter, bounce) == 1240);
FL_STATIC_ASSERT(offsetof(Emitter, dampen) == 1244);
FL_STATIC_ASSERT(offsetof(Emitter, life_loss) == 1248);
FL_STATIC_ASSERT(offsetof(Emitter, min_kill_speed) == 1252);
FL_STATIC_ASSERT(offsetof(Emitter, max_kill_speed) == 1256);
FL_STATIC_ASSERT(offsetof(Emitter, planes) == 1260);
FL_STATIC_ASSERT(offsetof(Emitter, plane_list) == 1264);
FL_STATIC_ASSERT(offsetof(Emitter, body_radius) == 1268);
FL_STATIC_ASSERT(offsetof(Emitter, sphere_radius) == 1272);
FL_STATIC_ASSERT(offsetof(Emitter, sphere_centre) == 1276);
FL_STATIC_ASSERT(offsetof(Emitter, distances) == 1288);
FL_STATIC_ASSERT(offsetof(Emitter, volumes) == 1292);
FL_STATIC_ASSERT(offsetof(Emitter, volume_list) == 1296);
FL_STATIC_ASSERT(offsetof(Emitter, inside) == 1300);
FL_STATIC_ASSERT(offsetof(Emitter, outside) == 1304);
FL_STATIC_ASSERT(offsetof(Emitter, enter) == 1308);
FL_STATIC_ASSERT(offsetof(Emitter, leave) == 1312);
FL_STATIC_ASSERT(offsetof(Emitter, trigger_radius) == 1316);
FL_STATIC_ASSERT(offsetof(Emitter, size_speed) == 1320);
FL_STATIC_ASSERT(offsetof(Emitter, mesh_points) == 1344);
FL_STATIC_ASSERT(offsetof(Emitter, mesh_corners) == 1348);
FL_STATIC_ASSERT(offsetof(Emitter, mesh_list) == 1352);
FL_STATIC_ASSERT(offsetof(Emitter, blend) == 1356);
FL_STATIC_ASSERT(offsetof(Emitter, facing) == 1360);
FL_STATIC_ASSERT(offsetof(Emitter, sorting) == 1364);
FL_STATIC_ASSERT(offsetof(Emitter, order) == 1368);
FL_STATIC_ASSERT(offsetof(Emitter, columns) == 1372);
FL_STATIC_ASSERT(offsetof(Emitter, sheet_rows) == 1376);
FL_STATIC_ASSERT(offsetof(Emitter, fps) == 1380);
FL_STATIC_ASSERT(offsetof(Emitter, cycles) == 1384);
FL_STATIC_ASSERT(offsetof(Emitter, frame_speeds) == 1388);
FL_STATIC_ASSERT(offsetof(Emitter, frame_times) == 1412);
FL_STATIC_ASSERT(offsetof(Emitter, pictures) == 1436);
FL_STATIC_ASSERT(offsetof(Emitter, picture_list) == 1440);
FL_STATIC_ASSERT(offsetof(Emitter, frame_width) == 1444);
FL_STATIC_ASSERT(offsetof(Emitter, frame_height) == 1448);
FL_STATIC_ASSERT(offsetof(Emitter, inset_x) == 1452);
FL_STATIC_ASSERT(offsetof(Emitter, inset_y) == 1456);
FL_STATIC_ASSERT(offsetof(Emitter, input_a) == 1460);
FL_STATIC_ASSERT(offsetof(Emitter, input_b) == 1464);
FL_STATIC_ASSERT(offsetof(Emitter, input_c) == 1468);
FL_STATIC_ASSERT(offsetof(Emitter, input_d) == 1472);
FL_STATIC_ASSERT(offsetof(Emitter, stretch) == 1476);
FL_STATIC_ASSERT(offsetof(Emitter, camera_stretch) == 1480);
FL_STATIC_ASSERT(offsetof(Emitter, least_size) == 1484);
FL_STATIC_ASSERT(offsetof(Emitter, most_size) == 1488);
FL_STATIC_ASSERT(offsetof(Emitter, pivot) == 1492);
FL_STATIC_ASSERT(offsetof(Emitter, colour_speeds) == 1504);
FL_STATIC_ASSERT(offsetof(Emitter, meshes_at) == 1528);
FL_STATIC_ASSERT(offsetof(Emitter, trail_blend) == 1532);
FL_STATIC_ASSERT(offsetof(Emitter, trail_mode) == 1536);
FL_STATIC_ASSERT(offsetof(Emitter, ribbons) == 1540);
FL_STATIC_ASSERT(offsetof(Emitter, light_colour) == 1544);
FL_STATIC_ASSERT(offsetof(Emitter, light_size) == 1556);
FL_STATIC_ASSERT(offsetof(Emitter, light_strength) == 1560);
FL_STATIC_ASSERT(offsetof(Emitter, light_ratio) == 1564);
FL_STATIC_ASSERT(offsetof(Emitter, most_lights) == 1568);
FL_STATIC_ASSERT(offsetof(Emitter, ring_buffer) == 1572);
FL_STATIC_ASSERT(offsetof(Emitter, looped) == 1573);
FL_STATIC_ASSERT(offsetof(Emitter, modules) == 1574);
FL_STATIC_ASSERT(offsetof(Emitter, turned) == 1575);
FL_STATIC_ASSERT(offsetof(Emitter, life_by_speed) == 1576);
FL_STATIC_ASSERT(offsetof(Emitter, start_over_time) == 1577);
FL_STATIC_ASSERT(offsetof(Emitter, start_pair) == 1578);
FL_STATIC_ASSERT(offsetof(Emitter, size_3d) == 1579);
FL_STATIC_ASSERT(offsetof(Emitter, rotation_3d) == 1580);
FL_STATIC_ASSERT(offsetof(Emitter, inherit) == 1581);
FL_STATIC_ASSERT(offsetof(Emitter, inherit_current) == 1582);
FL_STATIC_ASSERT(offsetof(Emitter, align) == 1583);
FL_STATIC_ASSERT(offsetof(Emitter, prewarm) == 1584);
FL_STATIC_ASSERT(offsetof(Emitter, trail) == 1585);
FL_STATIC_ASSERT(offsetof(Emitter, trail_ribbon) == 1586);
FL_STATIC_ASSERT(offsetof(Emitter, trail_by_size) == 1587);
FL_STATIC_ASSERT(offsetof(Emitter, trail_dies) == 1588);
FL_STATIC_ASSERT(offsetof(Emitter, trail_colour) == 1589);
FL_STATIC_ASSERT(offsetof(Emitter, drag_by_size) == 1590);
FL_STATIC_ASSERT(offsetof(Emitter, drag_by_speed) == 1591);
FL_STATIC_ASSERT(offsetof(Emitter, force) == 1592);
FL_STATIC_ASSERT(offsetof(Emitter, force_world) == 1593);
FL_STATIC_ASSERT(offsetof(Emitter, force_random) == 1594);
FL_STATIC_ASSERT(offsetof(Emitter, limits) == 1595);
FL_STATIC_ASSERT(offsetof(Emitter, limits_world) == 1596);
FL_STATIC_ASSERT(offsetof(Emitter, local) == 1597);
FL_STATIC_ASSERT(offsetof(Emitter, over_life) == 1598);
FL_STATIC_ASSERT(offsetof(Emitter, over_world) == 1599);
FL_STATIC_ASSERT(offsetof(Emitter, drifts) == 1600);
FL_STATIC_ASSERT(offsetof(Emitter, orbits) == 1601);
FL_STATIC_ASSERT(offsetof(Emitter, orbit_moved) == 1602);
FL_STATIC_ASSERT(offsetof(Emitter, limited) == 1603);
FL_STATIC_ASSERT(offsetof(Emitter, slowed) == 1604);
FL_STATIC_ASSERT(offsetof(Emitter, slowed_evenly) == 1605);
FL_STATIC_ASSERT(offsetof(Emitter, spins) == 1606);
FL_STATIC_ASSERT(offsetof(Emitter, noise) == 1607);
FL_STATIC_ASSERT(offsetof(Emitter, noise_damping) == 1608);
FL_STATIC_ASSERT(offsetof(Emitter, noise_remap) == 1609);
FL_STATIC_ASSERT(offsetof(Emitter, spin_3d) == 1610);
FL_STATIC_ASSERT(offsetof(Emitter, spin_by_speed) == 1611);
FL_STATIC_ASSERT(offsetof(Emitter, collision) == 1612);
FL_STATIC_ASSERT(offsetof(Emitter, ground) == 1613);
FL_STATIC_ASSERT(offsetof(Emitter, scene) == 1614);
FL_STATIC_ASSERT(offsetof(Emitter, trigger) == 1615);
FL_STATIC_ASSERT(offsetof(Emitter, size_low) == 1616);
FL_STATIC_ASSERT(offsetof(Emitter, size_by_speed) == 1617);
FL_STATIC_ASSERT(offsetof(Emitter, colour_low) == 1618);
FL_STATIC_ASSERT(offsetof(Emitter, hidden) == 1619);
FL_STATIC_ASSERT(offsetof(Emitter, moved_pivot) == 1620);
FL_STATIC_ASSERT(offsetof(Emitter, coloured_by_speed) == 1621);
FL_STATIC_ASSERT(offsetof(Emitter, sized_y) == 1622);
FL_STATIC_ASSERT(offsetof(Emitter, sized_z) == 1623);
FL_STATIC_ASSERT(offsetof(Emitter, trail_width_by_size) == 1624);
FL_STATIC_ASSERT(offsetof(Emitter, trail_life_colour) == 1625);
FL_STATIC_ASSERT(offsetof(Emitter, light) == 1626);
FL_STATIC_ASSERT(offsetof(Emitter, light_by_colour) == 1627);
FL_STATIC_ASSERT(offsetof(Emitter, light_by_size) == 1628);
FL_STATIC_ASSERT(offsetof(Emitter, light_by_alpha) == 1629);
FL_STATIC_ASSERT(offsetof(Emitter, light_sizes) == 1630);
FL_STATIC_ASSERT(offsetof(Emitter, light_strengths) == 1631);
typedef struct Key { float time; float value; } Key; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Key) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Key) == 4);
FL_STATIC_ASSERT(offsetof(Key, time) == 0);
FL_STATIC_ASSERT(offsetof(Key, value) == 4);
typedef struct Colour { float r; float g; float b; float a; } Colour; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Colour) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Colour) == 4);
FL_STATIC_ASSERT(offsetof(Colour, r) == 0);
FL_STATIC_ASSERT(offsetof(Colour, g) == 4);
FL_STATIC_ASSERT(offsetof(Colour, b) == 8);
FL_STATIC_ASSERT(offsetof(Colour, a) == 12);
typedef struct Eight { float a; float b; float c; float d; float e; float f; float g; float h; } Eight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Eight) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Eight) == 4);
FL_STATIC_ASSERT(offsetof(Eight, a) == 0);
FL_STATIC_ASSERT(offsetof(Eight, b) == 4);
FL_STATIC_ASSERT(offsetof(Eight, c) == 8);
FL_STATIC_ASSERT(offsetof(Eight, d) == 12);
FL_STATIC_ASSERT(offsetof(Eight, e) == 16);
FL_STATIC_ASSERT(offsetof(Eight, f) == 20);
FL_STATIC_ASSERT(offsetof(Eight, g) == 24);
FL_STATIC_ASSERT(offsetof(Eight, h) == 28);
typedef struct Particle { float age; float life_share; float step; float uid_number; vectors_Vec place; vectors_Vec speed; float size; float rotation; Colour tint; Eight attributes; Eight params; float birth_number; float per_life; float spin; float scale; vectors_Vec own_speed; float aspect; vectors_Vec shown_speed; vectors_Vec start_direction; float depth; float rotation_x; float rotation_y; float gravity; float noise_size; } Particle; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Particle) == 204);
FL_STATIC_ASSERT(FL_ALIGNOF(Particle) == 4);
FL_STATIC_ASSERT(offsetof(Particle, age) == 0);
FL_STATIC_ASSERT(offsetof(Particle, life_share) == 4);
FL_STATIC_ASSERT(offsetof(Particle, step) == 8);
FL_STATIC_ASSERT(offsetof(Particle, uid_number) == 12);
FL_STATIC_ASSERT(offsetof(Particle, place) == 16);
FL_STATIC_ASSERT(offsetof(Particle, speed) == 28);
FL_STATIC_ASSERT(offsetof(Particle, size) == 40);
FL_STATIC_ASSERT(offsetof(Particle, rotation) == 44);
FL_STATIC_ASSERT(offsetof(Particle, tint) == 48);
FL_STATIC_ASSERT(offsetof(Particle, attributes) == 64);
FL_STATIC_ASSERT(offsetof(Particle, params) == 96);
FL_STATIC_ASSERT(offsetof(Particle, birth_number) == 128);
FL_STATIC_ASSERT(offsetof(Particle, per_life) == 132);
FL_STATIC_ASSERT(offsetof(Particle, spin) == 136);
FL_STATIC_ASSERT(offsetof(Particle, scale) == 140);
FL_STATIC_ASSERT(offsetof(Particle, own_speed) == 144);
FL_STATIC_ASSERT(offsetof(Particle, aspect) == 156);
FL_STATIC_ASSERT(offsetof(Particle, shown_speed) == 160);
FL_STATIC_ASSERT(offsetof(Particle, start_direction) == 172);
FL_STATIC_ASSERT(offsetof(Particle, depth) == 184);
FL_STATIC_ASSERT(offsetof(Particle, rotation_x) == 188);
FL_STATIC_ASSERT(offsetof(Particle, rotation_y) == 192);
FL_STATIC_ASSERT(offsetof(Particle, gravity) == 196);
FL_STATIC_ASSERT(offsetof(Particle, noise_size) == 200);
typedef struct Words { int32_t uid; int32_t owner; int32_t effect; int32_t emitter; int32_t batch; int32_t trail; int32_t frame; int32_t level; int32_t mesh; int32_t row; int32_t flags; } Words; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Words) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(Words) == 4);
FL_STATIC_ASSERT(offsetof(Words, uid) == 0);
FL_STATIC_ASSERT(offsetof(Words, owner) == 4);
FL_STATIC_ASSERT(offsetof(Words, effect) == 8);
FL_STATIC_ASSERT(offsetof(Words, emitter) == 12);
FL_STATIC_ASSERT(offsetof(Words, batch) == 16);
FL_STATIC_ASSERT(offsetof(Words, trail) == 20);
FL_STATIC_ASSERT(offsetof(Words, frame) == 24);
FL_STATIC_ASSERT(offsetof(Words, level) == 28);
FL_STATIC_ASSERT(offsetof(Words, mesh) == 32);
FL_STATIC_ASSERT(offsetof(Words, row) == 36);
FL_STATIC_ASSERT(offsetof(Words, flags) == 40);
typedef struct Play { vectors_Vec place; vectors_Vec before; vectors_Vec direction; vectors_Vec side; vectors_Vec front; float scale; Colour tint; Eight params; float time; vectors_Vec moved; vectors_Vec speed; float size_times; float rotation_more; float life_times; float time_times; } Play; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Play) == 156);
FL_STATIC_ASSERT(FL_ALIGNOF(Play) == 4);
FL_STATIC_ASSERT(offsetof(Play, place) == 0);
FL_STATIC_ASSERT(offsetof(Play, before) == 12);
FL_STATIC_ASSERT(offsetof(Play, direction) == 24);
FL_STATIC_ASSERT(offsetof(Play, side) == 36);
FL_STATIC_ASSERT(offsetof(Play, front) == 48);
FL_STATIC_ASSERT(offsetof(Play, scale) == 60);
FL_STATIC_ASSERT(offsetof(Play, tint) == 64);
FL_STATIC_ASSERT(offsetof(Play, params) == 80);
FL_STATIC_ASSERT(offsetof(Play, time) == 112);
FL_STATIC_ASSERT(offsetof(Play, moved) == 116);
FL_STATIC_ASSERT(offsetof(Play, speed) == 128);
FL_STATIC_ASSERT(offsetof(Play, size_times) == 140);
FL_STATIC_ASSERT(offsetof(Play, rotation_more) == 144);
FL_STATIC_ASSERT(offsetof(Play, life_times) == 148);
FL_STATIC_ASSERT(offsetof(Play, time_times) == 152);
typedef struct PlayState { int32_t generation; int32_t effect; int32_t live; int32_t level; int32_t bursts_done; bool used; bool stopped; bool finishing; bool emitting; } PlayState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlayState) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PlayState) == 4);
FL_STATIC_ASSERT(offsetof(PlayState, generation) == 0);
FL_STATIC_ASSERT(offsetof(PlayState, effect) == 4);
FL_STATIC_ASSERT(offsetof(PlayState, live) == 8);
FL_STATIC_ASSERT(offsetof(PlayState, level) == 12);
FL_STATIC_ASSERT(offsetof(PlayState, bursts_done) == 16);
FL_STATIC_ASSERT(offsetof(PlayState, used) == 20);
FL_STATIC_ASSERT(offsetof(PlayState, stopped) == 21);
FL_STATIC_ASSERT(offsetof(PlayState, finishing) == 22);
FL_STATIC_ASSERT(offsetof(PlayState, emitting) == 23);
typedef struct Run { int32_t batch; int32_t first; int32_t count; int32_t mesh; } Run; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Run) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Run) == 4);
FL_STATIC_ASSERT(offsetof(Run, batch) == 0);
FL_STATIC_ASSERT(offsetof(Run, first) == 4);
FL_STATIC_ASSERT(offsetof(Run, count) == 8);
FL_STATIC_ASSERT(offsetof(Run, mesh) == 12);
typedef struct Shaped { vectors_Vec place; vectors_Vec normal; float u; float v; } Shaped; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Shaped) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Shaped) == 4);
FL_STATIC_ASSERT(offsetof(Shaped, place) == 0);
FL_STATIC_ASSERT(offsetof(Shaped, normal) == 12);
FL_STATIC_ASSERT(offsetof(Shaped, u) == 24);
FL_STATIC_ASSERT(offsetof(Shaped, v) == 28);
typedef struct Drawn { vectors_Vec place; float u; float v; int32_t colour; Colour inputs; } Drawn; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Drawn) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Drawn) == 4);
FL_STATIC_ASSERT(offsetof(Drawn, place) == 0);
FL_STATIC_ASSERT(offsetof(Drawn, u) == 12);
FL_STATIC_ASSERT(offsetof(Drawn, v) == 16);
FL_STATIC_ASSERT(offsetof(Drawn, colour) == 20);
FL_STATIC_ASSERT(offsetof(Drawn, inputs) == 24);
typedef struct Light { vectors_Vec place; vectors_Vec colour; float radius; float strength; int32_t uid; } Light; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Light) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(Light) == 4);
FL_STATIC_ASSERT(offsetof(Light, place) == 0);
FL_STATIC_ASSERT(offsetof(Light, colour) == 12);
FL_STATIC_ASSERT(offsetof(Light, radius) == 24);
FL_STATIC_ASSERT(offsetof(Light, strength) == 28);
FL_STATIC_ASSERT(offsetof(Light, uid) == 32);
typedef struct ui_patch_Rect { int32_t x; int32_t y; int32_t w; int32_t h; } ui_patch_Rect; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ui_patch_Rect) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ui_patch_Rect) == 4);
FL_STATIC_ASSERT(offsetof(ui_patch_Rect, x) == 0);
FL_STATIC_ASSERT(offsetof(ui_patch_Rect, y) == 4);
FL_STATIC_ASSERT(offsetof(ui_patch_Rect, w) == 8);
FL_STATIC_ASSERT(offsetof(ui_patch_Rect, h) == 12);
typedef struct ui_patch_Cell { int32_t column; int32_t row; ui_patch_Rect from; ui_patch_Rect to; float unit; } ui_patch_Cell; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ui_patch_Cell) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(ui_patch_Cell) == 4);
FL_STATIC_ASSERT(offsetof(ui_patch_Cell, column) == 0);
FL_STATIC_ASSERT(offsetof(ui_patch_Cell, row) == 4);
FL_STATIC_ASSERT(offsetof(ui_patch_Cell, from) == 8);
FL_STATIC_ASSERT(offsetof(ui_patch_Cell, to) == 24);
FL_STATIC_ASSERT(offsetof(ui_patch_Cell, unit) == 40);
typedef struct RigBone { int32_t parent; int32_t mode; int32_t needs_skin; int32_t children; int32_t child_count; float length; float x; float y; float rotation; float scale_x; float scale_y; float shear_x; float shear_y; } RigBone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigBone) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(RigBone) == 4);
FL_STATIC_ASSERT(offsetof(RigBone, parent) == 0);
FL_STATIC_ASSERT(offsetof(RigBone, mode) == 4);
FL_STATIC_ASSERT(offsetof(RigBone, needs_skin) == 8);
FL_STATIC_ASSERT(offsetof(RigBone, children) == 12);
FL_STATIC_ASSERT(offsetof(RigBone, child_count) == 16);
FL_STATIC_ASSERT(offsetof(RigBone, length) == 20);
FL_STATIC_ASSERT(offsetof(RigBone, x) == 24);
FL_STATIC_ASSERT(offsetof(RigBone, y) == 28);
FL_STATIC_ASSERT(offsetof(RigBone, rotation) == 32);
FL_STATIC_ASSERT(offsetof(RigBone, scale_x) == 36);
FL_STATIC_ASSERT(offsetof(RigBone, scale_y) == 40);
FL_STATIC_ASSERT(offsetof(RigBone, shear_x) == 44);
FL_STATIC_ASSERT(offsetof(RigBone, shear_y) == 48);
typedef struct RigSlot { int32_t bone; int32_t blend; int32_t shown; int32_t moved; int32_t room; float r; float g; float b; float a; } RigSlot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigSlot) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(RigSlot) == 4);
FL_STATIC_ASSERT(offsetof(RigSlot, bone) == 0);
FL_STATIC_ASSERT(offsetof(RigSlot, blend) == 4);
FL_STATIC_ASSERT(offsetof(RigSlot, shown) == 8);
FL_STATIC_ASSERT(offsetof(RigSlot, moved) == 12);
FL_STATIC_ASSERT(offsetof(RigSlot, room) == 16);
FL_STATIC_ASSERT(offsetof(RigSlot, r) == 20);
FL_STATIC_ASSERT(offsetof(RigSlot, g) == 24);
FL_STATIC_ASSERT(offsetof(RigSlot, b) == 28);
FL_STATIC_ASSERT(offsetof(RigSlot, a) == 32);
typedef struct RigIk { int32_t bone; int32_t child; int32_t target; int32_t bend; int32_t compress; int32_t stretch; int32_t uniform; int32_t needs_skin; float mix; float softness; } RigIk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigIk) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(RigIk) == 4);
FL_STATIC_ASSERT(offsetof(RigIk, bone) == 0);
FL_STATIC_ASSERT(offsetof(RigIk, child) == 4);
FL_STATIC_ASSERT(offsetof(RigIk, target) == 8);
FL_STATIC_ASSERT(offsetof(RigIk, bend) == 12);
FL_STATIC_ASSERT(offsetof(RigIk, compress) == 16);
FL_STATIC_ASSERT(offsetof(RigIk, stretch) == 20);
FL_STATIC_ASSERT(offsetof(RigIk, uniform) == 24);
FL_STATIC_ASSERT(offsetof(RigIk, needs_skin) == 28);
FL_STATIC_ASSERT(offsetof(RigIk, mix) == 32);
FL_STATIC_ASSERT(offsetof(RigIk, softness) == 36);
typedef struct RigFollow { int32_t bones; int32_t count; int32_t target; int32_t relative; int32_t needs_skin; float rotation; float x; float y; float scale_x; float scale_y; float shear_y; float mix_rotation; float mix_x; float mix_y; float mix_scale_x; float mix_scale_y; float mix_shear_y; } RigFollow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigFollow) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(RigFollow) == 4);
FL_STATIC_ASSERT(offsetof(RigFollow, bones) == 0);
FL_STATIC_ASSERT(offsetof(RigFollow, count) == 4);
FL_STATIC_ASSERT(offsetof(RigFollow, target) == 8);
FL_STATIC_ASSERT(offsetof(RigFollow, relative) == 12);
FL_STATIC_ASSERT(offsetof(RigFollow, needs_skin) == 16);
FL_STATIC_ASSERT(offsetof(RigFollow, rotation) == 20);
FL_STATIC_ASSERT(offsetof(RigFollow, x) == 24);
FL_STATIC_ASSERT(offsetof(RigFollow, y) == 28);
FL_STATIC_ASSERT(offsetof(RigFollow, scale_x) == 32);
FL_STATIC_ASSERT(offsetof(RigFollow, scale_y) == 36);
FL_STATIC_ASSERT(offsetof(RigFollow, shear_y) == 40);
FL_STATIC_ASSERT(offsetof(RigFollow, mix_rotation) == 44);
FL_STATIC_ASSERT(offsetof(RigFollow, mix_x) == 48);
FL_STATIC_ASSERT(offsetof(RigFollow, mix_y) == 52);
FL_STATIC_ASSERT(offsetof(RigFollow, mix_scale_x) == 56);
FL_STATIC_ASSERT(offsetof(RigFollow, mix_scale_y) == 60);
FL_STATIC_ASSERT(offsetof(RigFollow, mix_shear_y) == 64);
typedef struct RigPath { int32_t bones; int32_t count; int32_t slot; int32_t fixed; int32_t spaces; int32_t turns; int32_t needs_skin; float rotation; float position; float spacing; float mix_rotation; float mix_x; float mix_y; } RigPath; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigPath) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(RigPath) == 4);
FL_STATIC_ASSERT(offsetof(RigPath, bones) == 0);
FL_STATIC_ASSERT(offsetof(RigPath, count) == 4);
FL_STATIC_ASSERT(offsetof(RigPath, slot) == 8);
FL_STATIC_ASSERT(offsetof(RigPath, fixed) == 12);
FL_STATIC_ASSERT(offsetof(RigPath, spaces) == 16);
FL_STATIC_ASSERT(offsetof(RigPath, turns) == 20);
FL_STATIC_ASSERT(offsetof(RigPath, needs_skin) == 24);
FL_STATIC_ASSERT(offsetof(RigPath, rotation) == 28);
FL_STATIC_ASSERT(offsetof(RigPath, position) == 32);
FL_STATIC_ASSERT(offsetof(RigPath, spacing) == 36);
FL_STATIC_ASSERT(offsetof(RigPath, mix_rotation) == 40);
FL_STATIC_ASSERT(offsetof(RigPath, mix_x) == 44);
FL_STATIC_ASSERT(offsetof(RigPath, mix_y) == 48);
typedef struct RigSkin { int32_t name; int32_t bones; int32_t bone_count; int32_t iks; int32_t ik_count; int32_t follows; int32_t follow_count; int32_t paths; int32_t path_count; int32_t slots; } RigSkin; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigSkin) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(RigSkin) == 4);
FL_STATIC_ASSERT(offsetof(RigSkin, name) == 0);
FL_STATIC_ASSERT(offsetof(RigSkin, bones) == 4);
FL_STATIC_ASSERT(offsetof(RigSkin, bone_count) == 8);
FL_STATIC_ASSERT(offsetof(RigSkin, iks) == 12);
FL_STATIC_ASSERT(offsetof(RigSkin, ik_count) == 16);
FL_STATIC_ASSERT(offsetof(RigSkin, follows) == 20);
FL_STATIC_ASSERT(offsetof(RigSkin, follow_count) == 24);
FL_STATIC_ASSERT(offsetof(RigSkin, paths) == 28);
FL_STATIC_ASSERT(offsetof(RigSkin, path_count) == 32);
FL_STATIC_ASSERT(offsetof(RigSkin, slots) == 36);
typedef struct RigPart { int32_t kind; int32_t page; int32_t points; int32_t numbers; int32_t corners; int32_t weighted; int32_t uv; int32_t triangles; int32_t triangle_count; int32_t like; int32_t moved; int32_t last_slot; int32_t closed; int32_t even; int32_t lengths; int32_t length_count; float r; float g; float b; float a; } RigPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigPart) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(RigPart) == 4);
FL_STATIC_ASSERT(offsetof(RigPart, kind) == 0);
FL_STATIC_ASSERT(offsetof(RigPart, page) == 4);
FL_STATIC_ASSERT(offsetof(RigPart, points) == 8);
FL_STATIC_ASSERT(offsetof(RigPart, numbers) == 12);
FL_STATIC_ASSERT(offsetof(RigPart, corners) == 16);
FL_STATIC_ASSERT(offsetof(RigPart, weighted) == 20);
FL_STATIC_ASSERT(offsetof(RigPart, uv) == 24);
FL_STATIC_ASSERT(offsetof(RigPart, triangles) == 28);
FL_STATIC_ASSERT(offsetof(RigPart, triangle_count) == 32);
FL_STATIC_ASSERT(offsetof(RigPart, like) == 36);
FL_STATIC_ASSERT(offsetof(RigPart, moved) == 40);
FL_STATIC_ASSERT(offsetof(RigPart, last_slot) == 44);
FL_STATIC_ASSERT(offsetof(RigPart, closed) == 48);
FL_STATIC_ASSERT(offsetof(RigPart, even) == 52);
FL_STATIC_ASSERT(offsetof(RigPart, lengths) == 56);
FL_STATIC_ASSERT(offsetof(RigPart, length_count) == 60);
FL_STATIC_ASSERT(offsetof(RigPart, r) == 64);
FL_STATIC_ASSERT(offsetof(RigPart, g) == 68);
FL_STATIC_ASSERT(offsetof(RigPart, b) == 72);
FL_STATIC_ASSERT(offsetof(RigPart, a) == 76);
typedef struct RigMotion { int32_t name; int32_t lines; int32_t line_count; int32_t keys; int32_t key_count; float duration; } RigMotion; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigMotion) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(RigMotion) == 4);
FL_STATIC_ASSERT(offsetof(RigMotion, name) == 0);
FL_STATIC_ASSERT(offsetof(RigMotion, lines) == 4);
FL_STATIC_ASSERT(offsetof(RigMotion, line_count) == 8);
FL_STATIC_ASSERT(offsetof(RigMotion, keys) == 12);
FL_STATIC_ASSERT(offsetof(RigMotion, key_count) == 16);
FL_STATIC_ASSERT(offsetof(RigMotion, duration) == 20);
typedef struct RigLine { int32_t kind; int32_t target; int32_t channels; int32_t times; int32_t count; int32_t values; int32_t curves; int32_t more; int32_t part; int32_t size; } RigLine; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigLine) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(RigLine) == 4);
FL_STATIC_ASSERT(offsetof(RigLine, kind) == 0);
FL_STATIC_ASSERT(offsetof(RigLine, target) == 4);
FL_STATIC_ASSERT(offsetof(RigLine, channels) == 8);
FL_STATIC_ASSERT(offsetof(RigLine, times) == 12);
FL_STATIC_ASSERT(offsetof(RigLine, count) == 16);
FL_STATIC_ASSERT(offsetof(RigLine, values) == 20);
FL_STATIC_ASSERT(offsetof(RigLine, curves) == 24);
FL_STATIC_ASSERT(offsetof(RigLine, more) == 28);
FL_STATIC_ASSERT(offsetof(RigLine, part) == 32);
FL_STATIC_ASSERT(offsetof(RigLine, size) == 36);
typedef struct RigKey { int32_t event; int32_t whole; int32_t text; float time; float value; } RigKey; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RigKey) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(RigKey) == 4);
FL_STATIC_ASSERT(offsetof(RigKey, event) == 0);
FL_STATIC_ASSERT(offsetof(RigKey, whole) == 4);
FL_STATIC_ASSERT(offsetof(RigKey, text) == 8);
FL_STATIC_ASSERT(offsetof(RigKey, time) == 12);
FL_STATIC_ASSERT(offsetof(RigKey, value) == 16);
typedef struct SpineBone { float x; float y; float rotation; float scale_x; float scale_y; float shear_x; float shear_y; float now_x; float now_y; float now_rotation; float now_scale_x; float now_scale_y; float now_shear_x; float now_shear_y; float a; float b; float c; float d; float world_x; float world_y; int32_t active; int32_t kept; float own_a; float own_b; float own_c; float own_d; } SpineBone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpineBone) == 104);
FL_STATIC_ASSERT(FL_ALIGNOF(SpineBone) == 4);
FL_STATIC_ASSERT(offsetof(SpineBone, x) == 0);
FL_STATIC_ASSERT(offsetof(SpineBone, y) == 4);
FL_STATIC_ASSERT(offsetof(SpineBone, rotation) == 8);
FL_STATIC_ASSERT(offsetof(SpineBone, scale_x) == 12);
FL_STATIC_ASSERT(offsetof(SpineBone, scale_y) == 16);
FL_STATIC_ASSERT(offsetof(SpineBone, shear_x) == 20);
FL_STATIC_ASSERT(offsetof(SpineBone, shear_y) == 24);
FL_STATIC_ASSERT(offsetof(SpineBone, now_x) == 28);
FL_STATIC_ASSERT(offsetof(SpineBone, now_y) == 32);
FL_STATIC_ASSERT(offsetof(SpineBone, now_rotation) == 36);
FL_STATIC_ASSERT(offsetof(SpineBone, now_scale_x) == 40);
FL_STATIC_ASSERT(offsetof(SpineBone, now_scale_y) == 44);
FL_STATIC_ASSERT(offsetof(SpineBone, now_shear_x) == 48);
FL_STATIC_ASSERT(offsetof(SpineBone, now_shear_y) == 52);
FL_STATIC_ASSERT(offsetof(SpineBone, a) == 56);
FL_STATIC_ASSERT(offsetof(SpineBone, b) == 60);
FL_STATIC_ASSERT(offsetof(SpineBone, c) == 64);
FL_STATIC_ASSERT(offsetof(SpineBone, d) == 68);
FL_STATIC_ASSERT(offsetof(SpineBone, world_x) == 72);
FL_STATIC_ASSERT(offsetof(SpineBone, world_y) == 76);
FL_STATIC_ASSERT(offsetof(SpineBone, active) == 80);
FL_STATIC_ASSERT(offsetof(SpineBone, kept) == 84);
FL_STATIC_ASSERT(offsetof(SpineBone, own_a) == 88);
FL_STATIC_ASSERT(offsetof(SpineBone, own_b) == 92);
FL_STATIC_ASSERT(offsetof(SpineBone, own_c) == 96);
FL_STATIC_ASSERT(offsetof(SpineBone, own_d) == 100);
typedef struct SpineSlot { float r; float g; float b; float a; int32_t part; int32_t moved; } SpineSlot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpineSlot) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SpineSlot) == 4);
FL_STATIC_ASSERT(offsetof(SpineSlot, r) == 0);
FL_STATIC_ASSERT(offsetof(SpineSlot, g) == 4);
FL_STATIC_ASSERT(offsetof(SpineSlot, b) == 8);
FL_STATIC_ASSERT(offsetof(SpineSlot, a) == 12);
FL_STATIC_ASSERT(offsetof(SpineSlot, part) == 16);
FL_STATIC_ASSERT(offsetof(SpineSlot, moved) == 20);
typedef struct SpineEvent { int32_t kind; int32_t track; int32_t motion; int32_t key; } SpineEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpineEvent) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SpineEvent) == 4);
FL_STATIC_ASSERT(offsetof(SpineEvent, kind) == 0);
FL_STATIC_ASSERT(offsetof(SpineEvent, track) == 4);
FL_STATIC_ASSERT(offsetof(SpineEvent, motion) == 8);
FL_STATIC_ASSERT(offsetof(SpineEvent, key) == 12);
typedef struct SpineTrack { int32_t motion; int32_t loops; int32_t started; int32_t completed; int32_t from; int32_t from_loops; int32_t fading; float time; float last; float from_time; float mixed; float mix_long; } SpineTrack; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpineTrack) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(SpineTrack) == 4);
FL_STATIC_ASSERT(offsetof(SpineTrack, motion) == 0);
FL_STATIC_ASSERT(offsetof(SpineTrack, loops) == 4);
FL_STATIC_ASSERT(offsetof(SpineTrack, started) == 8);
FL_STATIC_ASSERT(offsetof(SpineTrack, completed) == 12);
FL_STATIC_ASSERT(offsetof(SpineTrack, from) == 16);
FL_STATIC_ASSERT(offsetof(SpineTrack, from_loops) == 20);
FL_STATIC_ASSERT(offsetof(SpineTrack, fading) == 24);
FL_STATIC_ASSERT(offsetof(SpineTrack, time) == 28);
FL_STATIC_ASSERT(offsetof(SpineTrack, last) == 32);
FL_STATIC_ASSERT(offsetof(SpineTrack, from_time) == 36);
FL_STATIC_ASSERT(offsetof(SpineTrack, mixed) == 40);
FL_STATIC_ASSERT(offsetof(SpineTrack, mix_long) == 44);
typedef struct SpineNext { int32_t track; int32_t motion; int32_t loops; float delay; } SpineNext; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpineNext) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SpineNext) == 4);
FL_STATIC_ASSERT(offsetof(SpineNext, track) == 0);
FL_STATIC_ASSERT(offsetof(SpineNext, motion) == 4);
FL_STATIC_ASSERT(offsetof(SpineNext, loops) == 8);
FL_STATIC_ASSERT(offsetof(SpineNext, delay) == 12);
typedef struct SpineMix { int32_t from; int32_t to; float seconds; } SpineMix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpineMix) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(SpineMix) == 4);
FL_STATIC_ASSERT(offsetof(SpineMix, from) == 0);
FL_STATIC_ASSERT(offsetof(SpineMix, to) == 4);
FL_STATIC_ASSERT(offsetof(SpineMix, seconds) == 8);
typedef struct SpineCorner { float x; float y; float u; float v; int32_t colour; } SpineCorner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpineCorner) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(SpineCorner) == 4);
FL_STATIC_ASSERT(offsetof(SpineCorner, x) == 0);
FL_STATIC_ASSERT(offsetof(SpineCorner, y) == 4);
FL_STATIC_ASSERT(offsetof(SpineCorner, u) == 8);
FL_STATIC_ASSERT(offsetof(SpineCorner, v) == 12);
FL_STATIC_ASSERT(offsetof(SpineCorner, colour) == 16);
typedef struct SpineRun { int32_t page; int32_t blend; int32_t first; int32_t count; int32_t base; } SpineRun; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SpineRun) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(SpineRun) == 4);
FL_STATIC_ASSERT(offsetof(SpineRun, page) == 0);
FL_STATIC_ASSERT(offsetof(SpineRun, blend) == 4);
FL_STATIC_ASSERT(offsetof(SpineRun, first) == 8);
FL_STATIC_ASSERT(offsetof(SpineRun, count) == 12);
FL_STATIC_ASSERT(offsetof(SpineRun, base) == 16);
typedef struct Size { int32_t height; int32_t crown; int32_t branches; int32_t leaves; } Size; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Size) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Size) == 4);
FL_STATIC_ASSERT(offsetof(Size, height) == 0);
FL_STATIC_ASSERT(offsetof(Size, crown) == 4);
FL_STATIC_ASSERT(offsetof(Size, branches) == 8);
FL_STATIC_ASSERT(offsetof(Size, leaves) == 12);
typedef struct Detail { float thinnest; float drawn; int32_t sides; int32_t stride; int32_t sprigs; float sprig; int32_t cells; int32_t bends; int32_t columns; float grow; float share; } Detail; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Detail) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(Detail) == 4);
FL_STATIC_ASSERT(offsetof(Detail, thinnest) == 0);
FL_STATIC_ASSERT(offsetof(Detail, drawn) == 4);
FL_STATIC_ASSERT(offsetof(Detail, sides) == 8);
FL_STATIC_ASSERT(offsetof(Detail, stride) == 12);
FL_STATIC_ASSERT(offsetof(Detail, sprigs) == 16);
FL_STATIC_ASSERT(offsetof(Detail, sprig) == 20);
FL_STATIC_ASSERT(offsetof(Detail, cells) == 24);
FL_STATIC_ASSERT(offsetof(Detail, bends) == 28);
FL_STATIC_ASSERT(offsetof(Detail, columns) == 32);
FL_STATIC_ASSERT(offsetof(Detail, grow) == 36);
FL_STATIC_ASSERT(offsetof(Detail, share) == 40);
typedef struct Sprig { vectors_Vec at; vectors_Vec along; vectors_Vec face; vectors_Vec soft; float open; float scale; int32_t picture; int32_t owner; float fold; } Sprig; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Sprig) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(Sprig) == 4);
FL_STATIC_ASSERT(offsetof(Sprig, at) == 0);
FL_STATIC_ASSERT(offsetof(Sprig, along) == 12);
FL_STATIC_ASSERT(offsetof(Sprig, face) == 24);
FL_STATIC_ASSERT(offsetof(Sprig, soft) == 36);
FL_STATIC_ASSERT(offsetof(Sprig, open) == 48);
FL_STATIC_ASSERT(offsetof(Sprig, scale) == 52);
FL_STATIC_ASSERT(offsetof(Sprig, picture) == 56);
FL_STATIC_ASSERT(offsetof(Sprig, owner) == 60);
FL_STATIC_ASSERT(offsetof(Sprig, fold) == 64);
typedef struct Skin { vectors_Vec at; vectors_Vec normal; float u; float v; int32_t material; int32_t owner; uint32_t colour; } Skin; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Skin) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(Skin) == 4);
FL_STATIC_ASSERT(offsetof(Skin, at) == 0);
FL_STATIC_ASSERT(offsetof(Skin, normal) == 12);
FL_STATIC_ASSERT(offsetof(Skin, u) == 24);
FL_STATIC_ASSERT(offsetof(Skin, v) == 28);
FL_STATIC_ASSERT(offsetof(Skin, material) == 32);
FL_STATIC_ASSERT(offsetof(Skin, owner) == 36);
FL_STATIC_ASSERT(offsetof(Skin, colour) == 40);
typedef struct TreeFace { int32_t a; int32_t b; int32_t c; } TreeFace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TreeFace) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(TreeFace) == 4);
FL_STATIC_ASSERT(offsetof(TreeFace, a) == 0);
FL_STATIC_ASSERT(offsetof(TreeFace, b) == 4);
FL_STATIC_ASSERT(offsetof(TreeFace, c) == 8);
typedef struct Look { int32_t sides; int32_t planes; int32_t rings; int32_t curve_rings; int32_t sprays; int32_t cover; int32_t bent; int32_t dead; float droop; bool two_sided; bool needles; bool compact; bool broad; bool flare; bool leader; bool roots; bool curved; } Look; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Look) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(Look) == 4);
FL_STATIC_ASSERT(offsetof(Look, sides) == 0);
FL_STATIC_ASSERT(offsetof(Look, planes) == 4);
FL_STATIC_ASSERT(offsetof(Look, rings) == 8);
FL_STATIC_ASSERT(offsetof(Look, curve_rings) == 12);
FL_STATIC_ASSERT(offsetof(Look, sprays) == 16);
FL_STATIC_ASSERT(offsetof(Look, cover) == 20);
FL_STATIC_ASSERT(offsetof(Look, bent) == 24);
FL_STATIC_ASSERT(offsetof(Look, dead) == 28);
FL_STATIC_ASSERT(offsetof(Look, droop) == 32);
FL_STATIC_ASSERT(offsetof(Look, two_sided) == 36);
FL_STATIC_ASSERT(offsetof(Look, needles) == 37);
FL_STATIC_ASSERT(offsetof(Look, compact) == 38);
FL_STATIC_ASSERT(offsetof(Look, broad) == 39);
FL_STATIC_ASSERT(offsetof(Look, flare) == 40);
FL_STATIC_ASSERT(offsetof(Look, leader) == 41);
FL_STATIC_ASSERT(offsetof(Look, roots) == 42);
FL_STATIC_ASSERT(offsetof(Look, curved) == 43);
typedef struct Capsule { vectors_Vec a; vectors_Vec b; float radius; int32_t branch; } Capsule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Capsule) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Capsule) == 4);
FL_STATIC_ASSERT(offsetof(Capsule, a) == 0);
FL_STATIC_ASSERT(offsetof(Capsule, b) == 12);
FL_STATIC_ASSERT(offsetof(Capsule, radius) == 24);
FL_STATIC_ASSERT(offsetof(Capsule, branch) == 28);
typedef struct Hard { int32_t thinnest; int32_t highest; int32_t share; int32_t most; bool trunk; } Hard; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hard) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Hard) == 4);
FL_STATIC_ASSERT(offsetof(Hard, thinnest) == 0);
FL_STATIC_ASSERT(offsetof(Hard, highest) == 4);
FL_STATIC_ASSERT(offsetof(Hard, share) == 8);
FL_STATIC_ASSERT(offsetof(Hard, most) == 12);
FL_STATIC_ASSERT(offsetof(Hard, trunk) == 16);
typedef struct ShootLeaf { uint64_t id; int32_t shoot; float station; vectors_Vec base; vectors_Vec way; vectors_Vec side; float length; float width; float stalk; } ShootLeaf; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShootLeaf) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(ShootLeaf) == 8);
FL_STATIC_ASSERT(offsetof(ShootLeaf, id) == 0);
FL_STATIC_ASSERT(offsetof(ShootLeaf, shoot) == 8);
FL_STATIC_ASSERT(offsetof(ShootLeaf, station) == 12);
FL_STATIC_ASSERT(offsetof(ShootLeaf, base) == 16);
FL_STATIC_ASSERT(offsetof(ShootLeaf, way) == 28);
FL_STATIC_ASSERT(offsetof(ShootLeaf, side) == 40);
FL_STATIC_ASSERT(offsetof(ShootLeaf, length) == 52);
FL_STATIC_ASSERT(offsetof(ShootLeaf, width) == 56);
FL_STATIC_ASSERT(offsetof(ShootLeaf, stalk) == 60);
typedef struct TreeShoot { uint64_t id; int32_t owner; int32_t parent; float at; float station; vectors_Vec base; vectors_Vec mid; vectors_Vec tip; float foot; float end; } TreeShoot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TreeShoot) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(TreeShoot) == 8);
FL_STATIC_ASSERT(offsetof(TreeShoot, id) == 0);
FL_STATIC_ASSERT(offsetof(TreeShoot, owner) == 8);
FL_STATIC_ASSERT(offsetof(TreeShoot, parent) == 12);
FL_STATIC_ASSERT(offsetof(TreeShoot, at) == 16);
FL_STATIC_ASSERT(offsetof(TreeShoot, station) == 20);
FL_STATIC_ASSERT(offsetof(TreeShoot, base) == 24);
FL_STATIC_ASSERT(offsetof(TreeShoot, mid) == 36);
FL_STATIC_ASSERT(offsetof(TreeShoot, tip) == 48);
FL_STATIC_ASSERT(offsetof(TreeShoot, foot) == 60);
FL_STATIC_ASSERT(offsetof(TreeShoot, end) == 64);
typedef struct SprigCopy { int32_t parent; int32_t source; float station; vectors_Vec root; vectors_Vec heading; vectors_Vec side; } SprigCopy; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SprigCopy) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(SprigCopy) == 4);
FL_STATIC_ASSERT(offsetof(SprigCopy, parent) == 0);
FL_STATIC_ASSERT(offsetof(SprigCopy, source) == 4);
FL_STATIC_ASSERT(offsetof(SprigCopy, station) == 8);
FL_STATIC_ASSERT(offsetof(SprigCopy, root) == 12);
FL_STATIC_ASSERT(offsetof(SprigCopy, heading) == 24);
FL_STATIC_ASSERT(offsetof(SprigCopy, side) == 36);
typedef struct SeedCone { uint64_t id; int32_t shoot; float station; vectors_Vec root; vectors_Vec axis; float length; float radius; int32_t scales; } SeedCone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SeedCone) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(SeedCone) == 8);
FL_STATIC_ASSERT(offsetof(SeedCone, id) == 0);
FL_STATIC_ASSERT(offsetof(SeedCone, shoot) == 8);
FL_STATIC_ASSERT(offsetof(SeedCone, station) == 12);
FL_STATIC_ASSERT(offsetof(SeedCone, root) == 16);
FL_STATIC_ASSERT(offsetof(SeedCone, axis) == 28);
FL_STATIC_ASSERT(offsetof(SeedCone, length) == 40);
FL_STATIC_ASSERT(offsetof(SeedCone, radius) == 44);
FL_STATIC_ASSERT(offsetof(SeedCone, scales) == 48);
typedef struct LifeBranch { float attach; float birth; float grow; float shed; float window; float kept; int32_t depth; } LifeBranch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LifeBranch) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(LifeBranch) == 4);
FL_STATIC_ASSERT(offsetof(LifeBranch, attach) == 0);
FL_STATIC_ASSERT(offsetof(LifeBranch, birth) == 4);
FL_STATIC_ASSERT(offsetof(LifeBranch, grow) == 8);
FL_STATIC_ASSERT(offsetof(LifeBranch, shed) == 12);
FL_STATIC_ASSERT(offsetof(LifeBranch, window) == 16);
FL_STATIC_ASSERT(offsetof(LifeBranch, kept) == 20);
FL_STATIC_ASSERT(offsetof(LifeBranch, depth) == 24);
typedef struct TreeMoss { int64_t colour; float amount; } TreeMoss; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TreeMoss) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TreeMoss) == 8);
FL_STATIC_ASSERT(offsetof(TreeMoss, colour) == 0);
FL_STATIC_ASSERT(offsetof(TreeMoss, amount) == 8);
typedef struct BarkLight { float relief; float rough; float shade; } BarkLight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BarkLight) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(BarkLight) == 4);
FL_STATIC_ASSERT(offsetof(BarkLight, relief) == 0);
FL_STATIC_ASSERT(offsetof(BarkLight, rough) == 4);
FL_STATIC_ASSERT(offsetof(BarkLight, shade) == 8);
typedef struct LeafForm { int32_t kind; float length; float width; float stalk; float widest; float shoulder; int32_t lobes; float lobe_depth; float teeth; int32_t tooth_count; int32_t veins; float vein_rise; float fold; float curl; float gloss; float hair; int32_t pinnae; int32_t leaflets; int32_t hand; int32_t fingers; } LeafForm; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LeafForm) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(LeafForm) == 4);
FL_STATIC_ASSERT(offsetof(LeafForm, kind) == 0);
FL_STATIC_ASSERT(offsetof(LeafForm, length) == 4);
FL_STATIC_ASSERT(offsetof(LeafForm, width) == 8);
FL_STATIC_ASSERT(offsetof(LeafForm, stalk) == 12);
FL_STATIC_ASSERT(offsetof(LeafForm, widest) == 16);
FL_STATIC_ASSERT(offsetof(LeafForm, shoulder) == 20);
FL_STATIC_ASSERT(offsetof(LeafForm, lobes) == 24);
FL_STATIC_ASSERT(offsetof(LeafForm, lobe_depth) == 28);
FL_STATIC_ASSERT(offsetof(LeafForm, teeth) == 32);
FL_STATIC_ASSERT(offsetof(LeafForm, tooth_count) == 36);
FL_STATIC_ASSERT(offsetof(LeafForm, veins) == 40);
FL_STATIC_ASSERT(offsetof(LeafForm, vein_rise) == 44);
FL_STATIC_ASSERT(offsetof(LeafForm, fold) == 48);
FL_STATIC_ASSERT(offsetof(LeafForm, curl) == 52);
FL_STATIC_ASSERT(offsetof(LeafForm, gloss) == 56);
FL_STATIC_ASSERT(offsetof(LeafForm, hair) == 60);
FL_STATIC_ASSERT(offsetof(LeafForm, pinnae) == 64);
FL_STATIC_ASSERT(offsetof(LeafForm, leaflets) == 68);
FL_STATIC_ASSERT(offsetof(LeafForm, hand) == 72);
FL_STATIC_ASSERT(offsetof(LeafForm, fingers) == 76);
typedef struct LeafPoint { float shade; float height; float through; float rough; float dry; } LeafPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LeafPoint) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(LeafPoint) == 4);
FL_STATIC_ASSERT(offsetof(LeafPoint, shade) == 0);
FL_STATIC_ASSERT(offsetof(LeafPoint, height) == 4);
FL_STATIC_ASSERT(offsetof(LeafPoint, through) == 8);
FL_STATIC_ASSERT(offsetof(LeafPoint, rough) == 12);
FL_STATIC_ASSERT(offsetof(LeafPoint, dry) == 16);
typedef struct TuftForm { float height; float spread; int32_t blades; float width; float lean; float bend; float fold; float twist; float straw; float dry_tip; float green_base; int32_t culms; float culm; float head_size; int32_t head; float ripe; float petal; } TuftForm; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TuftForm) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(TuftForm) == 4);
FL_STATIC_ASSERT(offsetof(TuftForm, height) == 0);
FL_STATIC_ASSERT(offsetof(TuftForm, spread) == 4);
FL_STATIC_ASSERT(offsetof(TuftForm, blades) == 8);
FL_STATIC_ASSERT(offsetof(TuftForm, width) == 12);
FL_STATIC_ASSERT(offsetof(TuftForm, lean) == 16);
FL_STATIC_ASSERT(offsetof(TuftForm, bend) == 20);
FL_STATIC_ASSERT(offsetof(TuftForm, fold) == 24);
FL_STATIC_ASSERT(offsetof(TuftForm, twist) == 28);
FL_STATIC_ASSERT(offsetof(TuftForm, straw) == 32);
FL_STATIC_ASSERT(offsetof(TuftForm, dry_tip) == 36);
FL_STATIC_ASSERT(offsetof(TuftForm, green_base) == 40);
FL_STATIC_ASSERT(offsetof(TuftForm, culms) == 44);
FL_STATIC_ASSERT(offsetof(TuftForm, culm) == 48);
FL_STATIC_ASSERT(offsetof(TuftForm, head_size) == 52);
FL_STATIC_ASSERT(offsetof(TuftForm, head) == 56);
FL_STATIC_ASSERT(offsetof(TuftForm, ripe) == 60);
FL_STATIC_ASSERT(offsetof(TuftForm, petal) == 64);
typedef struct TuftTier { int32_t rows; int32_t columns; float share; float widen; int32_t stem_sides; int32_t stem_rows; float head_share; int32_t seed_sides; int32_t seed_rings; bool hairs; } TuftTier; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TuftTier) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(TuftTier) == 4);
FL_STATIC_ASSERT(offsetof(TuftTier, rows) == 0);
FL_STATIC_ASSERT(offsetof(TuftTier, columns) == 4);
FL_STATIC_ASSERT(offsetof(TuftTier, share) == 8);
FL_STATIC_ASSERT(offsetof(TuftTier, widen) == 12);
FL_STATIC_ASSERT(offsetof(TuftTier, stem_sides) == 16);
FL_STATIC_ASSERT(offsetof(TuftTier, stem_rows) == 20);
FL_STATIC_ASSERT(offsetof(TuftTier, head_share) == 24);
FL_STATIC_ASSERT(offsetof(TuftTier, seed_sides) == 28);
FL_STATIC_ASSERT(offsetof(TuftTier, seed_rings) == 32);
FL_STATIC_ASSERT(offsetof(TuftTier, hairs) == 36);
typedef struct RockRules { uint64_t seed; int32_t spacing; int32_t thin; int32_t thick; int32_t density; int32_t kinds; int32_t steep; int32_t burial; } RockRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RockRules) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(RockRules) == 8);
FL_STATIC_ASSERT(offsetof(RockRules, seed) == 0);
FL_STATIC_ASSERT(offsetof(RockRules, spacing) == 8);
FL_STATIC_ASSERT(offsetof(RockRules, thin) == 12);
FL_STATIC_ASSERT(offsetof(RockRules, thick) == 16);
FL_STATIC_ASSERT(offsetof(RockRules, density) == 20);
FL_STATIC_ASSERT(offsetof(RockRules, kinds) == 24);
FL_STATIC_ASSERT(offsetof(RockRules, steep) == 28);
FL_STATIC_ASSERT(offsetof(RockRules, burial) == 32);
typedef struct RockSpot { uint64_t key; int64_t x; int64_t z; int32_t kind; int32_t turn; int32_t ground; int32_t radius; int32_t burial; } RockSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RockSpot) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(RockSpot) == 8);
FL_STATIC_ASSERT(offsetof(RockSpot, key) == 0);
FL_STATIC_ASSERT(offsetof(RockSpot, x) == 8);
FL_STATIC_ASSERT(offsetof(RockSpot, z) == 16);
FL_STATIC_ASSERT(offsetof(RockSpot, kind) == 24);
FL_STATIC_ASSERT(offsetof(RockSpot, turn) == 28);
FL_STATIC_ASSERT(offsetof(RockSpot, ground) == 32);
FL_STATIC_ASSERT(offsetof(RockSpot, radius) == 36);
FL_STATIC_ASSERT(offsetof(RockSpot, burial) == 40);
typedef struct FloodEdge { int32_t x; int32_t z; int32_t to_x; int32_t to_z; int32_t water; int32_t passes; int32_t dry; } FloodEdge; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FloodEdge) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(FloodEdge) == 4);
FL_STATIC_ASSERT(offsetof(FloodEdge, x) == 0);
FL_STATIC_ASSERT(offsetof(FloodEdge, z) == 4);
FL_STATIC_ASSERT(offsetof(FloodEdge, to_x) == 8);
FL_STATIC_ASSERT(offsetof(FloodEdge, to_z) == 12);
FL_STATIC_ASSERT(offsetof(FloodEdge, water) == 16);
FL_STATIC_ASSERT(offsetof(FloodEdge, passes) == 20);
FL_STATIC_ASSERT(offsetof(FloodEdge, dry) == 24);
typedef struct FloodRules { int32_t most; int32_t share; int32_t least; int32_t ms; } FloodRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FloodRules) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(FloodRules) == 4);
FL_STATIC_ASSERT(offsetof(FloodRules, most) == 0);
FL_STATIC_ASSERT(offsetof(FloodRules, share) == 4);
FL_STATIC_ASSERT(offsetof(FloodRules, least) == 8);
FL_STATIC_ASSERT(offsetof(FloodRules, ms) == 12);
typedef struct ShoreForce { int32_t waves; int32_t wet; int32_t slope; int32_t shield; int32_t most_cut; int32_t most_laid; int32_t rate; int32_t ms; } ShoreForce; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShoreForce) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ShoreForce) == 4);
FL_STATIC_ASSERT(offsetof(ShoreForce, waves) == 0);
FL_STATIC_ASSERT(offsetof(ShoreForce, wet) == 4);
FL_STATIC_ASSERT(offsetof(ShoreForce, slope) == 8);
FL_STATIC_ASSERT(offsetof(ShoreForce, shield) == 12);
FL_STATIC_ASSERT(offsetof(ShoreForce, most_cut) == 16);
FL_STATIC_ASSERT(offsetof(ShoreForce, most_laid) == 20);
FL_STATIC_ASSERT(offsetof(ShoreForce, rate) == 24);
FL_STATIC_ASSERT(offsetof(ShoreForce, ms) == 28);
typedef struct SheetPoint { float x; float y; float z; float u; float v; float shore; } SheetPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SheetPoint) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SheetPoint) == 4);
FL_STATIC_ASSERT(offsetof(SheetPoint, x) == 0);
FL_STATIC_ASSERT(offsetof(SheetPoint, y) == 4);
FL_STATIC_ASSERT(offsetof(SheetPoint, z) == 8);
FL_STATIC_ASSERT(offsetof(SheetPoint, u) == 12);
FL_STATIC_ASSERT(offsetof(SheetPoint, v) == 16);
FL_STATIC_ASSERT(offsetof(SheetPoint, shore) == 20);
typedef struct SheetLook { double x; double z; float y; float uv; float foam; int32_t detail; int32_t parts; int32_t morph; int32_t most; } SheetLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SheetLook) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(SheetLook) == 8);
FL_STATIC_ASSERT(offsetof(SheetLook, x) == 0);
FL_STATIC_ASSERT(offsetof(SheetLook, z) == 8);
FL_STATIC_ASSERT(offsetof(SheetLook, y) == 16);
FL_STATIC_ASSERT(offsetof(SheetLook, uv) == 20);
FL_STATIC_ASSERT(offsetof(SheetLook, foam) == 24);
FL_STATIC_ASSERT(offsetof(SheetLook, detail) == 28);
FL_STATIC_ASSERT(offsetof(SheetLook, parts) == 32);
FL_STATIC_ASSERT(offsetof(SheetLook, morph) == 36);
FL_STATIC_ASSERT(offsetof(SheetLook, most) == 40);
typedef struct SheetPart { double x0; double x1; double z0; double z1; int32_t first; int32_t count; bool again; } SheetPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SheetPart) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(SheetPart) == 8);
FL_STATIC_ASSERT(offsetof(SheetPart, x0) == 0);
FL_STATIC_ASSERT(offsetof(SheetPart, x1) == 8);
FL_STATIC_ASSERT(offsetof(SheetPart, z0) == 16);
FL_STATIC_ASSERT(offsetof(SheetPart, z1) == 24);
FL_STATIC_ASSERT(offsetof(SheetPart, first) == 32);
FL_STATIC_ASSERT(offsetof(SheetPart, count) == 36);
FL_STATIC_ASSERT(offsetof(SheetPart, again) == 40);
typedef struct SheetPlace { float x; float z; } SheetPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SheetPlace) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(SheetPlace) == 4);
FL_STATIC_ASSERT(offsetof(SheetPlace, x) == 0);
FL_STATIC_ASSERT(offsetof(SheetPlace, z) == 4);
typedef struct FallPoint { float x; float y; float z; float nx; float ny; float nz; float foam; float u; float v; } FallPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FallPoint) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(FallPoint) == 4);
FL_STATIC_ASSERT(offsetof(FallPoint, x) == 0);
FL_STATIC_ASSERT(offsetof(FallPoint, y) == 4);
FL_STATIC_ASSERT(offsetof(FallPoint, z) == 8);
FL_STATIC_ASSERT(offsetof(FallPoint, nx) == 12);
FL_STATIC_ASSERT(offsetof(FallPoint, ny) == 16);
FL_STATIC_ASSERT(offsetof(FallPoint, nz) == 20);
FL_STATIC_ASSERT(offsetof(FallPoint, foam) == 24);
FL_STATIC_ASSERT(offsetof(FallPoint, u) == 28);
FL_STATIC_ASSERT(offsetof(FallPoint, v) == 32);
typedef struct PlantLook { uint32_t size; uint32_t leaves; uint32_t vigour; uint32_t ageing; } PlantLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlantLook) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlantLook) == 4);
FL_STATIC_ASSERT(offsetof(PlantLook, size) == 0);
FL_STATIC_ASSERT(offsetof(PlantLook, leaves) == 4);
FL_STATIC_ASSERT(offsetof(PlantLook, vigour) == 8);
FL_STATIC_ASSERT(offsetof(PlantLook, ageing) == 12);
typedef struct PlantCare { uint64_t age; uint64_t ripe; uint64_t life; uint32_t light; uint32_t water; uint32_t food; } PlantCare; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlantCare) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(PlantCare) == 8);
FL_STATIC_ASSERT(offsetof(PlantCare, age) == 0);
FL_STATIC_ASSERT(offsetof(PlantCare, ripe) == 8);
FL_STATIC_ASSERT(offsetof(PlantCare, life) == 16);
FL_STATIC_ASSERT(offsetof(PlantCare, light) == 24);
FL_STATIC_ASSERT(offsetof(PlantCare, water) == 28);
FL_STATIC_ASSERT(offsetof(PlantCare, food) == 32);
typedef struct RootForm { int32_t kind; int32_t radius; int32_t depth; int32_t shows; int32_t falls; int32_t parts; } RootForm; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RootForm) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(RootForm) == 4);
FL_STATIC_ASSERT(offsetof(RootForm, kind) == 0);
FL_STATIC_ASSERT(offsetof(RootForm, radius) == 4);
FL_STATIC_ASSERT(offsetof(RootForm, depth) == 8);
FL_STATIC_ASSERT(offsetof(RootForm, shows) == 12);
FL_STATIC_ASSERT(offsetof(RootForm, falls) == 16);
FL_STATIC_ASSERT(offsetof(RootForm, parts) == 20);
typedef struct RootHold { int32_t lost; int32_t holds; int32_t x; int32_t z; bool shown; bool falls; } RootHold; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(RootHold) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(RootHold) == 4);
FL_STATIC_ASSERT(offsetof(RootHold, lost) == 0);
FL_STATIC_ASSERT(offsetof(RootHold, holds) == 4);
FL_STATIC_ASSERT(offsetof(RootHold, x) == 8);
FL_STATIC_ASSERT(offsetof(RootHold, z) == 12);
FL_STATIC_ASSERT(offsetof(RootHold, shown) == 16);
FL_STATIC_ASSERT(offsetof(RootHold, falls) == 17);
typedef struct PlantId { uint64_t key; uint32_t species; } PlantId; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlantId) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlantId) == 8);
FL_STATIC_ASSERT(offsetof(PlantId, key) == 0);
FL_STATIC_ASSERT(offsetof(PlantId, species) == 8);
typedef struct BareRoot { int32_t x0; int32_t y0; int32_t z0; int32_t x1; int32_t y1; int32_t z1; uint32_t radius; } BareRoot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BareRoot) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(BareRoot) == 4);
FL_STATIC_ASSERT(offsetof(BareRoot, x0) == 0);
FL_STATIC_ASSERT(offsetof(BareRoot, y0) == 4);
FL_STATIC_ASSERT(offsetof(BareRoot, z0) == 8);
FL_STATIC_ASSERT(offsetof(BareRoot, x1) == 12);
FL_STATIC_ASSERT(offsetof(BareRoot, y1) == 16);
FL_STATIC_ASSERT(offsetof(BareRoot, z1) == 20);
FL_STATIC_ASSERT(offsetof(BareRoot, radius) == 24);
typedef struct GrassDraw { int32_t blades; int32_t size; } GrassDraw; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrassDraw) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(GrassDraw) == 4);
FL_STATIC_ASSERT(offsetof(GrassDraw, blades) == 0);
FL_STATIC_ASSERT(offsetof(GrassDraw, size) == 4);
typedef struct GrassArea { int64_t x0; int64_t z0; int64_t x1; int64_t z1; uint32_t blades; uint32_t covered; } GrassArea; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrassArea) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(GrassArea) == 8);
FL_STATIC_ASSERT(offsetof(GrassArea, x0) == 0);
FL_STATIC_ASSERT(offsetof(GrassArea, z0) == 8);
FL_STATIC_ASSERT(offsetof(GrassArea, x1) == 16);
FL_STATIC_ASSERT(offsetof(GrassArea, z1) == 24);
FL_STATIC_ASSERT(offsetof(GrassArea, blades) == 32);
FL_STATIC_ASSERT(offsetof(GrassArea, covered) == 36);
typedef struct GrassSpot { int64_t x; int64_t z; uint32_t age; uint32_t light; uint32_t size; } GrassSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GrassSpot) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(GrassSpot) == 8);
FL_STATIC_ASSERT(offsetof(GrassSpot, x) == 0);
FL_STATIC_ASSERT(offsetof(GrassSpot, z) == 8);
FL_STATIC_ASSERT(offsetof(GrassSpot, age) == 16);
FL_STATIC_ASSERT(offsetof(GrassSpot, light) == 20);
FL_STATIC_ASSERT(offsetof(GrassSpot, size) == 24);
typedef struct EarthEdit { int64_t x; int64_t z; int32_t before; int32_t after; } EarthEdit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(EarthEdit) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(EarthEdit) == 8);
FL_STATIC_ASSERT(offsetof(EarthEdit, x) == 0);
FL_STATIC_ASSERT(offsetof(EarthEdit, z) == 8);
FL_STATIC_ASSERT(offsetof(EarthEdit, before) == 16);
FL_STATIC_ASSERT(offsetof(EarthEdit, after) == 20);
typedef struct ShorePatch { uint64_t key; uint64_t wet; uint64_t dry; uint32_t seeds; uint32_t keeps; } ShorePatch; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShorePatch) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ShorePatch) == 8);
FL_STATIC_ASSERT(offsetof(ShorePatch, key) == 0);
FL_STATIC_ASSERT(offsetof(ShorePatch, wet) == 8);
FL_STATIC_ASSERT(offsetof(ShorePatch, dry) == 16);
FL_STATIC_ASSERT(offsetof(ShorePatch, seeds) == 24);
FL_STATIC_ASSERT(offsetof(ShorePatch, keeps) == 28);
typedef struct ShoreAir { int32_t flood; int32_t water; int32_t light; int32_t food; } ShoreAir; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShoreAir) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ShoreAir) == 4);
FL_STATIC_ASSERT(offsetof(ShoreAir, flood) == 0);
FL_STATIC_ASSERT(offsetof(ShoreAir, water) == 4);
FL_STATIC_ASSERT(offsetof(ShoreAir, light) == 8);
FL_STATIC_ASSERT(offsetof(ShoreAir, food) == 12);
typedef struct ShoreRules { int32_t drowns; int32_t regrows; int32_t seeds; int32_t holds; int32_t loses; int32_t wet; int32_t least; } ShoreRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ShoreRules) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ShoreRules) == 4);
FL_STATIC_ASSERT(offsetof(ShoreRules, drowns) == 0);
FL_STATIC_ASSERT(offsetof(ShoreRules, regrows) == 4);
FL_STATIC_ASSERT(offsetof(ShoreRules, seeds) == 8);
FL_STATIC_ASSERT(offsetof(ShoreRules, holds) == 12);
FL_STATIC_ASSERT(offsetof(ShoreRules, loses) == 16);
FL_STATIC_ASSERT(offsetof(ShoreRules, wet) == 20);
FL_STATIC_ASSERT(offsetof(ShoreRules, least) == 24);
typedef struct EarthBrush { int64_t x; int64_t z; int32_t radius; int32_t depth; bool fills; } EarthBrush; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(EarthBrush) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(EarthBrush) == 8);
FL_STATIC_ASSERT(offsetof(EarthBrush, x) == 0);
FL_STATIC_ASSERT(offsetof(EarthBrush, z) == 8);
FL_STATIC_ASSERT(offsetof(EarthBrush, radius) == 16);
FL_STATIC_ASSERT(offsetof(EarthBrush, depth) == 20);
FL_STATIC_ASSERT(offsetof(EarthBrush, fills) == 24);
typedef struct ForestSpecies { uint64_t ripe; uint64_t life; uint64_t sows; uint64_t shade_kills; uint64_t flood_kills; uint64_t drought_kills; uint32_t species; int32_t shade; int32_t flood; int32_t water; int32_t crown; int32_t spread; int32_t inherits; int32_t varies; } ForestSpecies; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ForestSpecies) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(ForestSpecies) == 8);
FL_STATIC_ASSERT(offsetof(ForestSpecies, ripe) == 0);
FL_STATIC_ASSERT(offsetof(ForestSpecies, life) == 8);
FL_STATIC_ASSERT(offsetof(ForestSpecies, sows) == 16);
FL_STATIC_ASSERT(offsetof(ForestSpecies, shade_kills) == 24);
FL_STATIC_ASSERT(offsetof(ForestSpecies, flood_kills) == 32);
FL_STATIC_ASSERT(offsetof(ForestSpecies, drought_kills) == 40);
FL_STATIC_ASSERT(offsetof(ForestSpecies, species) == 48);
FL_STATIC_ASSERT(offsetof(ForestSpecies, shade) == 52);
FL_STATIC_ASSERT(offsetof(ForestSpecies, flood) == 56);
FL_STATIC_ASSERT(offsetof(ForestSpecies, water) == 60);
FL_STATIC_ASSERT(offsetof(ForestSpecies, crown) == 64);
FL_STATIC_ASSERT(offsetof(ForestSpecies, spread) == 68);
FL_STATIC_ASSERT(offsetof(ForestSpecies, inherits) == 72);
FL_STATIC_ASSERT(offsetof(ForestSpecies, varies) == 76);
typedef struct ForestRules { int32_t every; int32_t slice; int32_t most; int32_t births; int32_t water; int32_t food; bool mapped; } ForestRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ForestRules) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ForestRules) == 4);
FL_STATIC_ASSERT(offsetof(ForestRules, every) == 0);
FL_STATIC_ASSERT(offsetof(ForestRules, slice) == 4);
FL_STATIC_ASSERT(offsetof(ForestRules, most) == 8);
FL_STATIC_ASSERT(offsetof(ForestRules, births) == 12);
FL_STATIC_ASSERT(offsetof(ForestRules, water) == 16);
FL_STATIC_ASSERT(offsetof(ForestRules, food) == 20);
FL_STATIC_ASSERT(offsetof(ForestRules, mapped) == 24);
typedef struct ForestLife { PlantId id; uint64_t seen; uint64_t shade; uint64_t flood; uint64_t drought; uint64_t sown; uint64_t parent; uint32_t generation; uint32_t ripens; uint32_t drinks; bool settled; bool dead; bool sapling; } ForestLife; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ForestLife) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(ForestLife) == 8);
FL_STATIC_ASSERT(offsetof(ForestLife, id) == 0);
FL_STATIC_ASSERT(offsetof(ForestLife, seen) == 16);
FL_STATIC_ASSERT(offsetof(ForestLife, shade) == 24);
FL_STATIC_ASSERT(offsetof(ForestLife, flood) == 32);
FL_STATIC_ASSERT(offsetof(ForestLife, drought) == 40);
FL_STATIC_ASSERT(offsetof(ForestLife, sown) == 48);
FL_STATIC_ASSERT(offsetof(ForestLife, parent) == 56);
FL_STATIC_ASSERT(offsetof(ForestLife, generation) == 64);
FL_STATIC_ASSERT(offsetof(ForestLife, ripens) == 68);
FL_STATIC_ASSERT(offsetof(ForestLife, drinks) == 72);
FL_STATIC_ASSERT(offsetof(ForestLife, settled) == 76);
FL_STATIC_ASSERT(offsetof(ForestLife, dead) == 77);
FL_STATIC_ASSERT(offsetof(ForestLife, sapling) == 78);
typedef struct ForestPlant { PlantCare care; PlantId id; int64_t x; int64_t z; int32_t ground; int32_t roots; int32_t kind; int32_t from; bool fallen; bool born; } ForestPlant; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ForestPlant) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(ForestPlant) == 8);
FL_STATIC_ASSERT(offsetof(ForestPlant, care) == 0);
FL_STATIC_ASSERT(offsetof(ForestPlant, id) == 40);
FL_STATIC_ASSERT(offsetof(ForestPlant, x) == 56);
FL_STATIC_ASSERT(offsetof(ForestPlant, z) == 64);
FL_STATIC_ASSERT(offsetof(ForestPlant, ground) == 72);
FL_STATIC_ASSERT(offsetof(ForestPlant, roots) == 76);
FL_STATIC_ASSERT(offsetof(ForestPlant, kind) == 80);
FL_STATIC_ASSERT(offsetof(ForestPlant, from) == 84);
FL_STATIC_ASSERT(offsetof(ForestPlant, fallen) == 88);
FL_STATIC_ASSERT(offsetof(ForestPlant, born) == 89);
typedef struct ForestWeather { int32_t sun; int32_t flood; int32_t water; int32_t food; } ForestWeather; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ForestWeather) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ForestWeather) == 4);
FL_STATIC_ASSERT(offsetof(ForestWeather, sun) == 0);
FL_STATIC_ASSERT(offsetof(ForestWeather, flood) == 4);
FL_STATIC_ASSERT(offsetof(ForestWeather, water) == 8);
FL_STATIC_ASSERT(offsetof(ForestWeather, food) == 12);
typedef struct ForestSpot { int64_t x; int64_t z; int32_t ground; bool good; } ForestSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ForestSpot) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ForestSpot) == 8);
FL_STATIC_ASSERT(offsetof(ForestSpot, x) == 0);
FL_STATIC_ASSERT(offsetof(ForestSpot, z) == 8);
FL_STATIC_ASSERT(offsetof(ForestSpot, ground) == 16);
FL_STATIC_ASSERT(offsetof(ForestSpot, good) == 20);
typedef struct DeadLog { PlantId id; int64_t x; int64_t z; uint64_t made; uint64_t seen; uint64_t left; uint64_t first; uint32_t rate; uint32_t food; uint16_t rots; uint16_t feeds; bool fell; } DeadLog; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DeadLog) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(DeadLog) == 8);
FL_STATIC_ASSERT(offsetof(DeadLog, id) == 0);
FL_STATIC_ASSERT(offsetof(DeadLog, x) == 16);
FL_STATIC_ASSERT(offsetof(DeadLog, z) == 24);
FL_STATIC_ASSERT(offsetof(DeadLog, made) == 32);
FL_STATIC_ASSERT(offsetof(DeadLog, seen) == 40);
FL_STATIC_ASSERT(offsetof(DeadLog, left) == 48);
FL_STATIC_ASSERT(offsetof(DeadLog, first) == 56);
FL_STATIC_ASSERT(offsetof(DeadLog, rate) == 64);
FL_STATIC_ASSERT(offsetof(DeadLog, food) == 68);
FL_STATIC_ASSERT(offsetof(DeadLog, rots) == 72);
FL_STATIC_ASSERT(offsetof(DeadLog, feeds) == 74);
FL_STATIC_ASSERT(offsetof(DeadLog, fell) == 76);
typedef struct SoilFood { int64_t x; int64_t z; uint64_t units; } SoilFood; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SoilFood) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SoilFood) == 8);
FL_STATIC_ASSERT(offsetof(SoilFood, x) == 0);
FL_STATIC_ASSERT(offsetof(SoilFood, z) == 8);
FL_STATIC_ASSERT(offsetof(SoilFood, units) == 16);
typedef struct WaterFood { uint64_t body; int64_t x; int64_t z; uint64_t units; } WaterFood; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WaterFood) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(WaterFood) == 8);
FL_STATIC_ASSERT(offsetof(WaterFood, body) == 0);
FL_STATIC_ASSERT(offsetof(WaterFood, x) == 8);
FL_STATIC_ASSERT(offsetof(WaterFood, z) == 16);
FL_STATIC_ASSERT(offsetof(WaterFood, units) == 24);
typedef struct WoodWeather { int32_t warm; int32_t damp; } WoodWeather; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WoodWeather) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(WoodWeather) == 4);
FL_STATIC_ASSERT(offsetof(WoodWeather, warm) == 0);
FL_STATIC_ASSERT(offsetof(WoodWeather, damp) == 4);
typedef struct FoodLink { uint64_t key; int64_t x; int64_t z; int64_t to_x; int64_t to_z; uint64_t body; uint64_t to_body; uint32_t most; } FoodLink; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FoodLink) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(FoodLink) == 8);
FL_STATIC_ASSERT(offsetof(FoodLink, key) == 0);
FL_STATIC_ASSERT(offsetof(FoodLink, x) == 8);
FL_STATIC_ASSERT(offsetof(FoodLink, z) == 16);
FL_STATIC_ASSERT(offsetof(FoodLink, to_x) == 24);
FL_STATIC_ASSERT(offsetof(FoodLink, to_z) == 32);
FL_STATIC_ASSERT(offsetof(FoodLink, body) == 40);
FL_STATIC_ASSERT(offsetof(FoodLink, to_body) == 48);
FL_STATIC_ASSERT(offsetof(FoodLink, most) == 56);
typedef struct FoodRules { int32_t soils; int32_t waters; int32_t links; int32_t eaten; int32_t washed; int32_t carried; int32_t least; bool fine; bool routed; } FoodRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FoodRules) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(FoodRules) == 4);
FL_STATIC_ASSERT(offsetof(FoodRules, soils) == 0);
FL_STATIC_ASSERT(offsetof(FoodRules, waters) == 4);
FL_STATIC_ASSERT(offsetof(FoodRules, links) == 8);
FL_STATIC_ASSERT(offsetof(FoodRules, eaten) == 12);
FL_STATIC_ASSERT(offsetof(FoodRules, washed) == 16);
FL_STATIC_ASSERT(offsetof(FoodRules, carried) == 20);
FL_STATIC_ASSERT(offsetof(FoodRules, least) == 24);
FL_STATIC_ASSERT(offsetof(FoodRules, fine) == 28);
FL_STATIC_ASSERT(offsetof(FoodRules, routed) == 29);
typedef struct FoodPlace { uint64_t body; int32_t rain; int32_t damp; int32_t under; int32_t vx; int32_t vz; int32_t hunger; } FoodPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FoodPlace) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(FoodPlace) == 8);
FL_STATIC_ASSERT(offsetof(FoodPlace, body) == 0);
FL_STATIC_ASSERT(offsetof(FoodPlace, rain) == 8);
FL_STATIC_ASSERT(offsetof(FoodPlace, damp) == 12);
FL_STATIC_ASSERT(offsetof(FoodPlace, under) == 16);
FL_STATIC_ASSERT(offsetof(FoodPlace, vx) == 20);
FL_STATIC_ASSERT(offsetof(FoodPlace, vz) == 24);
FL_STATIC_ASSERT(offsetof(FoodPlace, hunger) == 28);
typedef struct FoodWay { int64_t x; int64_t z; int32_t speed; } FoodWay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FoodWay) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(FoodWay) == 8);
FL_STATIC_ASSERT(offsetof(FoodWay, x) == 0);
FL_STATIC_ASSERT(offsetof(FoodWay, z) == 8);
FL_STATIC_ASSERT(offsetof(FoodWay, speed) == 16);
typedef struct LandShape { uint64_t seed; int32_t base; int32_t relief; int32_t period; int32_t octaves; } LandShape; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandShape) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(LandShape) == 8);
FL_STATIC_ASSERT(offsetof(LandShape, seed) == 0);
FL_STATIC_ASSERT(offsetof(LandShape, base) == 8);
FL_STATIC_ASSERT(offsetof(LandShape, relief) == 12);
FL_STATIC_ASSERT(offsetof(LandShape, period) == 16);
FL_STATIC_ASSERT(offsetof(LandShape, octaves) == 20);
typedef struct LandClimate { int32_t warm; int32_t damp; int32_t kind; } LandClimate; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandClimate) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(LandClimate) == 4);
FL_STATIC_ASSERT(offsetof(LandClimate, warm) == 0);
FL_STATIC_ASSERT(offsetof(LandClimate, damp) == 4);
FL_STATIC_ASSERT(offsetof(LandClimate, kind) == 8);
typedef struct LandAir { uint64_t seed; int32_t sea; int32_t warm; int32_t damp; int32_t period; int32_t varies; int32_t cools; } LandAir; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandAir) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(LandAir) == 8);
FL_STATIC_ASSERT(offsetof(LandAir, seed) == 0);
FL_STATIC_ASSERT(offsetof(LandAir, sea) == 8);
FL_STATIC_ASSERT(offsetof(LandAir, warm) == 12);
FL_STATIC_ASSERT(offsetof(LandAir, damp) == 16);
FL_STATIC_ASSERT(offsetof(LandAir, period) == 20);
FL_STATIC_ASSERT(offsetof(LandAir, varies) == 24);
FL_STATIC_ASSERT(offsetof(LandAir, cools) == 28);
typedef struct LandBox { int64_t x0; int64_t z0; int64_t x1; int64_t z1; } LandBox; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandBox) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(LandBox) == 8);
FL_STATIC_ASSERT(offsetof(LandBox, x0) == 0);
FL_STATIC_ASSERT(offsetof(LandBox, z0) == 8);
FL_STATIC_ASSERT(offsetof(LandBox, x1) == 16);
FL_STATIC_ASSERT(offsetof(LandBox, z1) == 24);
typedef struct LandSpread { uint64_t seed; int32_t step; int32_t density; } LandSpread; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandSpread) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(LandSpread) == 8);
FL_STATIC_ASSERT(offsetof(LandSpread, seed) == 0);
FL_STATIC_ASSERT(offsetof(LandSpread, step) == 8);
FL_STATIC_ASSERT(offsetof(LandSpread, density) == 12);
typedef struct LandSpecies { uint64_t youngest; uint64_t oldest; uint64_t ripe; uint64_t life; uint32_t id; uint32_t kinds; uint32_t weight; int32_t low; int32_t high; int32_t steep; uint32_t smallest; uint32_t largest; uint32_t light; uint32_t water; uint32_t food; uint8_t habit; } LandSpecies; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandSpecies) == 80);
FL_STATIC_ASSERT(FL_ALIGNOF(LandSpecies) == 8);
FL_STATIC_ASSERT(offsetof(LandSpecies, youngest) == 0);
FL_STATIC_ASSERT(offsetof(LandSpecies, oldest) == 8);
FL_STATIC_ASSERT(offsetof(LandSpecies, ripe) == 16);
FL_STATIC_ASSERT(offsetof(LandSpecies, life) == 24);
FL_STATIC_ASSERT(offsetof(LandSpecies, id) == 32);
FL_STATIC_ASSERT(offsetof(LandSpecies, kinds) == 36);
FL_STATIC_ASSERT(offsetof(LandSpecies, weight) == 40);
FL_STATIC_ASSERT(offsetof(LandSpecies, low) == 44);
FL_STATIC_ASSERT(offsetof(LandSpecies, high) == 48);
FL_STATIC_ASSERT(offsetof(LandSpecies, steep) == 52);
FL_STATIC_ASSERT(offsetof(LandSpecies, smallest) == 56);
FL_STATIC_ASSERT(offsetof(LandSpecies, largest) == 60);
FL_STATIC_ASSERT(offsetof(LandSpecies, light) == 64);
FL_STATIC_ASSERT(offsetof(LandSpecies, water) == 68);
FL_STATIC_ASSERT(offsetof(LandSpecies, food) == 72);
FL_STATIC_ASSERT(offsetof(LandSpecies, habit) == 76);
typedef struct LandPlant { uint64_t key; int64_t x; int64_t z; uint64_t age; int32_t species; int32_t height; uint32_t turn; uint32_t size; } LandPlant; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandPlant) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(LandPlant) == 8);
FL_STATIC_ASSERT(offsetof(LandPlant, key) == 0);
FL_STATIC_ASSERT(offsetof(LandPlant, x) == 8);
FL_STATIC_ASSERT(offsetof(LandPlant, z) == 16);
FL_STATIC_ASSERT(offsetof(LandPlant, age) == 24);
FL_STATIC_ASSERT(offsetof(LandPlant, species) == 32);
FL_STATIC_ASSERT(offsetof(LandPlant, height) == 36);
FL_STATIC_ASSERT(offsetof(LandPlant, turn) == 40);
FL_STATIC_ASSERT(offsetof(LandPlant, size) == 44);
typedef struct Mountain { int64_t x; int64_t z; int32_t wide; int32_t deep; int32_t height; int32_t lean; uint8_t form; } Mountain; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mountain) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Mountain) == 8);
FL_STATIC_ASSERT(offsetof(Mountain, x) == 0);
FL_STATIC_ASSERT(offsetof(Mountain, z) == 8);
FL_STATIC_ASSERT(offsetof(Mountain, wide) == 16);
FL_STATIC_ASSERT(offsetof(Mountain, deep) == 20);
FL_STATIC_ASSERT(offsetof(Mountain, height) == 24);
FL_STATIC_ASSERT(offsetof(Mountain, lean) == 28);
FL_STATIC_ASSERT(offsetof(Mountain, form) == 32);
typedef struct GlobePlace { int64_t x; int64_t y; int64_t z; } GlobePlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GlobePlace) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(GlobePlace) == 8);
FL_STATIC_ASSERT(offsetof(GlobePlace, x) == 0);
FL_STATIC_ASSERT(offsetof(GlobePlace, y) == 8);
FL_STATIC_ASSERT(offsetof(GlobePlace, z) == 16);
typedef struct GlobeShape { int64_t radius; int32_t polar; } GlobeShape; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GlobeShape) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(GlobeShape) == 8);
FL_STATIC_ASSERT(offsetof(GlobeShape, radius) == 0);
FL_STATIC_ASSERT(offsetof(GlobeShape, polar) == 8);
typedef struct GlobePlant { int32_t species; uint32_t turn; uint32_t size; uint32_t u; uint32_t v; int32_t kind; } GlobePlant; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GlobePlant) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(GlobePlant) == 4);
FL_STATIC_ASSERT(offsetof(GlobePlant, species) == 0);
FL_STATIC_ASSERT(offsetof(GlobePlant, turn) == 4);
FL_STATIC_ASSERT(offsetof(GlobePlant, size) == 8);
FL_STATIC_ASSERT(offsetof(GlobePlant, u) == 12);
FL_STATIC_ASSERT(offsetof(GlobePlant, v) == 16);
FL_STATIC_ASSERT(offsetof(GlobePlant, kind) == 20);
typedef struct HorizonCard { int64_t x; int64_t z; int32_t size; int32_t bottom; int32_t top; int32_t left; int32_t high; int32_t left2; int32_t high2; int32_t pixels; uint8_t cover; uint8_t drawn; uint8_t seen; uint8_t middle; } HorizonCard; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HorizonCard) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(HorizonCard) == 8);
FL_STATIC_ASSERT(offsetof(HorizonCard, x) == 0);
FL_STATIC_ASSERT(offsetof(HorizonCard, z) == 8);
FL_STATIC_ASSERT(offsetof(HorizonCard, size) == 16);
FL_STATIC_ASSERT(offsetof(HorizonCard, bottom) == 20);
FL_STATIC_ASSERT(offsetof(HorizonCard, top) == 24);
FL_STATIC_ASSERT(offsetof(HorizonCard, left) == 28);
FL_STATIC_ASSERT(offsetof(HorizonCard, high) == 32);
FL_STATIC_ASSERT(offsetof(HorizonCard, left2) == 36);
FL_STATIC_ASSERT(offsetof(HorizonCard, high2) == 40);
FL_STATIC_ASSERT(offsetof(HorizonCard, pixels) == 44);
FL_STATIC_ASSERT(offsetof(HorizonCard, cover) == 48);
FL_STATIC_ASSERT(offsetof(HorizonCard, drawn) == 49);
FL_STATIC_ASSERT(offsetof(HorizonCard, seen) == 50);
FL_STATIC_ASSERT(offsetof(HorizonCard, middle) == 51);
typedef struct HorizonRules { uint64_t seed; int64_t eye_x; int64_t eye_z; int32_t close_end; int32_t middle_end; int32_t close_blend; int32_t middle_blend; int32_t pixels; int32_t views; int32_t crowns; int32_t tall; int32_t broad; int32_t needles; int32_t red; int32_t green; int32_t blue; int32_t side; bool owned; } HorizonRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HorizonRules) == 88);
FL_STATIC_ASSERT(FL_ALIGNOF(HorizonRules) == 8);
FL_STATIC_ASSERT(offsetof(HorizonRules, seed) == 0);
FL_STATIC_ASSERT(offsetof(HorizonRules, eye_x) == 8);
FL_STATIC_ASSERT(offsetof(HorizonRules, eye_z) == 16);
FL_STATIC_ASSERT(offsetof(HorizonRules, close_end) == 24);
FL_STATIC_ASSERT(offsetof(HorizonRules, middle_end) == 28);
FL_STATIC_ASSERT(offsetof(HorizonRules, close_blend) == 32);
FL_STATIC_ASSERT(offsetof(HorizonRules, middle_blend) == 36);
FL_STATIC_ASSERT(offsetof(HorizonRules, pixels) == 40);
FL_STATIC_ASSERT(offsetof(HorizonRules, views) == 44);
FL_STATIC_ASSERT(offsetof(HorizonRules, crowns) == 48);
FL_STATIC_ASSERT(offsetof(HorizonRules, tall) == 52);
FL_STATIC_ASSERT(offsetof(HorizonRules, broad) == 56);
FL_STATIC_ASSERT(offsetof(HorizonRules, needles) == 60);
FL_STATIC_ASSERT(offsetof(HorizonRules, red) == 64);
FL_STATIC_ASSERT(offsetof(HorizonRules, green) == 68);
FL_STATIC_ASSERT(offsetof(HorizonRules, blue) == 72);
FL_STATIC_ASSERT(offsetof(HorizonRules, side) == 76);
FL_STATIC_ASSERT(offsetof(HorizonRules, owned) == 80);
typedef struct HorizonRing { uint64_t salt; int32_t cell; int32_t count; int32_t from; int32_t to; int32_t slot; bool middle; } HorizonRing; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HorizonRing) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(HorizonRing) == 8);
FL_STATIC_ASSERT(offsetof(HorizonRing, salt) == 0);
FL_STATIC_ASSERT(offsetof(HorizonRing, cell) == 8);
FL_STATIC_ASSERT(offsetof(HorizonRing, count) == 12);
FL_STATIC_ASSERT(offsetof(HorizonRing, from) == 16);
FL_STATIC_ASSERT(offsetof(HorizonRing, to) == 20);
FL_STATIC_ASSERT(offsetof(HorizonRing, slot) == 24);
FL_STATIC_ASSERT(offsetof(HorizonRing, middle) == 28);
typedef struct HorizonNet { int64_t side; int64_t x; int64_t z; int32_t n; } HorizonNet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HorizonNet) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(HorizonNet) == 8);
FL_STATIC_ASSERT(offsetof(HorizonNet, side) == 0);
FL_STATIC_ASSERT(offsetof(HorizonNet, x) == 8);
FL_STATIC_ASSERT(offsetof(HorizonNet, z) == 16);
FL_STATIC_ASSERT(offsetof(HorizonNet, n) == 24);
typedef struct HorizonPoint { int64_t x; int64_t z; int32_t height; uint32_t colour; int32_t slope_x; int32_t slope_z; } HorizonPoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HorizonPoint) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(HorizonPoint) == 8);
FL_STATIC_ASSERT(offsetof(HorizonPoint, x) == 0);
FL_STATIC_ASSERT(offsetof(HorizonPoint, z) == 8);
FL_STATIC_ASSERT(offsetof(HorizonPoint, height) == 16);
FL_STATIC_ASSERT(offsetof(HorizonPoint, colour) == 20);
FL_STATIC_ASSERT(offsetof(HorizonPoint, slope_x) == 24);
FL_STATIC_ASSERT(offsetof(HorizonPoint, slope_z) == 28);
typedef struct NoiseForm { int32_t octaves; int32_t gain; int32_t ridged; int32_t warp; bool blocky; } NoiseForm; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(NoiseForm) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(NoiseForm) == 4);
FL_STATIC_ASSERT(offsetof(NoiseForm, octaves) == 0);
FL_STATIC_ASSERT(offsetof(NoiseForm, gain) == 4);
FL_STATIC_ASSERT(offsetof(NoiseForm, ridged) == 8);
FL_STATIC_ASSERT(offsetof(NoiseForm, warp) == 12);
FL_STATIC_ASSERT(offsetof(NoiseForm, blocky) == 16);
typedef struct MapPlace { int64_t x; int64_t y; } MapPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapPlace) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(MapPlace) == 8);
FL_STATIC_ASSERT(offsetof(MapPlace, x) == 0);
FL_STATIC_ASSERT(offsetof(MapPlace, y) == 8);
typedef struct MapFold { int32_t kind; int32_t n; int32_t wide; int32_t high; bool exact; } MapFold; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapFold) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(MapFold) == 4);
FL_STATIC_ASSERT(offsetof(MapFold, kind) == 0);
FL_STATIC_ASSERT(offsetof(MapFold, n) == 4);
FL_STATIC_ASSERT(offsetof(MapFold, wide) == 8);
FL_STATIC_ASSERT(offsetof(MapFold, high) == 12);
FL_STATIC_ASSERT(offsetof(MapFold, exact) == 16);
typedef struct MapPlan { uint64_t seed; int64_t scale; int32_t kind; int32_t wide; int32_t high; int32_t players; int32_t symmetry; int32_t noise; int32_t base; int32_t spread; int32_t jitter; int32_t octaves; int32_t gain; int32_t ridged; int32_t warp; int32_t islands; int32_t island_size; int32_t relief; int32_t water; int32_t thermal; int32_t talus; int32_t erosion; int32_t erosion_rate; int32_t rivers; int32_t lakes; int32_t temperature; int32_t moisture; int32_t latitude; int32_t peaks; int32_t shallows; int32_t levels; int32_t plateau; int32_t plain; int32_t gold; int32_t gem; int32_t gold_share; int32_t gem_share; int32_t bedrock; int32_t caverns; int32_t lanes; int32_t lane_width; int32_t bend; int32_t obstacles; bool smooth; bool exact; bool border; bool rock_bases; bool open; bool centre; } MapPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapPlan) == 192);
FL_STATIC_ASSERT(FL_ALIGNOF(MapPlan) == 8);
FL_STATIC_ASSERT(offsetof(MapPlan, seed) == 0);
FL_STATIC_ASSERT(offsetof(MapPlan, scale) == 8);
FL_STATIC_ASSERT(offsetof(MapPlan, kind) == 16);
FL_STATIC_ASSERT(offsetof(MapPlan, wide) == 20);
FL_STATIC_ASSERT(offsetof(MapPlan, high) == 24);
FL_STATIC_ASSERT(offsetof(MapPlan, players) == 28);
FL_STATIC_ASSERT(offsetof(MapPlan, symmetry) == 32);
FL_STATIC_ASSERT(offsetof(MapPlan, noise) == 36);
FL_STATIC_ASSERT(offsetof(MapPlan, base) == 40);
FL_STATIC_ASSERT(offsetof(MapPlan, spread) == 44);
FL_STATIC_ASSERT(offsetof(MapPlan, jitter) == 48);
FL_STATIC_ASSERT(offsetof(MapPlan, octaves) == 52);
FL_STATIC_ASSERT(offsetof(MapPlan, gain) == 56);
FL_STATIC_ASSERT(offsetof(MapPlan, ridged) == 60);
FL_STATIC_ASSERT(offsetof(MapPlan, warp) == 64);
FL_STATIC_ASSERT(offsetof(MapPlan, islands) == 68);
FL_STATIC_ASSERT(offsetof(MapPlan, island_size) == 72);
FL_STATIC_ASSERT(offsetof(MapPlan, relief) == 76);
FL_STATIC_ASSERT(offsetof(MapPlan, water) == 80);
FL_STATIC_ASSERT(offsetof(MapPlan, thermal) == 84);
FL_STATIC_ASSERT(offsetof(MapPlan, talus) == 88);
FL_STATIC_ASSERT(offsetof(MapPlan, erosion) == 92);
FL_STATIC_ASSERT(offsetof(MapPlan, erosion_rate) == 96);
FL_STATIC_ASSERT(offsetof(MapPlan, rivers) == 100);
FL_STATIC_ASSERT(offsetof(MapPlan, lakes) == 104);
FL_STATIC_ASSERT(offsetof(MapPlan, temperature) == 108);
FL_STATIC_ASSERT(offsetof(MapPlan, moisture) == 112);
FL_STATIC_ASSERT(offsetof(MapPlan, latitude) == 116);
FL_STATIC_ASSERT(offsetof(MapPlan, peaks) == 120);
FL_STATIC_ASSERT(offsetof(MapPlan, shallows) == 124);
FL_STATIC_ASSERT(offsetof(MapPlan, levels) == 128);
FL_STATIC_ASSERT(offsetof(MapPlan, plateau) == 132);
FL_STATIC_ASSERT(offsetof(MapPlan, plain) == 136);
FL_STATIC_ASSERT(offsetof(MapPlan, gold) == 140);
FL_STATIC_ASSERT(offsetof(MapPlan, gem) == 144);
FL_STATIC_ASSERT(offsetof(MapPlan, gold_share) == 148);
FL_STATIC_ASSERT(offsetof(MapPlan, gem_share) == 152);
FL_STATIC_ASSERT(offsetof(MapPlan, bedrock) == 156);
FL_STATIC_ASSERT(offsetof(MapPlan, caverns) == 160);
FL_STATIC_ASSERT(offsetof(MapPlan, lanes) == 164);
FL_STATIC_ASSERT(offsetof(MapPlan, lane_width) == 168);
FL_STATIC_ASSERT(offsetof(MapPlan, bend) == 172);
FL_STATIC_ASSERT(offsetof(MapPlan, obstacles) == 176);
FL_STATIC_ASSERT(offsetof(MapPlan, smooth) == 180);
FL_STATIC_ASSERT(offsetof(MapPlan, exact) == 181);
FL_STATIC_ASSERT(offsetof(MapPlan, border) == 182);
FL_STATIC_ASSERT(offsetof(MapPlan, rock_bases) == 183);
FL_STATIC_ASSERT(offsetof(MapPlan, open) == 184);
FL_STATIC_ASSERT(offsetof(MapPlan, centre) == 185);
typedef struct MapFooting { int32_t steepest; bool smooth; bool digs; } MapFooting; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapFooting) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(MapFooting) == 4);
FL_STATIC_ASSERT(offsetof(MapFooting, steepest) == 0);
FL_STATIC_ASSERT(offsetof(MapFooting, smooth) == 4);
FL_STATIC_ASSERT(offsetof(MapFooting, digs) == 5);
typedef struct MapRepair { int32_t climb; int32_t sea; bool fords; bool rock_bases; } MapRepair; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapRepair) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(MapRepair) == 4);
FL_STATIC_ASSERT(offsetof(MapRepair, climb) == 0);
FL_STATIC_ASSERT(offsetof(MapRepair, sea) == 4);
FL_STATIC_ASSERT(offsetof(MapRepair, fords) == 8);
FL_STATIC_ASSERT(offsetof(MapRepair, rock_bases) == 9);
typedef struct FillEvent { int64_t x; int64_t y; int32_t what; int32_t kind; int32_t owner; int32_t from; int32_t cx; int32_t cy; bool gone; } FillEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FillEvent) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(FillEvent) == 8);
FL_STATIC_ASSERT(offsetof(FillEvent, x) == 0);
FL_STATIC_ASSERT(offsetof(FillEvent, y) == 8);
FL_STATIC_ASSERT(offsetof(FillEvent, what) == 16);
FL_STATIC_ASSERT(offsetof(FillEvent, kind) == 20);
FL_STATIC_ASSERT(offsetof(FillEvent, owner) == 24);
FL_STATIC_ASSERT(offsetof(FillEvent, from) == 28);
FL_STATIC_ASSERT(offsetof(FillEvent, cx) == 32);
FL_STATIC_ASSERT(offsetof(FillEvent, cy) == 36);
FL_STATIC_ASSERT(offsetof(FillEvent, gone) == 40);
typedef struct FillPlan { uint64_t seed; int64_t near; int64_t turn; int64_t trees; int64_t riches; int64_t area; int32_t base; int32_t steepest; bool anywhere; } FillPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FillPlan) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(FillPlan) == 8);
FL_STATIC_ASSERT(offsetof(FillPlan, seed) == 0);
FL_STATIC_ASSERT(offsetof(FillPlan, near) == 8);
FL_STATIC_ASSERT(offsetof(FillPlan, turn) == 16);
FL_STATIC_ASSERT(offsetof(FillPlan, trees) == 24);
FL_STATIC_ASSERT(offsetof(FillPlan, riches) == 32);
FL_STATIC_ASSERT(offsetof(FillPlan, area) == 40);
FL_STATIC_ASSERT(offsetof(FillPlan, base) == 48);
FL_STATIC_ASSERT(offsetof(FillPlan, steepest) == 52);
FL_STATIC_ASSERT(offsetof(FillPlan, anywhere) == 56);
typedef struct FillType { int32_t wide; int32_t high; bool building; bool yard; } FillType; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FillType) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(FillType) == 4);
FL_STATIC_ASSERT(offsetof(FillType, wide) == 0);
FL_STATIC_ASSERT(offsetof(FillType, high) == 4);
FL_STATIC_ASSERT(offsetof(FillType, building) == 8);
FL_STATIC_ASSERT(offsetof(FillType, yard) == 9);
typedef struct FillItem { int64_t x; int64_t y; int32_t kind; int32_t count; } FillItem; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FillItem) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(FillItem) == 8);
FL_STATIC_ASSERT(offsetof(FillItem, x) == 0);
FL_STATIC_ASSERT(offsetof(FillItem, y) == 8);
FL_STATIC_ASSERT(offsetof(FillItem, kind) == 16);
FL_STATIC_ASSERT(offsetof(FillItem, count) == 20);
typedef struct FillSort { int32_t kind; int32_t sort; int32_t owner; int32_t near; int32_t far; int32_t middle; int32_t places; int32_t placed; } FillSort; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FillSort) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(FillSort) == 4);
FL_STATIC_ASSERT(offsetof(FillSort, kind) == 0);
FL_STATIC_ASSERT(offsetof(FillSort, sort) == 4);
FL_STATIC_ASSERT(offsetof(FillSort, owner) == 8);
FL_STATIC_ASSERT(offsetof(FillSort, near) == 12);
FL_STATIC_ASSERT(offsetof(FillSort, far) == 16);
FL_STATIC_ASSERT(offsetof(FillSort, middle) == 20);
FL_STATIC_ASSERT(offsetof(FillSort, places) == 24);
FL_STATIC_ASSERT(offsetof(FillSort, placed) == 28);
typedef struct FillPlace { int64_t x; int64_t y; int32_t radius; } FillPlace; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FillPlace) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(FillPlace) == 8);
FL_STATIC_ASSERT(offsetof(FillPlace, x) == 0);
FL_STATIC_ASSERT(offsetof(FillPlace, y) == 8);
FL_STATIC_ASSERT(offsetof(FillPlace, radius) == 16);
typedef struct FillField { int32_t resource; int32_t places; int32_t placed; int32_t radius; int32_t near; int32_t far; int32_t far_radius; } FillField; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FillField) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(FillField) == 4);
FL_STATIC_ASSERT(offsetof(FillField, resource) == 0);
FL_STATIC_ASSERT(offsetof(FillField, places) == 4);
FL_STATIC_ASSERT(offsetof(FillField, placed) == 8);
FL_STATIC_ASSERT(offsetof(FillField, radius) == 12);
FL_STATIC_ASSERT(offsetof(FillField, near) == 16);
FL_STATIC_ASSERT(offsetof(FillField, far) == 20);
FL_STATIC_ASSERT(offsetof(FillField, far_radius) == 24);
typedef struct FillBlock { int32_t x; int32_t y; int32_t wide; int32_t high; } FillBlock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FillBlock) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(FillBlock) == 4);
FL_STATIC_ASSERT(offsetof(FillBlock, x) == 0);
FL_STATIC_ASSERT(offsetof(FillBlock, y) == 4);
FL_STATIC_ASSERT(offsetof(FillBlock, wide) == 8);
FL_STATIC_ASSERT(offsetof(FillBlock, high) == 12);
typedef struct PlanetRelief { int64_t scale; int32_t noise; int32_t octaves; int32_t gain; int32_t ridged; int32_t warp; int32_t relief; int32_t craters; int32_t water; bool weave; } PlanetRelief; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlanetRelief) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(PlanetRelief) == 8);
FL_STATIC_ASSERT(offsetof(PlanetRelief, scale) == 0);
FL_STATIC_ASSERT(offsetof(PlanetRelief, noise) == 8);
FL_STATIC_ASSERT(offsetof(PlanetRelief, octaves) == 12);
FL_STATIC_ASSERT(offsetof(PlanetRelief, gain) == 16);
FL_STATIC_ASSERT(offsetof(PlanetRelief, ridged) == 20);
FL_STATIC_ASSERT(offsetof(PlanetRelief, warp) == 24);
FL_STATIC_ASSERT(offsetof(PlanetRelief, relief) == 28);
FL_STATIC_ASSERT(offsetof(PlanetRelief, craters) == 32);
FL_STATIC_ASSERT(offsetof(PlanetRelief, water) == 36);
FL_STATIC_ASSERT(offsetof(PlanetRelief, weave) == 40);
typedef struct PlanetAir { int32_t noise; int32_t peaks; int32_t ice; bool barren; bool smooth; bool weave; } PlanetAir; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlanetAir) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlanetAir) == 4);
FL_STATIC_ASSERT(offsetof(PlanetAir, noise) == 0);
FL_STATIC_ASSERT(offsetof(PlanetAir, peaks) == 4);
FL_STATIC_ASSERT(offsetof(PlanetAir, ice) == 8);
FL_STATIC_ASSERT(offsetof(PlanetAir, barren) == 12);
FL_STATIC_ASSERT(offsetof(PlanetAir, smooth) == 13);
FL_STATIC_ASSERT(offsetof(PlanetAir, weave) == 14);
typedef struct WorldEvent { int64_t x; int64_t y; int32_t what; int32_t kind; int32_t owner; int32_t from; int32_t body; int32_t face; int32_t more; } WorldEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WorldEvent) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(WorldEvent) == 8);
FL_STATIC_ASSERT(offsetof(WorldEvent, x) == 0);
FL_STATIC_ASSERT(offsetof(WorldEvent, y) == 8);
FL_STATIC_ASSERT(offsetof(WorldEvent, what) == 16);
FL_STATIC_ASSERT(offsetof(WorldEvent, kind) == 20);
FL_STATIC_ASSERT(offsetof(WorldEvent, owner) == 24);
FL_STATIC_ASSERT(offsetof(WorldEvent, from) == 28);
FL_STATIC_ASSERT(offsetof(WorldEvent, body) == 32);
FL_STATIC_ASSERT(offsetof(WorldEvent, face) == 36);
FL_STATIC_ASSERT(offsetof(WorldEvent, more) == 40);
typedef struct WorldPlan { uint64_t seed; int64_t near; int64_t riches; int64_t moon_riches; int32_t players; int32_t main; int32_t turns; int32_t base; int32_t core; bool shared; bool joined; } WorldPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WorldPlan) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(WorldPlan) == 8);
FL_STATIC_ASSERT(offsetof(WorldPlan, seed) == 0);
FL_STATIC_ASSERT(offsetof(WorldPlan, near) == 8);
FL_STATIC_ASSERT(offsetof(WorldPlan, riches) == 16);
FL_STATIC_ASSERT(offsetof(WorldPlan, moon_riches) == 24);
FL_STATIC_ASSERT(offsetof(WorldPlan, players) == 32);
FL_STATIC_ASSERT(offsetof(WorldPlan, main) == 36);
FL_STATIC_ASSERT(offsetof(WorldPlan, turns) == 40);
FL_STATIC_ASSERT(offsetof(WorldPlan, base) == 44);
FL_STATIC_ASSERT(offsetof(WorldPlan, core) == 48);
FL_STATIC_ASSERT(offsetof(WorldPlan, shared) == 52);
FL_STATIC_ASSERT(offsetof(WorldPlan, joined) == 53);
typedef struct WorldBody { int32_t kind; int32_t side; int32_t build; int32_t walk; } WorldBody; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WorldBody) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(WorldBody) == 4);
FL_STATIC_ASSERT(offsetof(WorldBody, kind) == 0);
FL_STATIC_ASSERT(offsetof(WorldBody, side) == 4);
FL_STATIC_ASSERT(offsetof(WorldBody, build) == 8);
FL_STATIC_ASSERT(offsetof(WorldBody, walk) == 12);
typedef struct WorldSort { int32_t kind; int32_t owner; int32_t near; int32_t far; int32_t moon; int32_t pole; int32_t places; int32_t placed; } WorldSort; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WorldSort) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(WorldSort) == 4);
FL_STATIC_ASSERT(offsetof(WorldSort, kind) == 0);
FL_STATIC_ASSERT(offsetof(WorldSort, owner) == 4);
FL_STATIC_ASSERT(offsetof(WorldSort, near) == 8);
FL_STATIC_ASSERT(offsetof(WorldSort, far) == 12);
FL_STATIC_ASSERT(offsetof(WorldSort, moon) == 16);
FL_STATIC_ASSERT(offsetof(WorldSort, pole) == 20);
FL_STATIC_ASSERT(offsetof(WorldSort, places) == 24);
FL_STATIC_ASSERT(offsetof(WorldSort, placed) == 28);
typedef struct CityPlan { uint64_t seed; uint64_t noise; int32_t wide; int32_t high; int32_t spacing; int32_t river; int32_t river_wide; int32_t block_wide; int32_t block_high; int32_t downtown; int32_t suburbs; int32_t radials; int32_t roundabouts; int32_t parks; int32_t parking; int32_t trees; int32_t props; int32_t people; int32_t cars; int32_t tree_budget; int32_t relief; int32_t hero; int32_t crowd; bool grown; bool tiled; bool exact; } CityPlan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityPlan) == 104);
FL_STATIC_ASSERT(FL_ALIGNOF(CityPlan) == 8);
FL_STATIC_ASSERT(offsetof(CityPlan, seed) == 0);
FL_STATIC_ASSERT(offsetof(CityPlan, noise) == 8);
FL_STATIC_ASSERT(offsetof(CityPlan, wide) == 16);
FL_STATIC_ASSERT(offsetof(CityPlan, high) == 20);
FL_STATIC_ASSERT(offsetof(CityPlan, spacing) == 24);
FL_STATIC_ASSERT(offsetof(CityPlan, river) == 28);
FL_STATIC_ASSERT(offsetof(CityPlan, river_wide) == 32);
FL_STATIC_ASSERT(offsetof(CityPlan, block_wide) == 36);
FL_STATIC_ASSERT(offsetof(CityPlan, block_high) == 40);
FL_STATIC_ASSERT(offsetof(CityPlan, downtown) == 44);
FL_STATIC_ASSERT(offsetof(CityPlan, suburbs) == 48);
FL_STATIC_ASSERT(offsetof(CityPlan, radials) == 52);
FL_STATIC_ASSERT(offsetof(CityPlan, roundabouts) == 56);
FL_STATIC_ASSERT(offsetof(CityPlan, parks) == 60);
FL_STATIC_ASSERT(offsetof(CityPlan, parking) == 64);
FL_STATIC_ASSERT(offsetof(CityPlan, trees) == 68);
FL_STATIC_ASSERT(offsetof(CityPlan, props) == 72);
FL_STATIC_ASSERT(offsetof(CityPlan, people) == 76);
FL_STATIC_ASSERT(offsetof(CityPlan, cars) == 80);
FL_STATIC_ASSERT(offsetof(CityPlan, tree_budget) == 84);
FL_STATIC_ASSERT(offsetof(CityPlan, relief) == 88);
FL_STATIC_ASSERT(offsetof(CityPlan, hero) == 92);
FL_STATIC_ASSERT(offsetof(CityPlan, crowd) == 96);
FL_STATIC_ASSERT(offsetof(CityPlan, grown) == 100);
FL_STATIC_ASSERT(offsetof(CityPlan, tiled) == 101);
FL_STATIC_ASSERT(offsetof(CityPlan, exact) == 102);
typedef struct CityType { int32_t bits; int32_t wide; int32_t high; } CityType; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityType) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(CityType) == 4);
FL_STATIC_ASSERT(offsetof(CityType, bits) == 0);
FL_STATIC_ASSERT(offsetof(CityType, wide) == 4);
FL_STATIC_ASSERT(offsetof(CityType, high) == 8);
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
typedef struct CaveShaftForm { uint64_t seed; int32_t spacing; int32_t radius; int32_t least; int32_t most; int32_t step; int32_t chance; } CaveShaftForm; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CaveShaftForm) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveShaftForm) == 8);
FL_STATIC_ASSERT(offsetof(CaveShaftForm, seed) == 0);
FL_STATIC_ASSERT(offsetof(CaveShaftForm, spacing) == 8);
FL_STATIC_ASSERT(offsetof(CaveShaftForm, radius) == 12);
FL_STATIC_ASSERT(offsetof(CaveShaftForm, least) == 16);
FL_STATIC_ASSERT(offsetof(CaveShaftForm, most) == 20);
FL_STATIC_ASSERT(offsetof(CaveShaftForm, step) == 24);
FL_STATIC_ASSERT(offsetof(CaveShaftForm, chance) == 28);
typedef struct CaveBlock { int64_t x; int64_t y; int64_t z; int32_t n; int32_t size; } CaveBlock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CaveBlock) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveBlock) == 8);
FL_STATIC_ASSERT(offsetof(CaveBlock, x) == 0);
FL_STATIC_ASSERT(offsetof(CaveBlock, y) == 8);
FL_STATIC_ASSERT(offsetof(CaveBlock, z) == 16);
FL_STATIC_ASSERT(offsetof(CaveBlock, n) == 24);
FL_STATIC_ASSERT(offsetof(CaveBlock, size) == 28);
typedef struct CavePoint { int64_t x; int64_t y; int64_t z; } CavePoint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CavePoint) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(CavePoint) == 8);
FL_STATIC_ASSERT(offsetof(CavePoint, x) == 0);
FL_STATIC_ASSERT(offsetof(CavePoint, y) == 8);
FL_STATIC_ASSERT(offsetof(CavePoint, z) == 16);
typedef struct CaveBody { int32_t radius; int32_t high; int32_t below; int32_t step; } CaveBody; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CaveBody) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveBody) == 4);
FL_STATIC_ASSERT(offsetof(CaveBody, radius) == 0);
FL_STATIC_ASSERT(offsetof(CaveBody, high) == 4);
FL_STATIC_ASSERT(offsetof(CaveBody, below) == 8);
FL_STATIC_ASSERT(offsetof(CaveBody, step) == 12);
typedef struct CaveChunk { int64_t x; int64_t y; int64_t z; int64_t source; int32_t n; int32_t size; int32_t corners; int32_t faces; } CaveChunk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CaveChunk) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(CaveChunk) == 8);
FL_STATIC_ASSERT(offsetof(CaveChunk, x) == 0);
FL_STATIC_ASSERT(offsetof(CaveChunk, y) == 8);
FL_STATIC_ASSERT(offsetof(CaveChunk, z) == 16);
FL_STATIC_ASSERT(offsetof(CaveChunk, source) == 24);
FL_STATIC_ASSERT(offsetof(CaveChunk, n) == 32);
FL_STATIC_ASSERT(offsetof(CaveChunk, size) == 36);
FL_STATIC_ASSERT(offsetof(CaveChunk, corners) == 40);
FL_STATIC_ASSERT(offsetof(CaveChunk, faces) == 44);
typedef struct MapField { int32_t w; int32_t h; int32_t layers; int32_t across; int32_t down; int32_t usual; int32_t least; int32_t most; int32_t stops; } MapField; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapField) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(MapField) == 4);
FL_STATIC_ASSERT(offsetof(MapField, w) == 0);
FL_STATIC_ASSERT(offsetof(MapField, h) == 4);
FL_STATIC_ASSERT(offsetof(MapField, layers) == 8);
FL_STATIC_ASSERT(offsetof(MapField, across) == 12);
FL_STATIC_ASSERT(offsetof(MapField, down) == 16);
FL_STATIC_ASSERT(offsetof(MapField, usual) == 20);
FL_STATIC_ASSERT(offsetof(MapField, least) == 24);
FL_STATIC_ASSERT(offsetof(MapField, most) == 28);
FL_STATIC_ASSERT(offsetof(MapField, stops) == 32);
typedef struct FieldRule { int64_t scale; int32_t kind; int32_t amount; int32_t percent; int32_t rate; int32_t above; int32_t below; int32_t set; int32_t chance; int32_t fuel_chance; int32_t fuel_least; int32_t shallow; int32_t out; bool eight; bool needs_fuel; } FieldRule; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FieldRule) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(FieldRule) == 8);
FL_STATIC_ASSERT(offsetof(FieldRule, scale) == 0);
FL_STATIC_ASSERT(offsetof(FieldRule, kind) == 8);
FL_STATIC_ASSERT(offsetof(FieldRule, amount) == 12);
FL_STATIC_ASSERT(offsetof(FieldRule, percent) == 16);
FL_STATIC_ASSERT(offsetof(FieldRule, rate) == 20);
FL_STATIC_ASSERT(offsetof(FieldRule, above) == 24);
FL_STATIC_ASSERT(offsetof(FieldRule, below) == 28);
FL_STATIC_ASSERT(offsetof(FieldRule, set) == 32);
FL_STATIC_ASSERT(offsetof(FieldRule, chance) == 36);
FL_STATIC_ASSERT(offsetof(FieldRule, fuel_chance) == 40);
FL_STATIC_ASSERT(offsetof(FieldRule, fuel_least) == 44);
FL_STATIC_ASSERT(offsetof(FieldRule, shallow) == 48);
FL_STATIC_ASSERT(offsetof(FieldRule, out) == 52);
FL_STATIC_ASSERT(offsetof(FieldRule, eight) == 56);
FL_STATIC_ASSERT(offsetof(FieldRule, needs_fuel) == 57);
typedef struct Space { int32_t advance; int32_t bearing; } Space; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Space) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Space) == 4);
FL_STATIC_ASSERT(offsetof(Space, advance) == 0);
FL_STATIC_ASSERT(offsetof(Space, bearing) == 4);
typedef struct Lines { int32_t ascent; int32_t descent; int32_t gap; } Lines; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Lines) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Lines) == 4);
FL_STATIC_ASSERT(offsetof(Lines, ascent) == 0);
FL_STATIC_ASSERT(offsetof(Lines, descent) == 4);
FL_STATIC_ASSERT(offsetof(Lines, gap) == 8);
typedef struct outline_Box { int32_t left; int32_t bottom; int32_t right; int32_t top; } outline_Box; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(outline_Box) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(outline_Box) == 4);
FL_STATIC_ASSERT(offsetof(outline_Box, left) == 0);
FL_STATIC_ASSERT(offsetof(outline_Box, bottom) == 4);
FL_STATIC_ASSERT(offsetof(outline_Box, right) == 8);
FL_STATIC_ASSERT(offsetof(outline_Box, top) == 12);
typedef struct Step { int32_t x; int32_t y; int32_t ax; int32_t ay; int32_t bx; int32_t by; Pen pen; } Step; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Step) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Step) == 4);
FL_STATIC_ASSERT(offsetof(Step, x) == 0);
FL_STATIC_ASSERT(offsetof(Step, y) == 4);
FL_STATIC_ASSERT(offsetof(Step, ax) == 8);
FL_STATIC_ASSERT(offsetof(Step, ay) == 12);
FL_STATIC_ASSERT(offsetof(Step, bx) == 16);
FL_STATIC_ASSERT(offsetof(Step, by) == 20);
FL_STATIC_ASSERT(offsetof(Step, pen) == 24);
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_decimate_Point
#define FL_TYPE_fl_arr_decimate_Point
typedef struct { decimate_Point *ptr; int64_t len; } fl_arr_decimate_Point;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_decimate_Point) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_unwrap_Point
#define FL_TYPE_fl_arr_unwrap_Point
typedef struct { unwrap_Point *ptr; int64_t len; } fl_arr_unwrap_Point;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_unwrap_Point) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_unwrap_Vec
#define FL_TYPE_fl_arr_unwrap_Vec
typedef struct { unwrap_Vec *ptr; int64_t len; } fl_arr_unwrap_Vec;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_unwrap_Vec) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_geodesic_Point
#define FL_TYPE_fl_arr_geodesic_Point
typedef struct { geodesic_Point *ptr; int64_t len; } fl_arr_geodesic_Point;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_geodesic_Point) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Corner
#define FL_TYPE_fl_arr_Corner
typedef struct { Corner *ptr; int64_t len; } fl_arr_Corner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Corner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Rim
#define FL_TYPE_fl_arr_Rim
typedef struct { Rim *ptr; int64_t len; } fl_arr_Rim;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Rim) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Spot
#define FL_TYPE_fl_arr_Spot
typedef struct { Spot *ptr; int64_t len; } fl_arr_Spot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Spot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Stop__1962
#define FL_TYPE_fl_arr_Stop__1962
typedef struct { Stop__1962 *ptr; int64_t len; } fl_arr_Stop__1962;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__1962) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Room
#define FL_TYPE_fl_arr_Room
typedef struct { Room *ptr; int64_t len; } fl_arr_Room;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Room) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__1963
#define FL_TYPE_fl_arr_Door__1963
typedef struct { Door__1963 *ptr; int64_t len; } fl_arr_Door__1963;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__1963) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__1964
#define FL_TYPE_fl_arr_Hop__1964
typedef struct { Hop__1964 *ptr; int64_t len; } fl_arr_Hop__1964;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__1964) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__1965
#define FL_TYPE_fl_arr_Mark__1965
typedef struct { Mark__1965 *ptr; int64_t len; } fl_arr_Mark__1965;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__1965) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__1967
#define FL_TYPE_fl_arr_Answer__1967
typedef struct { Answer__1967 *ptr; int64_t len; } fl_arr_Answer__1967;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__1967) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Stop__1968
#define FL_TYPE_fl_arr_Stop__1968
typedef struct { Stop__1968 *ptr; int64_t len; } fl_arr_Stop__1968;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__1968) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__1969
#define FL_TYPE_fl_arr_Door__1969
typedef struct { Door__1969 *ptr; int64_t len; } fl_arr_Door__1969;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__1969) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__1970
#define FL_TYPE_fl_arr_Hop__1970
typedef struct { Hop__1970 *ptr; int64_t len; } fl_arr_Hop__1970;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__1970) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__1971
#define FL_TYPE_fl_arr_Mark__1971
typedef struct { Mark__1971 *ptr; int64_t len; } fl_arr_Mark__1971;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__1971) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__1973
#define FL_TYPE_fl_arr_Answer__1973
typedef struct { Answer__1973 *ptr; int64_t len; } fl_arr_Answer__1973;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__1973) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_nav_rooms_Rect
#define FL_TYPE_fl_arr_nav_rooms_Rect
typedef struct { nav_rooms_Rect *ptr; int64_t len; } fl_arr_nav_rooms_Rect;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_nav_rooms_Rect) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int_int_int_int_int__bool
#define FL_TYPE_fl_fn_int_int_int_int_int_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t); void *ctx; } fl_fn_int_int_int_int_int_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_int_int_int_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_Way__1974
#define FL_TYPE_fl_arr_Way__1974
typedef struct { Way__1974 *ptr; int64_t len; } fl_arr_Way__1974;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__1974) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Way__1975
#define FL_TYPE_fl_arr_Way__1975
typedef struct { Way__1975 *ptr; int64_t len; } fl_arr_Way__1975;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__1975) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__1976
#define FL_TYPE_fl_arr_Gate__1976
typedef struct { Gate__1976 *ptr; int64_t len; } fl_arr_Gate__1976;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__1976) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__1977
#define FL_TYPE_fl_arr_Gate__1977
typedef struct { Gate__1977 *ptr; int64_t len; } fl_arr_Gate__1977;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__1977) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Vertex
#define FL_TYPE_fl_arr_Vertex
typedef struct { Vertex *ptr; int64_t len; } fl_arr_Vertex;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Vertex) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Vec3
#define FL_TYPE_fl_arr_Vec3
typedef struct { Vec3 *ptr; int64_t len; } fl_arr_Vec3;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Vec3) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Laid
#define FL_TYPE_fl_arr_Laid
typedef struct { Laid *ptr; int64_t len; } fl_arr_Laid;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Laid) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Flat
#define FL_TYPE_fl_arr_Flat
typedef struct { Flat *ptr; int64_t len; } fl_arr_Flat;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Flat) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Section
#define FL_TYPE_fl_arr_Section
typedef struct { Section *ptr; int64_t len; } fl_arr_Section;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Section) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Full
#define FL_TYPE_fl_arr_Full
typedef struct { Full *ptr; int64_t len; } fl_arr_Full;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Full) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Rimmed
#define FL_TYPE_fl_arr_Rimmed
typedef struct { Rimmed *ptr; int64_t len; } fl_arr_Rimmed;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Rimmed) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Turned
#define FL_TYPE_fl_arr_Turned
typedef struct { Turned *ptr; int64_t len; } fl_arr_Turned;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Turned) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Corners
#define FL_TYPE_fl_arr_Corners
typedef struct { Corners *ptr; int64_t len; } fl_arr_Corners;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Corners) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Dot
#define FL_TYPE_fl_arr_Dot
typedef struct { Dot *ptr; int64_t len; } fl_arr_Dot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Dot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_delaunay_Cell
#define FL_TYPE_fl_arr_delaunay_Cell
typedef struct { delaunay_Cell *ptr; int64_t len; } fl_arr_delaunay_Cell;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_delaunay_Cell) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Side
#define FL_TYPE_fl_arr_Side
typedef struct { Side *ptr; int64_t len; } fl_arr_Side;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Side) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_noise_Vec
#define FL_TYPE_fl_arr_noise_Vec
typedef struct { noise_Vec *ptr; int64_t len; } fl_arr_noise_Vec;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_noise_Vec) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_ShortRow
#define FL_TYPE_fl_arr_ShortRow
typedef struct { ShortRow *ptr; int64_t len; } fl_arr_ShortRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShortRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MatchSide
#define FL_TYPE_fl_arr_MatchSide
typedef struct { MatchSide *ptr; int64_t len; } fl_arr_MatchSide;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MatchSide) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WaveStep
#define FL_TYPE_fl_arr_WaveStep
typedef struct { WaveStep *ptr; int64_t len; } fl_arr_WaveStep;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WaveStep) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MatchWave
#define FL_TYPE_fl_arr_MatchWave
typedef struct { MatchWave *ptr; int64_t len; } fl_arr_MatchWave;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MatchWave) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WaveGroup
#define FL_TYPE_fl_arr_WaveGroup
typedef struct { WaveGroup *ptr; int64_t len; } fl_arr_WaveGroup;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WaveGroup) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int__int
#define FL_TYPE_fl_fn_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_MapBody
#define FL_TYPE_fl_arr_MapBody
typedef struct { MapBody *ptr; int64_t len; } fl_arr_MapBody;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MapBody) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32_f32__int
#define FL_TYPE_fl_fn_f32_f32_f32__int
typedef struct { int32_t (*fn)(void *ctx, float, float, float); void *ctx; } fl_fn_f32_f32_f32__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32_f32__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_MapDot
#define FL_TYPE_fl_arr_MapDot
typedef struct { MapDot *ptr; int64_t len; } fl_arr_MapDot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MapDot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int__int
#define FL_TYPE_fl_fn_int_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_PlaytestMover
#define FL_TYPE_fl_arr_PlaytestMover
typedef struct { PlaytestMover *ptr; int64_t len; } fl_arr_PlaytestMover;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlaytestMover) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlaytestStuck
#define FL_TYPE_fl_arr_PlaytestStuck
typedef struct { PlaytestStuck *ptr; int64_t len; } fl_arr_PlaytestStuck;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlaytestStuck) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlaceBucket
#define FL_TYPE_fl_arr_PlaceBucket
typedef struct { PlaceBucket *ptr; int64_t len; } fl_arr_PlaceBucket;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlaceBucket) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlaceTrip
#define FL_TYPE_fl_arr_PlaceTrip
typedef struct { PlaceTrip *ptr; int64_t len; } fl_arr_PlaceTrip;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlaceTrip) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlaceBot
#define FL_TYPE_fl_arr_PlaceBot
typedef struct { PlaceBot *ptr; int64_t len; } fl_arr_PlaceBot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlaceBot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenMark
#define FL_TYPE_fl_arr_ScreenMark
typedef struct { ScreenMark *ptr; int64_t len; } fl_arr_ScreenMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenMark) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenHand
#define FL_TYPE_fl_arr_ScreenHand
typedef struct { ScreenHand *ptr; int64_t len; } fl_arr_ScreenHand;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenHand) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenZone
#define FL_TYPE_fl_arr_ScreenZone
typedef struct { ScreenZone *ptr; int64_t len; } fl_arr_ScreenZone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenZone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenEvent
#define FL_TYPE_fl_arr_ScreenEvent
typedef struct { ScreenEvent *ptr; int64_t len; } fl_arr_ScreenEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenPanel
#define FL_TYPE_fl_arr_ScreenPanel
typedef struct { ScreenPanel *ptr; int64_t len; } fl_arr_ScreenPanel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenPanel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenWall
#define FL_TYPE_fl_arr_ScreenWall
typedef struct { ScreenWall *ptr; int64_t len; } fl_arr_ScreenWall;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenWall) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenFeel
#define FL_TYPE_fl_arr_ScreenFeel
typedef struct { ScreenFeel *ptr; int64_t len; } fl_arr_ScreenFeel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenFeel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TouchSpot
#define FL_TYPE_fl_arr_TouchSpot
typedef struct { TouchSpot *ptr; int64_t len; } fl_arr_TouchSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TouchSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_Fix_Fix__Fix
#define FL_TYPE_fl_fn_Fix_Fix__Fix
typedef struct { Fix (*fn)(void *ctx, Fix, Fix); void *ctx; } fl_fn_Fix_Fix__Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Fix_Fix__Fix) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_Float_Float__Float
#define FL_TYPE_fl_fn_Float_Float__Float
typedef struct { Float (*fn)(void *ctx, Float, Float); void *ctx; } fl_fn_Float_Float__Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Float_Float__Float) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32__f32
#define FL_TYPE_fl_fn_f32_f32__f32
typedef struct { float (*fn)(void *ctx, float, float); void *ctx; } fl_fn_f32_f32__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_f32_f32_f32__int
#define FL_TYPE_fl_fn_int_f32_f32_f32__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, float, float, float); void *ctx; } fl_fn_int_f32_f32_f32__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_f32_f32_f32__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__f32
#define FL_TYPE_fl_fn_int__f32
typedef struct { float (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_Fix__void
#define FL_TYPE_fl_fn_Fix__void
typedef struct { void (*fn)(void *ctx, Fix); void *ctx; } fl_fn_Fix__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Fix__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_Float__void
#define FL_TYPE_fl_fn_Float__void
typedef struct { void (*fn)(void *ctx, Float); void *ctx; } fl_fn_Float__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Float__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_spatial_Item
#define FL_TYPE_fl_arr_spatial_Item
typedef struct { spatial_Item *ptr; int64_t len; } fl_arr_spatial_Item;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_spatial_Item) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_kd_Vec
#define FL_TYPE_fl_arr_kd_Vec
typedef struct { kd_Vec *ptr; int64_t len; } fl_arr_kd_Vec;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_kd_Vec) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Neighbor
#define FL_TYPE_fl_arr_Neighbor
typedef struct { Neighbor *ptr; int64_t len; } fl_arr_Neighbor;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Neighbor) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Contact
#define FL_TYPE_fl_arr_Contact
typedef struct { Contact *ptr; int64_t len; } fl_arr_Contact;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Contact) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mover
#define FL_TYPE_fl_arr_Mover
typedef struct { Mover *ptr; int64_t len; } fl_arr_Mover;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mover) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PackHead
#define FL_TYPE_fl_arr_PackHead
typedef struct { PackHead *ptr; int64_t len; } fl_arr_PackHead;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PackHead) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PackEntry
#define FL_TYPE_fl_arr_PackEntry
typedef struct { PackEntry *ptr; int64_t len; } fl_arr_PackEntry;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PackEntry) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PackChunk
#define FL_TYPE_fl_arr_PackChunk
typedef struct { PackChunk *ptr; int64_t len; } fl_arr_PackChunk;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PackChunk) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PackBlob
#define FL_TYPE_fl_arr_PackBlob
typedef struct { PackBlob *ptr; int64_t len; } fl_arr_PackBlob;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PackBlob) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RayNode
#define FL_TYPE_fl_arr_RayNode
typedef struct { RayNode *ptr; int64_t len; } fl_arr_RayNode;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RayNode) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RayTri
#define FL_TYPE_fl_arr_RayTri
typedef struct { RayTri *ptr; int64_t len; } fl_arr_RayTri;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RayTri) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BakeTri
#define FL_TYPE_fl_arr_BakeTri
typedef struct { BakeTri *ptr; int64_t len; } fl_arr_BakeTri;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BakeTri) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vectors_Vec
#define FL_TYPE_fl_arr_vectors_Vec
typedef struct { vectors_Vec *ptr; int64_t len; } fl_arr_vectors_Vec;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vectors_Vec) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Uv
#define FL_TYPE_fl_arr_Uv
typedef struct { Uv *ptr; int64_t len; } fl_arr_Uv;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Uv) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u16
#define FL_TYPE_fl_arr_u16
typedef struct { uint16_t *ptr; int64_t len; } fl_arr_u16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BakeRegion
#define FL_TYPE_fl_arr_BakeRegion
typedef struct { BakeRegion *ptr; int64_t len; } fl_arr_BakeRegion;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BakeRegion) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BakeTexel
#define FL_TYPE_fl_arr_BakeTexel
typedef struct { BakeTexel *ptr; int64_t len; } fl_arr_BakeTexel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BakeTexel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BakeWork
#define FL_TYPE_fl_arr_BakeWork
typedef struct { BakeWork *ptr; int64_t len; } fl_arr_BakeWork;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BakeWork) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BakeMatter
#define FL_TYPE_fl_arr_BakeMatter
typedef struct { BakeMatter *ptr; int64_t len; } fl_arr_BakeMatter;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BakeMatter) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BakeLamp
#define FL_TYPE_fl_arr_BakeLamp
typedef struct { BakeLamp *ptr; int64_t len; } fl_arr_BakeLamp;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BakeLamp) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BakeLit
#define FL_TYPE_fl_arr_BakeLit
typedef struct { BakeLit *ptr; int64_t len; } fl_arr_BakeLit;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BakeLit) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_i8
#define FL_TYPE_fl_arr_i8
typedef struct { int8_t *ptr; int64_t len; } fl_arr_i8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_msgpack_Item
#define FL_TYPE_fl_arr_msgpack_Item
typedef struct { msgpack_Item *ptr; int64_t len; } fl_arr_msgpack_Item;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_msgpack_Item) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GroundFloor
#define FL_TYPE_fl_arr_GroundFloor
typedef struct { GroundFloor *ptr; int64_t len; } fl_arr_GroundFloor;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GroundFloor) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Triangle
#define FL_TYPE_fl_arr_Triangle
typedef struct { Triangle *ptr; int64_t len; } fl_arr_Triangle;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Triangle) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ground_Box
#define FL_TYPE_fl_arr_ground_Box
typedef struct { ground_Box *ptr; int64_t len; } fl_arr_ground_Box;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ground_Box) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BreakCorner
#define FL_TYPE_fl_arr_BreakCorner
typedef struct { BreakCorner *ptr; int64_t len; } fl_arr_BreakCorner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BreakCorner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_BreakPiece__void
#define FL_TYPE_fl_fn_BreakPiece__void
typedef struct { void (*fn)(void *ctx, BreakPiece); void *ctx; } fl_fn_BreakPiece__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_BreakPiece__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int_int_int__void
#define FL_TYPE_fl_fn_int_int_int_int__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t, int32_t, int32_t); void *ctx; } fl_fn_int_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int__void
#define FL_TYPE_fl_fn_int_int__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_PageSlot
#define FL_TYPE_fl_arr_PageSlot
typedef struct { PageSlot *ptr; int64_t len; } fl_arr_PageSlot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PageSlot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Request
#define FL_TYPE_fl_arr_Request
typedef struct { Request *ptr; int64_t len; } fl_arr_Request;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Request) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Region
#define FL_TYPE_fl_arr_Region
typedef struct { Region *ptr; int64_t len; } fl_arr_Region;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Region) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_long__bool
#define FL_TYPE_fl_fn_long__bool
typedef struct { bool (*fn)(void *ctx, int64_t); void *ctx; } fl_fn_long__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_i16
#define FL_TYPE_fl_arr_i16
typedef struct { int16_t *ptr; int64_t len; } fl_arr_i16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Layer
#define FL_TYPE_fl_arr_Layer
typedef struct { Layer *ptr; int64_t len; } fl_arr_Layer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Layer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Instrument
#define FL_TYPE_fl_arr_Instrument
typedef struct { Instrument *ptr; int64_t len; } fl_arr_Instrument;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Instrument) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Note
#define FL_TYPE_fl_arr_Note
typedef struct { Note *ptr; int64_t len; } fl_arr_Note;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Note) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Numbers
#define FL_TYPE_fl_arr_Numbers
typedef struct { Numbers *ptr; int64_t len; } fl_arr_Numbers;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Numbers) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StemSize
#define FL_TYPE_fl_arr_StemSize
typedef struct { StemSize *ptr; int64_t len; } fl_arr_StemSize;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StemSize) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Bin
#define FL_TYPE_fl_arr_Bin
typedef struct { Bin *ptr; int64_t len; } fl_arr_Bin;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Bin) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Quiet
#define FL_TYPE_fl_arr_Quiet
typedef struct { Quiet *ptr; int64_t len; } fl_arr_Quiet;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Quiet) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Chain
#define FL_TYPE_fl_arr_Chain
typedef struct { Chain *ptr; int64_t len; } fl_arr_Chain;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Chain) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PacketHead
#define FL_TYPE_fl_arr_PacketHead
typedef struct { PacketHead *ptr; int64_t len; } fl_arr_PacketHead;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PacketHead) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_JitterBuffer
#define FL_TYPE_fl_arr_JitterBuffer
typedef struct { JitterBuffer *ptr; int64_t len; } fl_arr_JitterBuffer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_JitterBuffer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_JitterSlot
#define FL_TYPE_fl_arr_JitterSlot
typedef struct { JitterSlot *ptr; int64_t len; } fl_arr_JitterSlot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_JitterSlot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_JitterCounts
#define FL_TYPE_fl_arr_JitterCounts
typedef struct { JitterCounts *ptr; int64_t len; } fl_arr_JitterCounts;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_JitterCounts) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RelayRules
#define FL_TYPE_fl_arr_RelayRules
typedef struct { RelayRules *ptr; int64_t len; } fl_arr_RelayRules;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RelayRules) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RelayMember
#define FL_TYPE_fl_arr_RelayMember
typedef struct { RelayMember *ptr; int64_t len; } fl_arr_RelayMember;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RelayMember) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RelayTraffic
#define FL_TYPE_fl_arr_RelayTraffic
typedef struct { RelayTraffic *ptr; int64_t len; } fl_arr_RelayTraffic;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RelayTraffic) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CodedPicture
#define FL_TYPE_fl_arr_CodedPicture
typedef struct { CodedPicture *ptr; int64_t len; } fl_arr_CodedPicture;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CodedPicture) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AacSound
#define FL_TYPE_fl_arr_AacSound
typedef struct { AacSound *ptr; int64_t len; } fl_arr_AacSound;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AacSound) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MovieHead
#define FL_TYPE_fl_arr_MovieHead
typedef struct { MovieHead *ptr; int64_t len; } fl_arr_MovieHead;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MovieHead) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MovieTrack
#define FL_TYPE_fl_arr_MovieTrack
typedef struct { MovieTrack *ptr; int64_t len; } fl_arr_MovieTrack;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MovieTrack) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MovieSample
#define FL_TYPE_fl_arr_MovieSample
typedef struct { MovieSample *ptr; int64_t len; } fl_arr_MovieSample;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MovieSample) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MovieOut
#define FL_TYPE_fl_arr_MovieOut
typedef struct { MovieOut *ptr; int64_t len; } fl_arr_MovieOut;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MovieOut) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MovieWritten
#define FL_TYPE_fl_arr_MovieWritten
typedef struct { MovieWritten *ptr; int64_t len; } fl_arr_MovieWritten;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MovieWritten) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_NetLink
#define FL_TYPE_fl_arr_NetLink
typedef struct { NetLink *ptr; int64_t len; } fl_arr_NetLink;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_NetLink) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_NetPiece
#define FL_TYPE_fl_arr_NetPiece
typedef struct { NetPiece *ptr; int64_t len; } fl_arr_NetPiece;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_NetPiece) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_NetPart
#define FL_TYPE_fl_arr_NetPart
typedef struct { NetPart *ptr; int64_t len; } fl_arr_NetPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_NetPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_NetRound
#define FL_TYPE_fl_arr_NetRound
typedef struct { NetRound *ptr; int64_t len; } fl_arr_NetRound;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_NetRound) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_NetLatest
#define FL_TYPE_fl_arr_NetLatest
typedef struct { NetLatest *ptr; int64_t len; } fl_arr_NetLatest;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_NetLatest) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WebFrame
#define FL_TYPE_fl_arr_WebFrame
typedef struct { WebFrame *ptr; int64_t len; } fl_arr_WebFrame;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WebFrame) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WebReading
#define FL_TYPE_fl_arr_WebReading
typedef struct { WebReading *ptr; int64_t len; } fl_arr_WebReading;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WebReading) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ContactModel
#define FL_TYPE_fl_arr_ContactModel
typedef struct { ContactModel *ptr; int64_t len; } fl_arr_ContactModel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ContactModel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ContactStuff
#define FL_TYPE_fl_arr_ContactStuff
typedef struct { ContactStuff *ptr; int64_t len; } fl_arr_ContactStuff;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ContactStuff) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ContactBody
#define FL_TYPE_fl_arr_ContactBody
typedef struct { ContactBody *ptr; int64_t len; } fl_arr_ContactBody;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ContactBody) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ContactRub
#define FL_TYPE_fl_arr_ContactRub
typedef struct { ContactRub *ptr; int64_t len; } fl_arr_ContactRub;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ContactRub) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpeechPhone
#define FL_TYPE_fl_arr_SpeechPhone
typedef struct { SpeechPhone *ptr; int64_t len; } fl_arr_SpeechPhone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpeechPhone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpeechWord
#define FL_TYPE_fl_arr_SpeechWord
typedef struct { SpeechWord *ptr; int64_t len; } fl_arr_SpeechWord;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpeechWord) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpeechMade
#define FL_TYPE_fl_arr_SpeechMade
typedef struct { SpeechMade *ptr; int64_t len; } fl_arr_SpeechMade;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpeechMade) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpeechMouth
#define FL_TYPE_fl_arr_SpeechMouth
typedef struct { SpeechMouth *ptr; int64_t len; } fl_arr_SpeechMouth;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpeechMouth) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SecureWindow
#define FL_TYPE_fl_arr_SecureWindow
typedef struct { SecureWindow *ptr; int64_t len; } fl_arr_SecureWindow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SecureWindow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u64
#define FL_TYPE_fl_arr_u64
typedef struct { uint64_t *ptr; int64_t len; } fl_arr_u64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AirChance
#define FL_TYPE_fl_arr_AirChance
typedef struct { AirChance *ptr; int64_t len; } fl_arr_AirChance;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AirChance) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaDef
#define FL_TYPE_fl_arr_ReplicaDef
typedef struct { ReplicaDef *ptr; int64_t len; } fl_arr_ReplicaDef;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaDef) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaField
#define FL_TYPE_fl_arr_ReplicaField
typedef struct { ReplicaField *ptr; int64_t len; } fl_arr_ReplicaField;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaField) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaValue
#define FL_TYPE_fl_arr_ReplicaValue
typedef struct { ReplicaValue *ptr; int64_t len; } fl_arr_ReplicaValue;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaValue) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaThing
#define FL_TYPE_fl_arr_ReplicaThing
typedef struct { ReplicaThing *ptr; int64_t len; } fl_arr_ReplicaThing;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaThing) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaClass
#define FL_TYPE_fl_arr_ReplicaClass
typedef struct { ReplicaClass *ptr; int64_t len; } fl_arr_ReplicaClass;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaClass) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaSpot
#define FL_TYPE_fl_arr_ReplicaSpot
typedef struct { ReplicaSpot *ptr; int64_t len; } fl_arr_ReplicaSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaSight
#define FL_TYPE_fl_arr_ReplicaSight
typedef struct { ReplicaSight *ptr; int64_t len; } fl_arr_ReplicaSight;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaSight) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaTrack
#define FL_TYPE_fl_arr_ReplicaTrack
typedef struct { ReplicaTrack *ptr; int64_t len; } fl_arr_ReplicaTrack;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaTrack) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaPeer
#define FL_TYPE_fl_arr_ReplicaPeer
typedef struct { ReplicaPeer *ptr; int64_t len; } fl_arr_ReplicaPeer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaPeer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaSent
#define FL_TYPE_fl_arr_ReplicaSent
typedef struct { ReplicaSent *ptr; int64_t len; } fl_arr_ReplicaSent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaSent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaTurn
#define FL_TYPE_fl_arr_ReplicaTurn
typedef struct { ReplicaTurn *ptr; int64_t len; } fl_arr_ReplicaTurn;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaTurn) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaPick
#define FL_TYPE_fl_arr_ReplicaPick
typedef struct { ReplicaPick *ptr; int64_t len; } fl_arr_ReplicaPick;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaPick) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaRank
#define FL_TYPE_fl_arr_ReplicaRank
typedef struct { ReplicaRank *ptr; int64_t len; } fl_arr_ReplicaRank;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaRank) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaEvent
#define FL_TYPE_fl_arr_ReplicaEvent
typedef struct { ReplicaEvent *ptr; int64_t len; } fl_arr_ReplicaEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaMade
#define FL_TYPE_fl_arr_ReplicaMade
typedef struct { ReplicaMade *ptr; int64_t len; } fl_arr_ReplicaMade;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaMade) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaKnown
#define FL_TYPE_fl_arr_ReplicaKnown
typedef struct { ReplicaKnown *ptr; int64_t len; } fl_arr_ReplicaKnown;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaKnown) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaHeld
#define FL_TYPE_fl_arr_ReplicaHeld
typedef struct { ReplicaHeld *ptr; int64_t len; } fl_arr_ReplicaHeld;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaHeld) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaEntry
#define FL_TYPE_fl_arr_ReplicaEntry
typedef struct { ReplicaEntry *ptr; int64_t len; } fl_arr_ReplicaEntry;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaEntry) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ReplicaClock
#define FL_TYPE_fl_arr_ReplicaClock
typedef struct { ReplicaClock *ptr; int64_t len; } fl_arr_ReplicaClock;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplicaClock) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_DesyncPart
#define FL_TYPE_fl_arr_DesyncPart
typedef struct { DesyncPart *ptr; int64_t len; } fl_arr_DesyncPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DesyncPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_DesyncLabel
#define FL_TYPE_fl_arr_DesyncLabel
typedef struct { DesyncLabel *ptr; int64_t len; } fl_arr_DesyncLabel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DesyncLabel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_DesyncValue
#define FL_TYPE_fl_arr_DesyncValue
typedef struct { DesyncValue *ptr; int64_t len; } fl_arr_DesyncValue;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DesyncValue) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_DesyncFound
#define FL_TYPE_fl_arr_DesyncFound
typedef struct { DesyncFound *ptr; int64_t len; } fl_arr_DesyncFound;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DesyncFound) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShownOffset
#define FL_TYPE_fl_arr_ShownOffset
typedef struct { ShownOffset *ptr; int64_t len; } fl_arr_ShownOffset;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShownOffset) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MixState
#define FL_TYPE_fl_arr_MixState
typedef struct { MixState *ptr; int64_t len; } fl_arr_MixState;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MixState) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MixVoice
#define FL_TYPE_fl_arr_MixVoice
typedef struct { MixVoice *ptr; int64_t len; } fl_arr_MixVoice;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MixVoice) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MixGroup
#define FL_TYPE_fl_arr_MixGroup
typedef struct { MixGroup *ptr; int64_t len; } fl_arr_MixGroup;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MixGroup) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MixMusic
#define FL_TYPE_fl_arr_MixMusic
typedef struct { MixMusic *ptr; int64_t len; } fl_arr_MixMusic;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MixMusic) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MixTrack
#define FL_TYPE_fl_arr_MixTrack
typedef struct { MixTrack *ptr; int64_t len; } fl_arr_MixTrack;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MixTrack) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MixLayer
#define FL_TYPE_fl_arr_MixLayer
typedef struct { MixLayer *ptr; int64_t len; } fl_arr_MixLayer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MixLayer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MixEcho
#define FL_TYPE_fl_arr_MixEcho
typedef struct { MixEcho *ptr; int64_t len; } fl_arr_MixEcho;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MixEcho) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HapKey
#define FL_TYPE_fl_arr_HapKey
typedef struct { HapKey *ptr; int64_t len; } fl_arr_HapKey;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HapKey) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HapRule
#define FL_TYPE_fl_arr_HapRule
typedef struct { HapRule *ptr; int64_t len; } fl_arr_HapRule;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HapRule) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HapVoice
#define FL_TYPE_fl_arr_HapVoice
typedef struct { HapVoice *ptr; int64_t len; } fl_arr_HapVoice;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HapVoice) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HapChannel
#define FL_TYPE_fl_arr_HapChannel
typedef struct { HapChannel *ptr; int64_t len; } fl_arr_HapChannel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HapChannel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HapState
#define FL_TYPE_fl_arr_HapState
typedef struct { HapState *ptr; int64_t len; } fl_arr_HapState;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HapState) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HapWheel
#define FL_TYPE_fl_arr_HapWheel
typedef struct { HapWheel *ptr; int64_t len; } fl_arr_HapWheel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HapWheel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HapBody
#define FL_TYPE_fl_arr_HapBody
typedef struct { HapBody *ptr; int64_t len; } fl_arr_HapBody;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HapBody) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HapWish
#define FL_TYPE_fl_arr_HapWish
typedef struct { HapWish *ptr; int64_t len; } fl_arr_HapWish;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HapWish) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_InputModifier
#define FL_TYPE_fl_arr_InputModifier
typedef struct { InputModifier *ptr; int64_t len; } fl_arr_InputModifier;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_InputModifier) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_InputAction
#define FL_TYPE_fl_arr_InputAction
typedef struct { InputAction *ptr; int64_t len; } fl_arr_InputAction;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_InputAction) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_InputContext
#define FL_TYPE_fl_arr_InputContext
typedef struct { InputContext *ptr; int64_t len; } fl_arr_InputContext;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_InputContext) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_InputBinding
#define FL_TYPE_fl_arr_InputBinding
typedef struct { InputBinding *ptr; int64_t len; } fl_arr_InputBinding;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_InputBinding) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_InputTrigger
#define FL_TYPE_fl_arr_InputTrigger
typedef struct { InputTrigger *ptr; int64_t len; } fl_arr_InputTrigger;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_InputTrigger) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_InputControl
#define FL_TYPE_fl_arr_InputControl
typedef struct { InputControl *ptr; int64_t len; } fl_arr_InputControl;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_InputControl) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_InputRun
#define FL_TYPE_fl_arr_InputRun
typedef struct { InputRun *ptr; int64_t len; } fl_arr_InputRun;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_InputRun) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_InputState
#define FL_TYPE_fl_arr_InputState
typedef struct { InputState *ptr; int64_t len; } fl_arr_InputState;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_InputState) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_InputEvent
#define FL_TYPE_fl_arr_InputEvent
typedef struct { InputEvent *ptr; int64_t len; } fl_arr_InputEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_InputEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TouchFinger
#define FL_TYPE_fl_arr_TouchFinger
typedef struct { TouchFinger *ptr; int64_t len; } fl_arr_TouchFinger;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TouchFinger) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TouchPair
#define FL_TYPE_fl_arr_TouchPair
typedef struct { TouchPair *ptr; int64_t len; } fl_arr_TouchPair;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TouchPair) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ChoiceSound
#define FL_TYPE_fl_arr_ChoiceSound
typedef struct { ChoiceSound *ptr; int64_t len; } fl_arr_ChoiceSound;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ChoiceSound) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ChoiceMix
#define FL_TYPE_fl_arr_ChoiceMix
typedef struct { ChoiceMix *ptr; int64_t len; } fl_arr_ChoiceMix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ChoiceMix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_XrStand
#define FL_TYPE_fl_arr_XrStand
typedef struct { XrStand *ptr; int64_t len; } fl_arr_XrStand;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_XrStand) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigDrive
#define FL_TYPE_fl_arr_RigDrive
typedef struct { RigDrive *ptr; int64_t len; } fl_arr_RigDrive;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigDrive) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_XrSample
#define FL_TYPE_fl_arr_XrSample
typedef struct { XrSample *ptr; int64_t len; } fl_arr_XrSample;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_XrSample) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PanelHand
#define FL_TYPE_fl_arr_PanelHand
typedef struct { PanelHand *ptr; int64_t len; } fl_arr_PanelHand;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PanelHand) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PanelFrame
#define FL_TYPE_fl_arr_PanelFrame
typedef struct { PanelFrame *ptr; int64_t len; } fl_arr_PanelFrame;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PanelFrame) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PanelEvent
#define FL_TYPE_fl_arr_PanelEvent
typedef struct { PanelEvent *ptr; int64_t len; } fl_arr_PanelEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PanelEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ArSheet
#define FL_TYPE_fl_arr_ArSheet
typedef struct { ArSheet *ptr; int64_t len; } fl_arr_ArSheet;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ArSheet) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ArTouch
#define FL_TYPE_fl_arr_ArTouch
typedef struct { ArTouch *ptr; int64_t len; } fl_arr_ArTouch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ArTouch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ArPin
#define FL_TYPE_fl_arr_ArPin
typedef struct { ArPin *ptr; int64_t len; } fl_arr_ArPin;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ArPin) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_XrKnot
#define FL_TYPE_fl_arr_XrKnot
typedef struct { XrKnot *ptr; int64_t len; } fl_arr_XrKnot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_XrKnot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenRay
#define FL_TYPE_fl_arr_ScreenRay
typedef struct { ScreenRay *ptr; int64_t len; } fl_arr_ScreenRay;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenRay) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WebView
#define FL_TYPE_fl_arr_WebView
typedef struct { WebView *ptr; int64_t len; } fl_arr_WebView;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WebView) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlugPart
#define FL_TYPE_fl_arr_PlugPart
typedef struct { PlugPart *ptr; int64_t len; } fl_arr_PlugPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlugPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HeldTouch
#define FL_TYPE_fl_arr_HeldTouch
typedef struct { HeldTouch *ptr; int64_t len; } fl_arr_HeldTouch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeldTouch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SimHeadset
#define FL_TYPE_fl_arr_SimHeadset
typedef struct { SimHeadset *ptr; int64_t len; } fl_arr_SimHeadset;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SimHeadset) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CameraWay
#define FL_TYPE_fl_arr_CameraWay
typedef struct { CameraWay *ptr; int64_t len; } fl_arr_CameraWay;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CameraWay) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ClipPicture
#define FL_TYPE_fl_arr_ClipPicture
typedef struct { ClipPicture *ptr; int64_t len; } fl_arr_ClipPicture;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ClipPicture) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ClipSound
#define FL_TYPE_fl_arr_ClipSound
typedef struct { ClipSound *ptr; int64_t len; } fl_arr_ClipSound;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ClipSound) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ClipEntry
#define FL_TYPE_fl_arr_ClipEntry
typedef struct { ClipEntry *ptr; int64_t len; } fl_arr_ClipEntry;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ClipEntry) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HeadTable
#define FL_TYPE_fl_arr_HeadTable
typedef struct { HeadTable *ptr; int64_t len; } fl_arr_HeadTable;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeadTable) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HeadKept
#define FL_TYPE_fl_arr_HeadKept
typedef struct { HeadKept *ptr; int64_t len; } fl_arr_HeadKept;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeadKept) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LinkState
#define FL_TYPE_fl_arr_LinkState
typedef struct { LinkState *ptr; int64_t len; } fl_arr_LinkState;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LinkState) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LinkStream
#define FL_TYPE_fl_arr_LinkStream
typedef struct { LinkStream *ptr; int64_t len; } fl_arr_LinkStream;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LinkStream) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LinkCut
#define FL_TYPE_fl_arr_LinkCut
typedef struct { LinkCut *ptr; int64_t len; } fl_arr_LinkCut;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LinkCut) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HeadLine
#define FL_TYPE_fl_arr_HeadLine
typedef struct { HeadLine *ptr; int64_t len; } fl_arr_HeadLine;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeadLine) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Piece
#define FL_TYPE_fl_arr_Piece
typedef struct { Piece *ptr; int64_t len; } fl_arr_Piece;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Piece) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HttpRead
#define FL_TYPE_fl_arr_HttpRead
typedef struct { HttpRead *ptr; int64_t len; } fl_arr_HttpRead;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HttpRead) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HttpTake
#define FL_TYPE_fl_arr_HttpTake
typedef struct { HttpTake *ptr; int64_t len; } fl_arr_HttpTake;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HttpTake) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ChatVolume
#define FL_TYPE_fl_arr_ChatVolume
typedef struct { ChatVolume *ptr; int64_t len; } fl_arr_ChatVolume;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ChatVolume) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ChatSettings
#define FL_TYPE_fl_arr_ChatSettings
typedef struct { ChatSettings *ptr; int64_t len; } fl_arr_ChatSettings;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ChatSettings) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityThing
#define FL_TYPE_fl_arr_CityThing
typedef struct { CityThing *ptr; int64_t len; } fl_arr_CityThing;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityThing) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityBook
#define FL_TYPE_fl_arr_CityBook
typedef struct { CityBook *ptr; int64_t len; } fl_arr_CityBook;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityBook) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityState
#define FL_TYPE_fl_arr_CityState
typedef struct { CityState *ptr; int64_t len; } fl_arr_CityState;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityState) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityTold
#define FL_TYPE_fl_arr_CityTold
typedef struct { CityTold *ptr; int64_t len; } fl_arr_CityTold;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityTold) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityShot
#define FL_TYPE_fl_arr_CityShot
typedef struct { CityShot *ptr; int64_t len; } fl_arr_CityShot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityShot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityEye
#define FL_TYPE_fl_arr_CityEye
typedef struct { CityEye *ptr; int64_t len; } fl_arr_CityEye;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityEye) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityNews
#define FL_TYPE_fl_arr_CityNews
typedef struct { CityNews *ptr; int64_t len; } fl_arr_CityNews;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityNews) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityPremise
#define FL_TYPE_fl_arr_CityPremise
typedef struct { CityPremise *ptr; int64_t len; } fl_arr_CityPremise;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityPremise) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityUnit
#define FL_TYPE_fl_arr_CityUnit
typedef struct { CityUnit *ptr; int64_t len; } fl_arr_CityUnit;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityUnit) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityFlying
#define FL_TYPE_fl_arr_CityFlying
typedef struct { CityFlying *ptr; int64_t len; } fl_arr_CityFlying;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityFlying) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityHero
#define FL_TYPE_fl_arr_CityHero
typedef struct { CityHero *ptr; int64_t len; } fl_arr_CityHero;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityHero) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityStick
#define FL_TYPE_fl_arr_CityStick
typedef struct { CityStick *ptr; int64_t len; } fl_arr_CityStick;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityStick) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_QueueGuest
#define FL_TYPE_fl_arr_QueueGuest
typedef struct { QueueGuest *ptr; int64_t len; } fl_arr_QueueGuest;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_QueueGuest) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_EloRow
#define FL_TYPE_fl_arr_EloRow
typedef struct { EloRow *ptr; int64_t len; } fl_arr_EloRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_EloRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_EloSeat
#define FL_TYPE_fl_arr_EloSeat
typedef struct { EloSeat *ptr; int64_t len; } fl_arr_EloSeat;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_EloSeat) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BangHit
#define FL_TYPE_fl_arr_BangHit
typedef struct { BangHit *ptr; int64_t len; } fl_arr_BangHit;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BangHit) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RubBody
#define FL_TYPE_fl_arr_RubBody
typedef struct { RubBody *ptr; int64_t len; } fl_arr_RubBody;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RubBody) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RubTouch
#define FL_TYPE_fl_arr_RubTouch
typedef struct { RubTouch *ptr; int64_t len; } fl_arr_RubTouch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RubTouch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RubFound
#define FL_TYPE_fl_arr_RubFound
typedef struct { RubFound *ptr; int64_t len; } fl_arr_RubFound;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RubFound) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_NeuralId
#define FL_TYPE_fl_arr_NeuralId
typedef struct { NeuralId *ptr; int64_t len; } fl_arr_NeuralId;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_NeuralId) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_VoiceLetter
#define FL_TYPE_fl_arr_VoiceLetter
typedef struct { VoiceLetter *ptr; int64_t len; } fl_arr_VoiceLetter;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_VoiceLetter) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_VoiceSymbol
#define FL_TYPE_fl_arr_VoiceSymbol
typedef struct { VoiceSymbol *ptr; int64_t len; } fl_arr_VoiceSymbol;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_VoiceSymbol) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_VoiceTime
#define FL_TYPE_fl_arr_VoiceTime
typedef struct { VoiceTime *ptr; int64_t len; } fl_arr_VoiceTime;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_VoiceTime) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_DraftVertex
#define FL_TYPE_fl_arr_DraftVertex
typedef struct { DraftVertex *ptr; int64_t len; } fl_arr_DraftVertex;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DraftVertex) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_bool__int
#define FL_TYPE_fl_fn_str_bool__int
typedef struct { int32_t (*fn)(void *ctx, fl_str, bool); void *ctx; } fl_fn_str_bool__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_bool__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str__int
#define FL_TYPE_fl_fn_str_str__int
typedef struct { int32_t (*fn)(void *ctx, fl_str, fl_str); void *ctx; } fl_fn_str_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__bool
#define FL_TYPE_fl_fn_str__bool
typedef struct { bool (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__str
#define FL_TYPE_fl_fn_void__str
typedef struct { fl_str (*fn)(void *ctx); void *ctx; } fl_fn_void__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__str
#define FL_TYPE_fl_fn_int__str
typedef struct { fl_str (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str__void
#define FL_TYPE_fl_fn_int_str__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_int_bool_str__int
#define FL_TYPE_fl_fn_str_int_bool_str__int
typedef struct { int32_t (*fn)(void *ctx, fl_str, int32_t, bool, fl_str); void *ctx; } fl_fn_str_int_bool_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int_bool_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str_str__void
#define FL_TYPE_fl_fn_int_str_str__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str, fl_str); void *ctx; } fl_fn_int_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftTexture_str_str_str__int
#define FL_TYPE_fl_fn_DraftTexture_str_str_str__int
typedef struct { int32_t (*fn)(void *ctx, DraftTexture, fl_str, fl_str, fl_str); void *ctx; } fl_fn_DraftTexture_str_str_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftTexture_str_str_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_int__void
#define FL_TYPE_fl_fn_str_int__void
typedef struct { void (*fn)(void *ctx, fl_str, int32_t); void *ctx; } fl_fn_str_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_DraftMaterial_str_str_str__int
#define FL_TYPE_fl_fn_int_DraftMaterial_str_str_str__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, DraftMaterial, fl_str, fl_str, fl_str); void *ctx; } fl_fn_int_DraftMaterial_str_str_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_DraftMaterial_str_str_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftCorners__void
#define FL_TYPE_fl_fn_DraftCorners__void
typedef struct { void (*fn)(void *ctx, DraftCorners); void *ctx; } fl_fn_DraftCorners__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftCorners__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftPart__void
#define FL_TYPE_fl_fn_DraftPart__void
typedef struct { void (*fn)(void *ctx, DraftPart); void *ctx; } fl_fn_DraftPart__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftPart__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__void
#define FL_TYPE_fl_fn_int__void
typedef struct { void (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftNode_str__void
#define FL_TYPE_fl_fn_DraftNode_str__void
typedef struct { void (*fn)(void *ctx, DraftNode, fl_str); void *ctx; } fl_fn_DraftNode_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftNode_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftMaterial_str__void
#define FL_TYPE_fl_fn_DraftMaterial_str__void
typedef struct { void (*fn)(void *ctx, DraftMaterial, fl_str); void *ctx; } fl_fn_DraftMaterial_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftMaterial_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftJoint__void
#define FL_TYPE_fl_fn_DraftJoint__void
typedef struct { void (*fn)(void *ctx, DraftJoint); void *ctx; } fl_fn_DraftJoint__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftJoint__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32_str__void
#define FL_TYPE_fl_fn_f32_str__void
typedef struct { void (*fn)(void *ctx, float, fl_str); void *ctx; } fl_fn_f32_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftChannel__void
#define FL_TYPE_fl_fn_DraftChannel__void
typedef struct { void (*fn)(void *ctx, DraftChannel); void *ctx; } fl_fn_DraftChannel__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftChannel__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32__void
#define FL_TYPE_fl_fn_f32__void
typedef struct { void (*fn)(void *ctx, float); void *ctx; } fl_fn_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_More_str__void
#define FL_TYPE_fl_fn_More_str__void
typedef struct { void (*fn)(void *ctx, More, fl_str); void *ctx; } fl_fn_More_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_More_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_GrainPatch
#define FL_TYPE_fl_arr_GrainPatch
typedef struct { GrainPatch *ptr; int64_t len; } fl_arr_GrainPatch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GrainPatch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GrainChoice
#define FL_TYPE_fl_arr_GrainChoice
typedef struct { GrainChoice *ptr; int64_t len; } fl_arr_GrainChoice;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GrainChoice) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SurfaceCell
#define FL_TYPE_fl_arr_SurfaceCell
typedef struct { SurfaceCell *ptr; int64_t len; } fl_arr_SurfaceCell;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SurfaceCell) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Grain
#define FL_TYPE_fl_arr_Grain
typedef struct { Grain *ptr; int64_t len; } fl_arr_Grain;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Grain) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Row
#define FL_TYPE_fl_arr_Row
typedef struct { Row *ptr; int64_t len; } fl_arr_Row;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Row) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_mat4
#define FL_TYPE_fl_arr_mat4
typedef struct { mat4 *ptr; int64_t len; } fl_arr_mat4;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_mat4) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlayLayer
#define FL_TYPE_fl_arr_PlayLayer
typedef struct { PlayLayer *ptr; int64_t len; } fl_arr_PlayLayer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlayLayer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlayExtra
#define FL_TYPE_fl_arr_PlayExtra
typedef struct { PlayExtra *ptr; int64_t len; } fl_arr_PlayExtra;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlayExtra) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlayStep
#define FL_TYPE_fl_arr_PlayStep
typedef struct { PlayStep *ptr; int64_t len; } fl_arr_PlayStep;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlayStep) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PoseRule
#define FL_TYPE_fl_arr_PoseRule
typedef struct { PoseRule *ptr; int64_t len; } fl_arr_PoseRule;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PoseRule) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PoseRuleState
#define FL_TYPE_fl_arr_PoseRuleState
typedef struct { PoseRuleState *ptr; int64_t len; } fl_arr_PoseRuleState;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PoseRuleState) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str__int
#define FL_TYPE_fl_fn_str__int
typedef struct { int32_t (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32_str_str__void
#define FL_TYPE_fl_fn_f32_str_str__void
typedef struct { void (*fn)(void *ctx, float, fl_str, fl_str); void *ctx; } fl_fn_f32_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_bool__void
#define FL_TYPE_fl_fn_int_bool__void
typedef struct { void (*fn)(void *ctx, int32_t, bool); void *ctx; } fl_fn_int_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_TrailTime
#define FL_TYPE_fl_arr_TrailTime
typedef struct { TrailTime *ptr; int64_t len; } fl_arr_TrailTime;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TrailTime) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Moment
#define FL_TYPE_fl_arr_Moment
typedef struct { Moment *ptr; int64_t len; } fl_arr_Moment;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Moment) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_RigMove_str_str_str_str_str_str__void
#define FL_TYPE_fl_fn_RigMove_str_str_str_str_str_str__void
typedef struct { void (*fn)(void *ctx, RigMove, fl_str, fl_str, fl_str, fl_str, fl_str, fl_str); void *ctx; } fl_fn_RigMove_str_str_str_str_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_RigMove_str_str_str_str_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_BodyRules_bool__void
#define FL_TYPE_fl_fn_BodyRules_bool__void
typedef struct { void (*fn)(void *ctx, BodyRules, bool); void *ctx; } fl_fn_BodyRules_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_BodyRules_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_BodyJoint__void
#define FL_TYPE_fl_fn_BodyJoint__void
typedef struct { void (*fn)(void *ctx, BodyJoint); void *ctx; } fl_fn_BodyJoint__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_BodyJoint__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_BodyWish_str_str_str__void
#define FL_TYPE_fl_fn_BodyWish_str_str_str__void
typedef struct { void (*fn)(void *ctx, BodyWish, fl_str, fl_str, fl_str); void *ctx; } fl_fn_BodyWish_str_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_BodyWish_str_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_WalkRules_str_str_str_str_str__void
#define FL_TYPE_fl_fn_WalkRules_str_str_str_str_str__void
typedef struct { void (*fn)(void *ctx, WalkRules, fl_str, fl_str, fl_str, fl_str, fl_str); void *ctx; } fl_fn_WalkRules_str_str_str_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_WalkRules_str_str_str_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_WalkLeg_str__void
#define FL_TYPE_fl_fn_WalkLeg_str__void
typedef struct { void (*fn)(void *ctx, WalkLeg, fl_str); void *ctx; } fl_fn_WalkLeg_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_WalkLeg_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_TouchRules__void
#define FL_TYPE_fl_fn_TouchRules__void
typedef struct { void (*fn)(void *ctx, TouchRules); void *ctx; } fl_fn_TouchRules__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_TouchRules__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_TouchFoot_str__void
#define FL_TYPE_fl_fn_TouchFoot_str__void
typedef struct { void (*fn)(void *ctx, TouchFoot, fl_str); void *ctx; } fl_fn_TouchFoot_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_TouchFoot_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_TouchRod__void
#define FL_TYPE_fl_fn_TouchRod__void
typedef struct { void (*fn)(void *ctx, TouchRod); void *ctx; } fl_fn_TouchRod__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_TouchRod__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_TouchThing_str__void
#define FL_TYPE_fl_fn_TouchThing_str__void
typedef struct { void (*fn)(void *ctx, TouchThing, fl_str); void *ctx; } fl_fn_TouchThing_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_TouchThing_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_TouchMass__void
#define FL_TYPE_fl_fn_TouchMass__void
typedef struct { void (*fn)(void *ctx, TouchMass); void *ctx; } fl_fn_TouchMass__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_TouchMass__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_RigMove
#define FL_TYPE_fl_arr_RigMove
typedef struct { RigMove *ptr; int64_t len; } fl_arr_RigMove;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigMove) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BodyJoint
#define FL_TYPE_fl_arr_BodyJoint
typedef struct { BodyJoint *ptr; int64_t len; } fl_arr_BodyJoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BodyJoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BodyWish
#define FL_TYPE_fl_arr_BodyWish
typedef struct { BodyWish *ptr; int64_t len; } fl_arr_BodyWish;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BodyWish) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TouchFoot
#define FL_TYPE_fl_arr_TouchFoot
typedef struct { TouchFoot *ptr; int64_t len; } fl_arr_TouchFoot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TouchFoot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TouchRod
#define FL_TYPE_fl_arr_TouchRod
typedef struct { TouchRod *ptr; int64_t len; } fl_arr_TouchRod;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TouchRod) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TouchThing
#define FL_TYPE_fl_arr_TouchThing
typedef struct { TouchThing *ptr; int64_t len; } fl_arr_TouchThing;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TouchThing) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TouchMass
#define FL_TYPE_fl_arr_TouchMass
typedef struct { TouchMass *ptr; int64_t len; } fl_arr_TouchMass;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TouchMass) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_vec3_vec3__TouchHit
#define FL_TYPE_fl_fn_vec3_vec3__TouchHit
typedef struct { TouchHit (*fn)(void *ctx, vec3, vec3); void *ctx; } fl_fn_vec3_vec3__TouchHit;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_vec3_vec3__TouchHit) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_vec3_f32__TouchHit
#define FL_TYPE_fl_fn_vec3_f32__TouchHit
typedef struct { TouchHit (*fn)(void *ctx, vec3, float); void *ctx; } fl_fn_vec3_f32__TouchHit;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_vec3_f32__TouchHit) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_u64__TouchFrame
#define FL_TYPE_fl_fn_u64__TouchFrame
typedef struct { TouchFrame (*fn)(void *ctx, uint64_t); void *ctx; } fl_fn_u64__TouchFrame;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_u64__TouchFrame) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_Planted
#define FL_TYPE_fl_arr_Planted
typedef struct { Planted *ptr; int64_t len; } fl_arr_Planted;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Planted) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WalkLeg
#define FL_TYPE_fl_arr_WalkLeg
typedef struct { WalkLeg *ptr; int64_t len; } fl_arr_WalkLeg;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WalkLeg) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WalkNow
#define FL_TYPE_fl_arr_WalkNow
typedef struct { WalkNow *ptr; int64_t len; } fl_arr_WalkNow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WalkNow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WalkStep
#define FL_TYPE_fl_arr_WalkStep
typedef struct { WalkStep *ptr; int64_t len; } fl_arr_WalkStep;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WalkStep) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_ControlMotion__void
#define FL_TYPE_fl_fn_ControlMotion__void
typedef struct { void (*fn)(void *ctx, ControlMotion); void *ctx; } fl_fn_ControlMotion__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ControlMotion__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ControlChild__void
#define FL_TYPE_fl_fn_ControlChild__void
typedef struct { void (*fn)(void *ctx, ControlChild); void *ctx; } fl_fn_ControlChild__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ControlChild__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ControlState_str__void
#define FL_TYPE_fl_fn_ControlState_str__void
typedef struct { void (*fn)(void *ctx, ControlState, fl_str); void *ctx; } fl_fn_ControlState_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ControlState_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ControlWay__void
#define FL_TYPE_fl_fn_ControlWay__void
typedef struct { void (*fn)(void *ctx, ControlWay); void *ctx; } fl_fn_ControlWay__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ControlWay__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ControlCondition__void
#define FL_TYPE_fl_fn_ControlCondition__void
typedef struct { void (*fn)(void *ctx, ControlCondition); void *ctx; } fl_fn_ControlCondition__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ControlCondition__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ControlLayer_str__void
#define FL_TYPE_fl_fn_ControlLayer_str__void
typedef struct { void (*fn)(void *ctx, ControlLayer, fl_str); void *ctx; } fl_fn_ControlLayer_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ControlLayer_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ControlInput__void
#define FL_TYPE_fl_fn_ControlInput__void
typedef struct { void (*fn)(void *ctx, ControlInput); void *ctx; } fl_fn_ControlInput__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ControlInput__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ControlMask__void
#define FL_TYPE_fl_fn_ControlMask__void
typedef struct { void (*fn)(void *ctx, ControlMask); void *ctx; } fl_fn_ControlMask__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ControlMask__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_ControlMotion
#define FL_TYPE_fl_arr_ControlMotion
typedef struct { ControlMotion *ptr; int64_t len; } fl_arr_ControlMotion;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ControlMotion) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ControlChild
#define FL_TYPE_fl_arr_ControlChild
typedef struct { ControlChild *ptr; int64_t len; } fl_arr_ControlChild;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ControlChild) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ControlState
#define FL_TYPE_fl_arr_ControlState
typedef struct { ControlState *ptr; int64_t len; } fl_arr_ControlState;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ControlState) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ControlWay
#define FL_TYPE_fl_arr_ControlWay
typedef struct { ControlWay *ptr; int64_t len; } fl_arr_ControlWay;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ControlWay) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ControlCondition
#define FL_TYPE_fl_arr_ControlCondition
typedef struct { ControlCondition *ptr; int64_t len; } fl_arr_ControlCondition;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ControlCondition) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ControlLayer
#define FL_TYPE_fl_arr_ControlLayer
typedef struct { ControlLayer *ptr; int64_t len; } fl_arr_ControlLayer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ControlLayer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ControlInput
#define FL_TYPE_fl_arr_ControlInput
typedef struct { ControlInput *ptr; int64_t len; } fl_arr_ControlInput;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ControlInput) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ControlNow
#define FL_TYPE_fl_arr_ControlNow
typedef struct { ControlNow *ptr; int64_t len; } fl_arr_ControlNow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ControlNow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ControlStep
#define FL_TYPE_fl_arr_ControlStep
typedef struct { ControlStep *ptr; int64_t len; } fl_arr_ControlStep;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ControlStep) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_f32__bool
#define FL_TYPE_fl_fn_str_f32__bool
typedef struct { bool (*fn)(void *ctx, fl_str, float); void *ctx; } fl_fn_str_f32__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_f32__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_vec3__bool
#define FL_TYPE_fl_fn_str_vec3__bool
typedef struct { bool (*fn)(void *ctx, fl_str, vec3); void *ctx; } fl_fn_str_vec3__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_vec3__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int__bool
#define FL_TYPE_fl_fn_int_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__bool
#define FL_TYPE_fl_fn_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str__int
#define FL_TYPE_fl_fn_int_str__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int_str__int
#define FL_TYPE_fl_fn_int_int_str__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, int32_t, fl_str); void *ctx; } fl_fn_int_int_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__void
#define FL_TYPE_fl_fn_void__void
typedef struct { void (*fn)(void *ctx); void *ctx; } fl_fn_void__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_GraphNode_str_str_str_str__void
#define FL_TYPE_fl_fn_GraphNode_str_str_str_str__void
typedef struct { void (*fn)(void *ctx, GraphNode, fl_str, fl_str, fl_str, fl_str); void *ctx; } fl_fn_GraphNode_str_str_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_GraphNode_str_str_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str__void
#define FL_TYPE_fl_fn_str_str__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str); void *ctx; } fl_fn_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_int_bool__void
#define FL_TYPE_fl_fn_str_int_bool__void
typedef struct { void (*fn)(void *ctx, fl_str, int32_t, bool); void *ctx; } fl_fn_str_int_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_f32_f32__void
#define FL_TYPE_fl_fn_int_f32_f32__void
typedef struct { void (*fn)(void *ctx, int32_t, float, float); void *ctx; } fl_fn_int_f32_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_f32_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_GraphTest_f32__void
#define FL_TYPE_fl_fn_str_GraphTest_f32__void
typedef struct { void (*fn)(void *ctx, fl_str, GraphTest, float); void *ctx; } fl_fn_str_GraphTest_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_GraphTest_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_GraphWay
#define FL_TYPE_fl_arr_GraphWay
typedef struct { GraphWay *ptr; int64_t len; } fl_arr_GraphWay;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GraphWay) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GraphCondition
#define FL_TYPE_fl_arr_GraphCondition
typedef struct { GraphCondition *ptr; int64_t len; } fl_arr_GraphCondition;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GraphCondition) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GraphClip
#define FL_TYPE_fl_arr_GraphClip
typedef struct { GraphClip *ptr; int64_t len; } fl_arr_GraphClip;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GraphClip) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GraphClock
#define FL_TYPE_fl_arr_GraphClock
typedef struct { GraphClock *ptr; int64_t len; } fl_arr_GraphClock;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GraphClock) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GraphTold
#define FL_TYPE_fl_arr_GraphTold
typedef struct { GraphTold *ptr; int64_t len; } fl_arr_GraphTold;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GraphTold) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_SplatAbout__void
#define FL_TYPE_fl_fn_SplatAbout__void
typedef struct { void (*fn)(void *ctx, SplatAbout); void *ctx; } fl_fn_SplatAbout__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_SplatAbout__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_SplatChunk__void
#define FL_TYPE_fl_fn_SplatChunk__void
typedef struct { void (*fn)(void *ctx, SplatChunk); void *ctx; } fl_fn_SplatChunk__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_SplatChunk__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_int__bool
#define FL_TYPE_fl_fn_long_int__bool
typedef struct { bool (*fn)(void *ctx, int64_t, int32_t); void *ctx; } fl_fn_long_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_SplatChunk
#define FL_TYPE_fl_arr_SplatChunk
typedef struct { SplatChunk *ptr; int64_t len; } fl_arr_SplatChunk;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SplatChunk) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlacedStone
#define FL_TYPE_fl_arr_PlacedStone
typedef struct { PlacedStone *ptr; int64_t len; } fl_arr_PlacedStone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlacedStone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_int_vec3_int_int__void
#define FL_TYPE_fl_fn_str_int_vec3_int_int__void
typedef struct { void (*fn)(void *ctx, fl_str, int32_t, vec3, int32_t, int32_t); void *ctx; } fl_fn_str_int_vec3_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int_vec3_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_StrideBone
#define FL_TYPE_fl_arr_StrideBone
typedef struct { StrideBone *ptr; int64_t len; } fl_arr_StrideBone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StrideBone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StrideLeg
#define FL_TYPE_fl_arr_StrideLeg
typedef struct { StrideLeg *ptr; int64_t len; } fl_arr_StrideLeg;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StrideLeg) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CaptureChannel
#define FL_TYPE_fl_arr_CaptureChannel
typedef struct { CaptureChannel *ptr; int64_t len; } fl_arr_CaptureChannel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaptureChannel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StrideFound
#define FL_TYPE_fl_arr_StrideFound
typedef struct { StrideFound *ptr; int64_t len; } fl_arr_StrideFound;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StrideFound) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StrideFoot
#define FL_TYPE_fl_arr_StrideFoot
typedef struct { StrideFoot *ptr; int64_t len; } fl_arr_StrideFoot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StrideFoot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FootHold
#define FL_TYPE_fl_arr_FootHold
typedef struct { FootHold *ptr; int64_t len; } fl_arr_FootHold;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FootHold) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vec2
#define FL_TYPE_fl_arr_vec2
typedef struct { vec2 *ptr; int64_t len; } fl_arr_vec2;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec2) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SwayWish
#define FL_TYPE_fl_arr_SwayWish
typedef struct { SwayWish *ptr; int64_t len; } fl_arr_SwayWish;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SwayWish) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SwayLevel
#define FL_TYPE_fl_arr_SwayLevel
typedef struct { SwayLevel *ptr; int64_t len; } fl_arr_SwayLevel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SwayLevel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SwayPart
#define FL_TYPE_fl_arr_SwayPart
typedef struct { SwayPart *ptr; int64_t len; } fl_arr_SwayPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SwayPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SwayLine
#define FL_TYPE_fl_arr_SwayLine
typedef struct { SwayLine *ptr; int64_t len; } fl_arr_SwayLine;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SwayLine) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_f32_f32__void
#define FL_TYPE_fl_fn_str_f32_f32__void
typedef struct { void (*fn)(void *ctx, fl_str, float, float); void *ctx; } fl_fn_str_f32_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_f32_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_f32__void
#define FL_TYPE_fl_fn_str_f32__void
typedef struct { void (*fn)(void *ctx, fl_str, float); void *ctx; } fl_fn_str_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str_SwayRule__void
#define FL_TYPE_fl_fn_str_str_SwayRule__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str, SwayRule); void *ctx; } fl_fn_str_str_SwayRule__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_SwayRule__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str_SwayWish__void
#define FL_TYPE_fl_fn_str_str_SwayWish__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str, SwayWish); void *ctx; } fl_fn_str_str_SwayWish__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_SwayWish__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_Bough
#define FL_TYPE_fl_arr_Bough
typedef struct { Bough *ptr; int64_t len; } fl_arr_Bough;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Bough) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Tuft
#define FL_TYPE_fl_arr_Tuft
typedef struct { Tuft *ptr; int64_t len; } fl_arr_Tuft;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Tuft) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarPiece
#define FL_TYPE_fl_arr_FarPiece
typedef struct { FarPiece *ptr; int64_t len; } fl_arr_FarPiece;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarPiece) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarPoint
#define FL_TYPE_fl_arr_FarPoint
typedef struct { FarPoint *ptr; int64_t len; } fl_arr_FarPoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarPoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarBox
#define FL_TYPE_fl_arr_FarBox
typedef struct { FarBox *ptr; int64_t len; } fl_arr_FarBox;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarBox) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarAsk
#define FL_TYPE_fl_arr_FarAsk
typedef struct { FarAsk *ptr; int64_t len; } fl_arr_FarAsk;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarAsk) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarSeam
#define FL_TYPE_fl_arr_FarSeam
typedef struct { FarSeam *ptr; int64_t len; } fl_arr_FarSeam;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarSeam) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarForest
#define FL_TYPE_fl_arr_FarForest
typedef struct { FarForest *ptr; int64_t len; } fl_arr_FarForest;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarForest) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarRect
#define FL_TYPE_fl_arr_FarRect
typedef struct { FarRect *ptr; int64_t len; } fl_arr_FarRect;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarRect) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarRange
#define FL_TYPE_fl_arr_FarRange
typedef struct { FarRange *ptr; int64_t len; } fl_arr_FarRange;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarRange) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarPlace
#define FL_TYPE_fl_arr_FarPlace
typedef struct { FarPlace *ptr; int64_t len; } fl_arr_FarPlace;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarPlace) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FarWind
#define FL_TYPE_fl_arr_FarWind
typedef struct { FarWind *ptr; int64_t len; } fl_arr_FarWind;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FarWind) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Ring
#define FL_TYPE_fl_arr_Ring
typedef struct { Ring *ptr; int64_t len; } fl_arr_Ring;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Ring) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GroundBlock
#define FL_TYPE_fl_arr_GroundBlock
typedef struct { GroundBlock *ptr; int64_t len; } fl_arr_GroundBlock;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GroundBlock) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RingDraw
#define FL_TYPE_fl_arr_RingDraw
typedef struct { RingDraw *ptr; int64_t len; } fl_arr_RingDraw;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RingDraw) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BlockDraw
#define FL_TYPE_fl_arr_BlockDraw
typedef struct { BlockDraw *ptr; int64_t len; } fl_arr_BlockDraw;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BlockDraw) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HeightPatch
#define FL_TYPE_fl_arr_HeightPatch
typedef struct { HeightPatch *ptr; int64_t len; } fl_arr_HeightPatch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeightPatch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_long_long_long__long
#define FL_TYPE_fl_fn_long_long_long__long
typedef struct { int64_t (*fn)(void *ctx, int64_t, int64_t, int64_t); void *ctx; } fl_fn_long_long_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_EdgePoint
#define FL_TYPE_fl_arr_EdgePoint
typedef struct { EdgePoint *ptr; int64_t len; } fl_arr_EdgePoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_EdgePoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GroundTile
#define FL_TYPE_fl_arr_GroundTile
typedef struct { GroundTile *ptr; int64_t len; } fl_arr_GroundTile;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GroundTile) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SeamVertex
#define FL_TYPE_fl_arr_SeamVertex
typedef struct { SeamVertex *ptr; int64_t len; } fl_arr_SeamVertex;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SeamVertex) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SeamPoint
#define FL_TYPE_fl_arr_SeamPoint
typedef struct { SeamPoint *ptr; int64_t len; } fl_arr_SeamPoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SeamPoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int_f32_f32__GrainBase
#define FL_TYPE_fl_fn_int_int_f32_f32__GrainBase
typedef struct { GrainBase (*fn)(void *ctx, int32_t, int32_t, float, float); void *ctx; } fl_fn_int_int_f32_f32__GrainBase;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_f32_f32__GrainBase) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f64__f64
#define FL_TYPE_fl_fn_f64__f64
typedef struct { double (*fn)(void *ctx, double); void *ctx; } fl_fn_f64__f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f64__f64) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_heat_Traits
#define FL_TYPE_fl_arr_heat_Traits
typedef struct { heat_Traits *ptr; int64_t len; } fl_arr_heat_Traits;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_heat_Traits) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Law
#define FL_TYPE_fl_arr_Law
typedef struct { Law *ptr; int64_t len; } fl_arr_Law;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Law) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_soft_ground_Traits
#define FL_TYPE_fl_arr_soft_ground_Traits
typedef struct { soft_ground_Traits *ptr; int64_t len; } fl_arr_soft_ground_Traits;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_soft_ground_Traits) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_soft_body_Traits
#define FL_TYPE_fl_arr_soft_body_Traits
typedef struct { soft_body_Traits *ptr; int64_t len; } fl_arr_soft_body_Traits;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_soft_body_Traits) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_soft_body_Link
#define FL_TYPE_fl_arr_soft_body_Link
typedef struct { soft_body_Link *ptr; int64_t len; } fl_arr_soft_body_Link;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_soft_body_Link) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_soft_body_Point
#define FL_TYPE_fl_arr_soft_body_Point
typedef struct { soft_body_Point *ptr; int64_t len; } fl_arr_soft_body_Point;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_soft_body_Point) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Press
#define FL_TYPE_fl_arr_Press
typedef struct { Press *ptr; int64_t len; } fl_arr_Press;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Press) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_cloth_Link
#define FL_TYPE_fl_arr_cloth_Link
typedef struct { cloth_Link *ptr; int64_t len; } fl_arr_cloth_Link;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_cloth_Link) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int__f64
#define FL_TYPE_fl_fn_int_int__f64
typedef struct { double (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__f64) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_BlockLayer
#define FL_TYPE_fl_arr_BlockLayer
typedef struct { BlockLayer *ptr; int64_t len; } fl_arr_BlockLayer;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BlockLayer) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BlockRule
#define FL_TYPE_fl_arr_BlockRule
typedef struct { BlockRule *ptr; int64_t len; } fl_arr_BlockRule;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BlockRule) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BlockSample
#define FL_TYPE_fl_arr_BlockSample
typedef struct { BlockSample *ptr; int64_t len; } fl_arr_BlockSample;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BlockSample) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BlockFrame
#define FL_TYPE_fl_arr_BlockFrame
typedef struct { BlockFrame *ptr; int64_t len; } fl_arr_BlockFrame;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BlockFrame) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int__long
#define FL_TYPE_fl_fn_int_int__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_long_long_long__long
#define FL_TYPE_fl_fn_long_long_long_long__long
typedef struct { int64_t (*fn)(void *ctx, int64_t, int64_t, int64_t, int64_t); void *ctx; } fl_fn_long_long_long_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_long_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__bool
#define FL_TYPE_fl_fn_void__bool
typedef struct { bool (*fn)(void *ctx); void *ctx; } fl_fn_void__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_GoalKey
#define FL_TYPE_fl_arr_GoalKey
typedef struct { GoalKey *ptr; int64_t len; } fl_arr_GoalKey;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GoalKey) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_UnderClip
#define FL_TYPE_fl_arr_UnderClip
typedef struct { UnderClip *ptr; int64_t len; } fl_arr_UnderClip;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_UnderClip) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GoalTrack
#define FL_TYPE_fl_arr_GoalTrack
typedef struct { GoalTrack *ptr; int64_t len; } fl_arr_GoalTrack;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GoalTrack) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FrameNow
#define FL_TYPE_fl_arr_FrameNow
typedef struct { FrameNow *ptr; int64_t len; } fl_arr_FrameNow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FrameNow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GoalNow
#define FL_TYPE_fl_arr_GoalNow
typedef struct { GoalNow *ptr; int64_t len; } fl_arr_GoalNow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GoalNow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PoseNode
#define FL_TYPE_fl_arr_PoseNode
typedef struct { PoseNode *ptr; int64_t len; } fl_arr_PoseNode;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PoseNode) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GoalBone
#define FL_TYPE_fl_arr_GoalBone
typedef struct { GoalBone *ptr; int64_t len; } fl_arr_GoalBone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GoalBone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PoseWish
#define FL_TYPE_fl_arr_PoseWish
typedef struct { PoseWish *ptr; int64_t len; } fl_arr_PoseWish;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PoseWish) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BoneTurn
#define FL_TYPE_fl_arr_BoneTurn
typedef struct { BoneTurn *ptr; int64_t len; } fl_arr_BoneTurn;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BoneTurn) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Miss
#define FL_TYPE_fl_arr_Miss
typedef struct { Miss *ptr; int64_t len; } fl_arr_Miss;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Miss) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FollowStep
#define FL_TYPE_fl_arr_FollowStep
typedef struct { FollowStep *ptr; int64_t len; } fl_arr_FollowStep;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FollowStep) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PassedMark
#define FL_TYPE_fl_arr_PassedMark
typedef struct { PassedMark *ptr; int64_t len; } fl_arr_PassedMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PassedMark) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WorkShare
#define FL_TYPE_fl_arr_WorkShare
typedef struct { WorkShare *ptr; int64_t len; } fl_arr_WorkShare;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WorkShare) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WorkFigure
#define FL_TYPE_fl_arr_WorkFigure
typedef struct { WorkFigure *ptr; int64_t len; } fl_arr_WorkFigure;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WorkFigure) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FigurePair
#define FL_TYPE_fl_arr_FigurePair
typedef struct { FigurePair *ptr; int64_t len; } fl_arr_FigurePair;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FigurePair) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FigureLeg
#define FL_TYPE_fl_arr_FigureLeg
typedef struct { FigureLeg *ptr; int64_t len; } fl_arr_FigureLeg;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FigureLeg) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MouthKey
#define FL_TYPE_fl_arr_MouthKey
typedef struct { MouthKey *ptr; int64_t len; } fl_arr_MouthKey;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MouthKey) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PuzzleSpecialRule
#define FL_TYPE_fl_arr_PuzzleSpecialRule
typedef struct { PuzzleSpecialRule *ptr; int64_t len; } fl_arr_PuzzleSpecialRule;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PuzzleSpecialRule) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PuzzleTile
#define FL_TYPE_fl_arr_PuzzleTile
typedef struct { PuzzleTile *ptr; int64_t len; } fl_arr_PuzzleTile;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PuzzleTile) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PuzzleSwap
#define FL_TYPE_fl_arr_PuzzleSwap
typedef struct { PuzzleSwap *ptr; int64_t len; } fl_arr_PuzzleSwap;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PuzzleSwap) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Match3Count
#define FL_TYPE_fl_arr_Match3Count
typedef struct { Match3Count *ptr; int64_t len; } fl_arr_Match3Count;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Match3Count) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FloodCount
#define FL_TYPE_fl_arr_FloodCount
typedef struct { FloodCount *ptr; int64_t len; } fl_arr_FloodCount;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FloodCount) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PipeCount
#define FL_TYPE_fl_arr_PipeCount
typedef struct { PipeCount *ptr; int64_t len; } fl_arr_PipeCount;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PipeCount) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TilesCount
#define FL_TYPE_fl_arr_TilesCount
typedef struct { TilesCount *ptr; int64_t len; } fl_arr_TilesCount;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TilesCount) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PuzzleEnd
#define FL_TYPE_fl_arr_PuzzleEnd
typedef struct { PuzzleEnd *ptr; int64_t len; } fl_arr_PuzzleEnd;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PuzzleEnd) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PuzzleBlock
#define FL_TYPE_fl_arr_PuzzleBlock
typedef struct { PuzzleBlock *ptr; int64_t len; } fl_arr_PuzzleBlock;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PuzzleBlock) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BlocksCount
#define FL_TYPE_fl_arr_BlocksCount
typedef struct { BlocksCount *ptr; int64_t len; } fl_arr_BlocksCount;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BlocksCount) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PuzzleCell
#define FL_TYPE_fl_arr_PuzzleCell
typedef struct { PuzzleCell *ptr; int64_t len; } fl_arr_PuzzleCell;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PuzzleCell) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PuzzlePiece
#define FL_TYPE_fl_arr_PuzzlePiece
typedef struct { PuzzlePiece *ptr; int64_t len; } fl_arr_PuzzlePiece;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PuzzlePiece) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PiecePlace
#define FL_TYPE_fl_arr_PiecePlace
typedef struct { PiecePlace *ptr; int64_t len; } fl_arr_PiecePlace;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PiecePlace) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PackCount
#define FL_TYPE_fl_arr_PackCount
typedef struct { PackCount *ptr; int64_t len; } fl_arr_PackCount;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PackCount) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PuzzleRule
#define FL_TYPE_fl_arr_PuzzleRule
typedef struct { PuzzleRule *ptr; int64_t len; } fl_arr_PuzzleRule;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PuzzleRule) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RulesCount
#define FL_TYPE_fl_arr_RulesCount
typedef struct { RulesCount *ptr; int64_t len; } fl_arr_RulesCount;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RulesCount) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PuzzleOrder
#define FL_TYPE_fl_arr_PuzzleOrder
typedef struct { PuzzleOrder *ptr; int64_t len; } fl_arr_PuzzleOrder;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PuzzleOrder) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TurnRow
#define FL_TYPE_fl_arr_TurnRow
typedef struct { TurnRow *ptr; int64_t len; } fl_arr_TurnRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TurnRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TurnDeed
#define FL_TYPE_fl_arr_TurnDeed
typedef struct { TurnDeed *ptr; int64_t len; } fl_arr_TurnDeed;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TurnDeed) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StackRule
#define FL_TYPE_fl_arr_StackRule
typedef struct { StackRule *ptr; int64_t len; } fl_arr_StackRule;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StackRule) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StackEffect
#define FL_TYPE_fl_arr_StackEffect
typedef struct { StackEffect *ptr; int64_t len; } fl_arr_StackEffect;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StackEffect) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StackCard
#define FL_TYPE_fl_arr_StackCard
typedef struct { StackCard *ptr; int64_t len; } fl_arr_StackCard;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StackCard) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StackSeat
#define FL_TYPE_fl_arr_StackSeat
typedef struct { StackSeat *ptr; int64_t len; } fl_arr_StackSeat;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StackSeat) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StackFrame
#define FL_TYPE_fl_arr_StackFrame
typedef struct { StackFrame *ptr; int64_t len; } fl_arr_StackFrame;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StackFrame) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_StackTurn
#define FL_TYPE_fl_arr_StackTurn
typedef struct { StackTurn *ptr; int64_t len; } fl_arr_StackTurn;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_StackTurn) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_long__long
#define FL_TYPE_fl_fn_long__long
typedef struct { int64_t (*fn)(void *ctx, int64_t); void *ctx; } fl_fn_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_FactoryGood
#define FL_TYPE_fl_arr_FactoryGood
typedef struct { FactoryGood *ptr; int64_t len; } fl_arr_FactoryGood;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FactoryGood) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FactoryMaking
#define FL_TYPE_fl_arr_FactoryMaking
typedef struct { FactoryMaking *ptr; int64_t len; } fl_arr_FactoryMaking;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FactoryMaking) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FactoryBelt
#define FL_TYPE_fl_arr_FactoryBelt
typedef struct { FactoryBelt *ptr; int64_t len; } fl_arr_FactoryBelt;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FactoryBelt) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RhythmTempo
#define FL_TYPE_fl_arr_RhythmTempo
typedef struct { RhythmTempo *ptr; int64_t len; } fl_arr_RhythmTempo;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RhythmTempo) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RhythmMark
#define FL_TYPE_fl_arr_RhythmMark
typedef struct { RhythmMark *ptr; int64_t len; } fl_arr_RhythmMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RhythmMark) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RhythmCount
#define FL_TYPE_fl_arr_RhythmCount
typedef struct { RhythmCount *ptr; int64_t len; } fl_arr_RhythmCount;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RhythmCount) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RunFoe
#define FL_TYPE_fl_arr_RunFoe
typedef struct { RunFoe *ptr; int64_t len; } fl_arr_RunFoe;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RunFoe) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RunPrize
#define FL_TYPE_fl_arr_RunPrize
typedef struct { RunPrize *ptr; int64_t len; } fl_arr_RunPrize;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RunPrize) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RunSpot
#define FL_TYPE_fl_arr_RunSpot
typedef struct { RunSpot *ptr; int64_t len; } fl_arr_RunSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RunSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RunClaim
#define FL_TYPE_fl_arr_RunClaim
typedef struct { RunClaim *ptr; int64_t len; } fl_arr_RunClaim;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RunClaim) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CardLaw
#define FL_TYPE_fl_arr_CardLaw
typedef struct { CardLaw *ptr; int64_t len; } fl_arr_CardLaw;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CardLaw) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CardWork
#define FL_TYPE_fl_arr_CardWork
typedef struct { CardWork *ptr; int64_t len; } fl_arr_CardWork;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CardWork) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CardDeed
#define FL_TYPE_fl_arr_CardDeed
typedef struct { CardDeed *ptr; int64_t len; } fl_arr_CardDeed;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CardDeed) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CardChoice
#define FL_TYPE_fl_arr_CardChoice
typedef struct { CardChoice *ptr; int64_t len; } fl_arr_CardChoice;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CardChoice) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Emitter
#define FL_TYPE_fl_arr_Emitter
typedef struct { Emitter *ptr; int64_t len; } fl_arr_Emitter;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Emitter) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Key
#define FL_TYPE_fl_arr_Key
typedef struct { Key *ptr; int64_t len; } fl_arr_Key;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Key) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Particle
#define FL_TYPE_fl_arr_Particle
typedef struct { Particle *ptr; int64_t len; } fl_arr_Particle;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Particle) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Words
#define FL_TYPE_fl_arr_Words
typedef struct { Words *ptr; int64_t len; } fl_arr_Words;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Words) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Play
#define FL_TYPE_fl_arr_Play
typedef struct { Play *ptr; int64_t len; } fl_arr_Play;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Play) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlayState
#define FL_TYPE_fl_arr_PlayState
typedef struct { PlayState *ptr; int64_t len; } fl_arr_PlayState;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlayState) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Run
#define FL_TYPE_fl_arr_Run
typedef struct { Run *ptr; int64_t len; } fl_arr_Run;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Run) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Shaped
#define FL_TYPE_fl_arr_Shaped
typedef struct { Shaped *ptr; int64_t len; } fl_arr_Shaped;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Shaped) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Drawn
#define FL_TYPE_fl_arr_Drawn
typedef struct { Drawn *ptr; int64_t len; } fl_arr_Drawn;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Drawn) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Light
#define FL_TYPE_fl_arr_Light
typedef struct { Light *ptr; int64_t len; } fl_arr_Light;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Light) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ui_patch_Cell
#define FL_TYPE_fl_arr_ui_patch_Cell
typedef struct { ui_patch_Cell *ptr; int64_t len; } fl_arr_ui_patch_Cell;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ui_patch_Cell) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigBone
#define FL_TYPE_fl_arr_RigBone
typedef struct { RigBone *ptr; int64_t len; } fl_arr_RigBone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigBone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigSlot
#define FL_TYPE_fl_arr_RigSlot
typedef struct { RigSlot *ptr; int64_t len; } fl_arr_RigSlot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigSlot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigIk
#define FL_TYPE_fl_arr_RigIk
typedef struct { RigIk *ptr; int64_t len; } fl_arr_RigIk;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigIk) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigFollow
#define FL_TYPE_fl_arr_RigFollow
typedef struct { RigFollow *ptr; int64_t len; } fl_arr_RigFollow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigFollow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigPath
#define FL_TYPE_fl_arr_RigPath
typedef struct { RigPath *ptr; int64_t len; } fl_arr_RigPath;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigPath) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigSkin
#define FL_TYPE_fl_arr_RigSkin
typedef struct { RigSkin *ptr; int64_t len; } fl_arr_RigSkin;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigSkin) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigPart
#define FL_TYPE_fl_arr_RigPart
typedef struct { RigPart *ptr; int64_t len; } fl_arr_RigPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigMotion
#define FL_TYPE_fl_arr_RigMotion
typedef struct { RigMotion *ptr; int64_t len; } fl_arr_RigMotion;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigMotion) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigLine
#define FL_TYPE_fl_arr_RigLine
typedef struct { RigLine *ptr; int64_t len; } fl_arr_RigLine;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigLine) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_RigKey
#define FL_TYPE_fl_arr_RigKey
typedef struct { RigKey *ptr; int64_t len; } fl_arr_RigKey;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_RigKey) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpineBone
#define FL_TYPE_fl_arr_SpineBone
typedef struct { SpineBone *ptr; int64_t len; } fl_arr_SpineBone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpineBone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpineSlot
#define FL_TYPE_fl_arr_SpineSlot
typedef struct { SpineSlot *ptr; int64_t len; } fl_arr_SpineSlot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpineSlot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpineEvent
#define FL_TYPE_fl_arr_SpineEvent
typedef struct { SpineEvent *ptr; int64_t len; } fl_arr_SpineEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpineEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpineTrack
#define FL_TYPE_fl_arr_SpineTrack
typedef struct { SpineTrack *ptr; int64_t len; } fl_arr_SpineTrack;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpineTrack) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpineNext
#define FL_TYPE_fl_arr_SpineNext
typedef struct { SpineNext *ptr; int64_t len; } fl_arr_SpineNext;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpineNext) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpineMix
#define FL_TYPE_fl_arr_SpineMix
typedef struct { SpineMix *ptr; int64_t len; } fl_arr_SpineMix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpineMix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpineCorner
#define FL_TYPE_fl_arr_SpineCorner
typedef struct { SpineCorner *ptr; int64_t len; } fl_arr_SpineCorner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpineCorner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SpineRun
#define FL_TYPE_fl_arr_SpineRun
typedef struct { SpineRun *ptr; int64_t len; } fl_arr_SpineRun;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SpineRun) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Sprig
#define FL_TYPE_fl_arr_Sprig
typedef struct { Sprig *ptr; int64_t len; } fl_arr_Sprig;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Sprig) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Skin
#define FL_TYPE_fl_arr_Skin
typedef struct { Skin *ptr; int64_t len; } fl_arr_Skin;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Skin) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_TreeFace__void
#define FL_TYPE_fl_fn_TreeFace__void
typedef struct { void (*fn)(void *ctx, TreeFace); void *ctx; } fl_fn_TreeFace__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_TreeFace__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_Capsule
#define FL_TYPE_fl_arr_Capsule
typedef struct { Capsule *ptr; int64_t len; } fl_arr_Capsule;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Capsule) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShootLeaf
#define FL_TYPE_fl_arr_ShootLeaf
typedef struct { ShootLeaf *ptr; int64_t len; } fl_arr_ShootLeaf;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShootLeaf) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_TreeShoot__void
#define FL_TYPE_fl_fn_TreeShoot__void
typedef struct { void (*fn)(void *ctx, TreeShoot); void *ctx; } fl_fn_TreeShoot__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_TreeShoot__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_TreeShoot
#define FL_TYPE_fl_arr_TreeShoot
typedef struct { TreeShoot *ptr; int64_t len; } fl_arr_TreeShoot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TreeShoot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SprigCopy
#define FL_TYPE_fl_arr_SprigCopy
typedef struct { SprigCopy *ptr; int64_t len; } fl_arr_SprigCopy;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SprigCopy) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SeedCone
#define FL_TYPE_fl_arr_SeedCone
typedef struct { SeedCone *ptr; int64_t len; } fl_arr_SeedCone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SeedCone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LifeBranch
#define FL_TYPE_fl_arr_LifeBranch
typedef struct { LifeBranch *ptr; int64_t len; } fl_arr_LifeBranch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LifeBranch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TuftForm
#define FL_TYPE_fl_arr_TuftForm
typedef struct { TuftForm *ptr; int64_t len; } fl_arr_TuftForm;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TuftForm) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_long_long__int
#define FL_TYPE_fl_fn_long_long__int
typedef struct { int32_t (*fn)(void *ctx, int64_t, int64_t); void *ctx; } fl_fn_long_long__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_RockSpot__void
#define FL_TYPE_fl_fn_RockSpot__void
typedef struct { void (*fn)(void *ctx, RockSpot); void *ctx; } fl_fn_RockSpot__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_RockSpot__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_FloodEdge
#define FL_TYPE_fl_arr_FloodEdge
typedef struct { FloodEdge *ptr; int64_t len; } fl_arr_FloodEdge;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FloodEdge) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int_long_long_int__int
#define FL_TYPE_fl_fn_int_int_long_long_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, int32_t, int64_t, int64_t, int32_t); void *ctx; } fl_fn_int_int_long_long_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_long_long_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_SheetPoint
#define FL_TYPE_fl_arr_SheetPoint
typedef struct { SheetPoint *ptr; int64_t len; } fl_arr_SheetPoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SheetPoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_SheetPart__void
#define FL_TYPE_fl_fn_SheetPart__void
typedef struct { void (*fn)(void *ctx, SheetPart); void *ctx; } fl_fn_SheetPart__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_SheetPart__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_FallPoint
#define FL_TYPE_fl_arr_FallPoint
typedef struct { FallPoint *ptr; int64_t len; } fl_arr_FallPoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FallPoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BareRoot
#define FL_TYPE_fl_arr_BareRoot
typedef struct { BareRoot *ptr; int64_t len; } fl_arr_BareRoot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BareRoot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GrassArea
#define FL_TYPE_fl_arr_GrassArea
typedef struct { GrassArea *ptr; int64_t len; } fl_arr_GrassArea;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GrassArea) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlantCare
#define FL_TYPE_fl_arr_PlantCare
typedef struct { PlantCare *ptr; int64_t len; } fl_arr_PlantCare;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlantCare) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_EarthEdit
#define FL_TYPE_fl_arr_EarthEdit
typedef struct { EarthEdit *ptr; int64_t len; } fl_arr_EarthEdit;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_EarthEdit) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShorePatch
#define FL_TYPE_fl_arr_ShorePatch
typedef struct { ShorePatch *ptr; int64_t len; } fl_arr_ShorePatch;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShorePatch) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShoreAir
#define FL_TYPE_fl_arr_ShoreAir
typedef struct { ShoreAir *ptr; int64_t len; } fl_arr_ShoreAir;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShoreAir) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ForestLife
#define FL_TYPE_fl_arr_ForestLife
typedef struct { ForestLife *ptr; int64_t len; } fl_arr_ForestLife;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ForestLife) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ForestPlant
#define FL_TYPE_fl_arr_ForestPlant
typedef struct { ForestPlant *ptr; int64_t len; } fl_arr_ForestPlant;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ForestPlant) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ForestSpecies
#define FL_TYPE_fl_arr_ForestSpecies
typedef struct { ForestSpecies *ptr; int64_t len; } fl_arr_ForestSpecies;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ForestSpecies) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int__ForestWeather
#define FL_TYPE_fl_fn_int__ForestWeather
typedef struct { ForestWeather (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__ForestWeather;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__ForestWeather) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_u64_long_long__ForestSpot
#define FL_TYPE_fl_fn_int_u64_long_long__ForestSpot
typedef struct { ForestSpot (*fn)(void *ctx, int32_t, uint64_t, int64_t, int64_t); void *ctx; } fl_fn_int_u64_long_long__ForestSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_u64_long_long__ForestSpot) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_DeadLog
#define FL_TYPE_fl_arr_DeadLog
typedef struct { DeadLog *ptr; int64_t len; } fl_arr_DeadLog;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DeadLog) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SoilFood
#define FL_TYPE_fl_arr_SoilFood
typedef struct { SoilFood *ptr; int64_t len; } fl_arr_SoilFood;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SoilFood) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WaterFood
#define FL_TYPE_fl_arr_WaterFood
typedef struct { WaterFood *ptr; int64_t len; } fl_arr_WaterFood;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WaterFood) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int__WoodWeather
#define FL_TYPE_fl_fn_int__WoodWeather
typedef struct { WoodWeather (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__WoodWeather;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__WoodWeather) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_FoodLink
#define FL_TYPE_fl_arr_FoodLink
typedef struct { FoodLink *ptr; int64_t len; } fl_arr_FoodLink;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FoodLink) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_long_long__FoodPlace
#define FL_TYPE_fl_fn_long_long__FoodPlace
typedef struct { FoodPlace (*fn)(void *ctx, int64_t, int64_t); void *ctx; } fl_fn_long_long__FoodPlace;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long__FoodPlace) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_long_u64__FoodPlace
#define FL_TYPE_fl_fn_long_long_u64__FoodPlace
typedef struct { FoodPlace (*fn)(void *ctx, int64_t, int64_t, uint64_t); void *ctx; } fl_fn_long_long_u64__FoodPlace;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_u64__FoodPlace) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_long_FoodPlace__FoodWay
#define FL_TYPE_fl_fn_long_long_FoodPlace__FoodWay
typedef struct { FoodWay (*fn)(void *ctx, int64_t, int64_t, FoodPlace); void *ctx; } fl_fn_long_long_FoodPlace__FoodWay;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_FoodPlace__FoodWay) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_LandSpecies
#define FL_TYPE_fl_arr_LandSpecies
typedef struct { LandSpecies *ptr; int64_t len; } fl_arr_LandSpecies;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LandSpecies) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LandPlant
#define FL_TYPE_fl_arr_LandPlant
typedef struct { LandPlant *ptr; int64_t len; } fl_arr_LandPlant;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LandPlant) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LandBox
#define FL_TYPE_fl_arr_LandBox
typedef struct { LandBox *ptr; int64_t len; } fl_arr_LandBox;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LandBox) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mountain
#define FL_TYPE_fl_arr_Mountain
typedef struct { Mountain *ptr; int64_t len; } fl_arr_Mountain;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mountain) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_HorizonCard
#define FL_TYPE_fl_arr_HorizonCard
typedef struct { HorizonCard *ptr; int64_t len; } fl_arr_HorizonCard;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HorizonCard) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_long_long__bool
#define FL_TYPE_fl_fn_long_long__bool
typedef struct { bool (*fn)(void *ctx, int64_t, int64_t); void *ctx; } fl_fn_long_long__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_HorizonPoint
#define FL_TYPE_fl_arr_HorizonPoint
typedef struct { HorizonPoint *ptr; int64_t len; } fl_arr_HorizonPoint;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HorizonPoint) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_long_long_long_long__bool
#define FL_TYPE_fl_fn_long_long_long_long__bool
typedef struct { bool (*fn)(void *ctx, int64_t, int64_t, int64_t, int64_t); void *ctx; } fl_fn_long_long_long_long__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_long_long__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_FillEvent
#define FL_TYPE_fl_arr_FillEvent
typedef struct { FillEvent *ptr; int64_t len; } fl_arr_FillEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FillEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FillType
#define FL_TYPE_fl_arr_FillType
typedef struct { FillType *ptr; int64_t len; } fl_arr_FillType;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FillType) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MapPlace
#define FL_TYPE_fl_arr_MapPlace
typedef struct { MapPlace *ptr; int64_t len; } fl_arr_MapPlace;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MapPlace) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FillItem
#define FL_TYPE_fl_arr_FillItem
typedef struct { FillItem *ptr; int64_t len; } fl_arr_FillItem;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FillItem) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FillSort
#define FL_TYPE_fl_arr_FillSort
typedef struct { FillSort *ptr; int64_t len; } fl_arr_FillSort;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FillSort) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FillPlace
#define FL_TYPE_fl_arr_FillPlace
typedef struct { FillPlace *ptr; int64_t len; } fl_arr_FillPlace;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FillPlace) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FillField
#define FL_TYPE_fl_arr_FillField
typedef struct { FillField *ptr; int64_t len; } fl_arr_FillField;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FillField) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FillBlock
#define FL_TYPE_fl_arr_FillBlock
typedef struct { FillBlock *ptr; int64_t len; } fl_arr_FillBlock;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FillBlock) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WorldEvent
#define FL_TYPE_fl_arr_WorldEvent
typedef struct { WorldEvent *ptr; int64_t len; } fl_arr_WorldEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WorldEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WorldBody
#define FL_TYPE_fl_arr_WorldBody
typedef struct { WorldBody *ptr; int64_t len; } fl_arr_WorldBody;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WorldBody) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlanetRelief
#define FL_TYPE_fl_arr_PlanetRelief
typedef struct { PlanetRelief *ptr; int64_t len; } fl_arr_PlanetRelief;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlanetRelief) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlanetAir
#define FL_TYPE_fl_arr_PlanetAir
typedef struct { PlanetAir *ptr; int64_t len; } fl_arr_PlanetAir;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlanetAir) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_WorldSort
#define FL_TYPE_fl_arr_WorldSort
typedef struct { WorldSort *ptr; int64_t len; } fl_arr_WorldSort;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_WorldSort) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityType
#define FL_TYPE_fl_arr_CityType
typedef struct { CityType *ptr; int64_t len; } fl_arr_CityType;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityType) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_fn_long_long__long
#define FL_TYPE_fl_fn_long_long__long
typedef struct { int64_t (*fn)(void *ctx, int64_t, int64_t); void *ctx; } fl_fn_long_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_CaveChunk
#define FL_TYPE_fl_arr_CaveChunk
typedef struct { CaveChunk *ptr; int64_t len; } fl_arr_CaveChunk;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CaveChunk) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Step
#define FL_TYPE_fl_arr_Step
typedef struct { Step *ptr; int64_t len; } fl_arr_Step;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Step) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_FDG_ABI_VERSION 1u
uint32_t nemi_fdg_abi_version(void); /* compare before calling the library */
void nemi_fdg_init(void);
void nemi_fdg_keep(void); /* what calls on this thread made so far stays until nemi_fdg_thread_end */
void nemi_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_mesh_reduce(fl_arr_decimate_Point points, fl_arr_int triangles, int32_t wanted, float limit, int32_t flags, fl_arr_f32 values, fl_arr_f32 weights, fl_arr_f32 info);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_triangle_order(fl_arr_int triangles, int32_t points);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_unwrap(fl_arr_unwrap_Vec points, fl_arr_unwrap_Vec normals, fl_arr_int corners, fl_arr_int sizes, float scale, int32_t size, int32_t gap, int32_t rounds, fl_arr_int sheet, fl_arr_unwrap_Point *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_geodesic_sphere(int32_t n, fl_arr_geodesic_Point centres, fl_arr_int first, fl_arr_int next, fl_arr_long areas, fl_arr_geodesic_Point face_centres, fl_arr_int face_starts);
void nemi_fdg_sphere_chords(fl_arr_geodesic_Point centres, fl_arr_int first, fl_arr_int next, fl_arr_int a3);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_solids_combine(fl_arr_Corner first, fl_arr_Corner second, int32_t operation, fl_arr_Corner *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Rim nemi_fdg_solids_cells(Spot low, Spot high, fl_arr_Spot sites);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__1962 nemi_fdg_nav_find(fl_arr_Room rooms, fl_arr_Door__1963 doors, fl_arr_Fix spot, fl_arr_Fix prices, uint64_t areas, Stop__1962 from, Stop__1962 to, int32_t start, int32_t end, fl_arr_Hop__1964 hops, int64_t most, bool by_doors, fl_arr_Mark__1965 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__1967 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__1968 nemi_fdg_nav_find_float(fl_arr_Room rooms, fl_arr_Door__1969 doors, fl_arr_Float spot, fl_arr_Float prices, uint64_t areas, Stop__1968 from, Stop__1968 to, int32_t start, int32_t end, fl_arr_Hop__1970 hops, int64_t most, bool by_doors, fl_arr_Mark__1971 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__1973 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_nav_rooms_Rect nemi_fdg_nav_rooms(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_nav_rooms_Rect nemi_fdg_nav_rooms_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__1974 nemi_fdg_nav_ways(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_nav_rooms_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__1975 nemi_fdg_nav_ways_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_nav_rooms_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends(fl_arr_Gate__1976 gates);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends_float(fl_arr_Gate__1977 gates);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Corner nemi_fdg_solids_half(fl_arr_Corner corners, int32_t axis, float at, float side, float slack);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_bevel(fl_arr_Vec3 places, fl_arr_f32 uv, fl_arr_int corners, Style style, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_mesh_weld(fl_arr_Vec3 places, fl_arr_int corners, float step, fl_arr_int made, fl_arr_int kept, fl_arr_int counts);
void nemi_fdg_mesh_coarsen(fl_arr_Vec3 places, fl_arr_int corners, float step, fl_arr_int made, fl_arr_int kept, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Vec3 nemi_fdg_mesh_net(fl_arr_Vec3 places, fl_arr_int corners, fl_arr_int first, fl_arr_int point, fl_arr_int offsets, fl_arr_int neighbours, fl_arr_u8 border);
void nemi_fdg_mesh_choose(fl_arr_Vec3 places, fl_arr_int corners, Choice by, fl_arr_int chosen);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_solidify(fl_arr_Vec3 places, fl_arr_Vec3 normals, fl_arr_int corners, float thickness, fl_arr_int made, fl_arr_int counts, fl_arr_Laid *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_extrude(fl_arr_Vec3 places, fl_arr_Vec3 normals, fl_arr_int corners, fl_arr_int chosen, Pull pull, fl_arr_int made, fl_arr_int counts, fl_arr_Laid *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_curve(fl_arr_Vec3 points, CurveStyle style, fl_arr_f32 far, fl_arr_Vec3 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_sweep(fl_arr_Flat outline, fl_arr_Vec3 path, fl_arr_f32 far, Sweep style, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_loft(fl_arr_Flat all, fl_arr_Section sections, Loft style, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_lathe(fl_arr_Flat outline, Lathe style, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Vertex nemi_fdg_box(Vec3 size, float width, int32_t steps, fl_arr_int made, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Vertex nemi_fdg_ball(float radius, int32_t rings, int32_t segments, fl_arr_int made, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Vertex nemi_fdg_drum(float bottom, float top, float height, int32_t segments, fl_arr_int made, fl_arr_int counts);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_chamfer(fl_arr_Vec3 places, fl_arr_int corners, float amount, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_subdivide(fl_arr_Vec3 places, fl_arr_int corners, int32_t levels, fl_arr_int made, fl_arr_int counts, fl_arr_Laid *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mesh_divide(fl_arr_Vec3 places, fl_arr_int corners, int32_t levels, fl_arr_int made, fl_arr_int counts, fl_arr_Vertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_mesh_move(fl_arr_Full vertices, Vec3 by, Vec3 angles, Vec3 scale);
void nemi_fdg_mesh_repeat(fl_arr_Full vertices, fl_arr_int corners, int32_t points, int32_t used, Copies by);
void nemi_fdg_mesh_shade(fl_arr_Full vertices, fl_arr_int corners);
void nemi_fdg_mesh_atlas(fl_arr_Full vertices, fl_arr_int corners, float gap, fl_arr_Full a3);
void nemi_fdg_mesh_project(fl_arr_Full vertices, int32_t way, float scale);
Fit nemi_fdg_fit(fl_arr_Vec3 points, fl_arr_Vec3 axes);
double nemi_fdg_volume(fl_arr_Vec3 points);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_outlines(fl_arr_Flat points, fl_arr_int ends, float eps, float smooth, fl_arr_f32 width, fl_arr_int ring_ends, fl_arr_int region_rings, fl_arr_int caps, fl_arr_int region_caps, fl_arr_int counts, fl_arr_Rimmed *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_text_contours(fl_arr_u8 data, Tables tables, fl_arr_u8 text, Layout layout, fl_arr_int ends, fl_arr_int missing, fl_arr_int counts, fl_arr_Flat *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_svg_contours(fl_str text, float width, float height, float tolerance, fl_arr_int ends, fl_arr_int counts, fl_arr_Flat *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_generators(void);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_generator_settings(int32_t kind, uint64_t seed, bool vary, fl_arr_f32 given, fl_arr_f32 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_generate(int32_t kind, uint64_t seed, fl_arr_f32 values, fl_arr_Flat way);
uint64_t nemi_fdg_generator_variant(uint64_t seed, int32_t number);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_border_color(fl_arr_u8 rgba, int32_t wide, int32_t high);
Bounds nemi_fdg_silhouette_clean(fl_arr_u8 mask, int32_t wide, int32_t high, float least, bool largest, bool filled, fl_arr_int dropped);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_silhouette_outlines(fl_arr_u8 mask, int32_t wide, int32_t high, float height, float tolerance, fl_arr_int ends, fl_arr_int counts, fl_arr_Flat *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Turned nemi_fdg_silhouette_profile(fl_arr_u8 mask, int32_t wide, int32_t high, float height, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_silhouette_widths(fl_arr_u8 mask, int32_t wide, int32_t high, int32_t count);
int32_t nemi_fdg_exact_side(Spot a, Spot b, Spot c, Spot d, int32_t slow);
int32_t nemi_fdg_exact_sphere(Spot a, Spot b, Spot c, Spot d, Spot e, int32_t slow);
int32_t nemi_fdg_exact_turn(Spot a, Spot b, Spot c);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Corners nemi_fdg_delaunay_plane(fl_arr_Dot points);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_delaunay_Cell nemi_fdg_delaunay_space(fl_arr_Spot at, fl_arr_int first, fl_arr_int info);
Found nemi_fdg_delaunay_find(fl_arr_Spot at, fl_arr_delaunay_Cell cells, fl_arr_Side sides, Spot p, int32_t hint);
bool nemi_fdg_rtl_language(fl_str tag);
bool nemi_fdg_rtl_char(int32_t c);
bool nemi_fdg_text_has_rtl(fl_arr_u8 bytes);
int32_t nemi_fdg_text_first_strong(fl_arr_int text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_text_decode(fl_arr_u8 bytes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_text_encode(fl_arr_int text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_text_shape(fl_arr_int text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_text_order(fl_arr_int text, int32_t direction);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_text_drawn(fl_arr_u8 bytes, int32_t direction);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_language_tag(fl_str tag);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_language_base(fl_str tag);
int32_t nemi_fdg_plural(fl_str tag, int64_t n);
int32_t nemi_fdg_plurals_needed(fl_str tag);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pattern_fill(fl_str pattern, fl_arr_str names, fl_arr_str values);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_pattern_names(fl_str pattern);
bool nemi_fdg_pattern_balanced(fl_str pattern);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pattern_visible(fl_str pattern);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pseudo_text(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_markup_keys(fl_str markup);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_grid_squared(int32_t width, int32_t height, fl_arr_bool mask, bool both_sides);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_grid_spread(int32_t width, int32_t height, fl_arr_bool passable, fl_arr_u32 source, int64_t loss, int32_t steps, bool eight);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_grid_parts(int32_t width, int32_t height, fl_arr_bool mask, bool eight);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_volume_parts(int32_t width, int32_t height, int32_t depth, fl_arr_bool mask, int32_t mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_volume_distance(int32_t width, int32_t height, int32_t depth, fl_arr_bool mask, fl_arr_int seeds, int32_t mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_noise(fl_arr_noise_Vec points, uint64_t seed, bool flat, fl_arr_long options);
int64_t nemi_fdg_value_noise(int64_t x, int64_t y, int64_t z, uint64_t seed);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_big_of(uint64_t n);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_big_parse(fl_str s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_big_text(fl_arr_int limbs);
int32_t nemi_fdg_big_compare(fl_arr_int a, fl_arr_int b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_big_combine(fl_arr_int a, fl_arr_int b, int32_t action);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_big_divide(fl_arr_int a, int32_t by);
Huge nemi_fdg_huge_scaled(int64_t n, int64_t power);
Huge nemi_fdg_huge_parse(fl_str s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_huge_text(Huge x);
double nemi_fdg_huge_approx(Huge x);
int32_t nemi_fdg_huge_compare(Huge a, Huge b);
Huge nemi_fdg_huge_combine(Huge a, Huge b, int32_t action);
Huge nemi_fdg_huge_change(Huge x, uint64_t n, int32_t action);
Huge nemi_fdg_huge_of_big(fl_arr_int limbs);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_huge_to_big(Huge x);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_number_words(fl_str tag, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_huge_shown(Huge x, fl_arr_int counts, fl_arr_str words);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_big_shown(fl_arr_int limbs, fl_arr_int counts, fl_arr_str words);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_graph_bfs(fl_arr_int starts, fl_arr_int to, int32_t start);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_graph_order(fl_arr_int starts, fl_arr_int to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_graph_parts(fl_arr_int starts, fl_arr_int to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_graph_nearest(fl_arr_int starts, fl_arr_int to, fl_arr_long costs, fl_arr_long sources, int64_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_unzstd(fl_str data, int64_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_zstd(fl_str data, int32_t effort);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_convex(fl_arr_f64 a, fl_arr_f64 b, double tolerance, double depth_tolerance, int32_t rounds);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_redact_text(fl_str text, fl_arr_str terms);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_redact_terms(fl_str list);
void nemi_fdg_redact_cover(fl_arr_u8 rgba, int32_t width, int32_t height, fl_arr_f32 rects);
int32_t nemi_fdg_data_most_rows(int32_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_data_scan(fl_arr_u8 text, fl_arr_TextSpot rows, fl_arr_u8 plain);
int32_t nemi_fdg_data_dump(fl_arr_ShortRow rows, fl_arr_u8 texts, int32_t step, fl_arr_u8 to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_data_wanted(fl_str path, fl_str text, fl_str first);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_data_compose(fl_str first, fl_arr_str paths, fl_arr_str texts, bool resolved);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_data_resolve(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_data_split(fl_str text, fl_str origin, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_read(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_check(fl_str base, fl_str base_tag, fl_str text, fl_str tag);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_todo(fl_str raw);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_language_name(fl_str tag);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_site_languages(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_table_pending(fl_str base, fl_str base_tag, fl_str text, fl_str tag, fl_arr_str todo, int32_t limit);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_table_status(fl_str base, fl_str text, fl_arr_str todo);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_apply(fl_str raw, fl_str base, fl_str base_tag, fl_str tag, fl_str answers);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_table_extract(fl_str game, fl_str base_tag, fl_str tag, fl_arr_str strings, fl_str base, fl_str old);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_text_sources(fl_str manifest, fl_str rules, fl_arr_str files, fl_arr_str maps);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_map_stem(fl_str file);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_sha_start(void);
void nemi_fdg_sha_add(fl_arr_u32 state, fl_arr_u8 kept, int64_t count, fl_arr_u8 data);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_sha_end(fl_arr_u32 state, fl_arr_u8 kept, int64_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_hmac_sha256(fl_arr_u8 key, fl_arr_u8 message);
int32_t nemi_fdg_crc32(fl_arr_u8 data);
int32_t nemi_fdg_adler32(fl_arr_u8 data);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_base64(fl_arr_u8 data, bool url, bool pad);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_from_base64(fl_arr_u8 text, bool strict, bool gaps, fl_arr_int ok);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_hex(fl_arr_u8 data, bool upper);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_from_hex(fl_arr_u8 text, fl_arr_int ok);
bool nemi_fdg_bytes_equal(fl_arr_u8 a, fl_arr_u8 b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_png(fl_arr_u8 rgba, int32_t width, int32_t height);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_match_lost(MatchRules r, fl_arr_MatchSide sides, fl_arr_Fix tickets);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_match_lost_float(MatchRules r, fl_arr_MatchSide sides, fl_arr_Float tickets);
int32_t nemi_fdg_match_won(MatchRules r, fl_arr_MatchSide sides, fl_arr_Fix points, int64_t tick, Fix share, int64_t total);
int32_t nemi_fdg_match_won_float(MatchRules r, fl_arr_MatchSide sides, fl_arr_Float points, int64_t tick, Float share, int64_t total);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_WaveStep nemi_fdg_match_waves(fl_arr_MatchWave list, fl_arr_Fix growth, fl_arr_WaveGroup groups, int64_t tick);
Fix nemi_fdg_match_offset(Fix chance, Fix spread);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_WaveStep nemi_fdg_match_waves_float(fl_arr_MatchWave list, fl_arr_Float growth, fl_arr_WaveGroup groups, int64_t tick);
Float nemi_fdg_match_offset_float(Float chance, Float spread);
int32_t nemi_fdg_match_pick(fl_arr_int pool, fl_arr_int can_build, int32_t wanted, int32_t kinds, fl_fn_int__int below);
Fix nemi_fdg_match_grown(Fix cost, Fix growth, int64_t built);
Float nemi_fdg_match_grown_float(Float cost, Float growth, int64_t built);
Fix nemi_fdg_match_returned(Fix refund, Fix health, Fix full);
Float nemi_fdg_match_returned_float(Float refund, Float health, Float full);
void nemi_fdg_map_system(fl_arr_int pixels, fl_arr_MapBody bodies, int32_t focus);
int32_t nemi_fdg_map_system_at(fl_arr_MapBody bodies, float u, float v);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_ground(fl_arr_f32 heights, fl_arr_u8 flags, float low, float high, float sea, bool moon);
void nemi_fdg_map_globe(fl_arr_int cells, fl_arr_f32 shades, MapGlobe g, vec3 sun, fl_fn_f32_f32_f32__int cell_at);
void nemi_fdg_map_planet(fl_arr_int pixels, fl_arr_int colors, fl_arr_int cells, fl_arr_f32 shades, fl_arr_u8 seen, MapGlobe g, fl_arr_MapDot dots, float half);
vec3 nemi_fdg_map_planet_at(MapGlobe g, float u, float v);
Attitude nemi_fdg_foresee_unit(Attitude turn);
vec3 nemi_fdg_foresee_spin(Attitude from, Attitude to, float seconds);
Stand nemi_fdg_foresee_onward(Stand now, vec3 speed, vec3 spin, float seconds);
Bulk nemi_fdg_foresee_bulk(int32_t shape, vec3 size, float density);
float nemi_fdg_foresee_turns(float now, float before, int32_t ticks);
Steps nemi_fdg_foresee_steps(vec3 speed, float yaw, float walk, float run);
Slip nemi_fdg_foresee_slipped(Stand off, Stand before, Stand now);
Stand nemi_fdg_foresee_faded(Stand off, float ms);
Sight nemi_fdg_foresee_sight(Stand told, Stand body, Stand off, vec3 centre, float reach);
Shove nemi_fdg_foresee_shove(vec3 at, float yaw, float reach, float height);
vec3 nemi_fdg_foresee_lift(vec3 start, vec3 way, float period, int64_t tick, float dt);
int32_t nemi_fdg_device_step(double ms);
double nemi_fdg_device_percentile(fl_arr_int steps, double count, double longest, double share);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_device_decimal(double v, int32_t places);
int32_t nemi_fdg_device_without_paths(fl_arr_u8 s, fl_arr_u8 a1);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_device_interval(fl_str session, int64_t number, fl_arr_str about, fl_arr_long size, fl_arr_int steps, fl_arr_f64 row);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_device_crash(fl_arr_u8 s, fl_arr_int ends, double uptime, fl_arr_str about, fl_arr_long size);
uint64_t nemi_fdg_device_crash_key(fl_arr_u8 s, fl_arr_int ends, fl_arr_u8 room);
int32_t nemi_fdg_device_read_crash(fl_arr_u8 s, fl_arr_u8 a1, fl_arr_int spans, fl_arr_f64 uptime);
bool nemi_fdg_device_may_send(fl_str url);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_softlock(fl_arr_long row, fl_arr_str names, fl_arr_u8 walkable, fl_arr_int step, fl_fn_int_int__int steps, int64_t budget, int32_t most, bool reduce, fl_arr_long *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_playtest_class(fl_arr_str kinds, int64_t result);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_playtest_summary(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_playtest_markdown(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_playtest_html(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PlaytestMover nemi_fdg_playtest_follow(fl_arr_PlaytestMover old, fl_arr_long ids, fl_arr_f64 rows, int64_t tick, PlaytestLimits limits, fl_arr_u8 stuck);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PlaytestStuck nemi_fdg_playtest_groups(fl_arr_f64 spots, double size);
PlaytestWatch nemi_fdg_playtest_look(PlaytestWatch before, int32_t objects, int64_t tick, double rate, double dead_end_seconds, double idle_seconds, bool plays);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_playtest_stuck_text(int64_t count, int64_t times, double x, double z, double seconds, double goal_x, double goal_z);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_playtest_dead_end_text(fl_str name, double seconds, int32_t objects);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_playtest_idle_text(fl_str name, double seconds);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_playtest_frozen_text(double seconds);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_playtest_timeout_text(double seconds);
PlaytestView nemi_fdg_playtest_view(fl_arr_f64 bounds, fl_arr_f64 spots, int32_t size);
void nemi_fdg_playtest_draw(fl_arr_u8 px, PlaytestView v, fl_arr_str rock, int32_t wide, fl_arr_f64 spots, fl_arr_u8 owners, PlaytestFocus focus);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_mechanic_effects(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_mechanic_triggers(void);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mechanic_read(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_str text, fl_str type, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mechanic_plan(fl_arr_u8 texts, fl_arr_TextSpot spots, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_mechanic_sign(fl_str effect, fl_str trigger, fl_str target, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_mechanic_systems(fl_str effect, fl_str trigger);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_mechanic_components(fl_str effect, fl_str trigger);
int32_t nemi_fdg_door_guest(fl_arr_u8 name, fl_arr_u8 a1);
void nemi_fdg_door_head(int32_t kind, fl_arr_u8 a1);
int32_t nemi_fdg_door_hello(fl_arr_u8 name, fl_arr_u8 ticket, fl_arr_u8 a2);
PlaceHello nemi_fdg_door_read_hello(fl_arr_u8 d);
bool nemi_fdg_door_is_proof(fl_arr_u8 d, int32_t size);
PlaceReply nemi_fdg_door_reply(fl_arr_u8 d, bool has_ticket);
PlaceSource nemi_fdg_door_source(fl_arr_u8 d);
bool nemi_fdg_door_may(fl_arr_PlaceBucket bucket, double rate, double most, uint64_t now);
bool nemi_fdg_door_full(PlaceBucket bucket, double rate, double most, uint64_t now);
PlaceTrip nemi_fdg_trip_start(uint64_t seed);
void nemi_fdg_trip_dial(fl_arr_PlaceTrip trip, uint64_t now);
void nemi_fdg_trip_lost(fl_arr_PlaceTrip trip, PlacePatience patience, uint64_t now, int32_t status);
int32_t nemi_fdg_trip_look(fl_arr_PlaceTrip trip, PlacePatience patience, PlaceSight sight, uint64_t now);
void nemi_fdg_trip_suspend(fl_arr_PlaceTrip trip, uint64_t now);
bool nemi_fdg_trip_resume(fl_arr_PlaceTrip trip, PlacePatience patience, uint64_t now);
int64_t nemi_fdg_trip_ping(PlaceTrip trip);
void nemi_fdg_bot_start(fl_arr_PlaceBot bot);
bool nemi_fdg_bot_tick(fl_arr_PlaceBot bot, float turn, bool there);
int32_t nemi_fdg_bot_choose(fl_arr_PlaceBot bot, int32_t bodies);
PlaceBotMove nemi_fdg_bot_think(fl_arr_PlaceBot bot, PlaceBotView view);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_screen_texts(void);
int32_t nemi_fdg_screen_over(fl_arr_ScreenMark marks, fl_arr_ScreenHand hand, fl_arr_ScreenZone zone, fl_arr_ScreenEvent feed, fl_arr_f64 crates, float w, float h, float letters);
int32_t nemi_fdg_screen_panel(fl_arr_ScreenMark marks, fl_arr_ScreenPanel from, fl_arr_int bag);
int32_t nemi_fdg_screen_wall(fl_arr_ScreenWall a0, ScreenCircle c, double x, double z, double reach);
int32_t nemi_fdg_screen_feel(fl_arr_ScreenFeel state, int64_t shots, int64_t hits, int64_t life, int64_t reload, bool walks, double dt);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_touch_names(void);
int32_t nemi_fdg_touch_spots(fl_arr_TouchSpot a0, TouchPlayer p);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_road_tile(int32_t mat, int32_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_road_marks(int32_t cell);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_road_verges(int32_t cell);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_road_strip(fl_arr_f32 forward, fl_arr_f32 backward, fl_arr_int forward_use, fl_arr_int backward_use, fl_arr_f32 sizes, fl_arr_int look, int32_t variant);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_road_shape(fl_str name, float metre);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_turns(int32_t which, fl_arr_Fix a, fl_arr_Fix b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_turns_float(int32_t which, fl_arr_Float a, fl_arr_Float b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_road_shape_of(fl_arr_Fix net, fl_arr_str kinds, fl_fn_Fix_Fix__Fix ground, bool has_ground, fl_fn_str__void issue);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_road_shape_of_float(fl_arr_Float net, fl_arr_str kinds, fl_fn_Float_Float__Float ground, bool has_ground, fl_fn_str__void issue);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_road_model(fl_arr_Fix net, fl_arr_str kinds, fl_arr_f32 looks, fl_arr_str names, float cell, fl_fn_f32_f32__f32 ground, bool has_ground, fl_fn_int_f32_f32_f32__int bridge, fl_fn_int__f32 number, bool signals, bool single, int32_t group, fl_fn_str__void issue, fl_fn_Fix__void tell);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_road_model_float(fl_arr_Float net, fl_arr_str kinds, fl_arr_f32 looks, fl_arr_str names, float cell, fl_fn_f32_f32__f32 ground, bool has_ground, fl_fn_int_f32_f32_f32__int bridge, fl_fn_int__f32 number, bool signals, bool single, int32_t group, fl_fn_str__void issue, fl_fn_Float__void tell);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_road_cells(fl_arr_Fix net, fl_arr_str kinds, int32_t wide, int32_t high);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_road_cells_float(fl_arr_Float net, fl_arr_str kinds, int32_t wide, int32_t high);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_road_changed(fl_arr_Fix net, fl_arr_Fix order, fl_arr_str kinds, fl_arr_u8 wet, int32_t wide, fl_arr_Fix *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_road_changed_float(fl_arr_Float net, fl_arr_Float order, fl_arr_str kinds, fl_arr_u8 wet, int32_t wide, fl_arr_Float *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_grid_ways(int32_t kind, int32_t wide, int32_t high, fl_arr_u8 cost, fl_arr_long links, fl_arr_int ends);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_grid_field(int32_t wide, int32_t high, fl_arr_u8 cost, fl_arr_long links, fl_arr_int goals);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_grid_pull(int32_t wide, int32_t high, fl_arr_u8 cost, fl_arr_int cells, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_grid_replan(int32_t wide, int32_t high, fl_arr_u8 cost, fl_arr_long links, int32_t start, int32_t goal, bool from_start, fl_arr_int steps);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_grid_together(int32_t wide, int32_t high, fl_arr_u8 cost, fl_arr_long links, fl_arr_int ends, bool best, int64_t wait, int32_t ticks, int32_t looked, int32_t tries);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_grid_meeting(fl_arr_int counts, fl_arr_int cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_space_ways(int32_t kind, fl_arr_int size, fl_arr_int bricks, fl_arr_u32 blocked, fl_arr_long links, fl_arr_int ends, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_space_field(fl_arr_int size, fl_arr_int bricks, fl_arr_u32 blocked, fl_arr_long links, fl_arr_int goals, fl_arr_int area, fl_arr_int line, fl_arr_int cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_space_pull(fl_arr_int size, fl_arr_int bricks, fl_arr_u32 blocked, fl_arr_long links, fl_arr_int way, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_space_sight(fl_arr_int size, fl_arr_int bricks, fl_arr_u32 blocked, fl_arr_int lines);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_space_rooms(fl_arr_int size, fl_arr_int bricks, fl_arr_u32 blocked, fl_arr_long links);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_sphere_ways(bool far, int32_t frequency, fl_arr_u8 cost, fl_arr_long links, fl_arr_int ends, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_sphere_field(int32_t frequency, fl_arr_u8 cost, fl_arr_long links, fl_arr_int goals);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_sphere_walks(int32_t frequency, fl_arr_u8 cost, fl_arr_int ends);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_sphere_pull(int32_t frequency, fl_arr_u8 cost, fl_arr_long links, fl_arr_int way, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_sphere_route(int32_t frequency, fl_arr_u8 cost, fl_arr_long links, fl_arr_int way, double radius, fl_arr_f64 distances);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_sphere_steps(int32_t kind, int32_t level, int32_t frequency, fl_arr_u8 cost, fl_arr_long links);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_sphere_bounds(int32_t level, int32_t frequency, fl_arr_u8 cost, fl_arr_long links, fl_arr_int goals);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_sphere_levels(int32_t frequency, fl_arr_u8 cost, fl_arr_long links);
void nemi_fdg_crowd_avoid(fl_arr_Fix me, fl_arr_Fix others, Fix ahead, Fix step);
void nemi_fdg_crowd_avoid_float(fl_arr_Float me, fl_arr_Float others, Float ahead, Float step);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_crowd_flock(fl_arr_Fix rules, fl_arr_long ids, fl_arr_Fix birds, fl_arr_Fix goals, fl_arr_Fix pushes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_crowd_flock_float(fl_arr_Float rules, fl_arr_long ids, fl_arr_Float birds, fl_arr_Float goals, fl_arr_Float pushes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_crowd_formation(int32_t shape, int32_t n, Fix gap);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_crowd_formation_float(int32_t shape, int32_t n, Float gap);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_crowd_slots(fl_arr_Fix target, fl_arr_Fix way, fl_arr_Fix offsets);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_crowd_slots_float(fl_arr_Float target, fl_arr_Float way, fl_arr_Float offsets);
void nemi_fdg_crowd_beside(fl_arr_Fix leader, fl_arr_Fix offset, Fix yaw, Fix pitch);
void nemi_fdg_crowd_beside_float(fl_arr_Float leader, fl_arr_Float offset, Float yaw, Float pitch);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_box_tree(fl_arr_spatial_Item items);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_point_tree(fl_arr_kd_Vec points);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Neighbor nemi_fdg_near_points(fl_arr_kd_Vec points, fl_arr_kd_Vec questions, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Contact nemi_fdg_box_contacts(fl_arr_Mover movers, fl_arr_spatial_Item still, fl_arr_int valid);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pack_plain_path(fl_str path);
bool nemi_fdg_pack_matches(fl_str pattern, fl_str text);
bool nemi_fdg_pack_is_tight(fl_str path);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pack_ignore_pattern(fl_str line);
bool nemi_fdg_pack_ignored(fl_arr_str patterns, fl_str path, bool folder);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pack_read_head(fl_arr_u8 b, int64_t total, fl_arr_PackHead a2);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pack_read_entries(fl_arr_u8 t, fl_arr_PackHead head, int64_t total, fl_arr_PackEntry entries);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PackChunk nemi_fdg_pack_read_chunks(fl_arr_u8 t, int64_t table);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pack_check_chunk(fl_arr_u8 b, int64_t size, int64_t wanted, int32_t index, int64_t content, fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_pack_order(fl_arr_str paths);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_pack_alike(fl_arr_str paths);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_pack_same(fl_arr_str contents, fl_arr_long sizes, fl_arr_long hashes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_pack_levels(fl_arr_str paths, fl_arr_long sizes, int32_t usual, fl_arr_str rules, fl_arr_int rule_levels);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_pack_place(fl_arr_str paths, fl_arr_PackBlob blobs, fl_arr_str must, fl_arr_str wishes, int64_t chunk_size, int64_t most_base, bool fill);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_pack_offsets(fl_arr_PackBlob blobs);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_pack_table(fl_arr_str paths, fl_arr_PackEntry entries);
int64_t nemi_fdg_pack_content_hash(fl_arr_str paths, fl_arr_long hashes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pack_chunk_name(fl_str prefix, int32_t index);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_pack_chunk_head(int32_t index, int64_t content);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_pack_chunk_table(fl_arr_str names, fl_arr_long sizes, fl_arr_u8 shas);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_pack_head(fl_arr_PackHead head);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pack_bytes_text(int64_t n);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pack_report(fl_arr_str paths, fl_arr_PackEntry entries, fl_arr_u8 copies, int64_t packed, int32_t top);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_RayNode nemi_fdg_ray_tree(fl_arr_RayTri tris);
RayHit nemi_fdg_ray_trace(fl_arr_RayNode nodes, fl_arr_RayTri tris, vectors_Vec from, vectors_Vec way, float least, float most, bool any);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_BakeTri nemi_fdg_bake_triangles(fl_arr_vectors_Vec points, fl_arr_vectors_Vec normals, fl_arr_Uv uvs, fl_arr_u32 colors, fl_arr_int index, fl_arr_u16 matters, fl_arr_u16 names, int32_t count, int32_t instance, fl_arr_f32 world, fl_arr_f32 inverse, fl_arr_int wrong);
double nemi_fdg_bake_side(fl_arr_vectors_Vec points, fl_arr_Uv uvs, fl_arr_int index, fl_arr_f32 world);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_bake_pack(fl_arr_BakeRegion regions, int32_t page_size, int32_t pad);
void nemi_fdg_bake_draw(fl_arr_BakeTexel texels, int32_t width, fl_arr_BakeRegion regions, int32_t id, int32_t pad, fl_arr_vectors_Vec points, fl_arr_vectors_Vec normals, fl_arr_Uv uvs, fl_arr_int index, fl_arr_f32 world, fl_arr_f32 inverse);
void nemi_fdg_bake_light(fl_arr_BakeWork work, fl_arr_RayNode nodes, fl_arr_RayTri corners, fl_arr_BakeTri tris, fl_arr_BakeMatter matters, fl_arr_u32 pixels, fl_arr_BakeLamp lamps, int32_t page, fl_arr_BakeTexel texels, fl_arr_BakeLit a9, int32_t from, int32_t end);
void nemi_fdg_bake_finish(fl_arr_BakeLit lit, fl_arr_BakeTexel texels, int32_t width, int32_t page, int32_t pad, fl_arr_BakeRegion regions, float texel);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_bake_pictures(fl_arr_BakeLit lit, float most, bool ways);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_bake_rgbm(vectors_Vec c, float most);
BakeGrid nemi_fdg_bake_grid(vectors_Vec low, vectors_Vec high, float spacing, float height, int32_t most);
void nemi_fdg_bake_probes(fl_arr_BakeWork work, fl_arr_RayNode nodes, fl_arr_RayTri corners, fl_arr_BakeTri tris, fl_arr_BakeMatter matters, fl_arr_u32 pixels, fl_arr_BakeLamp lamps, BakeGrid grid, int32_t samples, fl_arr_f32 a9, fl_arr_u8 valid, int32_t from, int32_t end);
void nemi_fdg_bake_fill_probes(BakeGrid grid, fl_arr_f32 a1, fl_arr_u8 valid);
vectors_Vec nemi_fdg_bake_from_probes(BakeGrid grid, fl_arr_f32 coefficients, vectors_Vec p, vectors_Vec n);
vectors_Vec nemi_fdg_bake_albedo(fl_arr_BakeTri tris, fl_arr_BakeMatter matters, fl_arr_u32 pixels, int32_t id, float u, float v);
bool nemi_fdg_bake_hidden(fl_arr_RayNode nodes, fl_arr_RayTri corners, fl_arr_BakeTri tris, fl_arr_BakeMatter matters, fl_arr_u32 pixels, vectors_Vec from, vectors_Vec way, float most);
void nemi_fdg_map_steps(fl_arr_int size, fl_arr_u8 open, fl_arr_i8 level, fl_arr_u8 ramp, bool by_level, fl_arr_int area, fl_arr_u8 steps);
void nemi_fdg_map_round_steps(fl_arr_int beside, fl_arr_u8 open, fl_arr_i8 level, fl_arr_u8 ramp, bool by_level, fl_arr_int changed, fl_arr_u8 steps);
void nemi_fdg_map_room(int32_t width, fl_arr_int beside, fl_arr_u8 closed, fl_arr_int area, fl_arr_u8 room);
bool nemi_fdg_map_sees(fl_arr_int n, fl_arr_u8 steps, fl_arr_u8 open, fl_arr_u8 room, fl_arr_u8 taken, fl_arr_int beside, fl_arr_Fix edges, fl_arr_Fix middles, int32_t from, int32_t to);
bool nemi_fdg_map_sees_float(fl_arr_int n, fl_arr_u8 steps, fl_arr_u8 open, fl_arr_u8 room, fl_arr_u8 taken, fl_arr_int beside, fl_arr_Float edges, fl_arr_Float middles, int32_t from, int32_t to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_pull(fl_arr_int n, fl_arr_u8 steps, fl_arr_u8 open, fl_arr_u8 room, fl_arr_u8 taken, fl_arr_int beside, fl_arr_Fix edges, fl_arr_Fix middles, fl_arr_int cells, int32_t window);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_pull_float(fl_arr_int n, fl_arr_u8 steps, fl_arr_u8 open, fl_arr_u8 room, fl_arr_u8 taken, fl_arr_int beside, fl_arr_Float edges, fl_arr_Float middles, fl_arr_int cells, int32_t window);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_map_search(fl_arr_int n, fl_arr_u8 steps, fl_arr_u8 room, fl_arr_u8 taken, fl_arr_int beside, fl_arr_Fix middles, fl_arr_Fix aim, fl_arr_u32 cost, fl_arr_u32 round, fl_arr_int before, fl_arr_long state, int32_t work);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_map_search_float(fl_arr_int n, fl_arr_u8 steps, fl_arr_u8 room, fl_arr_u8 taken, fl_arr_int beside, fl_arr_Float middles, fl_arr_Float aim, fl_arr_u32 cost, fl_arr_u32 round, fl_arr_int before, fl_arr_long state, int32_t work);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_doors(fl_arr_int n, fl_arr_u8 steps, fl_arr_int beside, fl_arr_int of, fl_arr_int parts, fl_arr_u8 changed);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_route(fl_arr_int n, fl_arr_u8 steps, fl_arr_int beside, fl_arr_int of, fl_arr_int parts, fl_arr_int at, fl_arr_int data, fl_arr_Fix middles, fl_arr_Fix aim, fl_arr_int ask);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_route_float(fl_arr_int n, fl_arr_u8 steps, fl_arr_int beside, fl_arr_int of, fl_arr_int parts, fl_arr_int at, fl_arr_int data, fl_arr_Float middles, fl_arr_Float aim, fl_arr_int ask);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_map_costs(fl_arr_int n, fl_arr_u8 steps, fl_arr_int beside, fl_arr_int of, fl_arr_int parts, int32_t tile, fl_arr_long seeds, fl_arr_u8 room);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_numbers(fl_arr_int at, fl_arr_int data);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_map_flow_start(fl_arr_int n, fl_arr_u8 steps, fl_arr_int beside, fl_arr_int of, fl_arr_int parts, fl_arr_int at, fl_arr_int data, fl_arr_int base, fl_arr_int goals, fl_arr_u32 cost, fl_arr_u8 done);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_map_flow_seeds(fl_arr_int n, fl_arr_u8 steps, fl_arr_int beside, fl_arr_int of, fl_arr_int parts, fl_arr_int at, fl_arr_int data, fl_arr_int base, fl_arr_int goals, fl_arr_u32 cost, fl_arr_u8 done, fl_arr_long open, int32_t tile);
int32_t nemi_fdg_map_down(fl_arr_int n, fl_arr_u8 steps, fl_arr_int beside, int32_t cell, int64_t cost, fl_arr_u32 around, fl_arr_u8 room);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_table(int32_t kind, fl_arr_int n, fl_arr_u8 steps, fl_arr_u8 room, fl_arr_u8 taken, fl_arr_int beside, fl_arr_int of, fl_arr_int parts, fl_arr_int at, fl_arr_int data, int32_t tile);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_route_table(int32_t kind, fl_arr_int n, fl_arr_u8 steps, fl_arr_int beside, fl_arr_int of, fl_arr_int parts, fl_arr_int at, fl_arr_int data, fl_arr_Fix middles, fl_arr_Fix aim, fl_arr_int ask);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_route_table_float(int32_t kind, fl_arr_int n, fl_arr_u8 steps, fl_arr_int beside, fl_arr_int of, fl_arr_int parts, fl_arr_int at, fl_arr_int data, fl_arr_Float middles, fl_arr_Float aim, fl_arr_int ask);
void nemi_fdg_blake_hash(fl_arr_u8 a0, fl_arr_u8 key, fl_arr_u8 data);
void nemi_fdg_sealed_bytes(fl_arr_u8 a0, fl_arr_u8 key, fl_arr_u8 once, fl_arr_u8 extra, fl_arr_u8 plain);
bool nemi_fdg_opened_bytes(fl_arr_u8 a0, fl_arr_u8 key, fl_arr_u8 once, fl_arr_u8 extra, fl_arr_u8 sealed);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_sha512(fl_arr_u8 data);
bool nemi_fdg_is_signed(fl_arr_u8 key, fl_arr_u8 message, fl_arr_u8 mark);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_sign(fl_arr_u8 secret, fl_arr_u8 message);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_public_key(fl_arr_u8 secret);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_msgpack_write(fl_arr_msgpack_Item items, fl_arr_u8 bytes, bool old);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_msgpack_Item nemi_fdg_msgpack_read(fl_arr_u8 b, int64_t most_deep, int64_t most_items);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_msgpack_trouble(int32_t what, int64_t at);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_GroundFloor nemi_fdg_nav_ground(fl_arr_f64 settings, fl_arr_Triangle triangles, fl_arr_ground_Box boxes, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_BreakCorner nemi_fdg_break_mesh(fl_arr_BreakCorner corners, fl_arr_int triangles, Blow blow, fl_fn_BreakPiece__void piece, fl_fn_int_int_int_int__void triangle, fl_fn_int_int__void beside);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_BreakCorner nemi_fdg_cut_mesh(fl_arr_BreakCorner corners, fl_arr_int triangles, vec3 point, vec3 normal, float uv, fl_fn_BreakPiece__void piece, fl_fn_int_int_int_int__void triangle, fl_fn_int_int__void beside);
BreakPiece nemi_fdg_whole_piece(fl_arr_BreakCorner corners, fl_arr_int triangles);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_glsl_translated(fl_str body, fl_str head, bool vertex, fl_arr_long shadow);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_glsl_scaled_bytes(fl_str body, int64_t places);
uint64_t nemi_fdg_glsl_hash(fl_arr_u8 text);
void nemi_fdg_pages_clear(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes);
Allocation nemi_fdg_pages_reserve(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, int32_t level, int32_t x, int32_t y, int32_t layer, bool pin);
bool nemi_fdg_pages_complete(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, int32_t level, int32_t x, int32_t y, int32_t layer, int32_t slot, int64_t generation, bool ok);
bool nemi_fdg_pages_mark(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, int32_t level, int32_t x, int32_t y, int32_t layer, int32_t what);
int32_t nemi_fdg_pages_resolve(fl_arr_PageSlot slots, fl_arr_int index, int32_t level, int32_t x, int32_t y, int32_t layer);
int32_t nemi_fdg_pages_resolve_up(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, int32_t level, int32_t x, int32_t y, int32_t layer);
int32_t nemi_fdg_pages_changes(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, int64_t revision, int32_t most);
int64_t nemi_fdg_pages_table(fl_arr_long head, fl_arr_PageSlot slots, fl_arr_int index, fl_arr_long changes, fl_arr_int cells, fl_arr_bool dirty, int32_t width, int32_t height, int32_t selectors, int64_t since);
int64_t nemi_fdg_page_mip_bytes(int32_t side, int32_t levels);
void nemi_fdg_page_mips(fl_arr_u8 a0, int32_t side, int32_t levels, bool srgb);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Request nemi_fdg_prefetch_plan(fl_arr_Region regions, int32_t tiles_x, int32_t tiles_y, int32_t levels, int32_t layers, int32_t most_regions, int32_t candidates, int32_t examined, int32_t requests, bool pin_coarsest, fl_fn_long__bool resident, fl_arr_long numbers);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Region nemi_fdg_feedback_decode(fl_arr_int texels, int32_t tiles_x, int32_t tiles_y, int32_t levels, int32_t layers, int32_t unique, int32_t most, fl_arr_long numbers);
int64_t nemi_fdg_feedback_page_at(double u, double v, int32_t level, int32_t layer, int32_t tiles_x, int32_t tiles_y, int32_t mode_u, int32_t mode_v);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Region nemi_fdg_prefetch_wrapped(fl_arr_Region regions, int32_t mode_u, int32_t mode_v, int32_t most);
int32_t nemi_fdg_residency_next(fl_arr_u8 states, int32_t levels, int32_t layers);
bool nemi_fdg_residency_whole(fl_arr_u8 states, int32_t level, int32_t layers);
int32_t nemi_fdg_residency_finest(fl_arr_u8 states, int32_t levels, int32_t layers);
void nemi_fdg_page_cut(fl_arr_u8 image, int32_t w, int32_t h, fl_arr_u8 a3, int32_t side, int32_t gutter, int32_t x, int32_t y, int32_t mode_u, int32_t mode_v);
void nemi_fdg_page_halve(fl_arr_u8 image, int32_t w, int32_t h, fl_arr_u8 a3, int32_t mode_u, int32_t mode_v);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_i16 nemi_fdg_sound_effect(fl_arr_Layer layers, int32_t rate, int64_t seed);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_notes_refused(fl_arr_Instrument tools, fl_arr_Note notes, int64_t frames, int32_t rate);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_notes_spans(fl_arr_Instrument tools, fl_arr_Note notes, int64_t frames, int32_t rate);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_notes_blocks(fl_arr_Instrument tools, fl_arr_Note notes, int64_t frames, int32_t rate);
void nemi_fdg_notes_pack(fl_arr_Instrument tools, fl_arr_f32 a1);
int64_t nemi_fdg_note_turns(float freq, int32_t rate);
void nemi_fdg_notes_play(fl_arr_Instrument tools, fl_arr_Note notes, int64_t frames, int32_t rate, fl_arr_int index, int32_t first, fl_arr_f32 a6);
void nemi_fdg_sound_whole(fl_arr_f32 samples, float peak, fl_arr_i16 a2);
void nemi_fdg_sound_fold(fl_arr_f32 samples, fl_arr_f32 a1);
void nemi_fdg_sound_wav(fl_arr_i16 samples, int32_t channels, int32_t rate, fl_arr_u8 a3);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_sound_words(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_sound_shapes(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_sound_describe(fl_str text, int64_t seed, int32_t take, float duration, fl_arr_int counts, fl_arr_Layer layers);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_music_moods(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_music_styles(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_music_plan(fl_str text, int64_t seed, float duration, float pace, int32_t bars, int32_t beats, fl_str key, fl_str scale, fl_arr_Numbers a8);
int32_t nemi_fdg_music_most(fl_arr_Numbers plan);
int64_t nemi_fdg_music_length(fl_arr_Numbers plan, int32_t rate);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_music_compose(fl_str mood, fl_str style, fl_str scale, fl_arr_Numbers plan, int64_t seed, int32_t rate, fl_arr_StemSize sizes, fl_arr_Instrument tools, fl_arr_Note notes);
void nemi_fdg_voice_fourier(fl_arr_f32 re, fl_arr_f32 im, bool back);
void nemi_fdg_voice_gains(fl_arr_Bin bins, fl_arr_Quiet q, fl_arr_f32 powers, fl_arr_f32 a3);
void nemi_fdg_voice_quiet_start(fl_arr_Bin bins, fl_arr_f32 memory);
void nemi_fdg_voice_quiet(fl_arr_f32 samples, fl_arr_Quiet q, fl_arr_Bin bins, fl_arr_f32 memory);
bool nemi_fdg_voice_frame(fl_arr_f32 samples, fl_arr_Chain c, fl_arr_Quiet q, fl_arr_Bin bins, fl_arr_f32 memory);
void nemi_fdg_voice_write(fl_arr_PacketHead head, fl_arr_u8 payload, fl_arr_u8 a2);
bool nemi_fdg_voice_read(fl_arr_u8 packet, fl_arr_PacketHead a1);
void nemi_fdg_voice_buffer_start(fl_arr_JitterBuffer b, fl_arr_JitterSlot slots, fl_arr_JitterCounts counts);
int32_t nemi_fdg_voice_buffer_arrive(fl_arr_JitterBuffer b, fl_arr_JitterSlot slots, fl_arr_JitterCounts counts, int32_t seq, int32_t flags, int32_t size, int64_t now);
JitterStep nemi_fdg_voice_buffer_pull(fl_arr_JitterBuffer b, fl_arr_JitterSlot slots, fl_arr_JitterCounts counts);
void nemi_fdg_voice_buffer_broken(fl_arr_JitterCounts counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_voice_listeners(fl_arr_RelayRules rules, fl_arr_RelayMember members, fl_arr_long muted, fl_arr_long blocked, fl_arr_long channels, int64_t speaker, int32_t channel);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_voice_route(fl_arr_RelayRules rules, fl_arr_RelayMember members, fl_arr_long muted, fl_arr_long blocked, fl_arr_long channels, fl_arr_RelayTraffic traffic, int64_t sender, fl_arr_u8 packet, int64_t now);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_plain(fl_arr_u8 unit);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_codec_sets(fl_arr_u8 record, bool hevc);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_codec_refusal(int32_t code, bool hevc);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_codec_units(fl_arr_u8 picture, int32_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_codec_stream_units(fl_arr_u8 stream);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_to_stream(fl_arr_u8 d, fl_arr_int parts);
int32_t nemi_fdg_codec_to_picture(fl_arr_u8 stream, bool bare, fl_arr_u8 a2);
bool nemi_fdg_codec_key(fl_arr_u8 picture, int32_t size, bool hevc);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_avc_record(fl_arr_u8 sets, fl_arr_int sizes, int32_t first);
bool nemi_fdg_codec_picture(fl_arr_u8 unit, bool hevc, fl_arr_CodedPicture a2);
bool nemi_fdg_codec_is_709(int32_t matrix, int32_t height);
bool nemi_fdg_codec_aac(fl_arr_u8 record, fl_arr_AacSound a1);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_aac_record(int32_t kind, int32_t rate, int32_t channels);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_codec_esds(fl_arr_u8 record);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_codec_name(fl_arr_u8 record, bool hevc);
int32_t nemi_fdg_movie_part(fl_arr_u8 head, int64_t left, fl_arr_long a2);
int32_t nemi_fdg_movie_most_tracks(fl_arr_u8 moov);
void nemi_fdg_movie_read(fl_arr_u8 moov, int64_t total, fl_arr_MovieHead head, fl_arr_MovieTrack tracks);
int32_t nemi_fdg_movie_samples(fl_arr_u8 moov, int64_t total, int32_t index, fl_arr_MovieSample a3);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_movie_refusal(fl_arr_u8 moov, int64_t total);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_movie_four(int64_t name);
int64_t nemi_fdg_movie_scaled(int64_t a, int64_t by, int64_t of);
int32_t nemi_fdg_movie_key_before(fl_arr_MovieSample samples, int64_t time);
int32_t nemi_fdg_movie_opening(bool quicktime, fl_arr_u8 a1);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_movie_track_refused(fl_arr_MovieOut t, int32_t config);
int32_t nemi_fdg_movie_sample_refused(int32_t frame, int64_t next, bool first, int64_t size, int64_t dts, int64_t duration);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_movie_sample_refusal(int32_t why);
int64_t nemi_fdg_movie_shown(fl_arr_MovieOut t, fl_arr_MovieWritten list);
int64_t nemi_fdg_movie_track_room(int32_t config, int32_t samples);
int32_t nemi_fdg_movie_track(fl_arr_MovieOut t, int32_t id, fl_arr_u8 config, fl_arr_MovieWritten list, bool quicktime, bool wide, fl_arr_u8 a6);
int32_t nemi_fdg_movie_contents(int64_t size, int32_t count, int64_t time, fl_arr_u8 a3);
void nemi_fdg_net_head(int32_t kind, int64_t token, fl_arr_u8 a2);
int32_t nemi_fdg_net_kind(fl_arr_u8 packet, fl_arr_u32 token);
NetLink nemi_fdg_net_start(void);
void nemi_fdg_net_queue(fl_arr_NetLink net, fl_arr_NetPiece pieces, int64_t start, int32_t size, int32_t on_way);
int32_t nemi_fdg_net_receive(fl_arr_NetLink net, fl_arr_NetPiece sent, fl_arr_u8 d, int64_t now, fl_arr_NetPart waiting, fl_arr_u8 held, fl_arr_int gone);
int32_t nemi_fdg_net_packet(fl_arr_NetLink net, fl_arr_NetPiece sent, fl_arr_u8 bytes, int64_t now, int64_t token, fl_arr_NetRound turn, fl_arr_u8 a6);
int32_t nemi_fdg_net_new_snapshot(fl_arr_NetLatest latest, int32_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_net_slice(fl_arr_NetLatest latest, fl_arr_u8 message, int32_t i, int64_t token);
NetNews nemi_fdg_net_news(fl_arr_NetLatest latest, fl_arr_u8 d, fl_arr_u8 room, fl_arr_bool have);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_web_accept_key(fl_str key);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_web_question(fl_str host, fl_str path, fl_str key);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_web_answer(fl_str head, fl_arr_bool good);
bool nemi_fdg_web_agreed(fl_str head, fl_str key);
int32_t nemi_fdg_web_head_end(fl_arr_u8 d);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_WebFrame nemi_fdg_web_frames(fl_arr_u8 d, bool server, fl_arr_WebReading reading);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_web_frame(int32_t code, fl_arr_u8 d, bool server, fl_arr_u32 masks);
int32_t nemi_fdg_web_frame_into(int32_t code, fl_arr_u8 d, bool server, fl_arr_u32 masks, fl_arr_u8 a4);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_web_host(fl_str address, fl_arr_int port);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_web_url(fl_str address, fl_arr_int port);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_web_request(fl_str method, fl_str host, int32_t port, fl_str path, fl_arr_str headers, fl_str body);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_web_response(fl_str raw, bool closed, fl_arr_int status);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_web_question_of(fl_str head, fl_arr_long length);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_web_reply(int32_t status, fl_arr_str headers, fl_str body);
int32_t nemi_fdg_message_read(int32_t kind, fl_arr_u8 d, fl_arr_long row);
int32_t nemi_fdg_message_write(int32_t kind, fl_arr_long row, fl_arr_u8 texts, fl_arr_u8 a3);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_contact_extents(ContactShape shape, fl_arr_f32 points);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_contact_centre(ContactShape shape, fl_arr_f32 points);
float nemi_fdg_contact_area(ContactShape shape, fl_arr_f32 points, fl_arr_u32 corners);
float nemi_fdg_contact_volume(ContactShape shape, fl_arr_f32 points, fl_arr_u32 corners);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_contact_analyse(ContactShape shape, fl_arr_f32 points, fl_arr_u32 corners, float poisson, fl_arr_ContactModel model, fl_arr_f32 omega, fl_arr_f32 radiate, fl_arr_int node);
float nemi_fdg_contact_motion(fl_arr_ContactModel model, fl_arr_int node, fl_arr_f32 motion, int32_t k, float x, float y, float z, float dx, float dy, float dz);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_contact_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_ContactStuff nemi_fdg_contact_materials(void);
ContactBody nemi_fdg_contact_body(ContactStuff m, ContactShape shape, fl_arr_f32 points, fl_arr_u32 corners, int32_t modes, fl_arr_f32 own_omega, fl_arr_f32 radiate, fl_arr_int index, fl_arr_f32 omega, fl_arr_f32 decay, fl_arr_f32 pressure);
void nemi_fdg_contact_drive(ContactBody b, ContactStuff m, ContactShape shape, fl_arr_f32 points, fl_arr_ContactModel model, fl_arr_f32 own_omega, fl_arr_int node, fl_arr_f32 motion, fl_arr_int index, fl_arr_f32 at, fl_arr_f32 along, fl_arr_f32 a11);
float nemi_fdg_contact_inertia(ContactBody b, ContactShape shape, fl_arr_f32 points, fl_arr_f32 at, fl_arr_f32 along);
float nemi_fdg_contact_curvature(ContactBody b, ContactShape shape, fl_arr_f32 points, fl_arr_f32 at);
ContactPulse nemi_fdg_contact_pulse(ContactStuff a, ContactStuff b, float inertia_a, float inertia_b, float radius_a, float radius_b, float speed);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_contact_impact(fl_arr_ContactBody bodies, ContactPulse p, float held, fl_arr_f32 gain, fl_arr_f32 omega, fl_arr_f32 decay, fl_arr_f32 pressure, int32_t rate, float most_seconds);
float nemi_fdg_contact_peak(fl_arr_f32 wave);
float nemi_fdg_contact_decibels(float peak);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_i16 nemi_fdg_contact_clip(fl_arr_f32 wave, float peak, fl_arr_f32 level);
ContactRub nemi_fdg_contact_rub(fl_arr_ContactBody bodies, ContactStuff a, ContactStuff b, float held, int64_t seed, int32_t rate, fl_arr_f32 gain, fl_arr_f32 omega, fl_arr_f32 decay, fl_arr_f32 pressure, fl_arr_f32 bank_a, fl_arr_f32 bank_b);
void nemi_fdg_contact_rub_on(fl_arr_ContactRub r, fl_arr_f32 bank_a, fl_arr_f32 bank_b, fl_arr_f32 a3);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_contact_seamless(fl_arr_f32 run, int32_t lead, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_speech_sound_names(void);
int32_t nemi_fdg_speech_shape(int32_t phoneme);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_speech_number(int64_t number, bool russian);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_speech_transcribe(fl_str word, int32_t language);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_SpeechPhone nemi_fdg_speech_plan(fl_str text, float rate, int32_t language, fl_arr_SpeechWord words, fl_arr_u8 letters, fl_arr_SpeechMade made);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_SpeechMouth nemi_fdg_speech_mouth(fl_arr_SpeechPhone phones, float seconds);
void nemi_fdg_speech_mouth_at(fl_arr_SpeechMouth keys, float time, fl_arr_f32 weights);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_speech_ipa(fl_arr_SpeechPhone phones, fl_arr_SpeechWord words, fl_str text, fl_arr_int owner);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_speech_presets(void);
SpeechVoice nemi_fdg_speech_preset(fl_str name, SpeechVoice before);
SpeechVoice nemi_fdg_speech_varied(SpeechVoice before, int64_t character);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_speech_wrong(SpeechVoice v);
SpeechTable nemi_fdg_speech_table(float seconds, int64_t seed, int32_t rate, int32_t frame, int32_t harmonics, int32_t taps);
void nemi_fdg_speech_frames(fl_arr_SpeechPhone phones, SpeechVoice v, SpeechTable t, fl_arr_f32 phase0, fl_arr_f32 hz_a, fl_arr_f32 hz_b, fl_arr_f32 harm, fl_arr_f32 noise, fl_arr_f32 mod);
void nemi_fdg_speech_render(SpeechTable t, fl_arr_f32 phase0, fl_arr_f32 hz_a, fl_arr_f32 hz_b, fl_arr_f32 harm, fl_arr_f32 noise, fl_arr_f32 mod, int64_t begin, fl_arr_f32 a8);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_i16 nemi_fdg_speech_clip(fl_arr_f32 wave);
bool nemi_fdg_secure_meet(fl_arr_SecureWindow window, fl_arr_u8 d, fl_arr_u8 nonce);
bool nemi_fdg_secure_fresh(fl_arr_SecureWindow window, uint64_t number);
void nemi_fdg_secure_mark(fl_arr_SecureWindow window, uint64_t number);
void nemi_fdg_secure_head(int32_t kind, int64_t session, uint64_t number, fl_arr_u8 head, fl_arr_u8 nonce);
int64_t nemi_fdg_secure_session(fl_arr_u8 d, fl_arr_u64 number);
void nemi_fdg_secure_key_message(bool to_server, int64_t session, fl_arr_u8 salt, fl_arr_u8 a3);
bool nemi_fdg_secure_request(fl_arr_u8 sealed, fl_arr_u8 a1);
int32_t nemi_fdg_secure_requested(fl_arr_u8 d);
void nemi_fdg_secure_challenge(int64_t session, fl_arr_u8 a1);
void nemi_fdg_secure_ping(uint64_t now, fl_arr_u8 a1);
bool nemi_fdg_secure_pong(fl_arr_u8 d, int32_t load, fl_arr_u8 a2);
int32_t nemi_fdg_secure_answered(fl_arr_u8 d, uint64_t now);
void nemi_fdg_ticket_head(uint64_t game, uint64_t until, uint64_t build, fl_arr_u8 a3);
SecureTicket nemi_fdg_ticket_open(fl_arr_u8 d, uint64_t now);
int32_t nemi_fdg_ticket_secret(fl_arr_u8 player, int32_t slot, fl_arr_u8 keys, fl_arr_u8 a3);
SecureTicket nemi_fdg_ticket_read_secret(fl_arr_u8 d);
int32_t nemi_fdg_ticket_size(int32_t server, int32_t player, int32_t sealed);
void nemi_fdg_ticket_pack(SecureTicket t, fl_arr_u8 server, fl_arr_u8 player, fl_arr_u8 keys, fl_arr_u8 sealed, fl_arr_u8 a5);
SecureTicket nemi_fdg_ticket_unpack(fl_arr_u8 d);
AirLink nemi_fdg_air_link(fl_str name, fl_arr_bool known);
AirFate nemi_fdg_air_cross(AirLink l, fl_arr_AirChance chance, fl_arr_u32 burst);
AirFate nemi_fdg_air_between(AirLink a, AirLink b, bool a_off, bool b_off, fl_arr_AirChance chance, fl_arr_u32 burst);
int32_t nemi_fdg_lan_write(int32_t kind, uint64_t game, uint64_t call, int32_t port, fl_arr_u8 label, fl_arr_u8 a5);
LanWord nemi_fdg_lan_read(fl_arr_u8 d, uint64_t game);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_replica_refused(fl_str name, fl_arr_str others, fl_arr_str names, fl_arr_ReplicaDef defs, float priority, float radius, int32_t position);
ReplicaClass nemi_fdg_replica_layout(fl_arr_ReplicaDef defs, int32_t first, int32_t sent, fl_arr_ReplicaField fields, fl_arr_ReplicaField snaps);
void nemi_fdg_replica_press(fl_arr_ReplicaField field, fl_arr_ReplicaValue value, fl_arr_u64 a2);
ReplicaValue nemi_fdg_replica_open(fl_arr_ReplicaField field, fl_arr_u64 numbers);
void nemi_fdg_replica_begin(ReplicaClass c, fl_arr_ReplicaField fields, fl_arr_u64 numbers, fl_arr_ReplicaThing thing, uint64_t epoch);
void nemi_fdg_replica_place(ReplicaClass c, fl_arr_ReplicaField fields, fl_arr_u64 numbers, fl_arr_ReplicaThing thing);
int32_t nemi_fdg_replica_change(fl_arr_ReplicaThing things, fl_arr_ReplicaClass classes, fl_arr_ReplicaField fields, fl_arr_u64 numbers, fl_arr_ReplicaValue values, uint64_t epoch, fl_arr_u64 logged, fl_arr_int log);
bool nemi_fdg_replica_moved(fl_arr_f32 viewers, fl_arr_f32 before, float slack);
ReplicaCells nemi_fdg_replica_cells(fl_arr_ReplicaThing things, float size, bool deep, float usual, fl_arr_int start, fl_arr_ReplicaSpot spots, fl_arr_int lists, fl_arr_int owned);
int64_t nemi_fdg_replica_look(fl_arr_ReplicaThing things, fl_arr_ReplicaSight sights, fl_arr_ReplicaClass classes, fl_arr_ReplicaTrack tracks, fl_arr_ReplicaPeer peer, ReplicaCells cells, float size, bool deep, fl_arr_int start, fl_arr_ReplicaSpot spots, fl_arr_int lists, fl_arr_int owned, fl_arr_f32 viewers, fl_arr_int found);
float nemi_fdg_replica_distance(fl_arr_ReplicaThing things, fl_arr_ReplicaSight sights, fl_arr_ReplicaTrack tracks, int32_t thing, int32_t slot, fl_arr_f32 viewers);
void nemi_fdg_replica_snapshot(fl_arr_ReplicaThing things, fl_arr_ReplicaSight sights, fl_arr_ReplicaClass classes, fl_arr_ReplicaField fields, fl_arr_u64 numbers, fl_arr_ReplicaTrack tracks, fl_arr_ReplicaPeer peer, fl_arr_int listed, fl_arr_int works, fl_arr_int leaves, fl_arr_u64 data, fl_arr_int free, fl_arr_ReplicaSent sent, fl_arr_int found, fl_arr_int changes, fl_arr_f32 viewers, fl_arr_ReplicaTurn now, fl_arr_ReplicaPick picks, fl_arr_ReplicaRank ranks, fl_arr_ReplicaEvent events, fl_arr_u8 a20, fl_arr_ReplicaMade made);
int64_t nemi_fdg_replica_arrived(fl_arr_ReplicaPeer peer, fl_arr_ReplicaSent sent, int64_t newest, int64_t bits, uint64_t now);
ReplicaHead nemi_fdg_replica_read(fl_arr_u8 packet, int64_t newest, fl_arr_ReplicaKnown known, fl_arr_ReplicaHeld held, fl_arr_u64 numbers, fl_arr_ReplicaClass classes, fl_arr_ReplicaField fields, int32_t class_bits, fl_arr_int removed, fl_arr_ReplicaEntry entries, fl_arr_u64 came);
void nemi_fdg_replica_apply(fl_arr_ReplicaClass classes, fl_arr_ReplicaField fields, fl_arr_ReplicaEntry entries, fl_arr_u64 came, fl_arr_ReplicaHeld held, fl_arr_u64 numbers, fl_arr_f64 times, fl_arr_ReplicaValue past, double time, double interval, double shown);
void nemi_fdg_replica_values(fl_arr_ReplicaClass classes, fl_arr_ReplicaField fields, fl_arr_ReplicaKnown known, fl_arr_ReplicaHeld held, fl_arr_f64 times, fl_arr_ReplicaValue past, double time, double newest, double further);
void nemi_fdg_replica_clock_snapshot(fl_arr_ReplicaClock clock, ReplicaPace pace, uint64_t now, double time, int64_t gap);
int32_t nemi_fdg_replica_clock_goes(fl_arr_ReplicaClock clock, ReplicaPace pace, uint64_t now, bool has_snapshot);
int32_t nemi_fdg_replica_patch(fl_arr_u8 old, fl_arr_u8 now, fl_arr_u8 a2);
int32_t nemi_fdg_replica_patched(fl_arr_u8 old, fl_arr_u8 change, fl_arr_u8 a2);
int64_t nemi_fdg_desync_size(DesyncHead head, fl_arr_DesyncPart entries, fl_arr_DesyncLabel labels);
void nemi_fdg_desync_write(DesyncHead head, fl_arr_u8 text, fl_arr_DesyncPart entries, fl_arr_DesyncLabel labels, fl_arr_DesyncValue values, fl_arr_u8 state, fl_arr_u8 a6);
DesyncHead nemi_fdg_desync_read(fl_arr_u8 d, bool counts, fl_arr_DesyncPart entries, fl_arr_DesyncLabel labels, fl_arr_DesyncValue values);
void nemi_fdg_desync_trace_write(DesyncHead head, fl_arr_u8 text, fl_arr_u64 sums, fl_arr_u8 a3);
DesyncHead nemi_fdg_desync_trace_read(fl_arr_u8 d);
void nemi_fdg_desync_trace_sums(fl_arr_u8 d, int32_t at, fl_arr_u64 a2);
int32_t nemi_fdg_desync_differences(fl_arr_u8 a_text, fl_arr_DesyncPart a, fl_arr_DesyncLabel a_labels, fl_arr_DesyncValue a_values, fl_arr_u8 b_text, fl_arr_DesyncPart b, fl_arr_DesyncLabel b_labels, fl_arr_DesyncValue b_values, bool with_values, fl_arr_DesyncFound found);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_desync_value_text(DesyncValue v);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_desync_part_text(int32_t kind, fl_str name, uint64_t id);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_desync_difference_text(fl_str label, int32_t number, DesyncValue a, DesyncValue b, bool has_a, bool has_b);
DesyncSearch nemi_fdg_desync_search(int64_t from, int64_t to, int64_t step);
DesyncSearch nemi_fdg_desync_searched(DesyncSearch s, bool same, bool first);
int32_t nemi_fdg_pace_ahead(int64_t tick, int64_t server_tick, uint64_t since, int64_t turn, double tick_rate, double rate);
double nemi_fdg_pace_speed(int32_t ahead);
int32_t nemi_fdg_pace_asked(double speed);
int32_t nemi_fdg_shown_correct(fl_arr_ShownOffset rows, int32_t count, uint64_t id, float x, float y, float most);
int32_t nemi_fdg_shown_fade(fl_arr_ShownOffset rows, int32_t count, float time, float half);
ShownOffset nemi_fdg_shown_offset(fl_arr_ShownOffset rows, int32_t count, uint64_t id);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_sound_surface_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_sound_surfaces(void);
bool nemi_fdg_sound_space_paint(SoundGrid g, fl_arr_u8 cells, SoundSpot centre, SoundSpot size, float yaw, int32_t surface);
int32_t nemi_fdg_sound_space_start(SoundGrid g, fl_arr_u8 cells, SoundSpot ear);
SoundPlace nemi_fdg_sound_space_room(SoundGrid g, fl_arr_u8 cells, int32_t root);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u64 nemi_fdg_sound_space_search(SoundGrid g, fl_arr_u8 cells, fl_arr_f32 length, fl_arr_int bend, fl_arr_int first, fl_arr_u8 closed, fl_arr_u64 open, int32_t root, float reach, int32_t budget);
SoundWay nemi_fdg_sound_space_path(SoundGrid g, fl_arr_u8 cells, fl_arr_f32 length, fl_arr_int bend, fl_arr_int first, int32_t root, SoundSpot source, SoundSpot ear);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_sound_space_corners(SoundGrid g, fl_arr_u8 cells, fl_arr_f32 length, fl_arr_int bend, int32_t root, SoundSpot source);
float nemi_fdg_mix_gain(MixDistance d, float distance, float hearing);
float nemi_fdg_mix_far(float t, float from);
MixPlaced nemi_fdg_mix_place(MixEar l, MixAir e, MixDistance d, SoundSpot p);
int32_t nemi_fdg_mix_play(fl_arr_MixState state, fl_arr_f32 gains, fl_arr_MixVoice voices, fl_arr_MixGroup groups, fl_arr_MixMusic streams, MixPlay c);
void nemi_fdg_mix_stop(fl_arr_MixState state, fl_arr_MixVoice voices, int64_t id, float fade);
void nemi_fdg_mix_stop_all(fl_arr_MixState state, fl_arr_MixVoice voices, int64_t buses, float fade);
void nemi_fdg_mix_change(fl_arr_MixState state, fl_arr_MixVoice voices, int64_t id, int32_t what, float volume, float pan, float pitch);
void nemi_fdg_mix_pause(fl_arr_MixVoice voices, int64_t id, bool paused);
void nemi_fdg_mix_seek(fl_arr_MixVoice voices, int64_t id, float seconds);
void nemi_fdg_mix_move(fl_arr_MixVoice voices, int64_t id, float x, float y, float z);
void nemi_fdg_mix_level(fl_arr_MixState state, fl_arr_MixVoice voices, bool field, float enclosed);
bool nemi_fdg_mix_begin(fl_arr_MixState state, int32_t n);
void nemi_fdg_mix_duck(fl_arr_MixState state, fl_arr_MixVoice voices, int32_t n);
void nemi_fdg_mix_voice(fl_arr_MixState state, fl_arr_f32 gains, fl_arr_MixVoice voices, int32_t i, fl_arr_i16 pcm, fl_arr_f32 ring, int64_t head, int32_t ready, fl_arr_f32 a8, fl_arr_f32 send, int32_t n, SoundGrid g, fl_arr_u8 cells, fl_arr_f32 length, fl_arr_int bend, fl_arr_int first, int32_t root);
bool nemi_fdg_mix_music_switch(fl_arr_MixState state, fl_arr_MixMusic streams, bool same);
int32_t nemi_fdg_mix_music_start(fl_arr_MixState state, fl_arr_MixMusic streams, float fade, bool back);
void nemi_fdg_mix_music_opens(fl_arr_MixState state, fl_arr_MixMusic streams, int32_t m, fl_arr_int order);
void nemi_fdg_mix_music_block(fl_arr_MixMusic streams, int32_t m);
void nemi_fdg_mix_music_stop(fl_arr_MixState state, fl_arr_MixMusic streams, float fade);
int32_t nemi_fdg_mix_music_turn(fl_arr_MixState state, fl_arr_f32 gains, fl_arr_MixMusic streams, int32_t m, fl_arr_int order, fl_arr_MixTrack tracks, fl_arr_MixLayer layers, fl_arr_f32 decoded, fl_arr_f32 track, fl_arr_f32 a9, int32_t n, int32_t answer);
int32_t nemi_fdg_mix_echo_lines(int32_t rate, fl_arr_MixEcho lines);
float nemi_fdg_mix_echo_size(float size);
float nemi_fdg_mix_echo_seconds(float seconds);
float nemi_fdg_mix_echo_damping(float damping);
void nemi_fdg_mix_echo(fl_arr_MixEcho lines, fl_arr_f32 held, fl_arr_f32 input, fl_arr_f32 a3, int32_t n, float feedback, float damp, float wet);
void nemi_fdg_mix_limit(fl_arr_MixState state, fl_arr_f32 a1, int32_t n);
HapSample nemi_fdg_haptics_sample(fl_arr_HapKey keys, float duration, float intensity, float sharpness, float t);
HapMotors nemi_fdg_haptics_motors(float intensity, float sharpness);
int32_t nemi_fdg_haptics_pattern(fl_arr_HapKey keys, float duration, float intensity, float sharpness, float scale, int32_t step, fl_arr_u16 ms, fl_arr_u8 strong, fl_arr_u8 sharp);
float nemi_fdg_haptics_level(float low, float high, float curve, float gain, float threshold, float magnitude);
int32_t nemi_fdg_haptics_fire(fl_arr_HapRule rules, int32_t first, int32_t n, int32_t event, float magnitude, double now, fl_arr_int which, fl_arr_f32 levels);
int32_t nemi_fdg_haptics_room(fl_arr_HapVoice voices, int32_t priority);
HapMix nemi_fdg_haptics_advance(fl_arr_HapVoice voices, fl_arr_HapKey keys, int32_t stride, fl_arr_HapChannel channels, float dt, bool pad);
float nemi_fdg_haptics_strength(float v);
int32_t nemi_fdg_haptics_ways(fl_arr_HapState state, int32_t target, bool pad);
HapStep nemi_fdg_haptics_turn(fl_arr_HapState state, fl_arr_HapVoice voices, fl_arr_HapKey keys, int32_t stride, fl_arr_HapChannel channels, float seconds, bool pad, bool motors, bool phone);
HapRide nemi_fdg_haptics_ride(fl_arr_HapWheel before, fl_arr_HapWheel now, HapRide last, float speed, float heave, float dt, float kerb);
HapHurt nemi_fdg_haptics_hurt(fl_arr_HapBody state, int64_t health, int64_t shots, int64_t life);
float nemi_fdg_haptics_closing(float ax, float ay, float az, float bx, float by, float bz, float nx, float ny, float nz);
float nemi_fdg_haptics_quake(float magnitude, float dx, float dz, float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_haptics_read(fl_str text, bool more);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_haptics_write(fl_arr_u8 bytes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_haptics_effect(fl_str id, fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_haptics_wish(fl_str text, fl_arr_HapWish into);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_haptics_wish_text(float strength, bool enabled, bool gamepad, bool phone);
InputAmount nemi_fdg_input_modify(InputAmount v, fl_arr_InputModifier list);
int32_t nemi_fdg_input_frame(fl_arr_InputAction actions, fl_arr_InputContext contexts, fl_arr_InputBinding bindings, fl_arr_InputModifier modifiers, fl_arr_InputTrigger triggers, fl_arr_InputControl controls, fl_arr_InputRun runs, fl_arr_InputRun acts, fl_arr_InputState states, fl_arr_InputEvent a9, float seconds);
void nemi_fdg_input_set(fl_arr_InputControl controls, int32_t i, float value);
void nemi_fdg_input_set_all(fl_arr_InputControl controls, fl_arr_int places, fl_arr_f32 values);
void nemi_fdg_input_move(fl_arr_InputControl controls, int32_t i, float value);
void nemi_fdg_input_seed(fl_arr_InputAction actions, InputContext context, fl_arr_InputBinding bindings, fl_arr_InputModifier modifiers, fl_arr_InputControl controls, fl_arr_InputRun runs, fl_arr_InputRun acts, fl_arr_InputState states);
void nemi_fdg_input_forget(fl_arr_InputRun runs, int32_t first, int32_t n);
bool nemi_fdg_input_number(fl_arr_u64 ids);
int32_t nemi_fdg_input_rebind(fl_arr_InputBinding bindings, int32_t first, int32_t n, uint64_t id, int32_t control, int32_t policy, fl_arr_int other);
bool nemi_fdg_input_acyclic(int32_t n, fl_arr_int from, fl_arr_int to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_input_conflicts(fl_arr_InputContext contexts, fl_arr_InputBinding bindings, int32_t controls, bool active_only, int64_t limit, fl_arr_long total);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_input_read(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_input_write(fl_arr_u8 bytes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_input_profile_read(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_input_profile_write(fl_arr_u8 bytes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_input_context_name(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_input_device_name(int32_t device);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_input_control_names(int32_t device);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_input_control_text(int32_t device, int32_t code, int32_t index);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_input_preset(int32_t kind);
TouchStep nemi_fdg_touch_step(fl_arr_TouchFinger fingers, fl_arr_TouchPair pair, int32_t kind, int64_t id, float x, float y);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_voice_normalize(fl_str text);
VoiceNumber nemi_fdg_voice_number(fl_arr_str words, int32_t at);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_voice_ready(fl_str pattern);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_voice_find(fl_arr_str patterns, fl_str text);
HandState nemi_fdg_hand_gestures(fl_arr_f32 places, HandRules rules, HandState was);
HandState nemi_fdg_hand_controls(fl_arr_f32 places, HandRules rules, HandState was, bool held, bool seen, bool drives, fl_arr_f32 buttons, fl_arr_f32 axes);
void nemi_fdg_input_move_all(fl_arr_InputControl controls, fl_arr_int places, fl_arr_f32 values);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_sound_bank(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_sound_bank_music(fl_str name, fl_str text);
float nemi_fdg_sound_audible(fl_arr_ChoiceSound sounds, MixEar ear, MixDistance usual, int32_t id, ChoiceSpot p);
bool nemi_fdg_sound_ready(fl_arr_ChoiceSound sounds, fl_arr_f32 groups, fl_arr_f64 last, fl_arr_f64 last_group, int32_t id, double time);
ChoiceMade nemi_fdg_sound_choose(fl_arr_ChoiceSound sounds, fl_arr_f32 groups, fl_arr_f64 last, fl_arr_f64 last_group, fl_arr_int variants, fl_arr_u32 random, MixEar ear, ChoiceAsk ask);
float nemi_fdg_sound_loudness(fl_arr_i16 samples);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_sound_settings(ChoiceMix m, fl_arr_f32 volumes, fl_arr_u8 silent);
void nemi_fdg_sound_settings_read(fl_str text, fl_arr_ChoiceMix m, fl_arr_f32 volumes, fl_arr_u8 silent);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_speech_bank(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_speech_line_key(fl_str text);
void nemi_fdg_speech_align(fl_arr_i16 samples, int32_t channels, int32_t rate, fl_arr_SpeechPhone phones, float seconds, fl_arr_f32 times);
RigStep nemi_fdg_xr_frame(fl_arr_XrStand places, fl_arr_RigDrive state, RigRules r, RigStick s);
float nemi_fdg_xr_heading(XrStand p);
XrStand nemi_fdg_xr_world(XrStand p, float x, float y, float z, float yaw);
XrStand nemi_fdg_xr_hold(XrStand hand, XrStand thing, bool far);
XrStand nemi_fdg_xr_held(XrStand hand, XrStand from);
XrMotion nemi_fdg_xr_thrown(fl_arr_XrSample ring, int32_t next, int32_t count, double window);
XrMotion nemi_fdg_xr_driven(XrStand is, XrStand to, float seconds, float most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_xr_arc(XrStand hand, ArcRules r);
ArcEnd nemi_fdg_xr_arc_end(XrStand hand, ArcRules r, float x, float y, float z, float up_x, float up_y, float up_z, bool walkable);
PanelFrame nemi_fdg_xr_panel(float x, float y, float z, double yaw, double pitch, float width, float height, float density, int32_t pixels_wide, int32_t pixels_high);
PanelHit nemi_fdg_xr_panel_ray(PanelFrame f, float x, float y, float z, float way_x, float way_y, float way_z, float most, bool beside);
PanelHit nemi_fdg_xr_panel_poke(PanelFrame f, float x, float y, float z);
int32_t nemi_fdg_xr_panels(fl_arr_PanelHand hands, fl_arr_XrStand aims, fl_arr_XrStand tips, fl_arr_u8 chosen, fl_arr_PanelFrame panels, PanelRules r, fl_arr_PanelEvent a6);
int32_t nemi_fdg_xr_panels_leave(fl_arr_PanelHand hands, fl_arr_PanelEvent a1);
void nemi_fdg_xr_panel_matrix(PanelFrame f, fl_arr_f32 m);
void nemi_fdg_xr_beam_matrix(fl_arr_f32 from, fl_arr_f32 to, float thick, fl_arr_f32 m);
void nemi_fdg_xr_step(fl_arr_Fix at, fl_arr_Fix move, fl_arr_Fix law, Fix seconds, bool turns);
int32_t nemi_fdg_xr_jump(Three__1945 from, Three__1945 to, Fix turn, Fix most, Fix wait);
Fix nemi_fdg_xr_jump_turn(Fix yaw, Fix turn);
bool nemi_fdg_xr_reaches(Three__1945 hand, Three__1945 rig, Three__1945 thing, Fix reach, Fix hold);
Three__1945 nemi_fdg_xr_short(Three__1945 v, Fix most);
void nemi_fdg_xr_upright(fl_arr_Fix q);
void nemi_fdg_xr_step_float(fl_arr_Float at, fl_arr_Float move, fl_arr_Float law, Float seconds, bool turns);
int32_t nemi_fdg_xr_jump_float(Three__1947 from, Three__1947 to, Float turn, Float most, Float wait);
Float nemi_fdg_xr_jump_turn_float(Float yaw, Float turn);
bool nemi_fdg_xr_reaches_float(Three__1947 hand, Three__1947 rig, Three__1947 thing, Float reach, Float hold);
Three__1947 nemi_fdg_xr_short_float(Three__1947 v, Float most);
void nemi_fdg_xr_upright_float(fl_arr_Float q);
void nemi_fdg_ar_wind(fl_arr_f32 points);
float nemi_fdg_ar_area(fl_arr_f32 points);
bool nemi_fdg_ar_inside(fl_arr_f32 points, float wide, float deep, float x, float z);
int32_t nemi_fdg_ar_hits(fl_arr_ArSheet sheets, fl_arr_f32 points, float x, float y, float z, float way_x, float way_y, float way_z, float most, fl_arr_ArTouch a9);
void nemi_fdg_ar_compare(fl_arr_ArSheet was, fl_arr_f32 old, fl_arr_ArSheet now, fl_arr_f32 points, bool floors, bool walls, fl_arr_u8 fate, fl_arr_u8 gone);
void nemi_fdg_ar_follow(fl_arr_ArPin pins, fl_arr_ArPin seen, fl_arr_u8 fate);
ArSpot nemi_fdg_ar_spot(XrStand p, float x, float y, float z, float yaw);
int32_t nemi_fdg_ar_frame_at(fl_arr_f64 times, double time, bool round);
XrStand nemi_fdg_ar_sheet(XrStand p, float x, float y, float z, fl_arr_f32 from, fl_arr_f32 a5);
XrStand nemi_fdg_ar_from_matrix(fl_arr_f32 m);
void nemi_fdg_ar_to_matrix(XrStand p, fl_arr_f32 m);
XrStand nemi_fdg_ar_upright(XrStand p, int32_t quarters);
ArGlow nemi_fdg_ar_light_of_grey(float grey, float red, float green, float blue);
ArGlow nemi_fdg_ar_light_of_heat(float lumens, float kelvin);
ArMap nemi_fdg_ar_backwards(ArMap t);
ArSight nemi_fdg_ar_sight(fl_arr_f32 m);
float nemi_fdg_ar_window_depth(float metres, float low, float high, bool half);
void nemi_fdg_ar_pack(int32_t wide, int32_t high, fl_arr_u8 y, int32_t y_row, fl_arr_u8 cb, fl_arr_u8 cr, int32_t c_row, int32_t gap, fl_arr_u8 luma, fl_arr_u8 chroma);
void nemi_fdg_ar_pack_pairs(int32_t wide, int32_t high, fl_arr_u8 y, int32_t y_row, fl_arr_u8 pairs, int32_t c_row, fl_arr_u8 luma, fl_arr_u8 chroma);
void nemi_fdg_ar_metres(fl_arr_u16 from, int32_t wide, int32_t high, int32_t row, fl_arr_f32 a4);
void nemi_fdg_ar_sure(fl_arr_f32 far, fl_arr_u8 trust, int32_t least);
float nemi_fdg_ar_far_at(fl_arr_f32 far, ArMap t, int32_t wide, int32_t high, float u, float v);
vec3 nemi_fdg_ar_colour_at(fl_arr_u8 luma, fl_arr_u8 chroma, ArMap t, int32_t wide, int32_t high, float u, float v);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_ar_film(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_ar_shot(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_ar_shot_text(double time, int32_t seen, XrStand eye, ArSight sight, ArGlow light, fl_arr_ArSheet sheets, fl_arr_f32 points);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_ar_film_text(fl_arr_str shots);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_ar_film_info(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_ar_film_meet(fl_str text, double time, float x, float y, float z, float way_x, float way_y, float way_z);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_ar_probe(fl_str name, int32_t seen, ProbeCount n, ArGlow light, XrStand eye, ArSight sight, fl_arr_f32 far);
XrWebFrame nemi_fdg_webxr_frame(fl_arr_f32 d, fl_arr_XrStand stands, fl_arr_f32 buttons, fl_arr_f32 axes, fl_arr_XrKnot joints, fl_arr_ScreenRay rays, fl_arr_ArSheet sheets, fl_arr_f32 points);
int32_t nemi_fdg_webxr_views(fl_arr_f32 d, fl_arr_WebView a1);
ArSight nemi_fdg_webxr_sight(fl_arr_f32 m);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_xr_fields(fl_str component);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_xr_values(fl_str component, fl_arr_f64 numbers, fl_arr_str words);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_openxr_actions(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_openxr_profiles(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_openxr_extensions(void);
void nemi_fdg_openxr_pad(fl_arr_f32 values, fl_arr_f32 buttons, fl_arr_f32 axes);
HandBuzz nemi_fdg_xr_buzz(float strength, float seconds, float pitch);
vec2 nemi_fdg_xr_blend(float heavy, float light, float low, float high);
int32_t nemi_fdg_xr_free_slot(int32_t used, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PlugPart nemi_fdg_plugin_read(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_plugin_fault(PlugPart part);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_plugin_plain(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_plugin_write(fl_arr_PlugPart parts, fl_str words, fl_str platform);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_plugin_quote(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_plugin_bare(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_key_table(int32_t system);
int32_t nemi_fdg_key_browser(fl_str code);
int32_t nemi_fdg_key_named(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_window_problems(fl_str text);
WindowPlan nemi_fdg_window_plan(fl_str text, fl_str system, int32_t width, int32_t height, bool fixed);
bool nemi_fdg_graphics_known(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_graphics_problems(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_graphics_name(fl_str text, fl_str system);
bool nemi_fdg_web_gpu(fl_str name, fl_str asked, bool built);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_web_gpu_slow(fl_str vendor, fl_str kind, fl_str about);
bool nemi_fdg_two_gpus(fl_str system);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_gpu_problems(fl_str text);
int32_t nemi_fdg_gpu_choice(fl_str text, fl_str system);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_gpu_with(fl_str text, fl_str system, int32_t choice);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_content_sources(fl_str packaging, fl_str more);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_typed(fl_str text);
bool nemi_fdg_may_open(fl_str url);
bool nemi_fdg_content_inside(fl_str path);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_content_below(fl_str path, fl_str root);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_content_whole(fl_str path, fl_str root);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_content_places(fl_str path, fl_str root, fl_str hosted, fl_str own);
double nemi_fdg_frame_time(double now, double last, bool fixed);
void nemi_fdg_host_picture(fl_arr_u8 rgba, int32_t width, int32_t height, bool upward, fl_arr_u8 a4);
void nemi_fdg_host_pointer(fl_arr_u8 rgba, fl_arr_u8 a1, int32_t count);
bool nemi_fdg_host_pointer_fits(int32_t width, int32_t height, int32_t x, int32_t y);
void nemi_fdg_window_shape(fl_arr_int rect, int32_t edge, int32_t border_x, int32_t border_y, float aspect);
int32_t nemi_fdg_window_presence(fl_str background, fl_str no_focus, bool agent);
bool nemi_fdg_window_agent(fl_arr_str flags);
int32_t nemi_fdg_window_asked(fl_str argument);
int32_t nemi_fdg_held_touch(fl_arr_HeldTouch list, int32_t count, HeldTouch touch);
int32_t nemi_fdg_held_touch_gone(fl_arr_HeldTouch list, int32_t count, int32_t id);
int32_t nemi_fdg_held_key(fl_arr_int keys, int32_t count, int32_t key);
int32_t nemi_fdg_held_key_gone(fl_arr_int keys, int32_t count, int32_t key);
bool nemi_fdg_input_stalled(int64_t last, int64_t now, int64_t most);
bool nemi_fdg_gpu_card(fl_str name);
int32_t nemi_fdg_gpu_kind(fl_str address, int32_t vendor, int64_t memory);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_gpu_offload(fl_arr_str addresses, fl_arr_str drivers, fl_arr_int vendors, fl_arr_long memory, fl_arr_bool boot);
double nemi_fdg_host_memory(fl_str info, fl_str name);
int32_t nemi_fdg_host_heat(int32_t status, bool android);
void nemi_fdg_sim_headset(fl_arr_SimHeadset state, SimKeys keys, SimRules rules, fl_arr_XrStand stands, fl_arr_f32 pads, fl_arr_XrKnot joints);
void nemi_fdg_sim_hand(XrStand palm, bool right, float pinch, float grab, float point, fl_arr_XrKnot joints);
FromYuv nemi_fdg_video_from_yuv(bool old, bool limited);
ToYuv nemi_fdg_video_to_yuv(bool old, bool limited);
int32_t nemi_fdg_video_pixel(int32_t y, int32_t u, int32_t v, FromYuv k);
void nemi_fdg_video_rgba(fl_arr_u8 y, fl_arr_u8 u, fl_arr_u8 v, int32_t width, int32_t height, int32_t row_y, int32_t row_c, bool apart, FromYuv k, fl_arr_int a9);
void nemi_fdg_video_nv12(fl_arr_int rgba, int32_t width, int32_t height, ToYuv k, fl_arr_u8 y, fl_arr_u8 uv, int32_t row_y, int32_t row_c);
int32_t nemi_fdg_video_middle(int32_t a, int32_t b, int32_t c, int32_t d);
void nemi_fdg_video_halve(fl_arr_int rgba, int32_t width, int32_t height, fl_arr_int a3);
void nemi_fdg_video_nearest(fl_arr_int rgba, int32_t width, int32_t height, fl_arr_int a3, int32_t to_width, int32_t to_height);
MediaTime nemi_fdg_media_lasting(MediaTime t, int64_t us);
int32_t nemi_fdg_media_rate(int32_t permille);
MediaTime nemi_fdg_media_play(MediaTime t);
MediaTime nemi_fdg_media_seek(MediaTime t, int64_t us);
MediaTime nemi_fdg_media_advance(MediaTime t, int64_t us);
MediaTime nemi_fdg_media_follow(MediaTime t, int64_t heard);
FramePick nemi_fdg_media_pick(fl_arr_long times, int64_t now);
VideoVoice nemi_fdg_media_voice(VideoVoice v, float time, int64_t us, int64_t duration, bool leads);
int64_t nemi_fdg_media_heard(float seconds, int32_t loops, int64_t duration);
void nemi_fdg_media_samples(fl_arr_u8 d, int32_t kind, fl_arr_f32 a2);
void nemi_fdg_media_shorts(fl_arr_f32 heard, fl_arr_i16 a1);
void nemi_fdg_media_clip(fl_arr_f32 heard, int32_t channels, int32_t kept, fl_arr_i16 a3);
int32_t nemi_fdg_camera_way(fl_arr_CameraWay ways, int32_t width, int32_t height, int32_t fps);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_camera_jpeg(fl_arr_u8 picture);
ClipSize nemi_fdg_clip_size(int32_t w, int32_t h, int32_t most_w, int32_t most_h);
int64_t nemi_fdg_clip_ticks(int64_t us);
bool nemi_fdg_clip_due(ClipPace p, int64_t us, int32_t fps, double most_seconds);
ClipPace nemi_fdg_clip_offer(ClipPace p, int64_t us, int32_t fps, double most_seconds, bool room);
ClipCut nemi_fdg_clip_trim(fl_arr_ClipPicture pictures, fl_arr_ClipSound sounds, double seconds, int32_t rate, int32_t fps);
ClipPlan nemi_fdg_clip_plan(fl_arr_ClipPicture pictures, fl_arr_ClipSound sounds, int32_t rate, int32_t fps, int64_t head, bool plain, bool heard, fl_arr_ClipEntry shown, fl_arr_ClipEntry played);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_hpack_plain(fl_str d, fl_arr_bool good);
int32_t nemi_fdg_hpack_size(fl_str s);
void nemi_fdg_hpack_code(fl_str s, fl_arr_u8 a1);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_hpack_read(fl_arr_HeadTable t, fl_arr_HeadKept kept, fl_arr_u8 bytes, fl_str block, int32_t most);
int32_t nemi_fdg_hpack_write(fl_arr_str list, fl_arr_u8 a1);
LinkState nemi_fdg_link_start(bool client);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_link_hello(bool client);
LinkStep nemi_fdg_link_hear(fl_arr_LinkState link, fl_arr_LinkStream streams, fl_arr_u8 d, int32_t from, fl_arr_u8 a4);
int32_t nemi_fdg_link_heads(fl_arr_LinkState link, fl_arr_LinkStream streams, int64_t id, fl_arr_str heads, bool last, fl_arr_u8 a5);
bool nemi_fdg_link_say(fl_arr_LinkState link, fl_arr_LinkStream streams, int64_t id, int64_t size, bool last);
int32_t nemi_fdg_link_cuts(fl_arr_LinkState link, fl_arr_LinkStream streams, fl_arr_LinkCut a2, fl_arr_u8 starts);
bool nemi_fdg_link_waiting(LinkState link, fl_arr_LinkStream streams, int64_t id);
void nemi_fdg_link_reset(fl_arr_LinkState link, fl_arr_LinkStream streams, int64_t id, int64_t code, fl_arr_u8 a4);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_link_away(LinkState link, int64_t code, fl_str why);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_link_ping(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_link_fault(int32_t i);
int32_t nemi_fdg_link_fault_code(int32_t i);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_grpc_target(fl_str s, fl_arr_int port, fl_arr_bool safe);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_grpc_timeout(uint64_t ms);
int32_t nemi_fdg_grpc_from_http(int32_t status);
int32_t nemi_fdg_grpc_status(fl_str s);
int32_t nemi_fdg_grpc_escaped(fl_str s, fl_arr_u8 a1);
int32_t nemi_fdg_grpc_unescaped(fl_arr_u8 s);
int32_t nemi_fdg_grpc_lines(fl_arr_u8 block, fl_arr_HeadLine a1);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_grpc_own_header(fl_str name);
int64_t nemi_fdg_grpc_again(int32_t tries, int64_t first, int64_t most, int64_t percent, bool asked, fl_str said);
int32_t nemi_fdg_grpc_pieces(fl_arr_u8 d, int32_t from, fl_arr_Piece a2);
HttpRead nemi_fdg_http_start(bool answer);
int32_t nemi_fdg_http_head(fl_arr_HttpRead h, fl_arr_u8 d, bool only, fl_arr_HttpTake take, fl_arr_HeadLine a4);
HttpTake nemi_fdg_http_body(fl_arr_HttpRead h, fl_arr_u8 d, int32_t from);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_http_fault(int32_t i);
WebFrame nemi_fdg_web_first_frame(fl_arr_u8 d, bool masked, int64_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_voice_settings_write(ChatSettings s, fl_str device, fl_arr_ChatVolume volumes, fl_arr_long muted);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_voice_settings_read(fl_str text, fl_arr_ChatSettings a1, fl_arr_ChatVolume volumes, fl_arr_long muted, fl_arr_int count);
float nemi_fdg_voice_level(fl_arr_f32 samples);
void nemi_fdg_city_look(fl_arr_CityThing things, fl_arr_CityBook book, int32_t tick, int32_t rest, fl_arr_CityState a4);
void nemi_fdg_city_forget(fl_arr_CityBook book, int32_t tick, int32_t after);
void nemi_fdg_city_squares(fl_arr_CityState states, fl_arr_long order);
void nemi_fdg_city_moved(fl_arr_CityTold from, fl_arr_CityTold to);
void nemi_fdg_city_see(fl_arr_CityState states, fl_arr_long order, fl_arr_CityShot shots, fl_arr_CityTold told, fl_arr_CityEye eye, fl_arr_int work, fl_arr_long kinds, fl_arr_u8 a7, fl_arr_int sizes);
int32_t nemi_fdg_city_news(fl_arr_CityNews list, fl_arr_str texts, int32_t tick, fl_arr_u8 a3, fl_arr_int sizes);
int32_t nemi_fdg_city_read_news(fl_arr_u8 b, int32_t jump, int32_t message, int32_t chat, fl_arr_CityNews a4);
int32_t nemi_fdg_city_premises(fl_arr_CityPremise now, fl_arr_CityPremise told, fl_arr_u8 a2, fl_arr_int sizes);
int32_t nemi_fdg_city_premises_of(fl_arr_u8 b);
void nemi_fdg_city_read_premises(fl_arr_u8 b, fl_arr_CityPremise a1);
CityHead nemi_fdg_city_read_snapshot(fl_arr_u8 b, int32_t newest, fl_arr_CityUnit units, fl_arr_CityFlying shots);
int32_t nemi_fdg_city_read_standing(fl_arr_u8 b, fl_arr_CityUnit units);
int32_t nemi_fdg_city_read_gone(fl_arr_u8 b, fl_arr_int ids);
int32_t nemi_fdg_city_small_packet(int32_t kind, fl_arr_long v, fl_arr_u8 a2);
bool nemi_fdg_city_read_small(fl_arr_u8 b, fl_arr_long v);
int32_t nemi_fdg_city_hello(int64_t protocol, int64_t content, fl_str name, fl_arr_u8 ticket, fl_arr_u8 a4);
int32_t nemi_fdg_city_read_hello(fl_arr_u8 b, int64_t protocol, int64_t content);
bool nemi_fdg_city_guest_name(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_city_ticket(fl_arr_u8 key, fl_str player, int64_t until);
int64_t nemi_fdg_city_until(fl_arr_u8 ticket);
void nemi_fdg_city_hero(fl_arr_CityHero h, fl_arr_CityStick sticks, double time, double late, double part, double seconds, double gain, double loss, bool guess, fl_arr_f64 a9);
void nemi_fdg_city_hero_turns(fl_arr_CityHero h, double part);
bool nemi_fdg_city_hero_told(fl_arr_CityHero h, double x, double z, double every, bool other);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_city_hex(fl_arr_u8 b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_city_from_hex(fl_str s);
int64_t nemi_fdg_match_tick(HostClock clock, int64_t now);
int64_t nemi_fdg_match_done(HostClock clock, int64_t now, int64_t lag, int64_t next, int64_t ready, int64_t last);
bool nemi_fdg_match_fits(fl_arr_u8 seats, int32_t teams, int32_t size);
int32_t nemi_fdg_match_next(fl_arr_QueueGuest guests, fl_arr_int maps, QueueRules rules, int64_t now, int32_t from, fl_arr_int group, fl_arr_int common, fl_arr_int counts);
void nemi_fdg_match_seats(fl_arr_int ratings, fl_arr_u8 teams_of, int32_t teams, fl_arr_int order, fl_arr_int a4);
void nemi_fdg_match_rate(fl_arr_EloRow rows, fl_arr_EloSeat seats, int32_t winner);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Layer nemi_fdg_synth_layers(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_synth_fault(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_contact_file(fl_str text, fl_str path, int32_t part);
void nemi_fdg_bang_order(fl_arr_BangHit hits, fl_arr_int a1);
BangBlow nemi_fdg_bang_blow(BangPlace a, BangPlace b, float x, float y, float z, float nx, float ny, float nz, float speed, int32_t resting);
int32_t nemi_fdg_rub_order(fl_arr_RubBody bodies, fl_arr_RubTouch touches, fl_arr_RubFound a2);
int32_t nemi_fdg_rub_wanted(int32_t queued, int32_t ahead, int32_t tick);
float nemi_fdg_rub_block(fl_arr_f32 samples, float level, float before);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_neural_file(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_NeuralId nemi_fdg_neural_piper(fl_arr_VoiceLetter line, fl_arr_VoiceSymbol known, fl_arr_long numbers, fl_arr_u8 unknown);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_NeuralId nemi_fdg_neural_kokoro(fl_arr_VoiceLetter line, fl_arr_VoiceSymbol known, fl_arr_long numbers, fl_arr_u8 unknown);
int32_t nemi_fdg_neural_piece(fl_arr_VoiceLetter line, fl_arr_VoiceSymbol known, int32_t first, int32_t most, bool kokoro);
void nemi_fdg_neural_times(fl_arr_NeuralId ids, fl_arr_f32 widths, int64_t base, int64_t samples, int32_t first, int32_t last, fl_arr_VoiceTime a6);
void nemi_fdg_neural_level(fl_arr_f32 samples, float volume);
void nemi_fdg_neural_retime(fl_arr_SpeechPhone phones, fl_arr_VoiceLetter line, fl_arr_VoiceTime said, fl_arr_f32 words, double total, int32_t rate);
SpokenKey nemi_fdg_speech_spoken(SpeechVoice v, int32_t language, bool vary, int64_t character, fl_str neural, int32_t speaker, fl_str style, fl_str text);
bool nemi_fdg_texture_block(Format format, fl_arr_u8 data, fl_arr_u8 a2);
bool nemi_fdg_texture_picture(Format format, fl_arr_u8 data, int32_t width, int32_t height, bool solid, fl_arr_u8 a5);
int32_t nemi_fdg_ktx2_open(fl_arr_u8 file, Texture *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_ktx2_level(fl_arr_u8 file, Texture t, int32_t level, fl_arr_u8 a3); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_dds_open(fl_arr_u8 file, Texture *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_dds_level(fl_arr_u8 file, Texture t, int32_t level, fl_arr_u8 a3); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int64_t nemi_fdg_texture_level_size(Texture t, int32_t level);
int32_t nemi_fdg_dds_picture_open(fl_arr_u8 file, Texture *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_dds_picture(fl_arr_u8 file, Texture t, fl_arr_u8 a2, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_blp(fl_arr_u8 file, fl_arr_int size);
bool nemi_fdg_texture_pack_level(fl_arr_u8 rgba, int32_t width, int32_t height, Format format, fl_arr_u8 a4);
bool nemi_fdg_texture_half(fl_arr_u8 rgba, int32_t width, int32_t height, bool colour, bool normal, fl_arr_u8 a5);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_texture_pack(fl_arr_u8 rgba, int32_t width, int32_t height, Format format, bool colour, bool normal, bool mips, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_texture_wrap(int32_t width, int32_t height, Format format, bool colour, int32_t levels, fl_arr_u8 data, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
float nemi_fdg_texture_light(float v);
int32_t nemi_fdg_model_vertices(ModelFormat format, fl_arr_u8 file);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_file(ModelFormat format, fl_arr_u8 file, fl_str path, fl_arr_DraftVertex room, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str_str__int exact, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int_str_str__void embedded, fl_fn_DraftTexture_str_str_str__int texture, fl_fn_str_int__void alias, fl_fn_int_DraftMaterial_str_str_str__int dress, fl_fn_DraftCorners__void corners, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_fn_More_str__void more, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_model_tangents(fl_arr_DraftVertex vertices, fl_arr_int indices, int32_t first, int32_t count);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_texture_make(fl_str description, fl_arr_int size, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_texture_patterns(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_texture_palette(fl_str pattern);
float nemi_fdg_texture_noise(float u, float v, int32_t period, int32_t octaves, int64_t seed);
float nemi_fdg_texture_cells(float u, float v, int32_t period, int64_t seed);
int32_t nemi_fdg_relief_make(fl_arr_u8 colours, fl_arr_u8 relief, ReliefTile tile, fl_arr_f32 heights, fl_arr_f32 normals, fl_arr_f64 numbers); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_relief_sample(fl_arr_f32 heights, fl_arr_f32 normals, int32_t width, int32_t height, float u, float v, fl_arr_f32 a6);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_strata_build(fl_arr_decimate_Point points, fl_arr_int indices, fl_arr_f32 values, fl_arr_f32 weights, StrataOptions options, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_strata_part(fl_arr_f32 vertices, fl_arr_u32 words, fl_arr_int indices, int32_t first, int32_t count, fl_arr_int marks, StrataOptions options, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_strata_same_contour(fl_arr_int a, fl_arr_int b); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_strata_audit(fl_arr_int nodes, fl_arr_int indices, fl_arr_long counts); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_strata_seams(fl_arr_f32 points, fl_arr_int indices, fl_arr_int parts, fl_arr_f32 moves, bool tolerant, fl_arr_long counts); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_subsurface_apply(fl_str text, fl_str name, fl_arr_f32 numbers, fl_arr_int marks, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_subsurface_preset(fl_str name, fl_arr_f32 numbers, fl_arr_int marks);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_subsurface_presets(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_subsurface_text(fl_arr_f32 numbers, fl_arr_int marks, fl_str name);
void nemi_fdg_subsurface_pack(fl_arr_f32 numbers, fl_arr_int marks, int32_t source, fl_arr_f32 a3);
void nemi_fdg_subsurface_from_old(float thin, float strength, float red, float green, float blue, float scale, float depth, fl_arr_f32 numbers, fl_arr_int marks);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_subsurface_keys(void);
SubsurfaceRange nemi_fdg_subsurface_range(int32_t i);
MacroMaterial nemi_fdg_macro_preset(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_macro_presets(void);
bool nemi_fdg_macro_good(MacroMaterial p);
bool nemi_fdg_macro_good_plate(MacroMaterial p);
bool nemi_fdg_macro_good_layout(MacroMaterial p);
bool nemi_fdg_macro_good_path(fl_str path);
int32_t nemi_fdg_macro_read(fl_str text, int32_t height, bool library, MacroMaterial *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_macro_good_patch(GrainPatch p);
Grain nemi_fdg_macro_grain(GrainPatch p, int32_t u, int32_t v);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_macro_plan(GrainPatch p, fl_arr_f32 clip, GrainView v, fl_arr_long counts, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_macro_scene(fl_arr_GrainPatch patches, fl_arr_f32 clip, GrainView v, fl_arr_long counts, fl_arr_GrainChoice choices, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
float nemi_fdg_macro_pitch(MacroMaterial look, fl_arr_f32 heights, fl_arr_f32 normals, int32_t width, int32_t height, bool given);
GrainPatch nemi_fdg_macro_relief_patch(MacroMaterial look, fl_arr_f32 heights, fl_arr_f32 normals, int32_t width, int32_t height, bool given, GrainPatch p);
GrainPatch nemi_fdg_macro_grain_patch(MacroMaterial look, GrainPatch p);
bool nemi_fdg_macro_good_map(MacroMaterial look, SurfaceMap m);
int32_t nemi_fdg_macro_cells(GrainPatch p, MacroMaterial look, fl_arr_f32 heights, fl_arr_f32 normals, int32_t width, int32_t height, bool given, SurfaceMap m, int32_t u, int32_t v, int32_t side, int32_t detail, int32_t most, fl_arr_SurfaceCell a13); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_macro_grains(GrainPatch p, MacroMaterial look, fl_arr_f32 heights, fl_arr_f32 normals, int32_t width, int32_t height, bool given, SurfaceMap m, int32_t u, int32_t v, int32_t side, int32_t detail, int32_t most, fl_arr_Grain a13, fl_arr_f32 below, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
GrainFound nemi_fdg_macro_grain_found(MacroMaterial look, GrainPatch p, int32_t u, int32_t v, fl_arr_f32 heights, fl_arr_f32 normals, int32_t width, int32_t height, float pu, float pv, fl_arr_Grain grain, fl_arr_f32 a11);
FineColour nemi_fdg_macro_colour(MacroMaterial look, ColourPlace p);
FineColour nemi_fdg_macro_grain_colour(MacroMaterial look, ColourPlace p, GrainPlace at);
bool nemi_fdg_macro_point(GrainShape s, int32_t side, int32_t level, int32_t u, int32_t v, fl_arr_f64 a5);
int64_t nemi_fdg_macro_point_count(int32_t level);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_macro_points(GrainShape s, GrainEye e, fl_arr_int counts, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
ScreenRaster nemi_fdg_macro_raster(int32_t width, int32_t height, int32_t detail, int32_t each, int64_t most, bool from_zero);
ScreenPlace nemi_fdg_macro_screen_place(ScreenRaster g, int64_t number);
double nemi_fdg_macro_on_triangle(ScreenRaster g, ScreenPlace p, fl_arr_f32 corners, fl_arr_f32 a3);
bool nemi_fdg_macro_screen_point(ScreenRaster g, ScreenPlace p, fl_arr_f32 from, double depth, float nx, float ny, float nz, float height, fl_arr_f32 a8);
void nemi_fdg_pose_sample(fl_arr_Row rows, fl_arr_f32 numbers, fl_arr_ClipTrack clip, fl_arr_f32 times, fl_arr_f32 values, fl_arr_vec3 threes, fl_arr_vec4 fours, float time, float weight, fl_arr_u8 mask, bool added);
KeyPart nemi_fdg_pose_needed(fl_arr_f32 times, float time);
void nemi_fdg_pose_place(fl_arr_Row rows, fl_arr_int parents, fl_arr_int order, fl_arr_mat4 world);
void nemi_fdg_pose_mix(fl_arr_Row rows, fl_arr_Row to, float part);
void nemi_fdg_pose_reach(fl_arr_Row rows, fl_arr_mat4 world, fl_arr_int parents, fl_arr_int order, int32_t a, int32_t b, int32_t c, vec3 target, vec3 pole, float weight);
vec4 nemi_fdg_pose_turn_of(mat4 matrix);
void nemi_fdg_pose_bake(fl_arr_Row bind, fl_arr_int parents, fl_arr_int order, fl_arr_int joints, fl_arr_mat4 back, fl_arr_mat4 world, fl_arr_ClipTrack clip, fl_arr_f32 times, fl_arr_vec3 threes, fl_arr_vec4 fours, float rate, float length, int32_t frames, fl_arr_vec4 a13);
PlayLayer nemi_fdg_play_start(PlayLayer l, bool base, PlayWish wish, int32_t count, fl_fn_int__f32 length);
PlayLayer nemi_fdg_play_stop(PlayLayer l, bool base, float fade);
int32_t nemi_fdg_play_seek(PlayLayer l, float seconds, int32_t count, fl_fn_int__f32 length, PlayLayer *out); /* 0 and *out: a value; 1: none; 101: a runtime error */
void nemi_fdg_play_go_on(fl_arr_PlayLayer layers, fl_arr_PlayExtra extras, float seconds, int32_t count, fl_fn_int__f32 length);
int32_t nemi_fdg_play_steps(fl_arr_PlayLayer layers, fl_arr_PlayExtra extras, int32_t count, fl_fn_int__f32 length, fl_arr_PlayStep a4);
mat4 nemi_fdg_pose_rules(fl_arr_PoseRule list, PoseNow now, fl_arr_f32 ages, fl_arr_f32 lifts, fl_arr_PoseRuleState states, fl_arr_Row rows, mat4 object);
PlayLayer nemi_fdg_play_mix(PlayLayer l, int32_t clip2, float part, int32_t count);
bool nemi_fdg_play_finished(PlayTrack t, float length);
float nemi_fdg_play_second_time(PlayTrack t, float first, float second);
void nemi_fdg_pose_come_from(fl_arr_Row rows, fl_arr_f32 numbers, fl_arr_Row other, fl_arr_f32 other_numbers, float part);
int32_t nemi_fdg_motion_read(fl_str text, fl_fn_str__int node, fl_fn_str__int clip, fl_fn_str__bool vector, fl_fn_int__void bone, fl_fn_f32_str_str__void trail, fl_fn_int_bool__void use_clip, fl_fn_f32__void weight, SearchRules *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_motion_moments(float length, float fps, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_motion_features(fl_arr_Row bind, fl_arr_int parents, fl_arr_int order, fl_arr_ClipTrack clip, fl_arr_f32 times, fl_arr_vec3 threes, fl_arr_vec4 fours, float length, SearchRules set, fl_arr_int bones, fl_arr_TrailTime trails, bool loop, float time, fl_arr_f32 a13);
int32_t nemi_fdg_motion_room(int32_t count, int32_t width);
void nemi_fdg_motion_ready(fl_arr_f32 rows, fl_arr_f32 weights, fl_arr_f32 a2);
MotionFound nemi_fdg_motion_search(SearchRules set, fl_arr_Moment moments, fl_arr_f32 rows, fl_arr_f32 wish, fl_arr_f32 weights, Moment now);
MotionNow nemi_fdg_motion_go_on(SearchRules set, MotionNow now, float seconds, float length, bool loop);
bool nemi_fdg_motion_other(SearchRules set, MotionNow now, MotionFound found, Moment m);
vec3 nemi_fdg_motion_flat(vec3 v, vec3 other);
int32_t nemi_fdg_rig_read(fl_str text, bool walks, fl_fn_str__int node, fl_fn_str__bool number, fl_fn_str__bool vector, fl_arr_Row bind, fl_arr_int parents, fl_arr_int order, fl_fn_RigMove_str_str_str_str_str_str__void move, fl_fn_BodyRules_bool__void body, fl_fn_BodyJoint__void joint, fl_fn_BodyWish_str_str_str__void wish, fl_fn_WalkRules_str_str_str_str_str__void walk, fl_fn_WalkLeg_str__void leg, fl_fn_TouchRules__void touches, fl_fn_TouchFoot_str__void foot, fl_fn_TouchRod__void rod, fl_fn_TouchThing_str__void thing, fl_fn_TouchMass__void mass); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_rig_move(fl_arr_RigMove moves, fl_arr_Row rows, fl_arr_int parents, fl_arr_int order, fl_arr_mat4 world);
BodyReport nemi_fdg_body_solve(BodyRules solver, fl_arr_BodyJoint joints, fl_arr_BodyWish wishes, fl_arr_int parents, fl_arr_int order, bool touches, TouchRules touching, fl_arr_TouchFoot feet, fl_arr_f32 plants, fl_arr_TouchRod rods, fl_arr_TouchThing things, fl_arr_TouchMass masses, TouchHost host, fl_fn_vec3_vec3__TouchHit ray, fl_fn_vec3_f32__TouchHit ball, fl_fn_u64__TouchFrame surface, fl_arr_Row rows, fl_arr_mat4 world, fl_arr_Planted planted, float strength);
TouchReport nemi_fdg_touch_report(TouchRules touching, fl_arr_TouchFoot feet, fl_arr_TouchRod rods, fl_arr_TouchThing things, fl_arr_TouchMass masses, TouchHost host, fl_fn_vec3_vec3__TouchHit ray, fl_fn_vec3_f32__TouchHit ball, fl_fn_u64__TouchFrame surface, fl_arr_Row rows, fl_arr_mat4 world, fl_arr_Planted planted);
void nemi_fdg_walk_solve(WalkRules gait, fl_arr_WalkLeg legs, fl_arr_int parents, fl_arr_int order, TouchRules touching, fl_arr_TouchThing things, TouchHost host, fl_fn_vec3_vec3__TouchHit ray, fl_fn_vec3_f32__TouchHit ball, fl_fn_u64__TouchFrame surface, bool collides, BodyRules body, fl_arr_BodyJoint joints, TouchRules body_touching, fl_arr_TouchRod rods, WalkWish wish, fl_arr_Row rows, fl_arr_mat4 world, fl_arr_WalkNow now, fl_arr_WalkStep steps);
TouchHit nemi_fdg_touch_ray_box(vec3 start, vec3 end, vec3 low, vec3 high, mat4 place);
TouchHit nemi_fdg_touch_ball_turned_box(vec3 center, float radius, vec3 low, vec3 high, mat4 place);
TouchHit nemi_fdg_touch_ball_box(vec3 center, float radius, vec3 low, vec3 high);
TouchHit nemi_fdg_touch_ball_plane(vec3 center, float radius, vec3 point, vec3 normal);
TouchHit nemi_fdg_touch_ball_ball(vec3 center, float radius, vec3 other, float other_radius);
int32_t nemi_fdg_control_read(fl_str text, fl_fn_str__int clip, fl_fn_str__int node, fl_fn_str__bool known, fl_arr_f32 lengths, fl_fn_str__void name, fl_fn_ControlMotion__void clips, fl_fn_ControlChild__void child, fl_fn_ControlState_str__void state, fl_fn_ControlWay__void way, fl_fn_ControlCondition__void condition, fl_fn_ControlLayer_str__void layer, fl_fn_ControlInput__void input, fl_fn_int__void trigger, fl_fn_ControlMask__void mask); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
ControlNow nemi_fdg_control_start(int32_t state);
int32_t nemi_fdg_control_go_on(fl_arr_ControlMotion motions, fl_arr_ControlChild children, fl_arr_ControlState states, fl_arr_ControlWay ways, fl_arr_ControlCondition conditions, fl_arr_ControlLayer layers, fl_arr_ControlInput inputs, fl_arr_int triggers, fl_arr_f32 lengths, fl_arr_f32 values, fl_arr_ControlNow now, fl_arr_f32 last, fl_arr_u8 latched, fl_arr_f32 scratch, float seconds);
ControlPlan nemi_fdg_control_steps(fl_arr_ControlMotion motions, fl_arr_ControlChild children, fl_arr_ControlState states, fl_arr_ControlLayer layers, fl_arr_f32 lengths, fl_arr_f32 values, fl_arr_ControlNow now, fl_arr_f32 scratch, int32_t cut, fl_arr_ControlStep a9);
void nemi_fdg_pose_rest(fl_arr_Row rows, fl_arr_Row from);
void nemi_fdg_pose_towards(fl_arr_Row rows, fl_arr_f32 numbers, fl_arr_Row other, fl_arr_f32 other_numbers, float part);
void nemi_fdg_pose_lay(fl_arr_Row rows, fl_arr_f32 numbers, fl_arr_Row layer, fl_arr_f32 layer_numbers, fl_arr_Row still, fl_arr_f32 still_numbers, fl_arr_f32 parts, float part);
void nemi_fdg_pose_blend(fl_arr_Row rows, fl_arr_f32 numbers, fl_arr_Row other, fl_arr_f32 other_numbers, fl_arr_Row still, fl_arr_f32 still_numbers, float part, fl_arr_u8 mask);
bool nemi_fdg_pose_finite(fl_arr_f32 numbers);
int32_t nemi_fdg_graph_read(fl_str text, fl_str more, fl_fn_str__int joint, fl_fn_str__int clip, fl_fn_int__f32 length, fl_arr_int parents, fl_fn_str_f32__bool number, fl_fn_str_vec3__bool vector, fl_fn_str__bool is_number, fl_fn_str__bool is_vector, fl_fn_str__int child_is, fl_fn_int_int__bool rig, fl_fn_int__int search, fl_fn_int__bool controller, fl_fn_int_str__int operation, fl_fn_int_int_str__int trait, fl_fn_str__void enter, fl_fn_void__void leave, fl_fn_GraphNode_str_str_str_str__void node, fl_fn_f32_str__void note, fl_fn_str_str__void bind, fl_fn_str_int_bool__void state, fl_fn_int__void step, fl_fn_int_f32_f32__void way, fl_fn_str_GraphTest_f32__void condition); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_graph_open_way(fl_arr_GraphWay ways, fl_arr_GraphCondition conditions, fl_arr_f32 values, float time);
int32_t nemi_fdg_graph_go_on(fl_arr_GraphClip clips, fl_arr_GraphClock clocks, fl_arr_f32 notes, float seconds, fl_arr_GraphTold a4);
double nemi_fdg_graph_in_round(double all, float length);
SplatKind nemi_fdg_splat_kind(fl_str name, fl_arr_u8 file);
bool nemi_fdg_splat_in_ply(fl_arr_u8 file);
SplatSize nemi_fdg_splat_size(SplatKind kind, fl_str name, fl_arr_u8 file, SplatAsk ask);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_splat_read(SplatKind kind, fl_str name, fl_arr_u8 file, SplatAsk ask, int32_t degree, fl_arr_f32 places, fl_arr_f32 sizes, fl_arr_f32 turns, fl_arr_f32 covers, fl_arr_f32 colours, fl_arr_f32 more, fl_fn_SplatAbout__void about, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str__void warn, fl_fn_SplatChunk__void chunk, fl_arr_f32 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_splat_stream(int64_t size, SplatAsk ask, int32_t pages, fl_fn_SplatAbout__void about, fl_arr_f32 room, fl_fn_long_int__bool load, fl_fn_void__str text, fl_fn_str__void warn, fl_fn_SplatChunk__void chunk, fl_fn_void__void first, fl_arr_f32 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_splat_write(int32_t count, int32_t degree, bool smoothed, fl_arr_f32 places, fl_arr_f32 sizes, fl_arr_f32 turns, fl_arr_f32 covers, fl_arr_f32 colours, fl_arr_f32 more, int32_t level, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_splat_arrange(fl_arr_f32 places, fl_arr_f32 sizes, fl_arr_f32 covers, fl_arr_int order, fl_arr_SplatChunk chunks);
void nemi_fdg_splat_turns(fl_arr_f32 turns);
void nemi_fdg_splat_mirror(int32_t degree, vec3 by, fl_arr_f32 places, fl_arr_f32 turns, fl_arr_f32 more);
int32_t nemi_fdg_splat_drop(int32_t count, int32_t degree, fl_arr_f32 places, fl_arr_f32 sizes, fl_arr_f32 turns, fl_arr_f32 covers, fl_arr_f32 colours, fl_arr_f32 more);
int32_t nemi_fdg_splat_edit(int32_t count, int32_t degree, fl_arr_f32 places, fl_arr_f32 sizes, fl_arr_f32 turns, fl_arr_f32 covers, fl_arr_f32 colours, fl_arr_f32 more, SplatEdit edit, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_splat_records(int32_t degree, fl_arr_f32 places, fl_arr_f32 sizes, fl_arr_f32 turns, fl_arr_f32 covers, fl_arr_f32 colours, fl_arr_int order, fl_arr_SplatChunk chunks, fl_arr_f32 a8);
void nemi_fdg_splat_ordered_more(int32_t degree, fl_arr_f32 more, fl_arr_int order, fl_arr_f32 a3);
SplatLook nemi_fdg_splat_looking(SplatLook look, vec3 low, vec3 high);
int32_t nemi_fdg_splat_project(fl_arr_f32 records, fl_arr_f32 more, SplatLook look, fl_arr_f32 seen, fl_arr_int colours, fl_arr_int pairs);
void nemi_fdg_splat_gather(fl_arr_int seen, fl_arr_int pairs, fl_arr_int a2);
void nemi_fdg_splat_paint(fl_arr_f32 points, fl_arr_int colours, int32_t count, int32_t wide, int32_t high, fl_arr_f32 a5);
void nemi_fdg_splat_depths(fl_arr_f32 points, fl_arr_int colours, int32_t count, int32_t wide, int32_t high, float cut, fl_arr_f32 a6);
int32_t nemi_fdg_splat_preview(int32_t degree, bool smoothed, fl_arr_f32 places, fl_arr_f32 sizes, fl_arr_f32 turns, fl_arr_f32 covers, fl_arr_f32 colours, fl_arr_f32 more, SplatShot shot, fl_arr_f32 seen, fl_arr_int seen_bits, fl_arr_f32 ordered, fl_arr_int ordered_bits, fl_arr_u8 a13);
void nemi_fdg_splat_sources(fl_arr_f32 places, fl_arr_f32 sizes, fl_arr_f32 turns, fl_arr_f32 covers, fl_arr_f32 a4);
SplatGrid nemi_fdg_splat_grid(fl_arr_f32 places, float cell, int64_t most);
void nemi_fdg_splat_cells(fl_arr_f32 sources, SplatGrid grid, float by, float cover, float up, fl_arr_int tops, fl_arr_int counts);
void nemi_fdg_splat_settle(fl_arr_int tops, fl_arr_int counts, int64_t least);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_splat_mesh(SplatGrid grid, fl_arr_int tops);
void nemi_fdg_splat_corners(fl_arr_int a0);
void nemi_fdg_splat_shades(fl_arr_f32 colours, fl_arr_f32 a1);
void nemi_fdg_splat_light(fl_arr_f32 sources, fl_arr_f32 shades, int32_t count, vec3 place, int32_t lanes, fl_arr_f32 a5);
float nemi_fdg_splat_light_sum(fl_arr_f32 lanes, int32_t count, fl_arr_f32 a2);
vec3 nemi_fdg_splat_light_on(fl_arr_f32 numbers, vec3 side);
bool nemi_fdg_strata_valid(fl_arr_int nodes, fl_arr_f32 numbers, fl_arr_int roots);
bool nemi_fdg_strata_complete(fl_arr_int nodes, fl_arr_f32 numbers, fl_arr_int roots, fl_arr_f32 boxes, int32_t indices);
StrataCut nemi_fdg_strata_cut(fl_arr_int nodes, fl_arr_f32 numbers, fl_arr_int roots, fl_arr_f32 errors, StrataAsk ask, fl_arr_u8 before, fl_arr_int shown, fl_arr_u8 replaced);
StrataPlan nemi_fdg_strata_plan(fl_arr_int nodes, fl_arr_f32 numbers, fl_arr_int roots, fl_arr_f32 boxes, StrataSight sight, fl_arr_u8 here, StrataAsk ask, fl_arr_u8 before, fl_arr_int shown, fl_arr_u8 replaced);
bool nemi_fdg_screen_outside(fl_arr_mat4 clip, vec3 low, vec3 high);
float nemi_fdg_screen_pixels(fl_arr_mat4 clip, vec3 low, vec3 high, float error, float width, float height, bool zero);
void nemi_fdg_screen_cover(fl_arr_mat4 clip, fl_arr_f32 triangles, bool zero, bool both, fl_arr_f32 depth);
bool nemi_fdg_screen_hidden(fl_arr_mat4 clip, vec3 low, vec3 high, bool zero, fl_arr_f32 depth);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_mesh_clusters(fl_arr_f32 vertices, fl_arr_u32 words, fl_arr_int indices, int32_t size);
ClusterDraw nemi_fdg_mesh_clusters_choose(fl_arr_int rows, fl_arr_f32 numbers, ClusterAsk ask, fl_arr_f32 depth, fl_arr_int runs);
VertexRange nemi_fdg_merge_range(fl_arr_int indices, int32_t first, int32_t count);
void nemi_fdg_merge_indices(fl_arr_int indices, int32_t first, int32_t count, int32_t shift, bool turned, fl_arr_int a5, int32_t at);
void nemi_fdg_merge_vertices(fl_arr_u32 words, fl_arr_f32 numbers, int32_t first, int32_t count, mat4 world, mat4 back, bool turned, fl_arr_u32 a7, fl_arr_f32 out_numbers, int32_t at);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_merge_materials(fl_arr_u32 words, fl_arr_int indices, fl_arr_int parts);
void nemi_fdg_merge_looks(fl_arr_u32 words, fl_arr_f32 numbers, fl_arr_f32 a2);
void nemi_fdg_merge_moves(fl_arr_f32 moves, int32_t first, int32_t count, fl_arr_f32 a3);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_clip_cut(fl_arr_ClipTrack clip, fl_arr_f32 numbers, fl_arr_vec3 threes, fl_arr_vec4 fours, float start, float end);
float nemi_fdg_clip_stay(fl_arr_f32 places, vec3 up, bool wide, bool high);
void nemi_fdg_clip_face_ahead(fl_arr_f32 turns, vec3 up);
void nemi_fdg_lightmap_find(fl_arr_int parts, fl_arr_int indices, int32_t vertices);
int64_t nemi_fdg_lightmap_hash(fl_arr_int parts, fl_arr_u32 vertices, fl_arr_int indices);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_lightmap_trouble(fl_arr_u32 file, fl_arr_int parts, int32_t meshes, int64_t hash);
Sizes nemi_fdg_lightmap_sizes(fl_arr_u32 file, fl_arr_int parts, int32_t meshes);
void nemi_fdg_lightmap_rebuild(fl_arr_u32 file, fl_arr_int parts, int32_t meshes, fl_arr_u32 vertices, fl_arr_int indices, fl_arr_u32 a5, fl_arr_int order);
StrataKey nemi_fdg_cook_key(fl_arr_long options, fl_arr_long layout, fl_arr_long looks, fl_arr_u32 indices, fl_arr_u32 vertices);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_cook_difference(StrataKey wanted, StrataKey file);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_strata_file(fl_str name, fl_str ending);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_cook_head(StrataKey key, float milliseconds, bool certified, int64_t shared, fl_arr_int left, fl_arr_str reasons, int32_t parts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_cook_part(fl_arr_long about, fl_arr_int nodes, fl_arr_u8 boxes, fl_arr_u8 roots, fl_arr_u8 indices, fl_arr_u8 leaves, fl_arr_u8 points, fl_arr_u8 corners);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_cook_groups(fl_arr_int nodes, fl_arr_f32 numbers, fl_arr_int roots, fl_arr_int indices, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_cook_tail(int64_t tables);
int32_t nemi_fdg_cook_open(fl_arr_u8 file, fl_arr_long about); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_cook_read(fl_arr_u8 file, StrataKey wanted, fl_arr_long about, fl_arr_long *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_cook_grouped(fl_arr_int nodes, fl_arr_int roots, fl_arr_int indices, fl_arr_int spans, fl_arr_int words, int64_t points);
uint64_t nemi_fdg_page_model(int32_t parts);
uint64_t nemi_fdg_page_signature(uint64_t from, fl_arr_u32 about, fl_arr_u32 nodes, fl_arr_u32 roots, fl_arr_u32 indices);
uint64_t nemi_fdg_page_sum(fl_arr_u32 vertices, fl_arr_u32 indices);
int32_t nemi_fdg_page_gather(fl_arr_int indices, fl_arr_int vertices, fl_arr_int marks, int32_t mark, fl_arr_int own, fl_arr_int places);
bool nemi_fdg_page_first_used(fl_arr_int indices, fl_arr_int places, int32_t count);
int32_t nemi_fdg_page_grid(fl_arr_f32 vertices, StrataGrid *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_page_pack(fl_arr_f32 vertices, fl_arr_int words, fl_arr_int indices, fl_arr_f32 back, fl_arr_int back_words, fl_arr_int back_indices, fl_arr_u32 back_all, fl_arr_u32 back_corners, StrataGrid grid, fl_arr_u64 sum, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_page_unpack(fl_arr_u8 stored, StrataGrid grid, uint64_t sum, fl_arr_f32 vertices, fl_arr_int words, fl_arr_int indices, fl_arr_u32 all, fl_arr_u32 corners);
bool nemi_fdg_page_good(fl_arr_u32 vertices, fl_arr_u32 indices, uint64_t sum);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_pages_start(int32_t version, uint64_t sign, StrataGrid grid, fl_arr_long pages, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_pages_start_size(fl_arr_u8 file, int64_t size, uint64_t sign, int64_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_pages_open(fl_arr_u8 file, int64_t size, fl_arr_int counts, fl_arr_int nodes, int64_t room, fl_arr_f64 found, fl_arr_long *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_room_share(fl_arr_str names, fl_arr_u64 roots, fl_arr_u64 most, uint64_t room, fl_arr_int order, fl_arr_u64 bytes);
int32_t nemi_fdg_room_part(fl_arr_int nodes, fl_arr_f32 numbers, fl_arr_f32 boxes, fl_arr_int roots, int32_t begin, fl_arr_int tree, int64_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_room_want(fl_arr_int tree, fl_arr_int roots, fl_arr_int asked, fl_arr_f32 urgent, int64_t room, int64_t own_room, fl_arr_int order, fl_arr_u8 wanted);
bool nemi_fdg_room_pack(fl_arr_int tree, fl_arr_u8 wanted, fl_arr_int places, fl_arr_long counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_room_begin(int32_t top, int32_t own_top);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_room_plan(fl_arr_int tree, fl_arr_int order, fl_arr_u8 wanted, StrataRoom ask, fl_arr_long state, fl_fn_int__int ready, fl_arr_int places, fl_arr_int own, fl_arr_int jobs, fl_arr_long counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_stones_find(int32_t w, int32_t h, fl_arr_f32 heights, fl_arr_u8 colours, StoneSearch search);
int32_t nemi_fdg_stones_place(fl_arr_f32 stones, GroundPatch patch, fl_arr_PlacedStone a2);
int32_t nemi_fdg_capture_read(fl_str text, fl_fn_str_int_vec3_int_int__void joint, fl_fn_str__void channel, CaptureHead *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_capture_frames(fl_str text, int32_t at, fl_arr_f32 to);
CaptureChannel nemi_fdg_capture_kind(fl_str name);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_walk_loop(fl_arr_Row bind, fl_arr_int parents, fl_arr_int order, vec3 low, vec3 high, int32_t root, int32_t pelvis, fl_arr_StrideBone bones, fl_arr_StrideLeg legs, fl_arr_int level, StrideWish wish, fl_arr_int up, fl_arr_vec3 places, fl_arr_CaptureChannel channels, fl_arr_int first, fl_arr_int count, fl_arr_f32 numbers, int32_t width, float step, fl_arr_StrideFound found, fl_arr_int nodes, fl_arr_f32 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_walk_borrow(fl_arr_Row bind, fl_arr_int parents, fl_arr_int order, fl_arr_int ends, fl_arr_int from, fl_arr_int to, fl_arr_int up, fl_arr_vec3 places, fl_arr_CaptureChannel channels, fl_arr_int first, fl_arr_int count, fl_arr_f32 numbers, int32_t width, float step, fl_arr_f32 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_walk_make(fl_arr_Row bind, fl_arr_int parents, fl_arr_int order, WalkBones bones, WalkMaking how, fl_arr_int nodes, fl_arr_f32 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
ArmRest nemi_fdg_walk_arm_rest(fl_arr_Row bind, fl_arr_int parents, fl_arr_int order, int32_t shoulder, int32_t elbow);
StrideQuality nemi_fdg_walk_measure(fl_arr_Row bind, fl_arr_int parents, fl_arr_int order, vec3 low, vec3 high, fl_arr_ClipTrack clip, fl_arr_f32 numbers, fl_arr_vec3 threes, fl_arr_vec4 fours, float length, fl_arr_StrideLeg legs, fl_arr_f32 left, fl_arr_f32 right, float step, StrideCheck check, fl_arr_StrideFoot feet);
float nemi_fdg_walk_sure_at(fl_arr_f32 stands, float step, float length, float time);
float nemi_fdg_walk_keep_feet(fl_arr_Row rows, fl_arr_mat4 world, fl_arr_int parents, fl_arr_int order, fl_arr_StrideLeg legs, fl_arr_mat4 to_world, fl_arr_f32 sure, FootRules how, fl_arr_FootHold holds);
bool nemi_fdg_sway_bake(fl_arr_vec2 points, fl_arr_u8 a1);
float nemi_fdg_sway_along(fl_arr_u8 curve, float t);
int32_t nemi_fdg_sway_build(fl_arr_SwayWish wishes, fl_arr_SwayLevel levels, uint64_t seed, fl_arr_SwayPart a3, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_sway_pack(fl_arr_SwayPart parts, int32_t exponent, fl_arr_u32 a2);
int32_t nemi_fdg_sway_count(fl_arr_u32 picture);
void nemi_fdg_sway_unpack(fl_arr_u32 picture, fl_arr_SwayPart a1);
vec3 nemi_fdg_sway_offset(fl_arr_u32 picture, fl_arr_u8 masks, vec3 place, vec3 normal, int32_t colour, SwayWind wind);
uint64_t nemi_fdg_sway_key(fl_arr_u8 picture);
void nemi_fdg_sway_nearest(fl_arr_DraftVertex vertices, fl_arr_u8 which, fl_arr_SwayPart parts, fl_arr_u16 a3);
int32_t nemi_fdg_sway_bind(fl_arr_DraftVertex vertices, fl_arr_u16 nodes, fl_arr_f32 flutter, fl_arr_SwayPart parts, fl_arr_u8 masks);
int32_t nemi_fdg_sway_colour(int32_t node, float flutter, float sway);
vec3 nemi_fdg_sway_take(fl_arr_DraftVertex vertices, fl_arr_int ranges, fl_arr_mat4 world, fl_arr_u8 done, int32_t part, fl_arr_u16 nodes);
void nemi_fdg_sway_lines(fl_arr_u32 picture, fl_arr_u8 masks, fl_arr_SwayPart parts, fl_arr_mat4 world, SwayWind wind, int32_t pieces, fl_arr_SwayLine a6);
int32_t nemi_fdg_sway_masks(fl_str text, fl_arr_u8 samples, fl_fn_str__bool take); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_sway_profile(fl_str text, fl_fn_str_f32_f32__void level, float *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_sway_profiles(fl_str text, fl_fn_str_f32_f32__void level, fl_fn_str_f32__void each); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_sway_model(fl_str text, fl_fn_str_f32_f32__void level, fl_fn_str__bool profile, fl_fn_str__bool mask, fl_fn_str_str_SwayRule__void rule, fl_fn_str__void flutters, fl_fn_str__void dresses, fl_fn_str_str_SwayWish__void part, SwaySpec *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_card_clear(fl_arr_f32 depth, fl_arr_u8 cover);
void nemi_fdg_card_draw(fl_arr_DraftVertex vertices, fl_arr_int indices, int32_t first, int32_t count, CardLook look, fl_arr_u8 picture, fl_arr_u8 shades, CardShot shot, fl_arr_f32 depth, fl_arr_f32 colour, fl_arr_f32 normal, fl_arr_u8 cover);
CardBox nemi_fdg_card_plain(fl_arr_f32 colour, fl_arr_u8 cover, int32_t wide, int32_t tall, fl_arr_u8 a4, int32_t row, int32_t left);
CardBox nemi_fdg_card_crown(fl_arr_f32 colour, fl_arr_f32 normal, fl_arr_u8 cover, int32_t wide, int32_t tall, fl_arr_u8 a5, fl_arr_u8 bumps, int32_t row, int32_t left);
CardBox nemi_fdg_card_fitted(CardBox seen, int32_t wide, int32_t tall, CardFit fit);
void nemi_fdg_card_stand_in(fl_arr_Bough boughs, fl_arr_Tuft tufts, CardTree tree, bool plus, fl_arr_u32 a4, int32_t row, int32_t wood, int32_t leaves);
int32_t nemi_fdg_card_cut(fl_arr_u8 picture, int32_t row, int32_t tall, int32_t views, int32_t first, int32_t bands, fl_arr_DraftVertex corners, bool sways, fl_arr_DraftVertex a8);
int32_t nemi_fdg_card_view_from(int32_t turn, double dx, double dz, int32_t views);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_far_plan(fl_arr_FarPoint grid, int32_t n, fl_arr_u8 owned, fl_arr_FarBox near, int32_t most, fl_arr_u8 touched, fl_arr_FarPiece *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_far_corners(fl_arr_FarPiece pieces, fl_arr_FarBox near, fl_arr_FarAsk *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_far_slope(int32_t left, int32_t right, int64_t distance);
bool nemi_fdg_far_fits(fl_arr_FarPoint grid, int32_t n, fl_arr_FarPiece pieces, fl_arr_FarSeam seam, int32_t most);
FarMade nemi_fdg_far_model(FarGround ground, fl_arr_FarPoint grid, int32_t n, fl_arr_u8 owned, fl_arr_u8 touched, fl_arr_FarPiece pieces, fl_arr_FarSeam seam, fl_arr_FarForest forests, fl_arr_DraftVertex vertices, fl_arr_int indices);
int32_t nemi_fdg_far_sway_colour(int64_t x, int64_t z, uint64_t seed, bool top);
bool nemi_fdg_horizon_same_layout(fl_arr_FarPoint grid, fl_arr_FarPoint grid2, fl_arr_FarBox near, fl_arr_FarBox near2, fl_arr_FarForest forests, fl_arr_FarForest forests2);
bool nemi_fdg_horizon_same_ground(fl_arr_FarPoint grid, fl_arr_FarPoint grid2, fl_arr_FarSeam seam, fl_arr_FarSeam seam2);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_horizon_picture(fl_arr_int was, fl_arr_int now, int32_t side, int32_t tile, int32_t most, int32_t percent, fl_arr_FarRect *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_horizon_vertices(fl_arr_int was, fl_arr_int now, int32_t ground, int32_t most, int32_t percent, fl_arr_FarRange *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_horizon_same_indices(fl_arr_int a, fl_arr_int b);
int32_t nemi_fdg_horizon_wind_colour(FarWind wind);
void nemi_fdg_horizon_colour(fl_arr_DraftVertex a0, fl_arr_FarPlace places, fl_arr_FarWind winds, uint64_t seed);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_FarRange nemi_fdg_horizon_winds(fl_arr_DraftVertex was, fl_arr_DraftVertex now, int32_t most, int32_t percent, fl_arr_int about);
int32_t nemi_fdg_horizon_pack(fl_arr_u8 from, fl_arr_u8 a1);
bool nemi_fdg_horizon_unpack(fl_arr_u8 from, fl_arr_u8 a1);
int32_t nemi_fdg_clipmap_check_settings(int32_t q, int32_t levels, int32_t step); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_clipmap_good_quarter(int32_t q);
int32_t nemi_fdg_clipmap_snap(int64_t at, int64_t step, int64_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_clipmap_plan(int32_t q, int32_t levels, int32_t step, int64_t x, int64_t z, fl_arr_Ring a5); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_clipmap_lattice(int32_t q, fl_arr_int a1);
int32_t nemi_fdg_clipmap_shape(int32_t q, int32_t shape, fl_arr_int a2);
int32_t nemi_fdg_clipmap_blocks(int32_t q, int32_t shape, fl_arr_int indices, fl_arr_GroundBlock a3);
int64_t nemi_fdg_clipmap_count(int32_t q, int32_t levels);
int32_t nemi_fdg_clipmap_check(fl_arr_Ring rings, int32_t q, int64_t limit); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_clipmap_texel(int64_t at, int64_t step, int32_t side, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_clipmap_draw(fl_arr_Ring rings, int32_t q, int32_t i, int64_t x, int64_t y, int64_t z, fl_arr_f32 view, fl_arr_f32 colour, float cells, int64_t span, RingDraw *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_clipmap_draws(fl_arr_Ring rings, int32_t q, int64_t x, int64_t y, int64_t z, fl_arr_f32 view, fl_arr_f32 colour, float cells, int64_t span, fl_arr_RingDraw a9); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
ivec2 nemi_fdg_clipmap_seen_range(Ring r, fl_arr_GroundBlock parts, fl_arr_BlockDraw draws, int32_t first, int32_t end, int32_t room, int32_t low, int32_t high, fl_arr_f32 view, int64_t x, int64_t y, int64_t z, bool half);
float nemi_fdg_clipmap_coarse(float a, float b, float c, float d, float x, float z);
int32_t nemi_fdg_clipmap_weight(int32_t x, int32_t z, int32_t side, float width, float *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_clipmap_box_seen(double x0, double y0, double z0, double x1, double y1, double z1, fl_arr_f32 view, bool half);
bool nemi_fdg_clipmap_seen(Ring r, GroundBlock b, int32_t low, int32_t high, fl_arr_f32 view, int64_t x, int64_t y, int64_t z, bool half);
int32_t nemi_fdg_clipmap_room(int32_t most);
void nemi_fdg_clipmap_clear(fl_arr_int pages, int32_t most);
void nemi_fdg_clipmap_forget(fl_arr_int pages, fl_arr_long rects);
int64_t nemi_fdg_clipmap_height(fl_arr_int pages, int64_t limit, int64_t step, int64_t x, int64_t z);
void nemi_fdg_clipmap_keep(fl_arr_int pages, int64_t step, int64_t x, int64_t z, int32_t height);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_HeightPatch nemi_fdg_clipmap_patches(fl_arr_Ring rings, fl_arr_Ring before, int32_t q, fl_arr_long dirty, int64_t most);
bool nemi_fdg_clipmap_fill(fl_fn_long_long_long__long ask, fl_arr_int pages, int64_t limit, fl_arr_Ring rings, int32_t q, fl_arr_HeightPatch list, fl_arr_f32 a6);
int32_t nemi_fdg_clipmap_check_patches(fl_arr_HeightPatch list, int32_t squares, int32_t q, int64_t count); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_clipmap_bake(fl_fn_long_long_long__long ask, fl_arr_int pages, int64_t limit, fl_arr_Ring rings, int32_t q, int64_t span, float cells, fl_arr_f32 a7, fl_arr_int ends, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_clipmap_good_edge(fl_arr_EdgePoint points, int64_t from, int64_t to);
bool nemi_fdg_clipmap_edge_matches(fl_fn_long_long_long__long ask, Ring r, int32_t side, int64_t from, int64_t to, fl_arr_EdgePoint points);
int32_t nemi_fdg_clipmap_morph(fl_fn_long_long_long__long ask, fl_arr_int pages, int64_t limit, fl_arr_Ring rings, int32_t q, int32_t level, int32_t x, int32_t z, int64_t span, float cells, MorphHeight *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_clipmap_seam_vertex(SeamPoint p, SeamVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_clipmap_cover(fl_fn_long_long_long__long ask, fl_arr_Ring rings, int32_t q, fl_arr_GroundTile tiles, fl_arr_EdgePoint points, CoverLimits limits, bool version, bool fresh, fl_arr_int keys, fl_arr_long stats, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_clipmap_mask(fl_fn_long_long_long__long ask, fl_arr_Ring rings, int32_t q, fl_arr_int indices, fl_arr_GroundBlock parts, fl_arr_int starts, int32_t mesh_q, fl_arr_GroundTile tiles, fl_arr_EdgePoint points, CoverLimits limits, bool version, bool fresh, fl_arr_int keys, fl_arr_BlockDraw draws, fl_arr_long stats, fl_arr_SeamVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_clipmap_triangles(fl_fn_long_long_long__long ask, fl_arr_int pages, int64_t limit, fl_arr_Ring rings, int32_t q, fl_arr_int indices, fl_arr_GroundBlock parts, fl_arr_int starts, fl_arr_int chosen, fl_arr_BlockDraw draws, fl_arr_SeamVertex seams, fl_arr_int order, int64_t span, float cells, int64_t x, int64_t y, int64_t z, fl_arr_f32 lift, fl_arr_f32 baked, int32_t count, fl_arr_f32 a20, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_SeamPoint nemi_fdg_clipmap_split(fl_arr_SeamPoint corners, fl_arr_SeamPoint extra, fl_arr_int starts, int32_t most);
int64_t nemi_fdg_macro_seed(uint64_t seed, uint64_t domain);
int64_t nemi_fdg_macro_mix(int64_t n);
int64_t nemi_fdg_macro_hash(int64_t seed, int64_t u, int64_t v, int64_t channel);
float nemi_fdg_macro_chance(int64_t seed, int64_t u, int64_t v, int32_t channel);
int32_t nemi_fdg_macro_features(MacroMaterial p);
MacroPack nemi_fdg_macro_pack_look(MacroMaterial p, uint64_t domain);
MacroPack nemi_fdg_macro_pack_grains(MacroMaterial p, vec3 to_eye, bool flat, bool zero_to_one);
bool nemi_fdg_macro_same(MacroMaterial a, MacroMaterial b, int32_t part);
int32_t nemi_fdg_macro_byte(int32_t what, float x);
ShineField nemi_fdg_macro_shine(int64_t seed, int64_t bands, int64_t tier, float first, float x, float y, float foot);
float nemi_fdg_macro_rougher(float rough, float by);
vec2 nemi_fdg_macro_highlight_size(float rough, float stretch);
float nemi_fdg_macro_highlight(float usual, float usual_seen, float rough, float stretch, vec3 h, vec3 l, vec3 v);
FaceLight nemi_fdg_macro_face(float from, float to, float cosine);
float nemi_fdg_macro_straight_back(float bends);
float nemi_fdg_macro_absorbed(float each, float metres);
BendField nemi_fdg_macro_bend_field(int64_t tier, float first, float x, float y, float foot);
float nemi_fdg_macro_back_of(BendField f);
float nemi_fdg_macro_exact_back(float usual, BendField f, float cosine, float metal);
float nemi_fdg_macro_inner_light(BendField f, float light, float eye);
PlateLight nemi_fdg_macro_plate(MacroMaterial p, vec3 way, vec3 normal);
CoatField nemi_fdg_macro_coat_field(int64_t seed, int64_t tier, int64_t layer, float x, float y, float foot);
CoatSurface nemi_fdg_macro_coat(CoatSurface s, CoatField f);
GrainBody nemi_fdg_grain_site(int32_t layout, int64_t seed, int64_t u, int64_t v);
GrainBody nemi_fdg_grain_body(MacroMaterial p, int64_t seed, int64_t u, int64_t v);
float nemi_fdg_grain_view_fade(float cosine);
float nemi_fdg_grain_seen(float radius, float foot, float cosine, int32_t layout, bool on_relief);
float nemi_fdg_grain_low_view(int32_t layout, vec3 way, float tall, float relief);
float nemi_fdg_grain_edge(float chord, float radius, float foot);
CellWindow nemi_fdg_grain_window(float x, float y, float dx, float dy, float radius);
GrainStand nemi_fdg_grain_stand(vec3 normal, float radius, float tall, int32_t layout);
vec3 nemi_fdg_grain_into(GrainStand s, vec3 p);
vec3 nemi_fdg_grain_normal_out(GrainStand s, vec3 normal);
vec3 nemi_fdg_grain_turned(vec3 p, vec3 normal, float way);
vec3 nemi_fdg_grain_facet_normal(int32_t i);
float nemi_fdg_grain_facet_far(int64_t seed, int64_t u, int64_t v, int32_t i);
GrainExit nemi_fdg_grain_faceted_exit(vec3 q, vec3 d, int64_t seed, int64_t u, int64_t v);
GrainExit nemi_fdg_grain_hollow_exit(vec3 q, vec3 d);
HoleSpan nemi_fdg_grain_without_hole(vec3 q, vec3 d, float low, float high, bool last);
vec2 nemi_fdg_crystal_arm(int32_t i);
CrystalSize nemi_fdg_crystal_size(float a, float b);
CrystalSpan nemi_fdg_crystal_hit(int32_t layout, vec3 q, vec3 d, float from, float to, CrystalSize size, bool last);
GrainMeet nemi_fdg_grain_meet(MacroMaterial p, GrainRay r, bool together, float from, float fade, GroundPicture g, fl_fn_int_int_f32_f32__GrainBase ask);
GrainShade nemi_fdg_grain_shade(MacroMaterial p, GrainRay r, float from, bool own, int32_t own_u, int32_t own_v, vec3 light, bool together, float fade, GroundPicture g, fl_fn_int_int_f32_f32__GrainBase ask);
GrainEntry nemi_fdg_grain_entry(int32_t layout, vec3 q, vec3 d, float limit, int64_t seed, int64_t u, int64_t v);
GrainAxes nemi_fdg_grain_axes(vec3 e1, vec3 e2, vec2 a, vec2 b, vec2 c);
bool nemi_fdg_grain_good_triangle(MacroMaterial p, vec3 a, vec3 b, vec3 c, vec2 ua, vec2 ub, vec2 uc);
float nemi_fdg_grain_distance(MacroMaterial p, TriangleRay t);
double nemi_fdg_relief_fade(double foot_fade, double x, double y, double z, double bound, double pitch_u, double pitch_v, double grain_cell, bool dense);
double nemi_fdg_relief_last_root(double a, double b, double c, double start, double step, double most);
ReliefMeet nemi_fdg_relief_meet(MacroMaterial p, fl_arr_f32 heights, fl_arr_f32 normals, GroundPicture g, ReliefRay r, double grain_cell);
GroundMeet nemi_fdg_relief_meet_both(MacroMaterial p, fl_arr_f32 heights, fl_arr_f32 normals, GroundPicture g, ReliefRay r);
bool nemi_fdg_relief_good_source(MacroMaterial p, fl_arr_f32 heights, fl_arr_f32 normals, GroundPicture g, bool grains);
GrainAxes nemi_fdg_relief_axes(MacroMaterial p, GroundPicture g, bool grains, vec3 a, vec3 b, vec3 c, vec2 ua, vec2 ub, vec2 uc);
float nemi_fdg_relief_distance(MacroMaterial p, fl_arr_f32 heights, fl_arr_f32 normals, GroundPicture g, bool grains, TriangleRay t);
double nemi_fdg_field_steady_limit(FieldRay r);
FieldSearch nemi_fdg_field_search_of(FieldRay r, double wrong);
FieldMeet nemi_fdg_field_search(FieldSearch s, double rise, fl_fn_f64__f64 height);
FieldMeet nemi_fdg_field_meet_steady(FieldRay r, fl_fn_f64__f64 height);
FieldMeet nemi_fdg_field_meet(FieldRay r, double wrong, fl_fn_f64__f64 height);
FieldRay nemi_fdg_field_of(ResidualRay p);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_heat_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_heat_Traits nemi_fdg_heat_traits(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_heat_problem(heat_Config c);
bool nemi_fdg_heat_sound(fl_arr_u8 matter, fl_arr_int energy);
uint64_t nemi_fdg_heat_checksum(fl_arr_u8 matter, fl_arr_int energy);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Law nemi_fdg_heat_rates(heat_Config c, int32_t used, fl_arr_int info);
void nemi_fdg_heat_fill(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, fl_arr_int from, fl_arr_int to, int32_t material, float kelvin);
void nemi_fdg_heat_blow(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, int32_t still, float x, float y, float z, float radius, float kelvin, float wind);
int32_t nemi_fdg_heat_temperature(Law l, int32_t matter, int32_t energy, int32_t air);
void nemi_fdg_heat_temperatures(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, fl_arr_int a7);
void nemi_fdg_heat_conduct(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, int32_t passes, int32_t still, fl_arr_int t, fl_arr_int g);
void nemi_fdg_heat_settle(heat_Config c, fl_arr_Law laws, fl_arr_u8 matter, fl_arr_u8 was, fl_arr_int energy, fl_arr_int air, fl_arr_int flow, int64_t tick, fl_arr_int report);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_ground_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_soft_ground_Traits nemi_fdg_ground_traits(void);
int32_t nemi_fdg_ground_fixed(double metres);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_ground_limits(soft_ground_Traits m, float cell);
bool nemi_fdg_ground_sound(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state);
uint64_t nemi_fdg_ground_checksum(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state);
void nemi_fdg_ground_heap(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state, float x, float z, float radius, float up);
void nemi_fdg_ground_fall(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state, float up);
float nemi_fdg_ground_height(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state, float x, float z);
Track nemi_fdg_ground_press(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state, Tool t);
bool nemi_fdg_ground_step(fl_arr_int size, float cell, soft_ground_Traits m, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_soft_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_soft_body_Traits nemi_fdg_soft_traits(void);
bool nemi_fdg_soft_possible(soft_body_Config c);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_soft_body_Link nemi_fdg_soft_build(soft_body_Config c, fl_arr_soft_body_Point points, fl_arr_soft_body_Point speed);
bool nemi_fdg_soft_sound(fl_arr_soft_body_Link links);
float nemi_fdg_soft_dent(fl_arr_soft_body_Link links);
uint64_t nemi_fdg_soft_checksum(fl_arr_soft_body_Point points, fl_arr_soft_body_Point speed, fl_arr_soft_body_Link links);
float nemi_fdg_soft_step(soft_body_Config c, soft_body_Traits m, fl_arr_soft_body_Point points, fl_arr_soft_body_Point speed, fl_arr_soft_body_Link links, fl_arr_long carried, float seconds, fl_arr_Press presses, fl_arr_long weight, fl_arr_int size, float cell, soft_ground_Traits ground, fl_arr_int height, fl_arr_int top, fl_arr_u32 tiles, fl_arr_long state);
void nemi_fdg_lattice_step(fl_arr_int size, Fix omega, fl_arr_u32 solid, fl_arr_Fix cells, fl_arr_Fix smoke, fl_arr_Fix next);
void nemi_fdg_lattice_step_float(fl_arr_int size, Float omega, fl_arr_u32 solid, fl_arr_Float cells, fl_arr_Float smoke, fl_arr_Float next);
void nemi_fdg_lattice_blow(fl_arr_int size, Fix omega, fl_arr_u32 solid, fl_arr_Fix cells, fl_arr_Fix smoke, fl_arr_Fix next);
void nemi_fdg_lattice_blow_float(fl_arr_int size, Float omega, fl_arr_u32 solid, fl_arr_Float cells, fl_arr_Float smoke, fl_arr_Float next);
void nemi_fdg_lattice_rest(Fix density, Three__1945 u, fl_arr_Fix a2);
void nemi_fdg_lattice_rest_float(Float density, Three__1947 u, fl_arr_Float a2);
bool nemi_fdg_liquid_possible(fl_arr_Fix setup, fl_arr_int counts);
bool nemi_fdg_liquid_possible_float(fl_arr_Float setup, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_numbers(fl_arr_Fix setup, fl_arr_int counts, fl_arr_int cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_numbers_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_int cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_zone(fl_arr_Fix setup, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_zone_float(fl_arr_Float setup, fl_arr_int counts);
Three__1945 nemi_fdg_liquid_placed(fl_arr_Fix setup, fl_arr_int counts, fl_arr_Fix numbers, Three__1945 world);
Three__1947 nemi_fdg_liquid_placed_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_Float numbers, Three__1947 world);
void nemi_fdg_liquid_kept(fl_arr_Fix numbers, fl_arr_Fix places);
void nemi_fdg_liquid_kept_float(fl_arr_Float numbers, fl_arr_Float places);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_fill(fl_arr_Fix setup, fl_arr_int counts, Three__1945 low, Three__1945 high, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_fill_float(fl_arr_Float setup, fl_arr_int counts, Three__1947 low, Three__1947 high, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_emit(fl_arr_Fix setup, fl_arr_int counts, Three__1945 at, Three__1945 speed, Fix radius, fl_arr_Fix travel);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_emit_float(fl_arr_Float setup, fl_arr_int counts, Three__1947 at, Three__1947 speed, Float radius, fl_arr_Float travel);
bool nemi_fdg_liquid_ground(fl_arr_int solid, fl_arr_Fix solid_at, fl_arr_Fix solid_values, Three__1945 k, fl_arr_Fix a4);
bool nemi_fdg_liquid_ground_float(fl_arr_int solid, fl_arr_Float solid_at, fl_arr_Float solid_values, Three__1947 k, fl_arr_Float a4);
void nemi_fdg_liquid_predict(fl_arr_Fix setup, fl_arr_int counts, fl_arr_Fix numbers, fl_arr_Fix place, fl_arr_Fix speed, fl_arr_u32 material, fl_arr_Fix warmth, fl_arr_Fix next, fl_arr_u32 rows, fl_arr_int solid, fl_arr_Fix solid_at, fl_arr_Fix solid_values, fl_arr_u32 shapes, fl_arr_Fix bodies, fl_arr_Fix push, fl_arr_u32 pushed, fl_arr_Fix pressure, fl_arr_Fix ratio, fl_arr_Fix pairs, fl_arr_Fix slopes, fl_arr_int points);
void nemi_fdg_liquid_predict_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_Float numbers, fl_arr_Float place, fl_arr_Float speed, fl_arr_u32 material, fl_arr_Float warmth, fl_arr_Float next, fl_arr_u32 rows, fl_arr_int solid, fl_arr_Float solid_at, fl_arr_Float solid_values, fl_arr_u32 shapes, fl_arr_Float bodies, fl_arr_Float push, fl_arr_u32 pushed, fl_arr_Float pressure, fl_arr_Float ratio, fl_arr_Float pairs, fl_arr_Float slopes, fl_arr_int points);
void nemi_fdg_liquid_solve(fl_arr_Fix setup, fl_arr_int counts, fl_arr_Fix numbers, fl_arr_Fix place, fl_arr_Fix speed, fl_arr_u32 material, fl_arr_Fix warmth, fl_arr_Fix next, fl_arr_u32 rows, fl_arr_int solid, fl_arr_Fix solid_at, fl_arr_Fix solid_values, fl_arr_u32 shapes, fl_arr_Fix bodies, fl_arr_Fix push, fl_arr_u32 pushed, fl_arr_Fix pressure, fl_arr_Fix ratio, fl_arr_Fix pairs, fl_arr_Fix slopes, fl_arr_Fix body_push);
void nemi_fdg_liquid_solve_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_Float numbers, fl_arr_Float place, fl_arr_Float speed, fl_arr_u32 material, fl_arr_Float warmth, fl_arr_Float next, fl_arr_u32 rows, fl_arr_int solid, fl_arr_Float solid_at, fl_arr_Float solid_values, fl_arr_u32 shapes, fl_arr_Float bodies, fl_arr_Float push, fl_arr_u32 pushed, fl_arr_Float pressure, fl_arr_Float ratio, fl_arr_Float pairs, fl_arr_Float slopes, fl_arr_Float body_push);
bool nemi_fdg_flip_water(fl_arr_Fix setup, fl_arr_int counts, int32_t kind);
bool nemi_fdg_flip_water_float(fl_arr_Float setup, fl_arr_int counts, int32_t kind);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_flip_cells(fl_arr_Fix setup, fl_arr_int counts, fl_arr_Fix numbers, fl_arr_Fix place, fl_arr_u32 material);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_flip_cells_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_Float numbers, fl_arr_Float place, fl_arr_u32 material);
bool nemi_fdg_flip_step(fl_arr_int size, fl_arr_Fix place, fl_arr_Fix speed, fl_arr_Fix twist, fl_arr_Fix pull, fl_arr_Fix low, fl_arr_Fix high, Fix dt, fl_arr_Fix faces, fl_arr_u32 wet, fl_arr_Fix pressure, int32_t rounds);
bool nemi_fdg_flip_step_float(fl_arr_int size, fl_arr_Float place, fl_arr_Float speed, fl_arr_Float twist, fl_arr_Float pull, fl_arr_Float low, fl_arr_Float high, Float dt, fl_arr_Float faces, fl_arr_u32 wet, fl_arr_Float pressure, int32_t rounds);
int32_t nemi_fdg_liquid_mesh_nodes(Samples grid, int64_t particles);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_liquid_mesh_cases(void);
bool nemi_fdg_liquid_mesh_build(Samples grid, fl_arr_f32 points, fl_arr_u32 table, fl_arr_f32 vertices, fl_arr_u32 cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_cloth_points(cloth_Traits t);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_cloth_Link nemi_fdg_cloth_links(cloth_Traits t, fl_arr_f32 rest);
float nemi_fdg_cloth_stretch(fl_arr_cloth_Link links, fl_arr_f32 place);
bool nemi_fdg_cloth_healthy(fl_arr_f32 place);
float nemi_fdg_cloth_step(cloth_Traits t, Air air, fl_arr_f32 capsules, fl_arr_cloth_Link links, fl_arr_f32 rest, fl_arr_f32 place, fl_arr_f32 before, fl_arr_f32 speed, fl_arr_f32 forces, fl_arr_f32 weights, float seconds);
bool nemi_fdg_rubble_rules(FallRules r);
bool nemi_fdg_rubble_body(fl_arr_int body);
bool nemi_fdg_rubble_turn(fl_arr_int turn);
bool nemi_fdg_rubble_box(fl_arr_int box);
RubbleAxes nemi_fdg_rubble_matrix(int32_t x, int32_t y, int32_t z, int32_t w);
void nemi_fdg_rubble_around(fl_arr_int turn, int32_t x, int32_t y, int32_t z);
void nemi_fdg_rubble_rotate(fl_arr_int turn, int32_t x, int32_t y, int32_t z);
void nemi_fdg_rubble_fall(fl_arr_int body, fl_arr_int turn, FallRules r);
void nemi_fdg_rubble_tick(fl_arr_int bodies, fl_arr_int turns, fl_arr_int boxes, FallRules r);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_blast_hits(fl_arr_int chunks, fl_arr_int blasts);
bool nemi_fdg_bearing_sound(fl_arr_u32 mass, fl_arr_u32 anchor, fl_arr_u32 first, fl_arr_u32 beside, fl_arr_u32 height, fl_arr_int box);
void nemi_fdg_bearing_loads(fl_arr_u32 mass, fl_arr_u32 anchor, fl_arr_u32 first, fl_arr_u32 beside, fl_arr_u32 height, bool shared, fl_arr_u32 level, fl_arr_u32 parent, fl_arr_u32 load);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_bearing_bending(fl_arr_u32 mass, fl_arr_u32 first, fl_arr_u32 beside, fl_arr_u32 height, fl_arr_int box, fl_arr_u32 level, fl_arr_u32 parent, fl_arr_u32 load);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u32 nemi_fdg_bearing_shares(fl_arr_u32 mass, fl_arr_u32 first, fl_arr_u32 beside, fl_arr_u32 height, fl_arr_u32 level, fl_arr_u32 parent, fl_arr_u32 load, fl_arr_u8 carries);
bool nemi_fdg_split_sound(int32_t grid, fl_arr_int weights, fl_arr_int sites);
void nemi_fdg_split(int32_t grid, fl_arr_int weights, fl_arr_int sites, fl_arr_u32 labels, fl_arr_u32 cells, fl_arr_u32 contacts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_split_sites(uint64_t key, int32_t grid, int32_t many, fl_arr_int focus, int32_t radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_solid_box(fl_arr_f64 low, fl_arr_f64 high);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_solid_from_mesh(fl_arr_f32 points, fl_arr_u32 triangles);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_solid_clip(fl_arr_f64 solid, fl_arr_f64 normal, double distance, bool cut);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_solid_cells(fl_arr_f64 solid, fl_arr_f64 sites);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_solid_cuts(fl_arr_f64 piece, fl_arr_f64 whole, double near);
double nemi_fdg_solid_volume(fl_arr_f64 solid);
void nemi_fdg_solid_mesh(fl_arr_f64 solid, double scale, fl_arr_f32 points, fl_arr_f32 normals, fl_arr_f32 uvs, fl_arr_u32 outside, fl_arr_u32 inside);
void nemi_fdg_climate_start(fl_arr_Fix air, fl_arr_int at, uint64_t seed, Fix warm, Fix damp);
void nemi_fdg_climate_start_float(fl_arr_Float air, fl_arr_int at, uint64_t seed, Float warm, Float damp);
void nemi_fdg_climate_blow(fl_arr_Fix air, fl_arr_Fix push, fl_arr_Fix more, fl_arr_int at, uint64_t seed, uint64_t tick, Fix warm, Fix damp);
void nemi_fdg_climate_blow_float(fl_arr_Float air, fl_arr_Float push, fl_arr_Float more, fl_arr_int at, uint64_t seed, uint64_t tick, Float warm, Float damp);
void nemi_fdg_climate_settle(fl_arr_Fix ground, fl_arr_Fix air, fl_arr_Fix matter, int32_t kind);
void nemi_fdg_climate_settle_float(fl_arr_Float ground, fl_arr_Float air, fl_arr_Float matter, int32_t kind);
Fix nemi_fdg_climate_season(uint64_t tick, int64_t year, int64_t phase, Fix zero);
Float nemi_fdg_climate_season_float(uint64_t tick, int64_t year, int64_t phase, Float zero);
void nemi_fdg_climate_forces(fl_arr_Fix push, fl_arr_int at, fl_arr_Fix zones, fl_arr_long years, fl_arr_Fix fronts, uint64_t tick);
void nemi_fdg_climate_forces_float(fl_arr_Float push, fl_arr_int at, fl_arr_Float zones, fl_arr_long years, fl_arr_Float fronts, uint64_t tick);
Fix nemi_fdg_snow_step(fl_arr_Fix column, fl_arr_long rest, Fix falls, Fix warm, Fix wind, fl_arr_u32 rules);
Float nemi_fdg_snow_step_float(fl_arr_Float column, fl_arr_long rest, Float falls, Float warm, Float wind, fl_arr_u32 rules);
bool nemi_fdg_snow_tick(fl_arr_Fix columns, fl_arr_long rest, fl_arr_u8 live, fl_arr_Fix air, fl_arr_Fix freezing, int32_t wide, fl_arr_u32 rules);
bool nemi_fdg_snow_tick_float(fl_arr_Float columns, fl_arr_long rest, fl_arr_u8 live, fl_arr_Float air, fl_arr_Float freezing, int32_t wide, fl_arr_u32 rules);
Fix nemi_fdg_snow_depth(Fix water, int64_t density);
Float nemi_fdg_snow_depth_float(Float water, int64_t density);
Fix nemi_fdg_snow_fitted(Fix water, Fix deep, fl_arr_u32 rules);
Float nemi_fdg_snow_fitted_float(Float water, Float deep, fl_arr_u32 rules);
bool nemi_fdg_snow_sound(fl_arr_Fix columns, fl_arr_long rest, fl_arr_u8 live, fl_arr_u32 rules);
bool nemi_fdg_snow_sound_float(fl_arr_Float columns, fl_arr_long rest, fl_arr_u8 live, fl_arr_u32 rules);
Fix nemi_fdg_snow_part(Fix a, Fix b);
Float nemi_fdg_snow_part_float(Float a, Float b);
int64_t nemi_fdg_snow_volume_step(fl_arr_long v, Fix falls, Fix warm, Fix wind, fl_arr_u32 rules);
int64_t nemi_fdg_snow_volume_step_float(fl_arr_long v, Float falls, Float warm, Float wind, fl_arr_u32 rules);
void nemi_fdg_snow_volume_fit(fl_arr_long v, fl_arr_u32 rules);
bool nemi_fdg_snow_volume_sound(fl_arr_long v, fl_arr_u32 rules);
uint64_t nemi_fdg_snow_volume_share(uint64_t a, uint64_t b, uint64_t d);
int64_t nemi_fdg_snow_volume_bulk(int64_t water, int64_t density);
void nemi_fdg_disasters_step(fl_arr_int size, fl_arr_int at, fl_arr_Fix ground, fl_arr_Fix air, fl_arr_Fix soil, fl_arr_u8 live, fl_arr_Fix old, fl_arr_Fix rules, fl_arr_Fix next, fl_arr_long leaves, fl_arr_int centres, fl_arr_Fix quakes, uint64_t seed, uint64_t tick, int32_t from, int32_t to);
void nemi_fdg_disasters_step_float(fl_arr_int size, fl_arr_int at, fl_arr_Float ground, fl_arr_Float air, fl_arr_Float soil, fl_arr_u8 live, fl_arr_Float old, fl_arr_Float rules, fl_arr_Float next, fl_arr_long leaves, fl_arr_int centres, fl_arr_Float quakes, uint64_t seed, uint64_t tick, int32_t from, int32_t to);
void nemi_fdg_disasters_run(fl_arr_int size, fl_arr_int at, fl_arr_Fix ground, fl_arr_Fix air, fl_arr_Fix soil, fl_arr_u8 live, fl_arr_Fix old, fl_arr_Fix rules, fl_arr_Fix next, fl_arr_long leaves, int32_t from, int32_t to);
void nemi_fdg_disasters_run_float(fl_arr_int size, fl_arr_int at, fl_arr_Float ground, fl_arr_Float air, fl_arr_Float soil, fl_arr_u8 live, fl_arr_Float old, fl_arr_Float rules, fl_arr_Float next, fl_arr_long leaves, int32_t from, int32_t to);
void nemi_fdg_wind_local(fl_arr_Fix zones, fl_arr_u64 bits, fl_arr_Fix shelters, fl_arr_Fix storms, fl_arr_int words, fl_arr_u64 times, fl_arr_Fix places, fl_arr_Fix a7);
void nemi_fdg_wind_local_float(fl_arr_Float zones, fl_arr_u64 bits, fl_arr_Float shelters, fl_arr_Float storms, fl_arr_int words, fl_arr_u64 times, fl_arr_Float places, fl_arr_Float a7);
void nemi_fdg_wind_plain(fl_arr_Fix zones, fl_arr_u64 bits, fl_arr_Fix shelters, fl_arr_Fix storms, fl_arr_int words, fl_arr_u64 times, fl_arr_Fix base, fl_arr_Fix places, fl_arr_Fix a8);
void nemi_fdg_wind_plain_float(fl_arr_Float zones, fl_arr_u64 bits, fl_arr_Float shelters, fl_arr_Float storms, fl_arr_int words, fl_arr_u64 times, fl_arr_Float base, fl_arr_Float places, fl_arr_Float a8);
void nemi_fdg_wind_full(fl_arr_Fix zones, fl_arr_u64 bits, fl_arr_Fix shelters, fl_arr_Fix storms, fl_arr_int words, fl_arr_u64 times, fl_arr_Fix base, fl_arr_Fix places, fl_arr_Fix a8);
void nemi_fdg_wind_full_float(fl_arr_Float zones, fl_arr_u64 bits, fl_arr_Float shelters, fl_arr_Float storms, fl_arr_int words, fl_arr_u64 times, fl_arr_Float base, fl_arr_Float places, fl_arr_Float a8);
Fix nemi_fdg_wind_weight(Three__1945 gap, Fix radius);
Float nemi_fdg_wind_weight_float(Three__1947 gap, Float radius);
void nemi_fdg_storm_one(fl_arr_Fix storms, fl_arr_int words, fl_arr_Fix place, fl_arr_Fix a3);
void nemi_fdg_storm_one_float(fl_arr_Float storms, fl_arr_int words, fl_arr_Float place, fl_arr_Float a3);
void nemi_fdg_storm_all(fl_arr_Fix storms, fl_arr_int words, fl_arr_Fix place, fl_arr_Fix a3);
void nemi_fdg_storm_all_float(fl_arr_Float storms, fl_arr_int words, fl_arr_Float place, fl_arr_Float a3);
void nemi_fdg_storm_push(fl_arr_Fix push, fl_arr_Fix storms, fl_arr_int words, fl_arr_Fix places);
void nemi_fdg_storm_push_float(fl_arr_Float push, fl_arr_Float storms, fl_arr_int words, fl_arr_Float places);
void nemi_fdg_gravity_at(fl_arr_Fix fields, fl_arr_int words, fl_arr_u64 ids, fl_arr_Fix common, fl_arr_Fix most, fl_arr_Fix places, fl_arr_Fix a6);
void nemi_fdg_gravity_at_float(fl_arr_Float fields, fl_arr_int words, fl_arr_u64 ids, fl_arr_Float common, fl_arr_Float most, fl_arr_Float places, fl_arr_Float a6);
Fix nemi_fdg_gravity_weight(fl_arr_Fix field, fl_arr_int words, fl_arr_Fix place);
Float nemi_fdg_gravity_weight_float(fl_arr_Float field, fl_arr_int words, fl_arr_Float place);
void nemi_fdg_gravity_one(fl_arr_Fix field, fl_arr_int words, fl_arr_Fix place, fl_arr_Fix a3, Fix share);
void nemi_fdg_gravity_one_float(fl_arr_Float field, fl_arr_int words, fl_arr_Float place, fl_arr_Float a3, Float share);
void nemi_fdg_wind_load(fl_arr_Fix a0, fl_arr_Fix bodies, fl_arr_Fix air, fl_arr_Fix pulls);
void nemi_fdg_wind_load_float(fl_arr_Float a0, fl_arr_Float bodies, fl_arr_Float air, fl_arr_Float pulls);
Fix nemi_fdg_tornado_envelope(int64_t age, int64_t lasts, int64_t ramp, Fix zero);
Float nemi_fdg_tornado_envelope_float(int64_t age, int64_t lasts, int64_t ramp, Float zero);
void nemi_fdg_tornado_probes(fl_arr_Fix storm, fl_arr_Fix a1);
void nemi_fdg_tornado_probes_float(fl_arr_Float storm, fl_arr_Float a1);
void nemi_fdg_tornado_blow(fl_arr_Fix storm, fl_arr_Fix track, fl_arr_Fix nature, fl_arr_u32 ticks, fl_arr_u8 marks, fl_arr_Fix deep, Fix envelope);
void nemi_fdg_tornado_blow_float(fl_arr_Float storm, fl_arr_Float track, fl_arr_Float nature, fl_arr_u32 ticks, fl_arr_u8 marks, fl_arr_Float deep, Float envelope);
void nemi_fdg_tornado_window(fl_arr_Fix storm, Fix radius, fl_arr_int grid, fl_arr_int a3);
void nemi_fdg_tornado_window_float(fl_arr_Float storm, Float radius, fl_arr_int grid, fl_arr_int a3);
void nemi_fdg_tornado_circle(fl_arr_Fix place, Fix radius, int32_t side, fl_arr_int box, fl_arr_u8 live);
void nemi_fdg_tornado_circle_float(fl_arr_Float place, Float radius, int32_t side, fl_arr_int box, fl_arr_u8 live);
int32_t nemi_fdg_tornado_fire(fl_arr_Fix storm, fl_arr_Fix track, fl_arr_Fix nature, fl_arr_u8 marks, fl_arr_u64 dice, int32_t side, fl_arr_int box, fl_arr_Fix cells, fl_arr_u8 live);
int32_t nemi_fdg_tornado_fire_float(fl_arr_Float storm, fl_arr_Float track, fl_arr_Float nature, fl_arr_u8 marks, fl_arr_u64 dice, int32_t side, fl_arr_int box, fl_arr_Float cells, fl_arr_u8 live);
int32_t nemi_fdg_tornado_room(fl_arr_Fix storm, int32_t side);
int32_t nemi_fdg_tornado_room_float(fl_arr_Float storm, int32_t side);
int32_t nemi_fdg_tornado_scour(fl_arr_Fix storm, fl_arr_Fix track, fl_arr_Fix nature, fl_arr_u8 marks, int32_t side, fl_arr_int at, fl_arr_Fix deep, fl_arr_int counts, fl_arr_int grid, fl_arr_int box, fl_arr_Fix water, fl_arr_u8 live);
int32_t nemi_fdg_tornado_scour_float(fl_arr_Float storm, fl_arr_Float track, fl_arr_Float nature, fl_arr_u8 marks, int32_t side, fl_arr_int at, fl_arr_Float deep, fl_arr_int counts, fl_arr_int grid, fl_arr_int box, fl_arr_Float water, fl_arr_u8 live);
int32_t nemi_fdg_tornado_ground(fl_arr_int at, int32_t x, int32_t z);
int32_t nemi_fdg_tornado_embers(fl_arr_Fix storm, fl_arr_Fix track, fl_arr_Fix nature, fl_arr_u64 dice, int64_t most, int64_t lasts, int64_t owner, int64_t age, fl_arr_u32 names, fl_arr_Fix list, fl_arr_u32 words, int32_t many, int32_t mine);
int32_t nemi_fdg_tornado_embers_float(fl_arr_Float storm, fl_arr_Float track, fl_arr_Float nature, fl_arr_u64 dice, int64_t most, int64_t lasts, int64_t owner, int64_t age, fl_arr_u32 names, fl_arr_Float list, fl_arr_u32 words, int32_t many, int32_t mine);
int32_t nemi_fdg_tornado_debris(fl_arr_Fix storm, fl_arr_Fix track, fl_arr_u64 dice, int64_t most, int64_t lasts, int64_t owner, int64_t age, fl_arr_u32 names, fl_arr_Fix list, fl_arr_u32 words, int32_t many, int32_t mine);
int32_t nemi_fdg_tornado_debris_float(fl_arr_Float storm, fl_arr_Float track, fl_arr_u64 dice, int64_t most, int64_t lasts, int64_t owner, int64_t age, fl_arr_u32 names, fl_arr_Float list, fl_arr_u32 words, int32_t many, int32_t mine);
void nemi_fdg_tornado_raise(fl_arr_Fix list, int32_t step, int32_t from, fl_arr_Fix ground, Fix up);
void nemi_fdg_tornado_raise_float(fl_arr_Float list, int32_t step, int32_t from, fl_arr_Float ground, Float up);
void nemi_fdg_tornado_launch(fl_arr_Fix list, int32_t step, int32_t from, fl_arr_Fix wind, Fix up);
void nemi_fdg_tornado_launch_float(fl_arr_Float list, int32_t step, int32_t from, fl_arr_Float wind, Float up);
void nemi_fdg_tornado_fly(fl_arr_Fix list, fl_arr_u32 words, fl_arr_Fix wind, fl_arr_Fix pull, Fix dt);
void nemi_fdg_tornado_fly_float(fl_arr_Float list, fl_arr_u32 words, fl_arr_Float wind, fl_arr_Float pull, Float dt);
void nemi_fdg_tornado_fly_embers(fl_arr_Fix list, fl_arr_Fix wind, fl_arr_Fix pull, Fix dt);
void nemi_fdg_tornado_fly_embers_float(fl_arr_Float list, fl_arr_Float wind, fl_arr_Float pull, Float dt);
int32_t nemi_fdg_tornado_settle(fl_arr_Fix list, fl_arr_u32 words, fl_arr_Fix wind, fl_arr_Fix ground);
int32_t nemi_fdg_tornado_settle_float(fl_arr_Float list, fl_arr_u32 words, fl_arr_Float wind, fl_arr_Float ground);
int32_t nemi_fdg_tornado_glow(fl_arr_Fix list, fl_arr_u32 words, fl_arr_Fix ground);
int32_t nemi_fdg_tornado_glow_float(fl_arr_Float list, fl_arr_u32 words, fl_arr_Float ground);
bool nemi_fdg_tornado_catches(fl_arr_Fix nature, fl_arr_u64 dice, fl_arr_Fix cell, Fix deep);
bool nemi_fdg_tornado_catches_float(fl_arr_Float nature, fl_arr_u64 dice, fl_arr_Float cell, Float deep);
Fix nemi_fdg_tornado_harm_far(fl_arr_Fix storm, fl_arr_Fix track, fl_arr_Fix nature);
Float nemi_fdg_tornado_harm_far_float(fl_arr_Float storm, fl_arr_Float track, fl_arr_Float nature);
void nemi_fdg_tornado_harm(fl_arr_Fix storm, fl_arr_Fix track, fl_arr_Fix nature, fl_arr_Fix places, fl_arr_Fix a4);
void nemi_fdg_tornado_harm_float(fl_arr_Float storm, fl_arr_Float track, fl_arr_Float nature, fl_arr_Float places, fl_arr_Float a4);
void nemi_fdg_tornado_move(fl_arr_Fix storm, fl_arr_Fix track, fl_arr_u64 dice, int32_t mode, bool loops, fl_arr_u32 next, fl_arr_Fix way, fl_arr_int grid);
void nemi_fdg_tornado_move_float(fl_arr_Float storm, fl_arr_Float track, fl_arr_u64 dice, int32_t mode, bool loops, fl_arr_u32 next, fl_arr_Float way, fl_arr_int grid);
void nemi_fdg_tornado_lift(fl_arr_Fix things, fl_arr_u32 words, fl_arr_Fix places, fl_arr_Fix wind);
void nemi_fdg_tornado_lift_float(fl_arr_Float things, fl_arr_u32 words, fl_arr_Float places, fl_arr_Float wind);
void nemi_fdg_tornado_carry(fl_arr_Fix things, fl_arr_Fix places, fl_arr_Fix wind, fl_arr_Fix pull, Fix dt);
void nemi_fdg_tornado_carry_float(fl_arr_Float things, fl_arr_Float places, fl_arr_Float wind, fl_arr_Float pull, Float dt);
int32_t nemi_fdg_tornado_drop(fl_arr_Fix things, fl_arr_u32 words, fl_arr_Fix places, fl_arr_Fix ground);
int32_t nemi_fdg_tornado_drop_float(fl_arr_Float things, fl_arr_u32 words, fl_arr_Float places, fl_arr_Float ground);
int64_t nemi_fdg_tracks_area(int64_t column, int32_t parts, int32_t x, int32_t z);
int64_t nemi_fdg_tracks_limit(fl_arr_long bulk, fl_arr_u32 rules);
void nemi_fdg_tracks_recover(fl_arr_u32 track, fl_arr_long bulk, int64_t fresh, fl_arr_u32 rules);
int64_t nemi_fdg_tracks_press(fl_arr_long bulk, fl_arr_u32 track, int64_t place, int64_t force, int64_t covered, fl_arr_u32 rules);
bool nemi_fdg_tracks_sound(fl_arr_u32 tracks, fl_arr_u64 rests, bool planet, fl_arr_u32 rules);
bool nemi_fdg_tracks_tick(fl_arr_u32 rules, bool planet, fl_arr_u32 tracks, fl_arr_long rests, fl_arr_long columns, fl_arr_long loads, fl_arr_u32 new_tracks, fl_arr_long new_rests, fl_arr_int counts);
int64_t nemi_fdg_tracks_depth(fl_arr_u32 tracks, int64_t entity, int64_t place);
int32_t nemi_fdg_tracks_footprint(int64_t x0, int64_t z0, int64_t x1, int64_t z1, int64_t force, int64_t column, fl_arr_u32 rules, fl_arr_long a7);
int64_t nemi_fdg_tracks_spread(fl_arr_long places, int64_t wanted);
int64_t nemi_fdg_tracks_pushes(int64_t impulse, int64_t rate);
int32_t nemi_fdg_tracks_part(int64_t steps, int64_t side, int32_t parts);
Fix nemi_fdg_air_power(Fix x, Fix p);
Float nemi_fdg_air_power_float(Float x, Float p);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_air_preset(int32_t kind);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_air_preset_float(int32_t kind);
bool nemi_fdg_air_prepare(fl_arr_Fix air, int32_t kind);
bool nemi_fdg_air_prepare_float(fl_arr_Float air, int32_t kind);
Fix nemi_fdg_air_hourly(fl_arr_Fix air, Fix falls);
Float nemi_fdg_air_hourly_float(fl_arr_Float air, Float falls);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_air_hides(Fix rain, Fix white, Fix fog, Fix dust);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_air_hides_float(Float rain, Float white, Float fog, Float dust);
bool nemi_fdg_bank_sound(fl_arr_Fix bank, fl_arr_long words);
bool nemi_fdg_bank_sound_float(fl_arr_Float bank, fl_arr_long words);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_bank_now(fl_arr_Fix bank, fl_arr_long words, uint64_t tick, Three__1945 at);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_bank_now_float(fl_arr_Float bank, fl_arr_long words, uint64_t tick, Three__1947 at);
Three__1945 nemi_fdg_bank_way(fl_arr_Fix bank, fl_arr_long words);
Three__1947 nemi_fdg_bank_way_float(fl_arr_Float bank, fl_arr_long words);
Fix nemi_fdg_bank_inside(fl_arr_Fix bank, fl_arr_long words, Three__1945 at);
Float nemi_fdg_bank_inside_float(fl_arr_Float bank, fl_arr_long words, Three__1947 at);
Fix nemi_fdg_bank_wall(fl_arr_Fix bank, fl_arr_long words, uint64_t tick, Three__1945 at);
Float nemi_fdg_bank_wall_float(fl_arr_Float bank, fl_arr_long words, uint64_t tick, Three__1947 at);
void nemi_fdg_bank_rain(fl_arr_Fix push, fl_arr_Fix banks, fl_arr_long words, fl_arr_Fix places, uint64_t tick);
void nemi_fdg_bank_rain_float(fl_arr_Float push, fl_arr_Float banks, fl_arr_long words, fl_arr_Float places, uint64_t tick);
void nemi_fdg_bank_drift(fl_arr_Fix banks, fl_arr_long words, uint64_t tick);
void nemi_fdg_bank_drift_float(fl_arr_Float banks, fl_arr_long words, uint64_t tick);
void nemi_fdg_weather_sample(fl_arr_Fix a0, fl_arr_Fix air, int32_t kind, bool misty, fl_arr_Fix cell, Three__1945 blows, fl_arr_Fix banks, fl_arr_long words, uint64_t tick, Three__1945 at);
void nemi_fdg_weather_sample_float(fl_arr_Float a0, fl_arr_Float air, int32_t kind, bool misty, fl_arr_Float cell, Three__1947 blows, fl_arr_Float banks, fl_arr_long words, uint64_t tick, Three__1947 at);
int32_t nemi_fdg_lightning_strokes(fl_arr_Fix a0, fl_arr_u64 bits, fl_arr_Fix banks, fl_arr_long words, uint64_t seed, uint64_t tick, int64_t rate);
int32_t nemi_fdg_lightning_strokes_float(fl_arr_Float a0, fl_arr_u64 bits, fl_arr_Float banks, fl_arr_long words, uint64_t seed, uint64_t tick, int64_t rate);
bool nemi_fdg_lightning_thunder(fl_arr_Fix a0, fl_arr_long ticks, Three__1945 start, Three__1945 end, Three__1945 ear, Fix power, Fix sound, int64_t rate);
bool nemi_fdg_lightning_thunder_float(fl_arr_Float a0, fl_arr_long ticks, Three__1947 start, Three__1947 end, Three__1947 ear, Float power, Float sound, int64_t rate);
int32_t nemi_fdg_lightning_bolt(fl_arr_Fix a0, Three__1945 start, Three__1945 end, uint64_t seed);
int32_t nemi_fdg_lightning_bolt_float(fl_arr_Float a0, Three__1947 start, Three__1947 end, uint64_t seed);
bool nemi_fdg_vehicle_sound(int32_t kind, fl_arr_Fix numbers, fl_arr_int counts);
bool nemi_fdg_vehicle_sound_float(int32_t kind, fl_arr_Float numbers, fl_arr_int counts);
bool nemi_fdg_vehicle_sound_state(fl_arr_Fix state, fl_arr_long words);
bool nemi_fdg_vehicle_sound_state_float(fl_arr_Float state, fl_arr_long words);
bool nemi_fdg_vehicle_sound_pedals(fl_arr_Fix pedals);
bool nemi_fdg_vehicle_sound_pedals_float(fl_arr_Float pedals);
Fix nemi_fdg_vehicle_sag(Fix mass, Fix gravity, Fix stiffness, int32_t wheels);
Float nemi_fdg_vehicle_sag_float(Float mass, Float gravity, Float stiffness, int32_t wheels);
int32_t nemi_fdg_vehicle_step(int32_t kind, fl_arr_Fix numbers, fl_arr_int counts, fl_arr_Fix state, fl_arr_long words, int64_t tick, Fix dt, fl_arr_Fix pedals, int32_t buttons, bool on_ground, fl_arr_Fix under, fl_arr_Fix wheels, fl_arr_int touch, fl_arr_Fix health, fl_arr_Fix told, fl_arr_int marks, fl_arr_long events);
int32_t nemi_fdg_vehicle_step_float(int32_t kind, fl_arr_Float numbers, fl_arr_int counts, fl_arr_Float state, fl_arr_long words, int64_t tick, Float dt, fl_arr_Float pedals, int32_t buttons, bool on_ground, fl_arr_Float under, fl_arr_Float wheels, fl_arr_int touch, fl_arr_Float health, fl_arr_Float told, fl_arr_int marks, fl_arr_long events);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_traffic_net(int32_t wide, int32_t high, fl_arr_u8 road, Fix lane, int32_t parking, int32_t widest, fl_arr_int road_at, fl_arr_int junction_at);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_traffic_net_float(int32_t wide, int32_t high, fl_arr_u8 road, Float lane, int32_t parking, int32_t widest, fl_arr_int road_at, fl_arr_int junction_at);
Flat__1966 nemi_fdg_traffic_heading(fl_arr_Fix line, fl_arr_Fix at, Fix along);
Flat__1972 nemi_fdg_traffic_heading_float(fl_arr_Float line, fl_arr_Float at, Float along);
Flat__1966 nemi_fdg_traffic_middle(fl_arr_Fix line, fl_arr_Fix at, Fix size, Fix along);
Flat__1972 nemi_fdg_traffic_middle_float(fl_arr_Float line, fl_arr_Float at, Float size, Float along);
Flat__1966 nemi_fdg_traffic_place(fl_arr_Fix line, fl_arr_Fix at, Fix size, Fix along, Fix across);
Flat__1972 nemi_fdg_traffic_place_float(fl_arr_Float line, fl_arr_Float at, Float size, Float along, Float across);
Flat__1966 nemi_fdg_traffic_nearest(fl_arr_Fix line, fl_arr_Fix at, Flat__1966 p);
Flat__1972 nemi_fdg_traffic_nearest_float(fl_arr_Float line, fl_arr_Float at, Flat__1972 p);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_traffic_lane_line(fl_arr_Fix line, fl_arr_Fix at, Fix size, Fix across, Fix from, Fix to, int32_t way);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_traffic_lane_line_float(fl_arr_Float line, fl_arr_Float at, Float size, Float across, Float from, Float to, int32_t way);
bool nemi_fdg_traffic_drive(fl_arr_Fix a0, Fix steer, Fix throttle, Fix brake, Fix near, Fix yaw, Fix speed, Flat__1966 from, Flat__1966 to, Fix wanted);
bool nemi_fdg_traffic_drive_float(fl_arr_Float a0, Float steer, Float throttle, Float brake, Float near, Float yaw, Float speed, Flat__1972 from, Flat__1972 to, Float wanted);
Flat__1966 nemi_fdg_traffic_pursue(Flat__1966 p, fl_arr_Fix points, Fix ahead);
Flat__1972 nemi_fdg_traffic_pursue_float(Flat__1972 p, fl_arr_Float points, Float ahead);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_traffic_bend(Flat__1966 a, Flat__1966 b, Flat__1966 c, int32_t steps);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_traffic_bend_float(Flat__1972 a, Flat__1972 b, Flat__1972 c, int32_t steps);
void nemi_fdg_traffic_walk_field(int32_t wide, int32_t high, fl_arr_u8 walk, int32_t start, fl_arr_int steps, fl_arr_int before, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_traffic_walk_way(int32_t wide, int32_t high, fl_arr_u8 walk, int32_t start, int32_t goal, fl_arr_int seen, int32_t stamp, fl_arr_int steps, fl_arr_int before, int32_t most);
int32_t nemi_fdg_neural_parts(int32_t kernel, int32_t count, fl_arr_int i);
void nemi_fdg_neural_run(fl_arr_f32 w, fl_arr_f32 a, fl_arr_int bits, fl_arr_int slot, fl_arr_int i, fl_arr_f32 f, int32_t kernel, int32_t from, int32_t to);
void nemi_fdg_neural_fold(fl_arr_f64 a, fl_arr_int slot, fl_arr_int i, fl_arr_f32 f, int32_t kernel, int32_t count);
WholeFactor nemi_fdg_neural_factor(double r);
int32_t nemi_fdg_neural_requantize(int32_t sum, int32_t m, int32_t n);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_neural_read(fl_arr_u8 file, fl_arr_long *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_neural_write(fl_arr_long model);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_neural_plan(fl_arr_long model, fl_arr_str names, fl_arr_int sizes, fl_arr_long axes, int64_t other, int64_t seed, int32_t flags, int32_t answers, fl_arr_f32 numbers, fl_fn_int_int__f64 number, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_volume_problem(BlockLattice l, fl_arr_BlockLayer layers, fl_arr_f32 start);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_volume_points(BlockLattice l, fl_arr_BlockLayer layers, fl_arr_f32 start);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_BlockRule nemi_fdg_volume_rules(BlockLattice l, fl_arr_BlockLayer layers, fl_arr_f32 start);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_volume_groups(BlockLattice l, fl_arr_BlockLayer layers, fl_arr_f32 start);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_volume_solids(BlockLattice l, fl_arr_BlockLayer layers, fl_arr_f32 start);
BlockControl nemi_fdg_volume_control(BlockLattice l, fl_arr_BlockLayer layers, fl_arr_f32 start);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_BlockSample nemi_fdg_volume_run(BlockLattice l, fl_arr_BlockLayer layers, fl_arr_f32 start, fl_arr_f32 spheres);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_BlockFrame nemi_fdg_volume_frames(BlockLattice l, fl_arr_BlockLayer layers, fl_arr_f32 start, fl_arr_BlockSample samples);
bool nemi_fdg_motion_sound(fl_arr_Fix n, fl_arr_u32 w);
bool nemi_fdg_motion_sound_float(fl_arr_Float n, fl_arr_u32 w);
int32_t nemi_fdg_motion_step(fl_arr_Fix n, fl_arr_u32 w, fl_arr_Fix s, fl_arr_u32 m, fl_arr_u8 marks, Fix wx, Fix wz, bool grounded, bool pressed, bool ceiling, int64_t tick, Fix dt);
int32_t nemi_fdg_motion_step_float(fl_arr_Float n, fl_arr_u32 w, fl_arr_Float s, fl_arr_u32 m, fl_arr_u8 marks, Float wx, Float wz, bool grounded, bool pressed, bool ceiling, int64_t tick, Float dt);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_locomotion_wrong(fl_arr_Fix mn, fl_arr_Fix n, fl_arr_u32 rmt, fl_arr_u32 rt, fl_arr_u8 rf, fl_arr_long rl);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_locomotion_wrong_float(fl_arr_Float mn, fl_arr_Float n, fl_arr_u32 rmt, fl_arr_u32 rt, fl_arr_u8 rf, fl_arr_long rl);
bool nemi_fdg_locomotion_sound_state(fl_arr_Fix v, fl_arr_Fix s, fl_arr_u32 mt, fl_arr_u32 t, fl_arr_u8 mf, fl_arr_u8 f, fl_arr_long l);
bool nemi_fdg_locomotion_sound_state_float(fl_arr_Float v, fl_arr_Float s, fl_arr_u32 mt, fl_arr_u32 t, fl_arr_u8 mf, fl_arr_u8 f, fl_arr_long l);
int64_t nemi_fdg_locomotion_step(fl_arr_Fix mn, fl_arr_Fix n, fl_arr_u32 rmt, fl_arr_u32 rt, fl_arr_u8 rf, fl_arr_long rl, fl_arr_Fix v, fl_arr_Fix s, fl_arr_u32 mt, fl_arr_u32 t, fl_arr_u8 mf, fl_arr_u8 f, fl_arr_long l, fl_arr_Fix p, fl_arr_Fix g, int32_t flags, int64_t wall, int64_t tick, Fix dt, int32_t owner);
int64_t nemi_fdg_locomotion_step_float(fl_arr_Float mn, fl_arr_Float n, fl_arr_u32 rmt, fl_arr_u32 rt, fl_arr_u8 rf, fl_arr_long rl, fl_arr_Float v, fl_arr_Float s, fl_arr_u32 mt, fl_arr_u32 t, fl_arr_u8 mf, fl_arr_u8 f, fl_arr_long l, fl_arr_Float p, fl_arr_Float g, int32_t flags, int64_t wall, int64_t tick, Float dt, int32_t owner);
bool nemi_fdg_combat_sound_blows(fl_arr_long b);
int32_t nemi_fdg_combat_strike(fl_arr_long b, bool known, fl_arr_long state, fl_arr_u32 now, fl_arr_u8 begun, int64_t tick, int64_t wanted, int32_t asked, fl_arr_long who);
int32_t nemi_fdg_combat_slot(fl_arr_long list, int64_t id);
int32_t nemi_fdg_combat_dodge(fl_arr_u32 c, fl_arr_u32 t, fl_arr_u8 marks, int64_t tick, bool wanted, int32_t asked);
bool nemi_fdg_combat_steady(fl_arr_long c, fl_arr_u32 w, fl_arr_long poise, fl_arr_u32 t, fl_arr_u8 marks, int64_t tick);
int64_t nemi_fdg_combat_shake(fl_arr_long c, fl_arr_u32 w, fl_arr_long poise, fl_arr_u32 t, fl_arr_u8 marks, int64_t tick, int64_t harm, int32_t contact);
bool nemi_fdg_combat_parried(fl_arr_long c, fl_arr_u32 w, fl_arr_u32 t, fl_arr_u8 marks, int64_t tick);
bool nemi_fdg_combat_sound_shape(fl_arr_Fix shape, int32_t kind);
bool nemi_fdg_combat_sound_shape_float(fl_arr_Float shape, int32_t kind);
void nemi_fdg_combat_place(fl_arr_Fix shape, fl_arr_Fix placed, fl_arr_Fix a2);
void nemi_fdg_combat_place_float(fl_arr_Float shape, fl_arr_Float placed, fl_arr_Float a2);
bool nemi_fdg_combat_overlap(fl_arr_Fix a, int32_t a_kind, fl_arr_Fix b, int32_t b_kind);
bool nemi_fdg_combat_overlap_float(fl_arr_Float a, int32_t a_kind, fl_arr_Float b, int32_t b_kind);
bool nemi_fdg_combat_sound_strikes(fl_arr_long b, fl_arr_long blows, fl_arr_int starts, fl_arr_long ids, fl_arr_Fix numbers, fl_arr_u8 bytes, fl_arr_u32 spans);
bool nemi_fdg_combat_sound_strikes_float(fl_arr_long b, fl_arr_long blows, fl_arr_int starts, fl_arr_long ids, fl_arr_Float numbers, fl_arr_u8 bytes, fl_arr_u32 spans);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_combat_hits(fl_arr_long b, fl_arr_long blows, fl_arr_int starts, fl_arr_long ids, fl_arr_Fix numbers, fl_arr_u8 bytes, fl_arr_u32 spans, int64_t blow, int64_t age, fl_arr_long me, fl_arr_Fix my_numbers, fl_arr_long own, fl_arr_Fix own_numbers, fl_arr_u8 own_bytes, int32_t own_many, fl_arr_long them, fl_arr_Fix their_numbers, int32_t step, int32_t many, fl_arr_int hurt_starts, fl_arr_long hurt, fl_arr_Fix hurt_numbers, fl_arr_u8 hurt_bytes, fl_arr_long hit, bool friends);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_combat_hits_float(fl_arr_long b, fl_arr_long blows, fl_arr_int starts, fl_arr_long ids, fl_arr_Float numbers, fl_arr_u8 bytes, fl_arr_u32 spans, int64_t blow, int64_t age, fl_arr_long me, fl_arr_Float my_numbers, fl_arr_long own, fl_arr_Float own_numbers, fl_arr_u8 own_bytes, int32_t own_many, fl_arr_long them, fl_arr_Float their_numbers, int32_t step, int32_t many, fl_arr_int hurt_starts, fl_arr_long hurt, fl_arr_Float hurt_numbers, fl_arr_u8 hurt_bytes, fl_arr_long hit, bool friends);
bool nemi_fdg_combat_guard(Fix arc, fl_arr_u32 c, fl_arr_u32 t, fl_arr_u8 marks, int64_t tick, bool held);
bool nemi_fdg_combat_guard_float(Float arc, fl_arr_u32 c, fl_arr_u32 t, fl_arr_u8 marks, int64_t tick, bool held);
bool nemi_fdg_combat_covers(Fix arc, Fix dx, Fix dz, Fix yaw);
bool nemi_fdg_combat_covers_float(Float arc, Float dx, Float dz, Float yaw);
int64_t nemi_fdg_combat_best(fl_arr_Fix c, fl_arr_long weights, fl_arr_Fix eye, fl_arr_long ids, fl_arr_Fix places, fl_arr_u8 marks, int32_t many);
int64_t nemi_fdg_combat_best_float(fl_arr_Float c, fl_arr_long weights, fl_arr_Float eye, fl_arr_long ids, fl_arr_Float places, fl_arr_u8 marks, int32_t many);
Fix nemi_fdg_combat_score(fl_arr_Fix c, fl_arr_long weights, fl_arr_Fix eye, fl_arr_long ids, fl_arr_Fix places, fl_arr_u8 marks, int32_t many);
Float nemi_fdg_combat_score_float(fl_arr_Float c, fl_arr_long weights, fl_arr_Float eye, fl_arr_long ids, fl_arr_Float places, fl_arr_u8 marks, int32_t many);
int32_t nemi_fdg_combat_hold(fl_arr_Fix c, fl_arr_long weights, fl_arr_long target, fl_arr_u32 last, fl_arr_u8 begun, int64_t tick, fl_arr_Fix eye, fl_arr_long ids, fl_arr_Fix places, fl_arr_u8 marks, int32_t many, bool toggle, int32_t way);
int32_t nemi_fdg_combat_hold_float(fl_arr_Float c, fl_arr_long weights, fl_arr_long target, fl_arr_u32 last, fl_arr_u8 begun, int64_t tick, fl_arr_Float eye, fl_arr_long ids, fl_arr_Float places, fl_arr_u8 marks, int32_t many, bool toggle, int32_t way);
int32_t nemi_fdg_telegraph_shown(int64_t wind, int64_t acts, int64_t recovers, int64_t age, fl_arr_long a4);
bool nemi_fdg_telegraph_sound_area(int32_t kind, fl_arr_Fix a);
bool nemi_fdg_telegraph_sound_area_float(int32_t kind, fl_arr_Float a);
bool nemi_fdg_telegraph_touches(int32_t kind, fl_arr_Fix a, fl_arr_Fix place, Fix x, Fix z, Fix r, Fix reach);
bool nemi_fdg_telegraph_touches_float(int32_t kind, fl_arr_Float a, fl_arr_Float place, Float x, Float z, Float r, Float reach);
int64_t nemi_fdg_telegraph_edge(int32_t kind, fl_arr_Fix a, fl_arr_Fix place, Fix x, Fix z);
int64_t nemi_fdg_telegraph_edge_float(int32_t kind, fl_arr_Float a, fl_arr_Float place, Float x, Float z);
bool nemi_fdg_telegraph_sound(int32_t kind, fl_arr_Fix numbers, fl_arr_long words, fl_arr_long statuses);
bool nemi_fdg_telegraph_sound_float(int32_t kind, fl_arr_Float numbers, fl_arr_long words, fl_arr_long statuses);
bool nemi_fdg_telegraph_begin(int32_t kind, fl_arr_Fix numbers, fl_arr_long words, fl_arr_long statuses, int64_t tick, fl_arr_Fix who, fl_arr_Fix aim, fl_arr_Fix place);
bool nemi_fdg_telegraph_begin_float(int32_t kind, fl_arr_Float numbers, fl_arr_long words, fl_arr_long statuses, int64_t tick, fl_arr_Float who, fl_arr_Float aim, fl_arr_Float place);
int32_t nemi_fdg_telegraph_step(int32_t kind, fl_arr_Fix numbers, fl_arr_long words, fl_arr_long statuses, fl_arr_Fix place, fl_arr_long state, int64_t source, int64_t team, int64_t tick, fl_arr_Fix who, bool alive, bool aims, fl_arr_long ids, fl_arr_Fix targets, fl_arr_u8 target_marks, int32_t many, fl_arr_long hit, fl_arr_long a17, fl_arr_long view);
int32_t nemi_fdg_telegraph_step_float(int32_t kind, fl_arr_Float numbers, fl_arr_long words, fl_arr_long statuses, fl_arr_Float place, fl_arr_long state, int64_t source, int64_t team, int64_t tick, fl_arr_Float who, bool alive, bool aims, fl_arr_long ids, fl_arr_Float targets, fl_arr_u8 target_marks, int32_t many, fl_arr_long hit, fl_arr_long a17, fl_arr_long view);
int64_t nemi_fdg_senses_scaled(int64_t v, int64_t milli);
int64_t nemi_fdg_senses_faded(int64_t lifetime, int64_t laid, int64_t strength, int64_t tick);
int32_t nemi_fdg_senses_level(int64_t meter, int64_t suspicious, int64_t searching, int64_t alert);
int64_t nemi_fdg_senses_disguised(fl_arr_long w, int64_t disguise, int64_t team, int64_t zone);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_senses_wrong(fl_arr_long w, fl_arr_Fix n);
bool nemi_fdg_senses_sound_rules(fl_arr_long w, fl_arr_Fix n);
bool nemi_fdg_senses_sound_state(fl_arr_long w, fl_arr_Fix n);
int32_t nemi_fdg_senses_seen(fl_arr_long w, fl_arr_Fix n, int32_t watcher, int32_t target, fl_arr_long a4, fl_arr_Fix far);
int64_t nemi_fdg_senses_loud(fl_arr_Fix noise, int64_t loudness, Fix x, Fix y, Fix z);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_senses_plan(fl_arr_long w, fl_arr_Fix n, int32_t place, fl_arr_int goals, int64_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_senses_step(fl_arr_long w, fl_arr_Fix n, fl_fn_int_int__bool free, fl_fn_int_int__long heard);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_senses_wrong_float(fl_arr_long w, fl_arr_Float n);
bool nemi_fdg_senses_sound_rules_float(fl_arr_long w, fl_arr_Float n);
bool nemi_fdg_senses_sound_state_float(fl_arr_long w, fl_arr_Float n);
int32_t nemi_fdg_senses_seen_float(fl_arr_long w, fl_arr_Float n, int32_t watcher, int32_t target, fl_arr_long a4, fl_arr_Float far);
int64_t nemi_fdg_senses_loud_float(fl_arr_Float noise, int64_t loudness, Float x, Float y, Float z);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_senses_plan_float(fl_arr_long w, fl_arr_Float n, int32_t place, fl_arr_int goals, int64_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_senses_step_float(fl_arr_long w, fl_arr_Float n, fl_fn_int_int__bool free, fl_fn_int_int__long heard);
bool nemi_fdg_match_sound(fl_arr_long c);
bool nemi_fdg_match_award(int64_t phase, fl_arr_long teams, int64_t id, int64_t event, int64_t points);
int32_t nemi_fdg_match_award_all(int64_t phase, fl_arr_long teams, fl_arr_long scoring, fl_arr_long events, int64_t last);
int64_t nemi_fdg_match_points_to_win(fl_arr_long c, fl_arr_long teams, int64_t id);
int64_t nemi_fdg_match_lead(fl_arr_long teams, int32_t by, fl_arr_long most);
bool nemi_fdg_match_step(fl_arr_long c, fl_arr_long s, fl_arr_long teams, int64_t tick);
int32_t nemi_fdg_match_capture(fl_arr_long s, fl_arr_long there, int64_t needs, int64_t tick);
bool nemi_fdg_objectives_sound(int32_t what, fl_arr_long w);
bool nemi_fdg_objectives_sound_lives(fl_arr_long s, fl_arr_long players, fl_arr_long gone);
bool nemi_fdg_objectives_sound_exit(fl_arr_long s, fl_arr_long progress, fl_arr_long gone);
bool nemi_fdg_objectives_sound_route(fl_arr_long s, fl_arr_long racers);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_zone(fl_arr_long c, fl_arr_long s, int64_t zone, fl_arr_long there, int64_t tick);
int32_t nemi_fdg_objectives_hill(int64_t turn, int64_t many, int64_t start, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_lives(fl_arr_long c, fl_arr_long s, fl_arr_long players, fl_arr_long gone, fl_arr_long deaths, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_exit(fl_arr_long c, fl_arr_long s, fl_arr_long progress, fl_arr_long gone, fl_arr_long inside, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_bomb(fl_arr_long c, fl_arr_long s, int64_t tick, int64_t site, bool down, fl_arr_long defusers, fl_arr_long finders);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_route(int64_t gates, int64_t laps, fl_arr_long s, fl_arr_long racers, fl_arr_long passed, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_standings(fl_arr_long racers);
bool nemi_fdg_objectives_start_clock(fl_arr_long c, fl_arr_long s, int64_t tick);
bool nemi_fdg_objectives_extend(fl_arr_long c, fl_arr_long s, int64_t ticks);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_clock(fl_arr_long c, fl_arr_long s, int64_t tick, bool fought);
bool nemi_fdg_objectives_died(fl_arr_long c, fl_arr_long s, int64_t killer, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_watch(fl_arr_long c, fl_arr_long s, int64_t tick, fl_arr_long others, int32_t turn);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_objectives_track(fl_arr_Fix points, fl_arr_Fix marks);
bool nemi_fdg_objectives_sound_track(fl_arr_Fix points, fl_arr_Fix ways, fl_arr_Fix marks, Fix long_way);
bool nemi_fdg_objectives_on_track(fl_arr_Fix points, fl_arr_Fix ways, fl_arr_Fix marks, Fix long_way, Fix distance, fl_arr_Fix a5);
bool nemi_fdg_objectives_sound_cart_rules(fl_arr_Fix n, fl_arr_long c);
bool nemi_fdg_objectives_sound_cart(Fix at, fl_arr_long s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_cart(fl_arr_Fix n, fl_arr_long c, fl_arr_Fix points, fl_arr_Fix ways, fl_arr_Fix marks, Fix long_way, fl_arr_Fix at, fl_arr_long s, int64_t pushers, int64_t defenders, int64_t tick);
bool nemi_fdg_objectives_passes(fl_arr_Fix gate, fl_arr_Fix from, fl_arr_Fix to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_objectives_track_float(fl_arr_Float points, fl_arr_Float marks);
bool nemi_fdg_objectives_sound_track_float(fl_arr_Float points, fl_arr_Float ways, fl_arr_Float marks, Float long_way);
bool nemi_fdg_objectives_on_track_float(fl_arr_Float points, fl_arr_Float ways, fl_arr_Float marks, Float long_way, Float distance, fl_arr_Float a5);
bool nemi_fdg_objectives_sound_cart_rules_float(fl_arr_Float n, fl_arr_long c);
bool nemi_fdg_objectives_sound_cart_float(Float at, fl_arr_long s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_objectives_cart_float(fl_arr_Float n, fl_arr_long c, fl_arr_Float points, fl_arr_Float ways, fl_arr_Float marks, Float long_way, fl_arr_Float at, fl_arr_long s, int64_t pushers, int64_t defenders, int64_t tick);
bool nemi_fdg_objectives_passes_float(fl_arr_Float gate, fl_arr_Float from, fl_arr_Float to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_race_again(fl_arr_long racers, int64_t racer, int32_t many, int32_t slots);
bool nemi_fdg_race_sound_course(fl_arr_Fix checks, fl_arr_Fix slots, int64_t laps);
bool nemi_fdg_race_sound_rules(fl_arr_long c, fl_arr_Fix speeds);
bool nemi_fdg_race_sound_state(fl_arr_long route, fl_arr_long racers, fl_arr_long states, fl_arr_Fix last, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_race_step(fl_arr_long c, fl_arr_Fix speeds, fl_arr_Fix checks, fl_arr_Fix slots, fl_arr_long route, fl_arr_long racers, fl_arr_long states, fl_arr_Fix last, fl_arr_long samples, fl_arr_Fix seen, fl_arr_long asks, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_race_standings(fl_arr_Fix checks, fl_arr_long racers, fl_arr_Fix last, fl_arr_Fix far);
bool nemi_fdg_race_sound_course_float(fl_arr_Float checks, fl_arr_Float slots, int64_t laps);
bool nemi_fdg_race_sound_rules_float(fl_arr_long c, fl_arr_Float speeds);
bool nemi_fdg_race_sound_state_float(fl_arr_long route, fl_arr_long racers, fl_arr_long states, fl_arr_Float last, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_race_step_float(fl_arr_long c, fl_arr_Float speeds, fl_arr_Float checks, fl_arr_Float slots, fl_arr_long route, fl_arr_long racers, fl_arr_long states, fl_arr_Float last, fl_arr_long samples, fl_arr_Float seen, fl_arr_long asks, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_race_standings_float(fl_arr_Float checks, fl_arr_long racers, fl_arr_Float last, fl_arr_Float far);
int64_t nemi_fdg_whole_curve(fl_arr_long points, int64_t x, bool straight);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_perks_config_wrong(int64_t choices, int64_t rerolls, int64_t most_level, int64_t most_units, int64_t most_squad, int64_t growth);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_perks_deck_rules_wrong(int64_t most_slots, int64_t most_same, int64_t budget, fl_arr_long choices);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_perks_unit_wrong(int64_t id, int64_t cost, fl_arr_long ids);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_perks_wrong(fl_arr_long b, fl_arr_long to_next, fl_arr_long curve);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_perks_deck_wrong(fl_arr_long b, fl_arr_long p, fl_arr_long slots, int32_t many, fl_fn_long__bool known);
int64_t nemi_fdg_perks_choice_count(int64_t own, int64_t tech, fl_arr_long choices, int64_t otherwise);
bool nemi_fdg_perks_sound(fl_arr_long p, fl_arr_long slots, int32_t many, fl_arr_long gains, fl_arr_long units, fl_arr_long offer);
int64_t nemi_fdg_perks_to_next(fl_arr_long to_next, fl_arr_long curve, int64_t most, int64_t growth, int64_t level);
int64_t nemi_fdg_perks_levels_ready(fl_arr_long to_next, fl_arr_long curve, int64_t most, int64_t growth, int64_t points, int64_t level);
int64_t nemi_fdg_perks_progress(fl_arr_long to_next, fl_arr_long curve, int64_t most, int64_t growth, int64_t points, int64_t level);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_perks_get_points(fl_arr_long to_next, fl_arr_long curve, int64_t most, int64_t growth, fl_arr_long p, int64_t amount, int64_t factor);
int64_t nemi_fdg_perks_value(fl_arr_long effects, int64_t base, int64_t slot, int64_t bearer, int64_t low, int64_t high, fl_arr_int order);
int64_t nemi_fdg_perks_scaled(int64_t amount, int64_t factor);
int64_t nemi_fdg_perks_health(int64_t now, int64_t before, int64_t after);
bool nemi_fdg_perks_can_recruit(fl_arr_long b, fl_arr_long p, fl_arr_long slots, int32_t many, fl_arr_long gains, fl_arr_long units, fl_arr_long offer, int64_t slot);
bool nemi_fdg_perks_can_select(fl_arr_long b, fl_arr_long p, fl_arr_long slots, int32_t many, fl_arr_long gains, fl_arr_long units, fl_arr_long offer, int64_t perk, int64_t slot);
bool nemi_fdg_perks_item_sound(fl_arr_long b, fl_arr_long p, fl_arr_long slots, int32_t many, fl_arr_long gains, fl_arr_long units, fl_arr_long offer, int64_t kind, int64_t perk, int64_t slot);
int32_t nemi_fdg_perks_bot_choice(fl_arr_long b, fl_arr_long p, fl_arr_long slots, int32_t many, fl_arr_long gains, fl_arr_long units, fl_arr_long offer, bool hurt);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_perks_open(fl_arr_long b, fl_arr_long to_next, fl_arr_long curve, int64_t most, int64_t growth, fl_arr_long p, fl_arr_long slots, int32_t many, fl_arr_long gains, fl_arr_long units, fl_arr_long offer, fl_arr_long chance, fl_fn_long_long_long_long__long weigh);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_perks_reroll(fl_arr_long b, fl_arr_long p, fl_arr_long slots, int32_t many, fl_arr_long gains, fl_arr_long units, fl_arr_long offer, fl_arr_long chance, fl_fn_long_long_long_long__long weigh, int64_t revision);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_perks_select(fl_arr_long b, fl_arr_long to_next, fl_arr_long curve, int64_t most, int64_t growth, fl_arr_long p, fl_arr_long slots, int32_t many, fl_arr_long gains, fl_arr_long units, fl_arr_long offer, fl_arr_long chance, fl_fn_long_long_long_long__long weigh, int64_t revision, int64_t index, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_perks_grant(fl_arr_long b, fl_arr_long p, fl_arr_long slots, int32_t many, fl_arr_long gains, fl_arr_long units, fl_arr_long offer, int64_t perk, int64_t slot);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_perks_first(fl_arr_long b, fl_arr_long slots, int32_t many);
bool nemi_fdg_perks_cleared(bool from_start, int64_t gain_slot, int64_t slot, bool keep_first);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_summons_wrong(fl_arr_long c);
bool nemi_fdg_summons_sound(fl_arr_long s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_summons_ask(fl_arr_long c, int64_t point, int64_t action, int64_t player, fl_arr_long s);
int64_t nemi_fdg_summons_view(fl_arr_long c, fl_arr_long def, fl_arr_long s, int64_t player, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_summons_confirm(fl_arr_long c, fl_arr_long defs, fl_arr_long s, fl_arr_long call, fl_arr_long ally);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_summons_cancel(fl_arr_long c, fl_arr_long s, int64_t point, int64_t player);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_summons_register(fl_arr_long s, fl_arr_long ally);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_summons_forget(fl_arr_long s, int64_t player);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_summons_point_wrong(fl_arr_long def, fl_arr_Fix place);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_summons_step(fl_arr_long c, fl_arr_long defs, fl_arr_Fix places, fl_arr_long s, fl_arr_long players, fl_arr_Fix spots, fl_arr_long died, fl_arr_long removed, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pickups_wrong(fl_arr_Fix n, fl_arr_long c);
bool nemi_fdg_pickups_sound(fl_arr_long w, fl_arr_Fix n, fl_arr_u32 h, int32_t many, int64_t next);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_pickups_step(fl_arr_Fix n, fl_arr_long c, fl_arr_long w, fl_arr_Fix o, fl_arr_u32 h, int32_t many, int64_t next, fl_arr_long drops, fl_arr_Fix places, fl_arr_long takers, fl_arr_Fix spots, fl_arr_u8 marks, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_summons_point_wrong_float(fl_arr_long def, fl_arr_Float place);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_summons_step_float(fl_arr_long c, fl_arr_long defs, fl_arr_Float places, fl_arr_long s, fl_arr_long players, fl_arr_Float spots, fl_arr_long died, fl_arr_long removed, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_pickups_wrong_float(fl_arr_Float n, fl_arr_long c);
bool nemi_fdg_pickups_sound_float(fl_arr_long w, fl_arr_Float n, fl_arr_u32 h, int32_t many, int64_t next);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_pickups_step_float(fl_arr_Float n, fl_arr_long c, fl_arr_long w, fl_arr_Float o, fl_arr_u32 h, int32_t many, int64_t next, fl_arr_long drops, fl_arr_Float places, fl_arr_long takers, fl_arr_Float spots, fl_arr_u8 marks, int64_t tick);
bool nemi_fdg_statuses_sound(fl_arr_long d);
int64_t nemi_fdg_statuses_apply(fl_arr_long d, fl_arr_long words, fl_arr_u32 ticks, int32_t held, bool immune, int64_t source, int64_t serial, int64_t last, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_statuses_step(fl_arr_long defs, fl_arr_long words, fl_arr_u32 ticks, int64_t tick);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_statuses_game(fl_arr_long d, fl_str slow, fl_str every);
bool nemi_fdg_schedule_sound(fl_arr_long c, fl_arr_long windows, fl_arr_long variants);
bool nemi_fdg_schedule_allows(fl_arr_long c, int64_t seen, int64_t latest, int64_t archetype);
int64_t nemi_fdg_schedule_recorded(fl_arr_long c, int64_t seen, int64_t archetype);
int64_t nemi_fdg_schedule_choose(fl_arr_long c, fl_arr_long windows, fl_arr_long variants, fl_arr_long s, int64_t before, fl_arr_long chance);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_schedule_step(fl_arr_long c, fl_arr_long windows, fl_arr_long variants, fl_arr_long s, fl_arr_long chosen, fl_arr_long words, fl_arr_u32 ticks, fl_arr_u8 marks, int64_t tick, fl_arr_long players, fl_arr_long chance);
int32_t nemi_fdg_schedule_find(fl_arr_long words, int64_t window, int64_t player);
bool nemi_fdg_schedule_came(fl_arr_long words, fl_arr_u32 ticks, fl_arr_u8 marks, int64_t window, int64_t player, int64_t entity, int64_t tick);
bool nemi_fdg_schedule_won(fl_arr_long w, fl_arr_u32 spans, fl_arr_u8 bytes, int32_t step, int32_t mark, fl_arr_long words, fl_arr_u32 ticks, fl_arr_u8 marks, int64_t entity, int64_t tick);
int32_t nemi_fdg_schedule_cancel(fl_arr_long words, fl_arr_u32 ticks, fl_arr_u8 marks, int64_t player);
bool nemi_fdg_schedule_waves(fl_arr_long w, fl_arr_u32 spans, fl_arr_u8 bytes, int32_t step, int32_t mark, fl_arr_long words, fl_arr_u32 ticks, fl_arr_u8 marks, int64_t tick, int64_t player);
int32_t nemi_fdg_schedule_wins(fl_arr_long words, fl_arr_u32 ticks, fl_arr_u8 marks, int64_t player);
int64_t nemi_fdg_boss_share(int64_t harm, int64_t thousandths);
bool nemi_fdg_boss_sound(int64_t id, fl_arr_long phases, fl_arr_long attacks, fl_arr_Fix ranges, fl_arr_long waves, fl_arr_Fix rings, fl_arr_long rage);
bool nemi_fdg_boss_sound_phase(int64_t id, fl_arr_long phases, fl_arr_long attacks, fl_arr_Fix ranges, fl_arr_long waves, fl_arr_Fix rings, fl_arr_long rage, bool first);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_boss_step(int64_t id, fl_arr_long phases, fl_arr_long attacks, fl_arr_Fix ranges, fl_arr_long waves, fl_arr_Fix rings, fl_arr_long rage, fl_arr_long s, int64_t tick, int64_t health, int64_t most, Fix far, bool there, bool busy, int64_t rest, fl_arr_long chance);
bool nemi_fdg_mobs_sound(fl_arr_long c, fl_arr_Fix n);
void nemi_fdg_mobs_apart(fl_arr_long c, fl_arr_Fix n, int64_t id, fl_arr_Fix at, Fix x, Fix y, fl_arr_long ids, fl_arr_Fix near, fl_arr_Fix a8);
int32_t nemi_fdg_mobs_step(fl_arr_long c, fl_arr_Fix n, fl_arr_long s, fl_arr_Fix y, int64_t tick, fl_arr_long m, fl_arr_Fix x, fl_arr_long ids, fl_arr_Fix places, fl_arr_u8 marks, fl_arr_long near_ids, fl_arr_Fix near, fl_arr_long chance, fl_arr_Fix point, fl_fn_void__bool walks, fl_arr_Fix a15);
bool nemi_fdg_boss_sound_float(int64_t id, fl_arr_long phases, fl_arr_long attacks, fl_arr_Float ranges, fl_arr_long waves, fl_arr_Float rings, fl_arr_long rage);
bool nemi_fdg_boss_sound_phase_float(int64_t id, fl_arr_long phases, fl_arr_long attacks, fl_arr_Float ranges, fl_arr_long waves, fl_arr_Float rings, fl_arr_long rage, bool first);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_boss_step_float(int64_t id, fl_arr_long phases, fl_arr_long attacks, fl_arr_Float ranges, fl_arr_long waves, fl_arr_Float rings, fl_arr_long rage, fl_arr_long s, int64_t tick, int64_t health, int64_t most, Float far, bool there, bool busy, int64_t rest, fl_arr_long chance);
bool nemi_fdg_mobs_sound_float(fl_arr_long c, fl_arr_Float n);
void nemi_fdg_mobs_apart_float(fl_arr_long c, fl_arr_Float n, int64_t id, fl_arr_Float at, Float x, Float y, fl_arr_long ids, fl_arr_Float near, fl_arr_Float a8);
int32_t nemi_fdg_mobs_step_float(fl_arr_long c, fl_arr_Float n, fl_arr_long s, fl_arr_Float y, int64_t tick, fl_arr_long m, fl_arr_Float x, fl_arr_long ids, fl_arr_Float places, fl_arr_u8 marks, fl_arr_long near_ids, fl_arr_Float near, fl_arr_long chance, fl_arr_Float point, fl_fn_void__bool walks, fl_arr_Float a15);
bool nemi_fdg_wounds_sound(fl_arr_long kinds, fl_arr_long illnesses);
bool nemi_fdg_wounds_happens(int64_t seed, int64_t tick, int64_t body, int64_t what, int64_t chance);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_wounds_step(fl_arr_long kinds, fl_arr_long illnesses, int64_t seed, fl_arr_long state, int64_t tick, fl_arr_long fresh, fl_arr_long helps, fl_arr_long touches);
void nemi_fdg_structures_held_by(fl_arr_u8 sources, fl_fn_int_int__bool touches, fl_arr_u8 marks);
bool nemi_fdg_structures_sound_box(fl_arr_Fix n);
bool nemi_fdg_structures_sound_piece(fl_arr_long words, fl_arr_Fix n, fl_arr_int halves);
bool nemi_fdg_structures_sound(fl_arr_long words, fl_arr_Fix n, fl_arr_int halves, fl_arr_long fallen, fl_arr_Fix m, int64_t next, int64_t next_fallen);
bool nemi_fdg_structures_sound_rules(fl_arr_Fix c, int64_t pieces, int64_t fallen);
bool nemi_fdg_structures_touch(fl_arr_Fix a, fl_arr_Fix b, Fix near);
Fix nemi_fdg_structures_gap(fl_arr_Fix box, fl_arr_Fix at);
void nemi_fdg_structures_held(fl_arr_Fix n, fl_arr_int halves, Fix near, fl_arr_u8 marks);
void nemi_fdg_structures_part(fl_arr_Fix box, int32_t x, int32_t y, int32_t z, int32_t across, int32_t up, int32_t along, fl_arr_Fix a7);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_structures_strike(fl_arr_long words, fl_arr_Fix n, fl_arr_int halves, fl_arr_long hits, fl_arr_Fix h, int64_t next, int64_t next_rubble, int64_t fallen, int64_t most, int64_t most_rubble);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_structures_fall(fl_arr_Fix c, Fix dt, int64_t tick, int64_t lasts, fl_arr_Fix n, fl_arr_u32 halves, fl_arr_u8 marks);
bool nemi_fdg_structures_sound_box_float(fl_arr_Float n);
bool nemi_fdg_structures_sound_piece_float(fl_arr_long words, fl_arr_Float n, fl_arr_int halves);
bool nemi_fdg_structures_sound_float(fl_arr_long words, fl_arr_Float n, fl_arr_int halves, fl_arr_long fallen, fl_arr_Float m, int64_t next, int64_t next_fallen);
bool nemi_fdg_structures_sound_rules_float(fl_arr_Float c, int64_t pieces, int64_t fallen);
bool nemi_fdg_structures_touch_float(fl_arr_Float a, fl_arr_Float b, Float near);
Float nemi_fdg_structures_gap_float(fl_arr_Float box, fl_arr_Float at);
void nemi_fdg_structures_held_float(fl_arr_Float n, fl_arr_int halves, Float near, fl_arr_u8 marks);
void nemi_fdg_structures_part_float(fl_arr_Float box, int32_t x, int32_t y, int32_t z, int32_t across, int32_t up, int32_t along, fl_arr_Float a7);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_structures_strike_float(fl_arr_long words, fl_arr_Float n, fl_arr_int halves, fl_arr_long hits, fl_arr_Float h, int64_t next, int64_t next_rubble, int64_t fallen, int64_t most, int64_t most_rubble);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_structures_fall_float(fl_arr_Float c, Float dt, int64_t tick, int64_t lasts, fl_arr_Float n, fl_arr_u32 halves, fl_arr_u8 marks);
bool nemi_fdg_rails_sound_tracks(fl_arr_long words, fl_arr_Fix n);
bool nemi_fdg_rails_sound(fl_arr_long words, fl_arr_Fix n, fl_arr_long trains, fl_arr_Fix t, fl_arr_long route);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_rails_placed(fl_arr_long words, fl_arr_Fix n, fl_arr_long trains, fl_arr_Fix t, fl_arr_long route);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_rails_step(fl_arr_long words, fl_arr_Fix n, fl_arr_long trains, fl_arr_Fix t, fl_arr_long route, fl_arr_long s, fl_arr_Fix y, fl_arr_long blocks, int64_t tick, Fix dt);
bool nemi_fdg_rails_sound_tracks_float(fl_arr_long words, fl_arr_Float n);
bool nemi_fdg_rails_sound_float(fl_arr_long words, fl_arr_Float n, fl_arr_long trains, fl_arr_Float t, fl_arr_long route);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_rails_placed_float(fl_arr_long words, fl_arr_Float n, fl_arr_long trains, fl_arr_Float t, fl_arr_long route);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_rails_step_float(fl_arr_long words, fl_arr_Float n, fl_arr_long trains, fl_arr_Float t, fl_arr_long route, fl_arr_long s, fl_arr_Float y, fl_arr_long blocks, int64_t tick, Float dt);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_roads_names(void);
int32_t nemi_fdg_roads_found(fl_arr_long words, int32_t step, int64_t id);
bool nemi_fdg_harm_sound(fl_arr_long words, fl_arr_Fix n, fl_arr_u8 marks, int32_t step, fl_arr_long loses, fl_arr_Fix left);
int32_t nemi_fdg_harm_at(fl_arr_long words, fl_arr_Fix n, int32_t step, Fix x, Fix y, Fix z);
void nemi_fdg_harm_left(fl_arr_long words, fl_arr_Fix n, fl_arr_u8 marks, int32_t step, fl_arr_long loses, fl_arr_Fix left, fl_arr_long health, bool disabled, fl_arr_Fix a8);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_harm_step(fl_arr_long words, fl_arr_Fix n, fl_arr_u8 marks, int32_t step, fl_arr_long loses, fl_arr_Fix left, fl_arr_long health, fl_arr_long s, fl_arr_long harm, fl_arr_Fix h);
void nemi_fdg_harm_local(Fix px, Fix py, Fix pz, Fix yaw, fl_arr_Fix place, fl_arr_Fix a5);
void nemi_fdg_harm_world(Fix px, Fix py, Fix pz, Fix yaw, fl_arr_Fix place, fl_arr_Fix a5);
bool nemi_fdg_seats_sound(fl_arr_long words, fl_arr_Fix n, fl_arr_u8 marks, int32_t step, fl_arr_int many, fl_arr_Fix outs, Fix quick_in, Fix quick_out);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_seats_step(fl_arr_long words, fl_arr_Fix n, fl_arr_u8 marks, int32_t step, fl_arr_int many, fl_arr_Fix outs, fl_arr_Fix v, fl_arr_long who, fl_arr_long s, fl_arr_long asks, fl_arr_Fix h, fl_arr_u8 bytes, fl_arr_Fix point, fl_fn_long__bool free, fl_arr_Fix places);
void nemi_fdg_roads_usual(fl_arr_Fix a0);
bool nemi_fdg_roads_sound(fl_arr_long words, fl_arr_Fix n, int32_t step, int32_t grip, fl_arr_str names);
int64_t nemi_fdg_roads_at(fl_arr_Fix zones, fl_arr_long what, Fix x, Fix z, int64_t other);
void nemi_fdg_roads_under(fl_arr_long words, int32_t row, fl_arr_Fix zones, fl_arr_long what, Fix x, Fix z, Fix yaw, fl_arr_Fix wheels, int32_t step, int64_t other, Fix metres, fl_arr_int a11);
bool nemi_fdg_harm_sound_float(fl_arr_long words, fl_arr_Float n, fl_arr_u8 marks, int32_t step, fl_arr_long loses, fl_arr_Float left);
int32_t nemi_fdg_harm_at_float(fl_arr_long words, fl_arr_Float n, int32_t step, Float x, Float y, Float z);
void nemi_fdg_harm_left_float(fl_arr_long words, fl_arr_Float n, fl_arr_u8 marks, int32_t step, fl_arr_long loses, fl_arr_Float left, fl_arr_long health, bool disabled, fl_arr_Float a8);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_harm_step_float(fl_arr_long words, fl_arr_Float n, fl_arr_u8 marks, int32_t step, fl_arr_long loses, fl_arr_Float left, fl_arr_long health, fl_arr_long s, fl_arr_long harm, fl_arr_Float h);
void nemi_fdg_harm_local_float(Float px, Float py, Float pz, Float yaw, fl_arr_Float place, fl_arr_Float a5);
void nemi_fdg_harm_world_float(Float px, Float py, Float pz, Float yaw, fl_arr_Float place, fl_arr_Float a5);
bool nemi_fdg_seats_sound_float(fl_arr_long words, fl_arr_Float n, fl_arr_u8 marks, int32_t step, fl_arr_int many, fl_arr_Float outs, Float quick_in, Float quick_out);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_seats_step_float(fl_arr_long words, fl_arr_Float n, fl_arr_u8 marks, int32_t step, fl_arr_int many, fl_arr_Float outs, fl_arr_Float v, fl_arr_long who, fl_arr_long s, fl_arr_long asks, fl_arr_Float h, fl_arr_u8 bytes, fl_arr_Float point, fl_fn_long__bool free, fl_arr_Float places);
void nemi_fdg_roads_usual_float(fl_arr_Float a0);
bool nemi_fdg_roads_sound_float(fl_arr_long words, fl_arr_Float n, int32_t step, int32_t grip, fl_arr_str names);
int64_t nemi_fdg_roads_at_float(fl_arr_Float zones, fl_arr_long what, Float x, Float z, int64_t other);
void nemi_fdg_roads_under_float(fl_arr_long words, int32_t row, fl_arr_Float zones, fl_arr_long what, Float x, Float z, Float yaw, fl_arr_Float wheels, int32_t step, int64_t other, Float metres, fl_arr_int a11);
bool nemi_fdg_race_driver_sound(fl_arr_Fix c, int64_t skill, int64_t band);
bool nemi_fdg_race_driver_measure(fl_arr_Fix points, fl_arr_Fix far, fl_arr_Fix bends, fl_arr_Fix long_);
Fix nemi_fdg_race_driver_along(fl_arr_Fix points, fl_arr_Fix far, fl_arr_Fix bends, Fix long_, Fix x, Fix z, fl_arr_int hint, int32_t window);
void nemi_fdg_race_driver_place(fl_arr_Fix points, fl_arr_Fix far, fl_arr_Fix bends, Fix long_, Fix at, fl_arr_Fix a5);
int32_t nemi_fdg_race_driver_drive(fl_arr_Fix c, int64_t skill, int64_t band, fl_arr_Fix points, fl_arr_Fix far, fl_arr_Fix bends, Fix long_, fl_arr_long s, fl_arr_Fix y, fl_arr_Fix car, int64_t place, int64_t racers, fl_arr_long ids, fl_arr_Fix others, fl_arr_Fix a14);
bool nemi_fdg_race_driver_sound_float(fl_arr_Float c, int64_t skill, int64_t band);
bool nemi_fdg_race_driver_measure_float(fl_arr_Float points, fl_arr_Float far, fl_arr_Float bends, fl_arr_Float long_);
Float nemi_fdg_race_driver_along_float(fl_arr_Float points, fl_arr_Float far, fl_arr_Float bends, Float long_, Float x, Float z, fl_arr_int hint, int32_t window);
void nemi_fdg_race_driver_place_float(fl_arr_Float points, fl_arr_Float far, fl_arr_Float bends, Float long_, Float at, fl_arr_Float a5);
int32_t nemi_fdg_race_driver_drive_float(fl_arr_Float c, int64_t skill, int64_t band, fl_arr_Float points, fl_arr_Float far, fl_arr_Float bends, Float long_, fl_arr_long s, fl_arr_Float y, fl_arr_Float car, int64_t place, int64_t racers, fl_arr_long ids, fl_arr_Float others, fl_arr_Float a14);
int64_t nemi_fdg_diplomacy_relation(fl_arr_long pairs, fl_arr_long factions, fl_arr_long rules, int64_t truce, int64_t shared, int64_t war, int64_t a, int64_t b);
int64_t nemi_fdg_diplomacy_worth(fl_arr_long pairs, fl_arr_long factions, fl_arr_long rules, int64_t truce, int64_t shared, int64_t war, fl_arr_long facts, int64_t from, int64_t to, fl_arr_long things, fl_arr_long treaties, int64_t turns);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_diplomacy_step(fl_arr_long pairs, fl_arr_long factions, fl_arr_long rules, int64_t truce, int64_t shared, int64_t war, fl_arr_long facts, fl_arr_long commands, int64_t turn);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_diplomacy_advise(fl_arr_long pairs, fl_arr_long factions, fl_arr_long rules, int64_t truce, int64_t shared, int64_t war, fl_arr_long facts, int64_t own);
int32_t nemi_fdg_choices_act(uint64_t knows, fl_arr_u64 words, fl_arr_int numbers, int64_t budget);
void nemi_fdg_choices_agree(fl_arr_u64 ids, fl_arr_int least, fl_arr_u64 offers, fl_arr_u64 who, fl_arr_int worth, int64_t budget, fl_arr_long a6);
void nemi_fdg_capture_clean(fl_arr_f32 n, fl_arr_u8 marks, CleanRules rules, fl_arr_f32 shaking, fl_arr_f32 bones, fl_arr_int counts);
void nemi_fdg_capture_smooth(fl_arr_f32 n, fl_arr_u8 marks, CleanRules rules);
void nemi_fdg_capture_follow(fl_arr_f32 state, fl_arr_u8 started, fl_arr_f32 n, fl_arr_u8 marks, float seconds, CleanRules rules);
void nemi_fdg_capture_bones(fl_arr_f32 n, fl_arr_u8 marks, float least, fl_arr_f32 to);
void nemi_fdg_capture_even(fl_arr_f32 n, fl_arr_u8 marks, fl_arr_f32 bones, float least);
void nemi_fdg_capture_usual_bones(float height, fl_arr_f32 to);
float nemi_fdg_capture_scale(fl_arr_f32 n, fl_arr_u8 marks, fl_arr_f32 bones, float least, float slack);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_capture_lift(fl_arr_f32 n, fl_arr_u8 marks, LiftRules rules, fl_arr_f32 known, fl_arr_f32 told);
int32_t nemi_fdg_capture_ground(fl_arr_f32 n, fl_arr_u8 marks, FeetRules rules, fl_arr_f32 to);
void nemi_fdg_capture_stands(fl_arr_f32 n, fl_arr_u8 marks, FeetRules rules, bool by_hips, fl_arr_u8 left, fl_arr_u8 right);
float nemi_fdg_capture_slide(fl_arr_f32 n, fl_arr_u8 marks, fl_arr_u8 left, fl_arr_u8 right);
void nemi_fdg_capture_reach(fl_arr_vec3 leg, vec3 target);
void nemi_fdg_capture_holds(fl_arr_f32 n, fl_arr_u8 marks, fl_arr_u8 left, fl_arr_u8 right, float ease, fl_arr_f32 to);
void nemi_fdg_capture_hold(fl_arr_f32 n, fl_arr_u8 marks, fl_arr_u8 left, fl_arr_u8 right, FeetRules rules);
void nemi_fdg_capture_feet(fl_arr_f32 n, fl_arr_u8 marks, FeetRules rules, int32_t wish, fl_arr_u8 left, fl_arr_u8 right, fl_arr_f32 plane, fl_arr_int counts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_capture_roles(fl_arr_str names, fl_arr_int parents, fl_arr_str wanted, fl_arr_int nodes);
bool nemi_fdg_capture_rest(fl_arr_Row rest, fl_arr_int parents, fl_arr_int order, fl_arr_int nodes, fl_arr_mat4 world, fl_arr_vec4 turns, fl_arr_vec4 body, fl_arr_f32 leg);
void nemi_fdg_capture_solve(fl_arr_Row rest, fl_arr_int parents, fl_arr_int order, fl_arr_int nodes, fl_arr_mat4 world, fl_arr_vec4 turns, fl_arr_vec4 body, fl_arr_f32 n, fl_arr_u8 marks, float scale, float least, vec3 origin, int32_t way, fl_arr_vec4 to);
float nemi_fdg_capture_leg(fl_arr_f32 n, fl_arr_u8 marks, float least);
void nemi_fdg_capture_find_fingers(fl_arr_str names, fl_arr_int firsts, fl_arr_int children, int32_t hand, fl_arr_int to);
void nemi_fdg_capture_fingers(fl_arr_Row rows, fl_arr_int parents, fl_arr_int order, fl_arr_mat4 rest, fl_arr_int hands, fl_arr_int chains, fl_arr_int seen, fl_arr_f32 points);
void nemi_fdg_capture_finger_rows(fl_arr_int parents, fl_arr_mat4 rest, fl_arr_int hands, fl_arr_int chains, fl_arr_vec4 to);
bool nemi_fdg_capture_usable(fl_arr_f32 points, int32_t side, float least);
void nemi_fdg_capture_face(fl_arr_f32 points, fl_arr_u8 seen, fl_arr_f32 to);
void nemi_fdg_capture_face_measure(fl_arr_f32 points, fl_arr_f32 to);
void nemi_fdg_capture_face_still(fl_arr_f32 measures, fl_arr_f32 to);
void nemi_fdg_capture_face_channels(fl_arr_f32 measures, fl_arr_f32 still, fl_arr_f32 to);
void nemi_fdg_capture_face_smooth(fl_arr_f32 frames, float half);
void nemi_fdg_capture_face_sample(fl_arr_f32 frames, float now, fl_arr_f32 to);
void nemi_fdg_capture_crop(fl_arr_u32 pixels, int32_t wide, int32_t high, int32_t turn, fl_arr_f32 part, int32_t net_wide, int32_t net_high, fl_arr_f32 mean, fl_arr_f32 spread, bool blue_first, fl_arr_f32 to);
float nemi_fdg_capture_colour(fl_arr_u32 pixels, int32_t wide, int32_t high, int32_t turn, float x, float y, int32_t which);
void nemi_fdg_capture_maps(fl_arr_f32 maps, int32_t many, int32_t high, int32_t wide, int32_t net_wide, int32_t net_high, fl_arr_f32 to);
void nemi_fdg_capture_lines(fl_arr_f32 columns, fl_arr_f32 rows, int32_t many, int32_t wide, int32_t high, float ratio, fl_arr_f32 to);
void nemi_fdg_capture_fit(fl_arr_f32 part, float shape, float more);
void nemi_fdg_capture_around(fl_arr_f32 points, fl_arr_f32 sure, float least, int32_t fewest, float shape, float more, fl_arr_f32 to);
bool nemi_fdg_motion_way_measure(fl_arr_vec3 points, bool smooth, bool closed, fl_arr_f32 to);
vec3 nemi_fdg_motion_way_place(fl_arr_vec3 points, bool smooth, bool closed, float u);
vec3 nemi_fdg_motion_way_direction(fl_arr_vec3 points, bool smooth, bool closed, float u);
float nemi_fdg_motion_way_after(int32_t points, bool closed, fl_arr_f32 far, float distance);
vec3 nemi_fdg_motion_way_place_after(fl_arr_vec3 points, bool smooth, bool closed, fl_arr_f32 far, float distance);
vec3 nemi_fdg_motion_way_direction_after(fl_arr_vec3 points, bool smooth, bool closed, fl_arr_f32 far, float distance);
float nemi_fdg_motion_far(fl_arr_vec3 points, fl_arr_f32 far, bool smooth, bool closed, fl_arr_f32 timing, RootRules r, float t);
RootSpot nemi_fdg_motion_root(fl_arr_vec3 points, fl_arr_f32 far, bool smooth, bool closed, fl_arr_f32 timing, RootRules r, float t);
GoalKey nemi_fdg_motion_goal(GoalTrack track, fl_arr_GoalKey keys, float t);
PoseMix nemi_fdg_motion_poses(fl_arr_f32 times, float t);
void nemi_fdg_motion_plan(fl_arr_vec3 points, fl_arr_f32 far, bool smooth, bool closed, fl_arr_f32 timing, RootRules r, float fps, fl_arr_UnderClip clips, fl_arr_f32 times, fl_arr_GoalTrack tracks, fl_arr_GoalKey keys, fl_arr_FrameNow frames, fl_arr_f32 plays, fl_arr_GoalNow goals);
void nemi_fdg_motion_frame(fl_arr_Row rows, fl_arr_mat4 world, fl_arr_int parents, fl_arr_int order, FrameNow now, fl_arr_PoseNode first, fl_arr_PoseNode second, int32_t root, vec3 still, fl_arr_GoalBone bones, fl_arr_GoalNow goals);
int32_t nemi_fdg_motion_misses(fl_arr_GoalTrack tracks, fl_arr_GoalKey keys, fl_arr_GoalBone bones, fl_arr_PoseWish wishes, fl_arr_BoneTurn turns, int32_t root, vec3 still, bool root_free, fl_arr_Row rows, fl_arr_mat4 world, RootSpot spot, int32_t f, float t, float fps, fl_arr_Miss to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_motion_bake(fl_arr_Row still, fl_arr_f32 numbers, int32_t frames, fl_arr_u8 which);
void nemi_fdg_change_leave(fl_arr_Row old, fl_arr_f32 old_numbers, fl_arr_Row now, fl_arr_f32 now_numbers, fl_arr_f32 old_speeds, fl_arr_f32 speeds, fl_arr_f32 to);
void nemi_fdg_change_settle(fl_arr_f32 left, float time, float all, fl_arr_Row rows, fl_arr_f32 numbers);
bool nemi_fdg_change_physical(fl_arr_Row rows, fl_arr_f32 numbers, fl_arr_Row other, fl_arr_f32 other_numbers, fl_arr_f32 parts, float part);
FollowReport nemi_fdg_other_check(fl_arr_Row source, fl_arr_int source_parents, fl_arr_int source_bends, fl_arr_Row visual, fl_arr_int visual_parents, fl_arr_int visual_bends, fl_arr_int nodes, fl_arr_int bends, float scale);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_other_steps(fl_arr_Row source, fl_arr_Row visual, fl_arr_int nodes, fl_arr_int bends, fl_arr_FollowStep to);
bool nemi_fdg_other_follow(fl_arr_FollowStep all, fl_arr_int bends, float scale, fl_arr_Row from, fl_arr_f32 from_numbers, fl_arr_Row to, fl_arr_f32 to_numbers);
bool nemi_fdg_other_by_name(fl_arr_str source, fl_arr_str visual, fl_arr_int to);
RootPlace nemi_fdg_root_then(RootPlace a, RootPlace b);
RootPlace nemi_fdg_root_undone(RootPlace a);
RootPlace nemi_fdg_root_times(RootPlace a, int64_t count);
RootPlace nemi_fdg_root_moved(RootPlace first, RootPlace last, int64_t before, RootPlace from, int64_t rounds, RootPlace to);
RootPlace nemi_fdg_root_led(RootPlace now, RootPlace last, RootPlace target, float progress, float begin, float end);
int32_t nemi_fdg_marks_passed(fl_arr_f32 times, float whole, double from, double to, bool loop, int32_t most, fl_arr_PassedMark a6);
int32_t nemi_fdg_work_shares(fl_arr_u32 costs, int64_t wanted, int64_t least, fl_arr_WorkShare to);
void nemi_fdg_work_paces(fl_arr_WorkFigure list, int64_t full, int64_t medium);
int32_t nemi_fdg_figure_map(fl_arr_FigurePair pairs, FigureChoice choice, fl_arr_Row source, fl_arr_Row target, fl_arr_Row from, fl_arr_Row to);
float nemi_fdg_figure_ratio(vec3 source, vec3 target);
void nemi_fdg_figure_turns(fl_arr_Row rows, fl_arr_int parents, fl_arr_int order, fl_arr_vec4 to);
void nemi_fdg_figure_act(fl_arr_vec4 source_turns, fl_arr_int source_parents, fl_arr_int source_order, fl_arr_vec4 target_turns, fl_arr_int target_parents, fl_arr_int target_order, fl_arr_int source_of, fl_arr_Row from, fl_arr_Row to);
float nemi_fdg_figure_stand(fl_arr_Row rows, fl_arr_mat4 world, fl_arr_int parents, fl_arr_int order, int32_t hips, fl_arr_FigureLeg legs, fl_arr_f32 heights, FigureStand s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_MouthKey nemi_fdg_lipsync_hear(fl_arr_f32 sound, int32_t rate, MouthSettings s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_MouthKey nemi_fdg_lipsync_read(fl_str line, double seconds);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_lipsync_at(fl_arr_MouthKey keys, double time);
TraversalShow nemi_fdg_traversal_next(TraversalShow s, int32_t move, vec3 velocity, float seconds);
vec3 nemi_fdg_traversal_body(TraversalShow s);
int32_t nemi_fdg_puzzle_step(int32_t width, int32_t height, int32_t cell, int32_t direction);
int32_t nemi_fdg_puzzle_flood_fill(int32_t width, int32_t height, int32_t start, fl_arr_int labels, fl_arr_int found);
int32_t nemi_fdg_puzzle_regions(int32_t width, int32_t height, fl_arr_int labels, fl_arr_int region, fl_arr_int sizes);
bool nemi_fdg_match3_valid(Match3Numbers n, fl_arr_u8 holes, fl_arr_PuzzleSpecialRule specials, fl_arr_long collect);
bool nemi_fdg_match3_valid_goals(Match3Numbers n, fl_arr_long collect);
bool nemi_fdg_match3_valid_board(fl_arr_PuzzleTile tiles, fl_arr_u32 collected, Match3Count count);
bool nemi_fdg_match3_fits(Match3Numbers n, fl_arr_u8 holes, fl_arr_PuzzleSpecialRule specials, fl_arr_PuzzleTile tiles, fl_arr_u32 collected, Match3Count count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_match3_groups(Match3Numbers n, fl_arr_PuzzleTile tiles);
bool nemi_fdg_match3_legal(Match3Numbers n, fl_arr_PuzzleTile tiles, int32_t from, int32_t to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PuzzleSwap nemi_fdg_match3_moves(Match3Numbers n, fl_arr_PuzzleTile tiles, int32_t most);
bool nemi_fdg_match3_shuffle(Match3Numbers n, fl_arr_u8 holes, fl_arr_PuzzleSpecialRule specials, fl_arr_PuzzleTile tiles, fl_arr_long stream);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PuzzleTile nemi_fdg_match3_generate(Match3Numbers n, fl_arr_u8 holes, fl_arr_PuzzleSpecialRule specials, fl_arr_long stream);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PuzzleTile nemi_fdg_match3_begin(Match3Numbers n, fl_arr_u8 holes, fl_arr_PuzzleSpecialRule specials, fl_arr_long collect, fl_arr_PuzzleTile start, fl_arr_long stream, fl_arr_Match3Count counts);
bool nemi_fdg_match3_done(Match3Numbers n, fl_arr_long collect, fl_arr_PuzzleTile tiles, fl_arr_u32 collected, Match3Count count);
Match3Report nemi_fdg_match3_play(Match3Numbers n, fl_arr_u8 holes, fl_arr_PuzzleSpecialRule specials, fl_arr_long collect, fl_arr_PuzzleTile tiles, fl_arr_u32 collected, fl_arr_Match3Count counts, int64_t number, int32_t from, int32_t to, fl_arr_long stream, fl_fn_int_int__void made);
PuzzleSwap nemi_fdg_match3_hint(Match3Numbers n, fl_arr_u8 holes, fl_arr_PuzzleSpecialRule specials, fl_arr_long collect, fl_arr_PuzzleTile tiles, fl_arr_u32 collected, Match3Count count, bool simple);
PuzzleSwap nemi_fdg_match3_bot(Match3Numbers n, fl_arr_u8 holes, fl_arr_PuzzleSpecialRule specials, fl_arr_long collect, fl_arr_PuzzleTile tiles, fl_arr_u32 collected, Match3Count count, PuzzleSkill skill, fl_arr_long stream);
bool nemi_fdg_flood_valid(FloodNumbers n, fl_arr_u8 cells);
bool nemi_fdg_flood_valid_board(fl_arr_u8 cells, FloodCount count);
bool nemi_fdg_flood_fits(FloodNumbers n, fl_arr_u8 cells, fl_arr_u8 now, FloodCount count);
int32_t nemi_fdg_flood_region(FloodNumbers n, fl_arr_u8 now, fl_arr_int found);
int32_t nemi_fdg_flood_play(FloodNumbers n, fl_arr_u8 cells, fl_arr_u8 now, fl_arr_FloodCount counts, int64_t number, int32_t color);
PuzzleEnd nemi_fdg_flood_solve(FloodNumbers n, fl_arr_u8 cells, fl_arr_u8 now, FloodCount count, int64_t most, int64_t used, fl_arr_int path);
int32_t nemi_fdg_flood_hint(FloodNumbers n, fl_arr_u8 cells, fl_arr_u8 now, FloodCount count, int64_t most, int64_t used);
int32_t nemi_fdg_flood_bot(FloodNumbers n, fl_arr_u8 cells, fl_arr_u8 now, FloodCount count, PuzzleSkill skill, fl_arr_long stream);
int32_t nemi_fdg_pipes_turn(int32_t openings, int32_t turns);
bool nemi_fdg_pipes_valid(int32_t width, int32_t height, fl_arr_u8 openings, fl_arr_u8 flags);
bool nemi_fdg_pipes_valid_board(fl_arr_u8 turned, PipeCount count);
bool nemi_fdg_pipes_fits(int32_t width, int32_t height, fl_arr_u8 openings, fl_arr_u8 flags, fl_arr_u8 turned, PipeCount count);
void nemi_fdg_pipes_reached(int32_t width, int32_t height, fl_arr_u8 openings, fl_arr_u8 flags, fl_arr_u8 turned, fl_arr_u8 wet);
bool nemi_fdg_pipes_solved(int32_t width, int32_t height, bool closed, fl_arr_u8 openings, fl_arr_u8 flags, fl_arr_u8 turned);
bool nemi_fdg_pipes_play(int32_t width, int32_t height, bool closed, fl_arr_u8 openings, fl_arr_u8 flags, fl_arr_u8 turned, fl_arr_PipeCount counts, int64_t number, int32_t cell, int32_t turns);
PuzzleEnd nemi_fdg_pipes_solve(int32_t width, int32_t height, bool closed, fl_arr_u8 openings, fl_arr_u8 flags, int64_t most, int64_t used, fl_arr_u8 turned);
PipeTurn nemi_fdg_pipes_hint(int32_t width, int32_t height, bool closed, fl_arr_u8 openings, fl_arr_u8 flags, fl_arr_u8 turned, PipeCount count, int64_t most, int64_t used);
PipeTurn nemi_fdg_pipes_bot(int32_t width, int32_t height, bool closed, fl_arr_u8 openings, fl_arr_u8 flags, fl_arr_u8 turned, PipeCount count, PuzzleSkill skill, fl_arr_long stream);
bool nemi_fdg_tiles_valid(int32_t width, int32_t height, fl_arr_u16 tiles);
bool nemi_fdg_tiles_solvable(int32_t width, int32_t height, fl_arr_u16 tiles);
bool nemi_fdg_tiles_solved(fl_arr_u16 tiles);
void nemi_fdg_tiles_shuffle(int32_t width, int32_t height, fl_arr_u16 tiles, fl_arr_long stream);
bool nemi_fdg_tiles_play(int32_t width, int32_t height, fl_arr_u16 tiles, fl_arr_TilesCount counts, int64_t number, int32_t cell);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_tiles_solve(int32_t width, int32_t height, fl_arr_u16 tiles, TilesCount count, int64_t most, int64_t used, fl_arr_PuzzleEnd end);
int32_t nemi_fdg_tiles_hint(int32_t width, int32_t height, fl_arr_u16 tiles, TilesCount count, int64_t most, int64_t used);
int32_t nemi_fdg_tiles_bot(int32_t width, int32_t height, fl_arr_u16 tiles, TilesCount count, PuzzleSkill skill, fl_arr_long stream);
bool nemi_fdg_blocks_valid(int32_t width, int32_t height, int32_t target, int32_t goal, fl_arr_u8 walls, fl_arr_PuzzleBlock blocks, fl_arr_int start);
bool nemi_fdg_blocks_shift(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_PuzzleBlock blocks, fl_arr_int at, int32_t block, int32_t direction);
bool nemi_fdg_blocks_play(int32_t width, int32_t height, int32_t target, int32_t goal, fl_arr_u8 walls, fl_arr_PuzzleBlock blocks, fl_arr_int start, fl_arr_int at, fl_arr_BlocksCount counts, int64_t number, int32_t block, int32_t direction);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_blocks_solve(int32_t width, int32_t height, int32_t target, int32_t goal, fl_arr_u8 walls, fl_arr_PuzzleBlock blocks, fl_arr_int start, fl_arr_int at, int64_t most, int64_t used, fl_arr_PuzzleEnd end);
int32_t nemi_fdg_blocks_bot(int32_t width, int32_t height, int32_t target, int32_t goal, fl_arr_u8 walls, fl_arr_PuzzleBlock blocks, fl_arr_int start, fl_arr_int at, BlocksCount count, PuzzleSkill skill, fl_arr_long stream);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PuzzleCell nemi_fdg_pack_forms(fl_arr_PuzzleCell cells, PuzzlePiece piece);
bool nemi_fdg_pack_valid(int32_t width, int32_t height, bool all_pieces, fl_arr_u8 shape, fl_arr_PuzzlePiece pieces, fl_arr_PuzzleCell cells);
bool nemi_fdg_pack_valid_board(fl_arr_PiecePlace placed, PackCount count);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PiecePlace nemi_fdg_pack_solve(int32_t width, int32_t height, bool all_pieces, fl_arr_u8 shape, fl_arr_PuzzlePiece pieces, fl_arr_PuzzleCell cells, fl_arr_PiecePlace placed, int64_t ways, int64_t most, int64_t used, fl_arr_PuzzleEnd end);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_PiecePlace nemi_fdg_pack_play(int32_t width, int32_t height, bool all_pieces, fl_arr_u8 shape, fl_arr_PuzzlePiece pieces, fl_arr_PuzzleCell cells, fl_arr_PiecePlace placed, fl_arr_PackCount counts, int64_t number, int32_t action, PiecePlace p);
PackAdvice nemi_fdg_pack_hint(int32_t width, int32_t height, bool all_pieces, fl_arr_u8 shape, fl_arr_PuzzlePiece pieces, fl_arr_PuzzleCell cells, fl_arr_PiecePlace placed, PackCount count, int64_t most, int64_t used);
PackAdvice nemi_fdg_pack_bot(int32_t width, int32_t height, bool all_pieces, fl_arr_u8 shape, fl_arr_PuzzlePiece pieces, fl_arr_PuzzleCell cells, fl_arr_PiecePlace placed, PackCount count, PuzzleSkill skill, fl_arr_long stream);
bool nemi_fdg_rules_valid(int32_t width, int32_t height, fl_arr_u32 allowed, fl_arr_PuzzleRule rules, fl_arr_int cells, fl_arr_int runs);
bool nemi_fdg_rules_valid_board(fl_arr_i8 values, int64_t moves, int64_t last);
PuzzleEnd nemi_fdg_rules_narrow(int32_t width, int32_t height, fl_arr_u32 allowed, fl_arr_PuzzleRule rules, fl_arr_int cells, fl_arr_int runs, int64_t most, int64_t used);
PuzzleEnd nemi_fdg_rules_solve(int32_t width, int32_t height, fl_arr_u32 allowed, fl_arr_PuzzleRule rules, fl_arr_int cells, fl_arr_int runs, fl_arr_i8 values, int64_t ways, int64_t most, int64_t used, fl_arr_i8 found);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_rules_broken(int32_t width, int32_t height, fl_arr_u32 allowed, fl_arr_PuzzleRule rules, fl_arr_int cells, fl_arr_int runs, fl_arr_i8 values);
bool nemi_fdg_rules_solved(int32_t width, int32_t height, fl_arr_u32 allowed, fl_arr_PuzzleRule rules, fl_arr_int cells, fl_arr_int runs, fl_arr_i8 values);
bool nemi_fdg_rules_begin(int32_t width, int32_t height, fl_arr_u32 allowed, fl_arr_PuzzleRule rules, fl_arr_int cells, fl_arr_int runs, fl_arr_i8 values);
bool nemi_fdg_rules_play(int32_t width, int32_t height, fl_arr_u32 allowed, fl_arr_PuzzleRule rules, fl_arr_int cells, fl_arr_int runs, fl_arr_i8 values, fl_arr_RulesCount counts, int64_t number, int32_t cell, int32_t value);
PuzzleEntry nemi_fdg_rules_hint(int32_t width, int32_t height, fl_arr_u32 allowed, fl_arr_PuzzleRule rules, fl_arr_int cells, fl_arr_int runs, fl_arr_i8 values, RulesCount count, int64_t most, int64_t used);
PuzzleEntry nemi_fdg_rules_bot(int32_t width, int32_t height, fl_arr_u32 allowed, fl_arr_PuzzleRule rules, fl_arr_int cells, fl_arr_int runs, fl_arr_i8 values, RulesCount count, PuzzleSkill skill, fl_arr_long stream);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_rules_sudoku(int32_t box_width, int32_t box_height, fl_arr_i8 cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_rules_nonogram(int32_t width, int32_t height, fl_arr_int lines, fl_arr_int runs);
bool nemi_fdg_boxes_valid(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_int goals, int32_t player, fl_arr_int boxes);
bool nemi_fdg_boxes_valid_all(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_int goals, fl_arr_int positions);
bool nemi_fdg_boxes_solved(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_int goals, int32_t player, fl_arr_int boxes);
BoxStep nemi_fdg_boxes_step(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_int goals, int32_t player, fl_arr_int boxes, int32_t direction);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_bool nemi_fdg_boxes_dead_cells(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_int goals);
bool nemi_fdg_boxes_stuck(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_int goals, int32_t player, fl_arr_int boxes, fl_arr_bool dead);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_boxes_solve(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_int goals, int32_t player, fl_arr_int boxes, bool wide, int64_t most, fl_arr_PuzzleEnd end);
BoxAdvice nemi_fdg_boxes_hint(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_int goals, int32_t player, fl_arr_int boxes, bool past, int64_t most);
BoxAdvice nemi_fdg_boxes_bot(int32_t width, int32_t height, fl_arr_u8 walls, fl_arr_int goals, int32_t player, fl_arr_int boxes, bool past, PuzzleSkill skill, fl_arr_long stream);
bool nemi_fdg_machine_valid(fl_arr_PuzzleOrder program, int32_t words);
bool nemi_fdg_machine_valid_state(MachineNow now, int32_t words, int32_t input);
MachineNow nemi_fdg_machine_run(fl_arr_PuzzleOrder program, int32_t words, MachineNow before, fl_arr_int registers, fl_arr_int memory, fl_arr_int input, fl_arr_int output, int32_t budget);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_puzzle_level(int32_t kind, fl_str text, fl_str path, fl_arr_long *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_puzzle_verdict(fl_str text, int64_t nodes, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
bool nemi_fdg_puzzle_skill(PuzzleSkill skill);
bool nemi_fdg_turns_valid(fl_arr_TurnRow actors, fl_arr_long order, fl_arr_TurnDeed pending, TurnPlace place);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_turns_begin(fl_arr_TurnRow actors);
int64_t nemi_fdg_turns_active(fl_arr_TurnRow actors, fl_arr_long order, fl_arr_TurnDeed pending, TurnPlace place);
int32_t nemi_fdg_turns_may(fl_arr_TurnRow actors, fl_arr_long order, fl_arr_TurnDeed pending, TurnPlace place, int32_t player, TurnDeed a);
TurnPlace nemi_fdg_turns_end(fl_arr_TurnRow actors, fl_arr_long order, fl_arr_TurnDeed pending, TurnPlace place, int32_t player);
bool nemi_fdg_stack_valid_rules(fl_arr_StackRule rules, fl_arr_StackEffect effects);
bool nemi_fdg_stack_valid(fl_arr_StackCard cards, fl_arr_StackSeat seats, fl_arr_u64 held, fl_arr_int ends, fl_arr_StackFrame stack, fl_arr_StackTurn t);
bool nemi_fdg_stack_fits(fl_arr_StackRule rules, fl_arr_StackEffect effects, fl_arr_StackCard cards, fl_arr_StackSeat seats, fl_arr_u64 held, fl_arr_int ends, fl_arr_StackFrame stack, fl_arr_StackTurn t);
int32_t nemi_fdg_stack_deal(fl_arr_StackRule rules, fl_arr_StackEffect effects, fl_arr_int decks, fl_arr_int sizes, int32_t hand, fl_arr_u64 held, fl_arr_int ends);
bool nemi_fdg_stack_shuffle(fl_arr_u64 deck, fl_fn_long__long draw);
bool nemi_fdg_stack_play(fl_arr_StackRule rules, fl_arr_StackEffect effects, fl_arr_StackCard cards, fl_arr_StackSeat seats, fl_arr_u64 held, fl_arr_int ends, fl_arr_StackFrame stack, fl_arr_StackTurn t, int32_t player, uint64_t card, int32_t target, uint64_t command);
bool nemi_fdg_stack_pass(fl_arr_StackRule rules, fl_arr_StackEffect effects, fl_arr_StackCard cards, fl_arr_StackSeat seats, fl_arr_u64 held, fl_arr_int ends, fl_arr_StackFrame stack, fl_arr_StackTurn t, int32_t player, uint64_t command);
bool nemi_fdg_stack_end_turn(fl_arr_StackCard cards, fl_arr_StackSeat seats, fl_arr_u64 held, fl_arr_int ends, fl_arr_StackFrame stack, fl_arr_StackTurn t, int32_t player, int32_t energy, uint64_t command);
bool nemi_fdg_stack_seen(int32_t viewer, int32_t seat, int32_t place);
bool nemi_fdg_factory_pay(fl_arr_long stock, fl_arr_FactoryGood goods);
bool nemi_fdg_factory_valid(fl_arr_long nodes, fl_arr_long stock, fl_arr_long capacity);
bool nemi_fdg_factory_fits(fl_arr_long nodes, fl_arr_long stock, fl_arr_long capacity, fl_arr_FactoryMaking makings, fl_arr_FactoryGood goods, fl_arr_FactoryBelt belts);
bool nemi_fdg_factory_step(fl_arr_long nodes, fl_arr_long stock, fl_arr_long capacity, fl_arr_FactoryMaking makings, fl_arr_FactoryGood goods, fl_arr_FactoryBelt belts);
int64_t nemi_fdg_rhythm_pulse_time(fl_arr_RhythmTempo tempos, int64_t quarter, int64_t pulse);
bool nemi_fdg_rhythm_valid_chart(RhythmChartRow c, fl_arr_RhythmMark notes);
bool nemi_fdg_rhythm_valid(RhythmCount p, fl_arr_u8 held, fl_arr_u8 results, fl_arr_u8 heads);
bool nemi_fdg_rhythm_fits(RhythmChartRow c, fl_arr_RhythmMark notes, RhythmCount p, fl_arr_u8 held, fl_arr_u8 results, fl_arr_u8 heads);
bool nemi_fdg_rhythm_advance(RhythmChartRow c, fl_arr_RhythmMark notes, RhythmCount p, fl_arr_u8 held, fl_arr_u8 results, fl_arr_u8 heads, int64_t now, fl_arr_RhythmCount moved);
bool nemi_fdg_rhythm_press(RhythmChartRow c, fl_arr_RhythmMark notes, RhythmCount p, fl_arr_u8 held, fl_arr_u8 results, fl_arr_u8 heads, int64_t lane, bool down, int64_t at, uint64_t sequence, fl_arr_RhythmCount moved);
bool nemi_fdg_run_valid_config(fl_arr_int widths, fl_arr_int budgets, fl_arr_RunFoe foes, fl_arr_RunPrize prizes, int32_t offers);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_run_generate(fl_arr_int widths, fl_arr_int budgets, fl_arr_RunFoe foes, fl_arr_RunPrize prizes, int32_t offers, fl_fn_long__long draw);
bool nemi_fdg_run_valid(fl_arr_RunSpot rooms, fl_arr_long offers, fl_arr_int doors, fl_arr_int path, fl_arr_RunClaim claims, int32_t phase);
int32_t nemi_fdg_run_finish(fl_arr_RunSpot rooms, fl_arr_long offers, fl_arr_int doors, fl_arr_int path, fl_arr_RunClaim claims, int32_t phase, bool won);
int32_t nemi_fdg_run_claim(fl_arr_RunSpot rooms, fl_arr_long offers, fl_arr_int doors, fl_arr_int path, fl_arr_RunClaim claims, int32_t phase, int64_t reward);
bool nemi_fdg_run_may_travel(fl_arr_RunSpot rooms, fl_arr_long offers, fl_arr_int doors, fl_arr_int path, fl_arr_RunClaim claims, int32_t phase, int32_t to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_card_faults(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works);
bool nemi_fdg_card_valid_library(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works);
bool nemi_fdg_card_valid(fl_arr_long row);
bool nemi_fdg_card_fits(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works, fl_arr_long row);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_card_view(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works, fl_arr_long row, int32_t viewer);
bool nemi_fdg_card_sees(int32_t bits, int32_t viewer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_CardDeed nemi_fdg_card_view_actions(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works, fl_arr_long view);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_CardDeed nemi_fdg_card_actions(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works, fl_arr_long row, int32_t seat);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_card_begin(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works, fl_arr_long decks, fl_arr_int sizes, int32_t first, fl_arr_long chance);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_card_step(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works, fl_arr_long row, int64_t command, int32_t seat, CardDeed a, fl_arr_long chance);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_card_game_of_view(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works, fl_arr_long view);
int64_t nemi_fdg_card_value(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works, int32_t winner, fl_arr_long row, int32_t seat, CardWeights w);
bool nemi_fdg_card_good_weights(CardWeights w);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_CardChoice nemi_fdg_card_choose(CardVariant r, fl_arr_CardLaw cards, fl_arr_CardWork works, fl_arr_long view, CardWeights w);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_card_read_library(fl_str text, CardVariant r, fl_arr_long *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_card_read_decks(fl_str text, CardVariant r, fl_arr_CardLaw cards, fl_arr_long *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_minimap_ground(fl_arr_f32 at, fl_arr_int sizes, fl_arr_u8 cells, fl_arr_u8 painted, fl_arr_int painted_sizes, fl_arr_int a5);
void nemi_fdg_minimap_fog(fl_arr_f32 at, fl_arr_int sizes, fl_arr_u8 seen, fl_arr_int pixels);
void nemi_fdg_minimap_dots(fl_arr_f32 at, fl_arr_int sizes, fl_arr_f32 places, fl_arr_int colours, fl_arr_int pixels);
void nemi_fdg_minimap_marks(fl_arr_f32 at, fl_arr_int sizes, fl_arr_f32 places, fl_arr_int colours, fl_arr_u8 rings, fl_arr_int pixels);
void nemi_fdg_minimap_frame(fl_arr_f32 at, fl_arr_int sizes, fl_arr_f32 places, bool square, fl_arr_int pixels);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_effect_read(fl_str text, fl_str place, bool exact);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_effect_graph(fl_str text, fl_str overrides);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_effect_graph_edit(fl_str graph, fl_str action, fl_str args);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_effect_graph_nodes(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_volume_limits(int32_t kind, int32_t which);
bool nemi_fdg_volume_valid(int32_t kind, fl_arr_int low, fl_arr_int high, fl_arr_int lists, fl_arr_int words, fl_arr_f32 f, fl_arr_u32 w);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_volume_read(bool field, fl_str text, fl_arr_f32 f, fl_arr_u32 w);
bool nemi_fdg_volume_ray(fl_str text, fl_arr_f32 to);
int32_t nemi_fdg_gas_room(int32_t n);
void nemi_fdg_gas_step(fl_arr_f32 box, int32_t n, int32_t rounds, fl_arr_f32 cells, fl_arr_f32 moved, fl_arr_u8 solid, fl_arr_f32 room, fl_arr_f32 sources, int64_t tick);
void nemi_fdg_gas_flicker(fl_arr_f32 source, int64_t tick);
void nemi_fdg_gas_inject(fl_arr_f32 box, int32_t n, fl_arr_f32 cells, fl_arr_u8 solid, fl_arr_f32 source, float seconds);
bool nemi_fdg_gas_at(fl_arr_f32 box, int32_t n, fl_arr_f32 cells, float x, float y, float z, fl_arr_f32 a6);
void nemi_fdg_gas_sum(fl_arr_f32 cells, fl_arr_u8 solid, fl_arr_f64 to);
int32_t nemi_fdg_gas_march(fl_arr_f32 box, int32_t n, fl_arr_f32 cells, fl_arr_f32 look, fl_arr_f32 ray, int64_t tick, int32_t most, fl_arr_f32 to);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_field_write(fl_arr_f32 f, fl_arr_u32 w);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_gas_write(fl_arr_f32 f, fl_arr_u32 w, fl_str place, fl_str wall);
bool nemi_fdg_field_preset(fl_str name, fl_arr_f32 f, fl_arr_u32 w);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_effect_branches(fl_str graph, fl_str overrides, fl_arr_f32 field, fl_arr_u32 field_w, fl_arr_f32 gas, fl_arr_u32 gas_w, fl_arr_f32 coupling, fl_arr_f32 cloud, fl_arr_u32 cloud_w);
bool nemi_fdg_volume_path(fl_str path, fl_str ending);
bool nemi_fdg_effect_graph_name(fl_str name, bool dash);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_effect_inputs(fl_str text, fl_arr_f32 a1);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_effect_sources(fl_str text, fl_arr_str names, fl_arr_f32 inputs, fl_arr_f32 a3);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_effect_write(fl_arr_u8 effect);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_fx_shape(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_fx_pictures(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_fx_program_fault(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_fx_program(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_fx_program_card(fl_str text, bool birth_random);
bool nemi_fdg_fx_program_run(fl_arr_f32 program, int32_t stage, fl_arr_f32 row, fl_arr_f32 stack);
float nemi_fdg_fx_mesh(fl_arr_f32 places, fl_arr_int corners, fl_arr_f32 normals, fl_arr_f32 areas, bool given);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_fx_table(fl_arr_Emitter rows, int32_t start, fl_arr_u8 effect, fl_arr_str programs, fl_arr_int batches, fl_arr_f32 radii, fl_arr_f32 pictures, fl_arr_f32 frames, fl_arr_int inputs, fl_arr_int meshes, fl_arr_int counts, fl_arr_int sizes, fl_arr_f32 places, fl_arr_f32 normals, fl_arr_f32 areas, fl_arr_int corners);
void nemi_fdg_fx_particles(fl_arr_f32 table, fl_arr_Key keys, fl_arr_int effects, fl_arr_Emitter emitters, fl_arr_Particle p, fl_arr_f32 numbers, fl_arr_Words q, fl_arr_Play plays, fl_arr_f32 counts, fl_arr_PlayState states, fl_arr_int free, fl_arr_f32 trails, fl_arr_int free_trails, fl_arr_f32 orphans, fl_arr_int orphan_words, fl_arr_f32 starts, fl_arr_int start_words, fl_arr_int s, fl_arr_f32 r, fl_arr_f32 asked, fl_arr_f32 stack, fl_fn_int__bool ask, int32_t task, int32_t id, float a, float b, float c);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Run nemi_fdg_fx_draw(fl_arr_f32 table, fl_arr_Key keys, fl_arr_int effects, fl_arr_Emitter emitters, fl_arr_Particle p, fl_arr_f32 numbers, fl_arr_Words q, fl_arr_Play plays, fl_arr_PlayState states, fl_arr_f32 trails, fl_arr_f32 orphans, fl_arr_int orphan_words, fl_arr_int s, fl_arr_f32 r, fl_arr_f32 asked, fl_fn_int__bool ask, fl_arr_f32 view, bool far_first, fl_arr_f32 live, fl_arr_Shaped points, fl_arr_int corners, fl_arr_int parts, fl_arr_f32 radii, fl_arr_Drawn to, fl_arr_f32 stats);
vectors_Vec nemi_fdg_fx_upright(vectors_Vec up, vectors_Vec v);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Light nemi_fdg_fx_lights(fl_arr_f32 table, fl_arr_Key keys, fl_arr_int effects, fl_arr_Emitter emitters, fl_arr_Particle p, fl_arr_Words q, fl_arr_int s, int32_t most);
void nemi_fdg_fx_looks(fl_arr_f32 table, fl_arr_Key keys, fl_arr_int effects, fl_arr_Emitter emitters, fl_arr_Particle p, fl_arr_Words q, fl_arr_int s, fl_arr_f32 a7);
float nemi_fdg_ui_linear(float c);
float nemi_fdg_ui_encoded(float light);
void nemi_fdg_ui_premultiply(fl_arr_u8 pixels);
int32_t nemi_fdg_ui_patch_mode(fl_str name);
bool nemi_fdg_ui_patch_sound(fl_arr_int cuts);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_ui_patch_Cell nemi_fdg_ui_patch_cells(fl_arr_int cuts, int32_t width, int32_t height, float density);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_ui_patch_samples(int32_t mode, int32_t extent, int32_t source, float scale);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_ui_patch_quads(fl_arr_int cuts, fl_arr_int modes, fl_arr_f32 picture, int32_t width, int32_t height, float density);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_ui_role(fl_str role, fl_str language);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_ui_describe(fl_str role, fl_str name, fl_str value, fl_str about, int32_t level, fl_arr_u8 flags, fl_str language);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_ui_collapse(fl_str text);
bool nemi_fdg_ui_touch_begin(fl_arr_f64 touch, double at);
void nemi_fdg_ui_touch_move(fl_arr_f64 touch, float dx, float dy, double at);
bool nemi_fdg_ui_touch_end(fl_arr_f64 touch, double at);
void nemi_fdg_ui_touch_step(fl_arr_f64 touch, float dt);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_spine_read(fl_str text, fl_str atlas, float scale, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
void nemi_fdg_spine_pose(fl_arr_RigBone bones, fl_arr_RigSlot slots, fl_arr_RigIk iks, fl_arr_RigFollow follows, fl_arr_RigPath paths, fl_arr_int steps, fl_arr_RigSkin skins, fl_arr_RigPart parts, fl_arr_RigMotion motions, fl_arr_RigLine lines, fl_arr_RigKey keys, fl_arr_f32 numbers, fl_arr_int lists, fl_arr_SpineBone places, fl_arr_SpineSlot shown, fl_arr_f32 moved, fl_arr_int order, fl_arr_f32 limbs, fl_arr_f32 root, int32_t skin, int32_t task);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_spine_corners(fl_arr_RigBone bones, fl_arr_RigSlot slots, fl_arr_RigIk iks, fl_arr_RigFollow follows, fl_arr_RigPath paths, fl_arr_int steps, fl_arr_RigSkin skins, fl_arr_RigPart parts, fl_arr_RigMotion motions, fl_arr_RigLine lines, fl_arr_RigKey keys, fl_arr_f32 numbers, fl_arr_int lists, fl_arr_SpineBone places, fl_arr_SpineSlot shown, fl_arr_f32 moved, fl_arr_int order, fl_arr_f32 limbs, fl_arr_f32 root, int32_t skin, int32_t slot, fl_arr_f32 frame);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_SpineEvent nemi_fdg_spine_step(fl_arr_RigBone bones, fl_arr_RigSlot slots, fl_arr_RigIk iks, fl_arr_RigFollow follows, fl_arr_RigPath paths, fl_arr_int steps, fl_arr_RigSkin skins, fl_arr_RigPart parts, fl_arr_RigMotion motions, fl_arr_RigLine lines, fl_arr_RigKey keys, fl_arr_f32 numbers, fl_arr_int lists, fl_arr_SpineBone places, fl_arr_SpineSlot shown, fl_arr_f32 moved, fl_arr_int order, fl_arr_f32 limbs, fl_arr_f32 root, int32_t skin, fl_arr_SpineTrack tracks, fl_arr_SpineNext nexts, fl_arr_SpineMix mixes, float mix, float seconds, int32_t asked, fl_arr_SpineCorner to, fl_arr_u16 triangles, fl_arr_SpineRun runs, fl_arr_int sizes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_SpineEvent nemi_fdg_spine_play(fl_arr_RigMotion motions, fl_arr_RigKey keys, fl_arr_SpineTrack tracks, fl_arr_SpineNext nexts, fl_arr_SpineMix mixes, float mix, int32_t task, int32_t track, int32_t motion, bool loops, float seconds);
bool nemi_fdg_spine_finished(fl_arr_RigMotion motions, fl_arr_SpineTrack tracks, fl_arr_SpineNext nexts, int32_t track);
void nemi_fdg_spine_fit(fl_arr_f32 box, int32_t width, int32_t height, float pad, bool flip, fl_arr_f32 a5);
bool nemi_fdg_flame_pack(fl_arr_f32 f, fl_arr_u32 w, float seconds, float level, bool single, fl_arr_vec4 rows, fl_arr_vec4 masks, fl_arr_u32 kept, fl_arr_vec4 more, fl_arr_f32 about, fl_arr_u32 counts);
void nemi_fdg_flame_look(fl_arr_vec4 rows, fl_arr_vec4 masks, fl_arr_vec4 more, bool single, float x, float y, float z, float detail, fl_arr_f32 a8);
void nemi_fdg_flame_medium(fl_arr_vec4 rows, fl_arr_vec4 masks, int64_t wanted, float x, float y, float z, fl_arr_f32 a6);
int32_t nemi_fdg_flame_march(fl_arr_vec4 rows, fl_arr_vec4 masks, bool many, int64_t wanted, float detail, bool single, fl_arr_f32 light, int32_t shadow_steps, fl_arr_f32 ray, int32_t steps, float extinction, fl_arr_f32 to);
int32_t nemi_fdg_flame_ray_plan(fl_arr_vec4 rows, fl_arr_f32 ray, fl_arr_f32 box, int32_t steps, float hot_weight, bool exact, fl_arr_vec4 to, fl_arr_f32 length);
int32_t nemi_fdg_flame_cells(fl_arr_vec4 rows, int32_t from, int32_t count, fl_arr_vec4 to, int32_t at);
void nemi_fdg_flame_batch_begin(fl_arr_vec4 rows, fl_arr_vec4 masks, fl_arr_u32 counts, fl_arr_f32 box);
bool nemi_fdg_flame_batch_add(fl_arr_vec4 rows, fl_arr_vec4 masks, fl_arr_u32 counts, fl_arr_f32 box, fl_arr_f32 f, fl_arr_u32 w, int32_t number, float seconds, float level, bool single);
void nemi_fdg_flame_tiles(fl_arr_vec4 rows, int32_t count, fl_arr_f32 view, int32_t width, int32_t height, fl_arr_u8 to);
bool nemi_fdg_flame_batch_tiles(fl_arr_vec4 rows, fl_arr_u32 counts, fl_arr_u8 tiles);
float nemi_fdg_flame_pixels(fl_arr_f32 box, fl_arr_f32 view, int32_t width, int32_t height);
float nemi_fdg_flame_coverage(fl_arr_f32 box, fl_arr_f32 view);
bool nemi_fdg_flame_policy_fits(fl_arr_f32 f, fl_arr_u32 w);
float nemi_fdg_flame_choose(fl_arr_f32 f, fl_arr_u32 w, float size, int32_t tier, int32_t steps, int32_t shadows, int32_t before, fl_arr_u32 to);
bool nemi_fdg_flame_timing_fits(double target, int32_t oldest, int32_t slow, int32_t fast);
void nemi_fdg_flame_timing_forget(fl_arr_f64 state);
bool nemi_fdg_flame_timing_observe(fl_arr_f64 state, double target, int32_t oldest, int32_t slow, int32_t fast, int64_t sent, int64_t done, int64_t now, double ms);
float nemi_fdg_flame_timing_limits(int32_t step, int32_t steps, int32_t shadows, float detail, fl_arr_u32 to);
void nemi_fdg_flame_scene_find(fl_arr_f32 kinds_f, fl_arr_u32 kinds_w, fl_arr_f32 placed, fl_arr_f32 bounds, fl_arr_f32 groups, fl_arr_int a5);
void nemi_fdg_flame_scene_plan(fl_arr_f32 kinds_f, fl_arr_u32 kinds_w, fl_arr_f32 placed, fl_arr_f32 bounds, fl_arr_f32 groups, int32_t group_count, fl_arr_f32 view, fl_arr_f32 eye, fl_arr_int sizes, fl_arr_f32 policy_f, fl_arr_u32 policy_w, fl_arr_f32 to, fl_arr_int a12);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_tree_species_texts(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_tree_species_numbers(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_tree_species_tints(void);
bool nemi_fdg_tree_sound(fl_arr_int form);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_tree_sized(fl_arr_int form, int64_t low, int64_t high, int64_t trunk, int64_t crown, int64_t kind, uint64_t seed);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_tree_grow(fl_arr_int form, uint64_t seed);
int32_t nemi_fdg_tree_skeleton(fl_arr_int form, uint64_t seed, int32_t most, fl_arr_Bough branches, fl_arr_Tuft leaves);
int32_t nemi_fdg_tree_thick(fl_arr_int growth, uint64_t seed, int32_t most, fl_arr_int owner, fl_arr_Bough branches, fl_arr_Tuft leaves);
Size nemi_fdg_tree_recipe_size(fl_arr_int recipe, int64_t kind, uint64_t seed, int32_t detail);
void nemi_fdg_tree_recipe(fl_arr_int recipe, int64_t kind, uint64_t seed, int32_t detail, fl_arr_Bough branches, fl_arr_Tuft leaves);
int32_t nemi_fdg_tree_age(fl_arr_Bough branches, fl_arr_Tuft leaves, uint64_t seed, int32_t dead);
Detail nemi_fdg_tree_detail(int32_t level, float size, int32_t shoots);
Detail nemi_fdg_tree_bare(int32_t level, float trunk);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Sprig nemi_fdg_tree_sprigs(fl_arr_int growth, fl_arr_int form, uint64_t seed, fl_arr_int owner, int32_t pictures);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Skin nemi_fdg_tree_dressed(fl_arr_int growth, fl_arr_int form, uint64_t seed, fl_arr_int owner, fl_arr_Sprig sprigs, Detail d, fl_fn_TreeFace__void face);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Skin nemi_fdg_tree_wood(fl_arr_int growth, fl_arr_int form, uint64_t seed, fl_arr_int owner, Detail d, fl_fn_TreeFace__void face);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Skin nemi_fdg_tree_mesh(fl_arr_Bough branches, fl_arr_Tuft leaves, uint64_t seed, float height, Look look, int32_t only, bool outer, fl_fn_TreeFace__void face, fl_arr_int problem);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Skin nemi_fdg_tree_mesh_at_age(fl_arr_Bough branches, fl_arr_Tuft leaves, uint64_t seed, float height, Look look, fl_arr_f32 visible, fl_arr_f32 from, fl_arr_f32 to, fl_arr_f32 taper, fl_arr_f32 leaf_at, fl_arr_f32 leaf_size, fl_arr_u32 bark, fl_arr_u32 tint, int64_t moss_colour, float moss, fl_fn_TreeFace__void face, fl_arr_int problem);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Capsule nemi_fdg_tree_capsules(fl_arr_Bough branches, fl_arr_Tuft leaves, uint64_t seed, Look look, Hard hard, bool aged, fl_arr_f32 visible, fl_arr_f32 from, fl_arr_f32 to, fl_arr_f32 taper, fl_arr_f32 leaf_at, fl_arr_f32 leaf_size, fl_arr_int problem);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_tree_curves(fl_arr_Bough branches, uint64_t seed, Look look, fl_arr_int problem);
vectors_Vec nemi_fdg_tree_curve_at(fl_arr_f32 points, int32_t spacing, float t);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_ShootLeaf nemi_fdg_tree_shoots(fl_arr_Bough branches, fl_arr_Tuft leaves, uint64_t seed, Look look, fl_str name, int32_t most, fl_fn_TreeShoot__void give, fl_arr_int problem);
vectors_Vec nemi_fdg_tree_shoot_at(fl_arr_TreeShoot shoot, float station);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_SprigCopy nemi_fdg_tree_sprig_copies(fl_arr_TreeShoot shoots, fl_arr_ShootLeaf leaves, fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_SeedCone nemi_fdg_tree_cones(fl_arr_TreeShoot shoots, fl_str name, uint64_t age, uint64_t mature);
bool nemi_fdg_tree_life(fl_arr_Bough branches, fl_arr_Tuft leaves, uint64_t seed, fl_arr_LifeBranch lives, fl_arr_f32 leaf_at, fl_arr_f32 order, fl_arr_f32 times);
TreeMoss nemi_fdg_tree_life_view(fl_arr_Bough branches, fl_arr_Tuft leaves, fl_arr_LifeBranch lives, fl_arr_f32 leaf_at, fl_arr_f32 order, fl_arr_f32 times, int32_t grown, int32_t cover, int32_t aging, int32_t dead, fl_arr_f32 visible, fl_arr_f32 from, fl_arr_f32 to, fl_arr_f32 taper, fl_arr_f32 at, fl_arr_f32 size, fl_arr_u32 bark, fl_arr_u32 tint);
BarkLight nemi_fdg_tree_life_bark(int32_t grown, int32_t aging, int32_t dead);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_tree_life_ages(uint64_t mature, uint64_t lifespan, float last, int32_t count);
LeafForm nemi_fdg_leaf_form(fl_str species);
LeafPoint nemi_fdg_leaf_look(LeafForm form, float t, float x, uint64_t seed);
float nemi_fdg_leaf_half_width(LeafForm form, float t);
float nemi_fdg_sprig_size(fl_str species, uint64_t seed, int32_t sides, float length);
void nemi_fdg_sprig_paint(fl_str species, uint64_t seed, int32_t sides, float length, int32_t size, fl_arr_u8 colour, fl_arr_u8 normal, fl_arr_u8 surface, int32_t left, int32_t top, int32_t wide, int32_t high, float width, int32_t samples);
void nemi_fdg_sprig_bleed(int32_t size, fl_arr_u8 colour, fl_arr_u8 normal, fl_arr_u8 surface);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Skin nemi_fdg_sprig_macro(fl_str species, uint64_t seed, int32_t sides, float length, fl_fn_TreeFace__void face);
void nemi_fdg_leaf_sheet(fl_str species, uint64_t seed, int32_t sides, float length, int32_t size, fl_arr_u8 colour, fl_arr_u8 normal, fl_arr_u8 surface, int32_t first, int32_t last);
void nemi_fdg_leaf_micro(int32_t size, fl_arr_u8 colour, fl_arr_u8 normal, bool blade);
void nemi_fdg_bark_micro(int32_t size, fl_arr_u8 colour, fl_arr_u8 normal, float rough, uint64_t seed);
void nemi_fdg_palm_bark(int32_t size, fl_arr_u8 colour, fl_arr_u8 normal, float width, int32_t rings, uint64_t seed);
void nemi_fdg_bark_colour(fl_arr_u8 tile, float red, float green, float blue, fl_arr_u8 colour, fl_arr_u8 surface);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_plant_photograph(fl_arr_Skin points, fl_arr_int corners, int32_t sprig_size, fl_arr_u8 sprig_colour, fl_arr_u8 sprig_surface, int32_t size, fl_arr_u8 colour, fl_arr_u8 normal, fl_arr_u8 surface, int32_t frames, float bark, float cutoff, int32_t samples, int32_t first, int32_t last);
vectors_Vec nemi_fdg_plant_direction(int32_t i, int32_t j, int32_t n);
vectors_Vec nemi_fdg_plant_right(vectors_Vec d);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_str nemi_fdg_tuft_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_TuftForm nemi_fdg_tuft_forms(void);
TuftTier nemi_fdg_tuft_tier(int32_t level);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Skin nemi_fdg_tuft(TuftForm form, fl_str broad, uint64_t seed, TuftTier tier, fl_fn_TreeFace__void face);
void nemi_fdg_grass_paint(int32_t size, fl_arr_u8 colour, fl_arr_u8 normal, fl_arr_u8 surface, fl_str broad, uint64_t seed, int32_t samples, int32_t first, int32_t last);
int32_t nemi_fdg_rock_kind(int64_t cx, int64_t cz, uint64_t seed, int32_t kinds);
void nemi_fdg_rocks(int64_t x0, int64_t z0, int64_t x1, int64_t z1, RockRules rules, fl_fn_long_long__int height, fl_fn_RockSpot__void found);
bool nemi_fdg_water_covers(fl_arr_Fix nodes, bool river, Fix x, Fix z);
bool nemi_fdg_water_covers_float(fl_arr_Float nodes, bool river, Float x, Float z);
bool nemi_fdg_water_bank(fl_arr_Fix nodes, bool river, Fix x, Fix z, fl_arr_Fix a4);
bool nemi_fdg_water_bank_float(fl_arr_Float nodes, bool river, Float x, Float z, fl_arr_Float a4);
Fix nemi_fdg_water_box_bank(Fix x, Fix z, Fix half_x, Fix half_z);
Float nemi_fdg_water_box_bank_float(Float x, Float z, Float half_x, Float half_z);
void nemi_fdg_water_current(fl_arr_Fix flow, fl_arr_Fix nodes, fl_arr_Fix currents, Fix fade, Fix x, Fix z);
void nemi_fdg_water_current_float(fl_arr_Float flow, fl_arr_Float nodes, fl_arr_Float currents, Float fade, Float x, Float z);
void nemi_fdg_water_swirl(fl_arr_Fix flow, fl_arr_Fix eddies, Fix x, Fix z);
void nemi_fdg_water_flow(fl_arr_Fix flow, fl_arr_Fix nodes, fl_arr_Fix currents, Fix fade, fl_arr_Fix eddies, Fix x, Fix z);
void nemi_fdg_water_swirl_float(fl_arr_Float flow, fl_arr_Float eddies, Float x, Float z);
void nemi_fdg_water_flow_float(fl_arr_Float flow, fl_arr_Float nodes, fl_arr_Float currents, Float fade, fl_arr_Float eddies, Float x, Float z);
void nemi_fdg_water_slope(fl_arr_Fix grade, fl_arr_Fix nodes, bool river, bool flows, Fix x, Fix z, fl_arr_Fix level, fl_arr_Fix flow);
void nemi_fdg_water_slope_float(fl_arr_Float grade, fl_arr_Float nodes, bool river, bool flows, Float x, Float z, fl_arr_Float level, fl_arr_Float flow);
void nemi_fdg_water_deflect(fl_arr_Fix flow, fl_arr_Fix at, int32_t passes, int32_t turns, uint64_t name, Fix x, Fix z);
void nemi_fdg_water_deflect_float(fl_arr_Float flow, fl_arr_Float at, int32_t passes, int32_t turns, uint64_t name, Float x, Float z);
Fix nemi_fdg_water_mouth(Fix dx, Fix dz, Fix radius, Fix blend);
Float nemi_fdg_water_mouth_float(Float dx, Float dz, Float radius, Float blend);
void nemi_fdg_water_mix(fl_arr_Fix flow, fl_arr_Fix mouths, fl_arr_u64 names);
void nemi_fdg_water_mix_float(fl_arr_Float flow, fl_arr_Float mouths, fl_arr_u64 names);
bool nemi_fdg_water_good_fall(fl_arr_Fix points, Fix axis_x, Fix axis_z, Fix foam, Fix speed);
bool nemi_fdg_water_good_fall_float(fl_arr_Float points, Float axis_x, Float axis_z, Float foam, Float speed);
void nemi_fdg_water_heading(fl_arr_Fix points, Fix axis_x, Fix axis_z, bool foot, fl_arr_Fix a4);
void nemi_fdg_water_heading_float(fl_arr_Float points, Float axis_x, Float axis_z, bool foot, fl_arr_Float a4);
void nemi_fdg_water_push(Fix depth, Fix high, Fix lift, Fix drag, fl_arr_Fix up, fl_arr_Fix speed, fl_arr_Fix flow, fl_arr_Fix a7);
void nemi_fdg_water_push_float(Float depth, Float high, Float lift, Float drag, fl_arr_Float up, fl_arr_Float speed, fl_arr_Float flow, fl_arr_Float a7);
int32_t nemi_fdg_water_sea(fl_arr_Fix s, fl_arr_Fix waves, fl_arr_Fix at, Fix seconds, fl_arr_Fix a4);
int32_t nemi_fdg_water_sea_float(fl_arr_Float s, fl_arr_Float waves, fl_arr_Float at, Float seconds, fl_arr_Float a4);
int32_t nemi_fdg_flood_check(int32_t side, int64_t x, int64_t z, fl_arr_int cells, fl_arr_int ports, int64_t store);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_FloodEdge nemi_fdg_flood_step(int32_t side, int64_t x, int64_t z, fl_arr_int cells, fl_arr_int ports, FloodRules rules, int64_t store, fl_arr_long report, fl_fn_int_int_long_long_int__int resists);
int32_t nemi_fdg_shore_speed(int64_t x, int64_t z);
bool nemi_fdg_shore_good(fl_arr_int place, ShoreForce force);
int32_t nemi_fdg_shore_erode(fl_arr_int place, ShoreForce force, int64_t x, int64_t z);
bool nemi_fdg_shore_order(fl_arr_long cells, fl_arr_u64 names, fl_arr_int from);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_shore_carry(fl_arr_long cells, fl_arr_u64 names, fl_arr_u64 links, int32_t side, int32_t ms, int32_t most);
int64_t nemi_fdg_shore_leaves(int64_t amount, int64_t v, int32_t side, int32_t ms, fl_arr_long rest);
bool nemi_fdg_water_good_shape(fl_arr_Fix nodes, bool river);
bool nemi_fdg_water_good_shape_float(fl_arr_Float nodes, bool river);
bool nemi_fdg_water_good_current(fl_arr_Fix nodes, fl_arr_Fix currents, Fix fade);
bool nemi_fdg_water_good_current_float(fl_arr_Float nodes, fl_arr_Float currents, Float fade);
bool nemi_fdg_water_good_eddies(fl_arr_Fix eddies);
bool nemi_fdg_water_good_eddies_float(fl_arr_Float eddies);
bool nemi_fdg_water_good_slope(fl_arr_Fix grade);
bool nemi_fdg_water_good_slope_float(fl_arr_Float grade);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_water_boxes(fl_arr_u8 cells, int32_t width, int32_t height, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_SheetPoint nemi_fdg_water_sheet(int32_t kind, fl_arr_f64 nodes, SheetLook look, fl_arr_f64 slope, fl_fn_TreeFace__void face, fl_fn_SheetPart__void part);
int32_t nemi_fdg_water_ring_levels(double cell, int32_t half, double radius);
double nemi_fdg_water_ring_middle(double camera, double step);
SheetPlace nemi_fdg_water_morph(float x, float z, float share);
float nemi_fdg_water_morph_share(int32_t step);
int32_t nemi_fdg_water_morph_next(int32_t detail, int32_t step, int32_t wanted);
void nemi_fdg_water_optics(fl_arr_f32 style);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_FallPoint nemi_fdg_water_fall(fl_arr_f64 points, double axis_x, double axis_z, double foam, double x, double y, double z, int32_t steps, float uv);
PlantLook nemi_fdg_plant_look(PlantCare c);
bool nemi_fdg_roots_good(RootForm r);
RootHold nemi_fdg_roots_hold(int64_t x, int64_t z, int32_t planted, RootForm r, fl_fn_long_long__int ground);
int32_t nemi_fdg_roots_fall(PlantId id);
int32_t nemi_fdg_roots_way(int32_t k, bool south);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_BareRoot nemi_fdg_roots_bare(PlantId id, RootForm r, int32_t lost);
GrassDraw nemi_fdg_grass_draw(GrassArea g, PlantCare c);
bool nemi_fdg_grass_good(fl_arr_GrassArea areas, fl_arr_PlantCare cares);
GrassSpot nemi_fdg_grass_blade(GrassArea g, PlantCare c, uint64_t key, uint64_t seed, int32_t i);
bool nemi_fdg_grass_crowded(fl_arr_GrassArea areas);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_grass_dig(fl_arr_GrassArea areas, fl_arr_EarthEdit edits, int32_t side);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_grass_shields(fl_arr_GrassArea areas, fl_arr_int keeps, fl_arr_long places);
bool nemi_fdg_grass_recover(fl_arr_ShorePatch state, fl_arr_int covered, fl_arr_ShoreAir air, ShoreRules rules, int32_t periods, uint64_t ticks);
int32_t nemi_fdg_earth_check(EarthBrush b, int32_t side);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_EarthEdit nemi_fdg_earth_stroke(EarthBrush b, int32_t side, int32_t rock, fl_fn_long_long__int height);
bool nemi_fdg_forest_species(ForestSpecies s);
bool nemi_fdg_forest_rules(ForestRules r);
bool nemi_fdg_forest_lives(fl_arr_ForestLife lives, bool inherits, bool begun, uint64_t now);
void nemi_fdg_forest_step(fl_arr_ForestPlant plants, int32_t n, fl_arr_ForestLife lives, fl_arr_ForestLife lives_out, fl_arr_ForestSpecies kinds, ForestRules rules, uint64_t now, uint64_t since, uint64_t cursor, fl_fn_int__ForestWeather weather, fl_fn_long_long__int ground, fl_fn_int_int__int light, fl_fn_int_u64_long_long__ForestSpot spot, fl_arr_int marks, fl_arr_long report);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_forest_canopy(fl_arr_ForestPlant plants, fl_arr_ForestSpecies kinds, fl_arr_bool dead, fl_arr_int suns, fl_arr_long places);
bool nemi_fdg_wood_good(fl_arr_DeadLog logs, fl_arr_SoilFood soil, fl_arr_SoilFood wet, fl_arr_WaterFood fine, fl_arr_u64 book);
int32_t nemi_fdg_wood_fertile(fl_arr_SoilFood soil, int64_t x, int64_t z, int32_t ground);
int32_t nemi_fdg_wood_matter(int32_t radius, bool tree);
int32_t nemi_fdg_wood_rots(WoodWeather w);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_SoilFood nemi_fdg_wood_rot(fl_arr_DeadLog logs, fl_arr_SoilFood soil, fl_arr_u64 book, uint64_t now, uint64_t latest, fl_fn_int__WoodWeather weather, fl_arr_int gone, fl_arr_u64 report);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_WaterFood nemi_fdg_wood_feed(fl_arr_SoilFood soil, fl_arr_WaterFood wet, fl_arr_FoodLink links, FoodRules rules, fl_arr_u64 book, uint64_t now, fl_fn_long_long__FoodPlace soil_at, fl_fn_long_long_u64__FoodPlace water_at, fl_fn_long_long_FoodPlace__FoodWay way_of, fl_arr_u64 report);
int64_t nemi_fdg_land_noise(int64_t x, int64_t z, int32_t period, uint64_t seed);
int32_t nemi_fdg_land_height(LandShape s, int64_t x, int64_t z);
int32_t nemi_fdg_land_slope(LandShape s, int64_t x, int64_t z, int32_t step);
LandClimate nemi_fdg_land_climate(LandShape s, LandAir a, int64_t x, int64_t z);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_land_heights(LandShape s, int64_t x0, int64_t z0, int32_t across, int32_t along, int32_t step);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_land_piece(LandShape s, LandAir a, int64_t x0, int64_t z0, int32_t side, int32_t step);
int32_t nemi_fdg_land_check(LandBox b, LandSpread r, fl_arr_LandSpecies species);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_LandPlant nemi_fdg_land_plants(LandShape s, LandAir a, LandSpread r, LandBox b, fl_arr_LandSpecies species, fl_arr_LandBox free);
int32_t nemi_fdg_mountains(LandShape s, fl_arr_Mountain list, int64_t x, int64_t z, int32_t valley, int32_t blend);
int32_t nemi_fdg_globe_height(LandShape s, GlobePlace p);
LandClimate nemi_fdg_globe_climate(GlobeShape g, LandAir a, GlobePlace p, int32_t height);
GlobePlant nemi_fdg_globe_plant(GlobeShape g, LandAir a, GlobePlace p, int32_t height, int32_t steep, uint64_t key, int32_t density, fl_arr_LandSpecies species);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_HorizonCard nemi_fdg_horizon_ring(HorizonRules r, HorizonRing g, LandShape s, LandAir a, bool own_height, bool own_kind, fl_fn_long_long__int height, fl_fn_long_long__int kind, fl_fn_long_long__bool allowed, bool again, fl_arr_LandBox edited, fl_arr_HorizonCard before, fl_arr_u8 picture);
void nemi_fdg_horizon_ground(HorizonNet net, LandShape s, LandAir a, bool own_height, bool own_kind, fl_fn_long_long__int height, fl_fn_long_long__int kind, bool again, fl_arr_LandBox edited, fl_arr_HorizonPoint points);
void nemi_fdg_horizon_near(HorizonNet net, bool again, fl_arr_LandBox edited, fl_fn_long_long_long_long__bool owns, fl_arr_u8 squares);
int32_t nemi_fdg_map_noise(int32_t kind, int64_t x, int64_t y, int64_t z, uint64_t seed, NoiseForm f);
int64_t nemi_fdg_map_hash(int32_t x, int32_t y, int32_t z, uint64_t seed);
int64_t nemi_fdg_map_mix(uint64_t a);
int32_t nemi_fdg_map_step(int32_t from, int32_t to, int32_t x);
int64_t nemi_fdg_map_root(int64_t a);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_distances(int32_t wide, int32_t high, fl_arr_u8 sources, int32_t most);
MapPlace nemi_fdg_map_image(MapFold m, int32_t part, int64_t x, int64_t y);
int32_t nemi_fdg_map_part(MapFold m, int64_t x, int64_t y);
MapPlace nemi_fdg_map_fold(MapFold m, int64_t x, int64_t y);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_map_make(MapPlan p, fl_arr_long given, fl_arr_int heights, fl_arr_u8 cells, fl_arr_u8 levels, fl_arr_u8 biomes, fl_arr_int moist);
int32_t nemi_fdg_map_share(fl_arr_int list, int32_t share);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_join(MapFold m, MapFooting foot, fl_arr_u8 letters, fl_arr_u8 cells, fl_arr_u8 levels, fl_arr_int heights, fl_arr_int starts, MapRepair r);
int64_t nemi_fdg_map_frame(MapFold m, MapPlace start, int64_t x, int64_t y, bool whole);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_FillEvent nemi_fdg_map_fill(MapFold m, MapFooting foot, fl_arr_u8 letters, fl_arr_u8 cells, fl_arr_u8 levels, fl_arr_int heights, FillPlan p, fl_arr_FillType types, fl_arr_MapPlace starts, fl_arr_int ways, fl_arr_u8 biomes, fl_arr_FillItem items, fl_arr_FillSort sorts, fl_arr_FillPlace places, fl_arr_FillField fields, fl_arr_int spawns);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_map_dug_ways(MapFold m, MapFooting foot, fl_arr_u8 letters, fl_arr_u8 cells, fl_arr_u8 levels, fl_arr_int heights, fl_arr_MapPlace starts, fl_arr_FillBlock things);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_neighbours(fl_arr_MapPlace places);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_lands(MapFold m, fl_arr_u8 cells, uint64_t seed, fl_arr_MapPlace starts, int32_t each);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_planet_make(PlanetRelief r, PlanetAir a, int32_t side, int32_t players, int32_t base, fl_arr_int heights, fl_arr_u8 cells, fl_arr_u8 biomes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_WorldEvent nemi_fdg_world_make(WorldPlan w, fl_arr_WorldBody bodies, fl_arr_PlanetRelief reliefs, fl_arr_PlanetAir airs, fl_arr_FillType types, fl_arr_FillItem items, fl_arr_WorldSort sorts, fl_arr_FillPlace places, fl_arr_int rich, fl_arr_int heights, fl_arr_u8 cells, fl_arr_u8 biomes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_planet_make_float(PlanetRelief r, PlanetAir a, int32_t side, int32_t players, int32_t base, fl_arr_int heights, fl_arr_u8 cells, fl_arr_u8 biomes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_WorldEvent nemi_fdg_world_make_float(WorldPlan w, fl_arr_WorldBody bodies, fl_arr_PlanetRelief reliefs, fl_arr_PlanetAir airs, fl_arr_FillType types, fl_arr_FillItem items, fl_arr_WorldSort sorts, fl_arr_FillPlace places, fl_arr_int rich, fl_arr_int heights, fl_arr_u8 cells, fl_arr_u8 biomes);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_city_make(CityPlan p, fl_arr_CityType types, fl_arr_u8 letters, fl_arr_int looks, fl_arr_int tiles, fl_arr_int heights, fl_arr_u8 ground, fl_arr_u8 stuff, fl_arr_u8 rows);
int64_t nemi_fdg_cave_at(CaveForm f, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, fl_arr_int index, int64_t x, int64_t y, int64_t z);
bool nemi_fdg_cave_empty(CaveForm f, int64_t x, int64_t y, int64_t z);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_cave_cells(CaveForm f, int64_t x, int64_t y, int64_t z, int32_t n, int32_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_CaveShaft nemi_fdg_cave_shafts(CaveForm f, CaveShaftForm e, int64_t x0, int64_t z0, int64_t x1, int64_t z1, fl_fn_long_long__long surface, fl_fn_long_long__bool taken);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_cave_mesh(CaveForm f, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, int64_t cap, CaveBlock b);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_cave_mesh_by(CaveBlock b, fl_fn_long_long_long__long at);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_cave_edges(CaveForm f, CaveBlock b, fl_arr_int edges, fl_arr_int faces);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_cave_index(fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, int32_t least);
int32_t nemi_fdg_cave_looked_at(int32_t shafts, fl_arr_int index, int64_t x, int64_t y, int64_t z, bool balls);
int64_t nemi_fdg_cave_ray(CaveForm f, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, fl_arr_int index, CavePoint from, CavePoint way, int64_t most, int64_t step);
int32_t nemi_fdg_cave_stand(CaveForm f, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, fl_arr_int index, CaveBody b, CavePoint p);
bool nemi_fdg_cave_floor(CaveForm f, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, fl_arr_int index, CaveBody b, CavePoint p);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_cave_fit(fl_arr_CaveChunk chunks, fl_arr_f32 looks, fl_arr_int faces);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_cave_compare(fl_arr_CaveChunk chunks, fl_arr_f32 looks, fl_arr_int faces, int32_t axis);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_cave_cut(fl_arr_CaveChunk chunks, fl_arr_f32 looks, fl_arr_int faces, int32_t axis, int32_t end);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_cave_weld(fl_arr_f32 looks, fl_arr_int faces);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_cave_finest(fl_arr_CaveChunk chunks);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f64 nemi_fdg_cave_carve(fl_arr_f64 tris, fl_arr_CaveShaft shafts, int32_t sides, int32_t most);
bool nemi_fdg_cave_reaches(fl_arr_f64 tri, CaveShaft s, int32_t sides);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_split_rings(fl_arr_long rings, fl_arr_int first, int64_t grid);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_cave_mouths(fl_arr_Fix tris, fl_arr_long cells, fl_arr_int first, int64_t size, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, bool whole, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_cave_mouths_float(fl_arr_Float tris, fl_arr_long cells, fl_arr_int first, int64_t size, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, bool whole, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_open_ground(fl_arr_Fix tris, fl_arr_CaveShaft shafts, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_open_ground_float(fl_arr_Float tris, fl_arr_CaveShaft shafts, int32_t most);
bool nemi_fdg_cave_meets(fl_arr_Fix a, fl_arr_Fix b, int32_t axis, int64_t plane);
bool nemi_fdg_cave_meets_float(fl_arr_Float a, fl_arr_Float b, int32_t axis, int64_t plane);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_ring(fl_arr_Fix tris, CaveShaft s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_ring_float(fl_arr_Float tris, CaveShaft s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_cave_trim(fl_arr_Fix tris, Fix plane, fl_arr_int state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_cave_trim_float(fl_arr_Float tris, Float plane, fl_arr_int state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_collar(fl_arr_long ring, CaveShaft s, fl_arr_Fix walls, int64_t plane);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_collar_float(fl_arr_long ring, CaveShaft s, fl_arr_Float walls, int64_t plane);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_cave_split_ground(fl_arr_Fix tris, fl_arr_int tiles, fl_arr_long rings, fl_arr_int first, int64_t grid, fl_arr_int state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_cave_split_ground_float(fl_arr_Float tris, fl_arr_int tiles, fl_arr_long rings, fl_arr_int first, int64_t grid, fl_arr_int state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_cave_into_chart(fl_arr_Fix frame, fl_arr_Fix tris, fl_arr_int state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_cave_into_chart_float(fl_arr_Float frame, fl_arr_Float tris, fl_arr_int state);
bool nemi_fdg_cave_height(fl_arr_Fix tris, Fix x, Fix z, fl_arr_Fix a3);
bool nemi_fdg_cave_height_float(fl_arr_Float tris, Float x, Float z, fl_arr_Float a3);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_open_edges(fl_arr_Fix tris);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_open_edges_float(fl_arr_Float tris);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_cave_open_planet(fl_arr_Fix frame, fl_arr_Fix tris, fl_arr_int first, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_cave_open_planet_float(fl_arr_Float frame, fl_arr_Float tris, fl_arr_int first, fl_arr_CaveShaft shafts, fl_arr_CaveBall balls, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_solid(fl_arr_f32 looks, fl_arr_int faces, fl_arr_long corner, int64_t size, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_blocks(CaveShaft s, int64_t plane, int64_t size, int32_t spacing);
bool nemi_fdg_cave_holds(fl_arr_long ring, fl_arr_long box, CaveShaft s);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_long nemi_fdg_cave_share(fl_arr_long collar, fl_arr_long low, int64_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_cave_trim_blocks(fl_arr_Fix tris, fl_arr_int first, Fix plane, fl_arr_long box, CaveShaft s, fl_arr_int state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_cave_trim_blocks_float(fl_arr_Float tris, fl_arr_int first, Float plane, fl_arr_long box, CaveShaft s, fl_arr_int state);
bool nemi_fdg_cave_fits(fl_arr_Fix before, fl_arr_int first_before, fl_arr_Fix after, fl_arr_int first, fl_arr_long low, int64_t size);
bool nemi_fdg_cave_fits_float(fl_arr_Float before, fl_arr_int first_before, fl_arr_Float after, fl_arr_int first, fl_arr_long low, int64_t size);
bool nemi_fdg_cave_closes(fl_arr_Fix tris, fl_arr_long ground, fl_arr_long walls);
bool nemi_fdg_cave_closes_float(fl_arr_Float tris, fl_arr_long ground, fl_arr_long walls);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_cave_exact(fl_arr_Fix tris, fl_arr_Fix corner, fl_arr_int corners, fl_arr_int state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_cave_exact_float(fl_arr_Float tris, fl_arr_Float corner, fl_arr_int corners, fl_arr_int state);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_field_step(MapField f, fl_arr_int values, fl_arr_u16 live, fl_arr_u8 dirty, fl_arr_u8 stopped, fl_arr_int hooks, MapField g, fl_arr_int others, fl_arr_u16 live2, fl_arr_u8 dirty2, fl_arr_u8 stopped2, fl_arr_int hooks2, FieldRule rule, fl_arr_long ground, fl_arr_u8 fuel, fl_arr_long stream, fl_arr_long change);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_field_write(MapField f, fl_arr_int values, fl_arr_u16 live, fl_arr_u8 dirty, fl_arr_u8 stopped, fl_arr_int hooks, int32_t i, int32_t v, int32_t mode);
bool nemi_fdg_map_field_put(MapField f, fl_arr_int values, fl_arr_u16 live, fl_arr_u8 dirty, int32_t i, int32_t v, int32_t mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_field_box(MapField f, fl_arr_int values, fl_arr_u16 live, fl_arr_u8 dirty, fl_arr_u8 stopped, fl_arr_int hooks, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t layer, int32_t v, int32_t mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_field_circle(MapField f, fl_arr_int values, fl_arr_u16 live, fl_arr_u8 dirty, fl_arr_u8 stopped, fl_arr_int hooks, Fix x, Fix z, Fix radius, int32_t size, int32_t layer, int32_t v, int32_t mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_field_circle_float(MapField f, fl_arr_int values, fl_arr_u16 live, fl_arr_u8 dirty, fl_arr_u8 stopped, fl_arr_int hooks, Float x, Float z, Float radius, int32_t size, int32_t layer, int32_t v, int32_t mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_field_cells(MapField f, fl_arr_int values, fl_arr_u16 live, int32_t least, bool each);
int64_t nemi_fdg_map_field_sum(fl_arr_int values, int32_t from, int32_t to, int32_t least, bool scaled);
void nemi_fdg_map_field_count(MapField f, fl_arr_int values, fl_arr_u16 live);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_field_take(MapField f, fl_arr_int values, fl_arr_u16 live, fl_arr_u8 dirty, fl_arr_u8 stopped, fl_arr_int hooks, fl_arr_int fresh);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_map_field_text(fl_arr_int values);
bool nemi_fdg_map_field_read(fl_str text, fl_arr_int a1);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_map_field_runs(fl_arr_int values);
int32_t nemi_fdg_font_open(fl_arr_u8 data, int32_t index, Tables *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_font_glyph(fl_arr_u8 data, Tables tables, int32_t code);
Space nemi_fdg_font_space(fl_arr_u8 data, Tables tables, int32_t glyph);
int32_t nemi_fdg_font_kern(fl_arr_u8 data, Tables tables, int32_t a, int32_t b);
int32_t nemi_fdg_font_em(fl_arr_u8 data, Tables tables);
Lines nemi_fdg_font_lines(fl_arr_u8 data, Tables tables, bool old);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_font_name(fl_arr_u8 data, Tables tables, int32_t which);
int32_t nemi_fdg_font_box(fl_arr_u8 data, Tables tables, int32_t glyph, outline_Box *out); /* 0 and *out: a value; 1: none; 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Step nemi_fdg_font_outline(fl_arr_u8 data, Tables tables, int32_t glyph);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_font_draw(fl_arr_u8 data, Tables tables, int32_t glyph, float scale, fl_arr_int place);

#ifdef __cplusplus
}
#endif
#endif
