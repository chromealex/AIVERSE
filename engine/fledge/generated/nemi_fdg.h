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
typedef uint8_t Format;
enum { Format_Plain = 0, Format_Etc2Rgb = 1, Format_Etc2Rgba = 2, Format_EacR11 = 3, Format_Bc1 = 4, Format_Bc3 = 5, Format_Bc4 = 6, Format_Bc7 = 7, Format_Astc4 = 8, Format_Astc6 = 9, Format_Bc5 = 10, Format_Bc6Unsigned = 11, Format_Bc6Signed = 12, Format_Bc2 = 13 };
typedef uint8_t ModelFormat;
enum { ModelFormat_Obj = 0, ModelFormat_Ply = 1, ModelFormat_Stl = 2, ModelFormat_Max3ds = 3, ModelFormat_Vox = 4, ModelFormat_Vxl = 5, ModelFormat_Mdx = 6, ModelFormat_Mdl = 7, ModelFormat_Ta3do = 8, ModelFormat_W3d = 9, ModelFormat_Bsp = 10, ModelFormat_Dae = 11, ModelFormat_Gltf = 12 };
typedef uint8_t More;
enum { More_Planes = 0, More_Branches = 1, More_Leaves = 2, More_Clusters = 3, More_Rows = 4, More_RowBytes = 5, More_Baked = 6, More_Variant = 7, More_LightName = 8, More_Light = 9, More_NodeBends = 10, More_MeshBends = 11, More_BendName = 12, More_Simpler = 13, More_Looks = 14, More_Moves = 15 };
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
typedef struct Stop__967 { Fix x; Fix y; Fix z; int32_t part; } Stop__967; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__967) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__967) == 8);
FL_STATIC_ASSERT(offsetof(Stop__967, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__967, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__967, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__967, part) == 24);
typedef struct Room { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t area; int32_t first; } Room; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Room) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Room) == 4);
FL_STATIC_ASSERT(offsetof(Room, x0) == 0);
FL_STATIC_ASSERT(offsetof(Room, z0) == 4);
FL_STATIC_ASSERT(offsetof(Room, x1) == 8);
FL_STATIC_ASSERT(offsetof(Room, z1) == 12);
FL_STATIC_ASSERT(offsetof(Room, area) == 16);
FL_STATIC_ASSERT(offsetof(Room, first) == 20);
typedef struct Door__968 { Fix line; Fix low; Fix high; Fix y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__968; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__968) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__968) == 8);
FL_STATIC_ASSERT(offsetof(Door__968, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__968, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__968, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__968, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__968, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__968, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__968, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__968, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__968, push_high) == 48);
typedef struct Hop__969 { Fix x; Fix y; Fix z; Fix to_x; Fix to_y; Fix to_z; Fix cost; int32_t room; int32_t land; } Hop__969; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__969) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__969) == 8);
FL_STATIC_ASSERT(offsetof(Hop__969, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__969, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__969, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__969, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__969, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__969, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__969, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__969, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__969, land) == 60);
typedef struct Flat__971 { Fix x; Fix y; } Flat__971; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__971) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__971) == 8);
FL_STATIC_ASSERT(offsetof(Flat__971, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__971, y) == 8);
typedef struct Mark__970 { Fix cost; Flat__971 at; int32_t from; int32_t by; } Mark__970; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__970) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__970) == 8);
FL_STATIC_ASSERT(offsetof(Mark__970, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__970, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__970, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__970, by) == 28);
typedef struct Answer__972 { Fix cost; int32_t rooms; int32_t visits; } Answer__972; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__972) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__972) == 8);
FL_STATIC_ASSERT(offsetof(Answer__972, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__972, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__972, visits) == 12);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct Stop__973 { Float x; Float y; Float z; int32_t part; } Stop__973; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Stop__973) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Stop__973) == 8);
FL_STATIC_ASSERT(offsetof(Stop__973, x) == 0);
FL_STATIC_ASSERT(offsetof(Stop__973, y) == 8);
FL_STATIC_ASSERT(offsetof(Stop__973, z) == 16);
FL_STATIC_ASSERT(offsetof(Stop__973, part) == 24);
typedef struct Door__974 { Float line; Float low; Float high; Float y; int32_t owner; int32_t to; int32_t marks; int32_t push_low; int32_t push_high; } Door__974; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Door__974) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(Door__974) == 8);
FL_STATIC_ASSERT(offsetof(Door__974, line) == 0);
FL_STATIC_ASSERT(offsetof(Door__974, low) == 8);
FL_STATIC_ASSERT(offsetof(Door__974, high) == 16);
FL_STATIC_ASSERT(offsetof(Door__974, y) == 24);
FL_STATIC_ASSERT(offsetof(Door__974, owner) == 32);
FL_STATIC_ASSERT(offsetof(Door__974, to) == 36);
FL_STATIC_ASSERT(offsetof(Door__974, marks) == 40);
FL_STATIC_ASSERT(offsetof(Door__974, push_low) == 44);
FL_STATIC_ASSERT(offsetof(Door__974, push_high) == 48);
typedef struct Hop__975 { Float x; Float y; Float z; Float to_x; Float to_y; Float to_z; Float cost; int32_t room; int32_t land; } Hop__975; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hop__975) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(Hop__975) == 8);
FL_STATIC_ASSERT(offsetof(Hop__975, x) == 0);
FL_STATIC_ASSERT(offsetof(Hop__975, y) == 8);
FL_STATIC_ASSERT(offsetof(Hop__975, z) == 16);
FL_STATIC_ASSERT(offsetof(Hop__975, to_x) == 24);
FL_STATIC_ASSERT(offsetof(Hop__975, to_y) == 32);
FL_STATIC_ASSERT(offsetof(Hop__975, to_z) == 40);
FL_STATIC_ASSERT(offsetof(Hop__975, cost) == 48);
FL_STATIC_ASSERT(offsetof(Hop__975, room) == 56);
FL_STATIC_ASSERT(offsetof(Hop__975, land) == 60);
typedef struct Flat__977 { Float x; Float y; } Flat__977; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Flat__977) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Flat__977) == 8);
FL_STATIC_ASSERT(offsetof(Flat__977, x) == 0);
FL_STATIC_ASSERT(offsetof(Flat__977, y) == 8);
typedef struct Mark__976 { Float cost; Flat__977 at; int32_t from; int32_t by; } Mark__976; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Mark__976) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Mark__976) == 8);
FL_STATIC_ASSERT(offsetof(Mark__976, cost) == 0);
FL_STATIC_ASSERT(offsetof(Mark__976, at) == 8);
FL_STATIC_ASSERT(offsetof(Mark__976, from) == 24);
FL_STATIC_ASSERT(offsetof(Mark__976, by) == 28);
typedef struct Answer__978 { Float cost; int32_t rooms; int32_t visits; } Answer__978; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Answer__978) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Answer__978) == 8);
FL_STATIC_ASSERT(offsetof(Answer__978, cost) == 0);
FL_STATIC_ASSERT(offsetof(Answer__978, rooms) == 8);
FL_STATIC_ASSERT(offsetof(Answer__978, visits) == 12);
typedef struct nav_rooms_Rect { int32_t x0; int32_t z0; int32_t x1; int32_t z1; int32_t span; } nav_rooms_Rect; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(nav_rooms_Rect) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(nav_rooms_Rect) == 4);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, x0) == 0);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, z0) == 4);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, x1) == 8);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, z1) == 12);
FL_STATIC_ASSERT(offsetof(nav_rooms_Rect, span) == 16);
typedef struct Way__979 { Fix y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__979; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__979) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__979) == 8);
FL_STATIC_ASSERT(offsetof(Way__979, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__979, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__979, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__979, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__979, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__979, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__979, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__979, push_high) == 32);
typedef struct Way__980 { Float y; int32_t room; int32_t owner; int32_t low; int32_t high; int32_t marks; int32_t push_low; int32_t push_high; } Way__980; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way__980) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Way__980) == 8);
FL_STATIC_ASSERT(offsetof(Way__980, y) == 0);
FL_STATIC_ASSERT(offsetof(Way__980, room) == 8);
FL_STATIC_ASSERT(offsetof(Way__980, owner) == 12);
FL_STATIC_ASSERT(offsetof(Way__980, low) == 16);
FL_STATIC_ASSERT(offsetof(Way__980, high) == 20);
FL_STATIC_ASSERT(offsetof(Way__980, marks) == 24);
FL_STATIC_ASSERT(offsetof(Way__980, push_low) == 28);
FL_STATIC_ASSERT(offsetof(Way__980, push_high) == 32);
typedef struct Gate__981 { Flat__971 left; Flat__971 right; } Gate__981; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__981) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__981) == 8);
FL_STATIC_ASSERT(offsetof(Gate__981, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__981, right) == 16);
typedef struct Gate__982 { Flat__977 left; Flat__977 right; } Gate__982; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Gate__982) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Gate__982) == 8);
FL_STATIC_ASSERT(offsetof(Gate__982, left) == 0);
FL_STATIC_ASSERT(offsetof(Gate__982, right) == 16);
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
typedef struct Turn { float x; float y; float z; float w; } Turn; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Turn) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Turn) == 4);
FL_STATIC_ASSERT(offsetof(Turn, x) == 0);
FL_STATIC_ASSERT(offsetof(Turn, y) == 4);
FL_STATIC_ASSERT(offsetof(Turn, z) == 8);
FL_STATIC_ASSERT(offsetof(Turn, w) == 12);
typedef struct Fit { int32_t kind; Vec3 at; Vec3 size; Turn turn; float radius; float half; float volume; } Fit; /* fields: largest first, as Fledge keeps them */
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
#ifndef FLEDGE_vec2
#define FLEDGE_vec2
typedef struct vec2 { float x; float y; } vec2; /* fields: largest first, as Fledge keeps them */
#endif
FL_STATIC_ASSERT(sizeof(vec2) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(vec2) == 4);
FL_STATIC_ASSERT(offsetof(vec2, x) == 0);
FL_STATIC_ASSERT(offsetof(vec2, y) == 4);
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
typedef struct Three__950 { Fix x; Fix y; Fix z; } Three__950; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Three__950) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Three__950) == 8);
FL_STATIC_ASSERT(offsetof(Three__950, x) == 0);
FL_STATIC_ASSERT(offsetof(Three__950, y) == 8);
FL_STATIC_ASSERT(offsetof(Three__950, z) == 16);
typedef struct Three__952 { Float x; Float y; Float z; } Three__952; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Three__952) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Three__952) == 8);
FL_STATIC_ASSERT(offsetof(Three__952, x) == 0);
FL_STATIC_ASSERT(offsetof(Three__952, y) == 8);
FL_STATIC_ASSERT(offsetof(Three__952, z) == 16);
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
#ifndef FL_TYPE_fl_arr_Stop__967
#define FL_TYPE_fl_arr_Stop__967
typedef struct { Stop__967 *ptr; int64_t len; } fl_arr_Stop__967;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__967) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Room
#define FL_TYPE_fl_arr_Room
typedef struct { Room *ptr; int64_t len; } fl_arr_Room;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Room) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__968
#define FL_TYPE_fl_arr_Door__968
typedef struct { Door__968 *ptr; int64_t len; } fl_arr_Door__968;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__968) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__969
#define FL_TYPE_fl_arr_Hop__969
typedef struct { Hop__969 *ptr; int64_t len; } fl_arr_Hop__969;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__969) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__970
#define FL_TYPE_fl_arr_Mark__970
typedef struct { Mark__970 *ptr; int64_t len; } fl_arr_Mark__970;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__970) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__972
#define FL_TYPE_fl_arr_Answer__972
typedef struct { Answer__972 *ptr; int64_t len; } fl_arr_Answer__972;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__972) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Stop__973
#define FL_TYPE_fl_arr_Stop__973
typedef struct { Stop__973 *ptr; int64_t len; } fl_arr_Stop__973;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Stop__973) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Door__974
#define FL_TYPE_fl_arr_Door__974
typedef struct { Door__974 *ptr; int64_t len; } fl_arr_Door__974;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Door__974) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Hop__975
#define FL_TYPE_fl_arr_Hop__975
typedef struct { Hop__975 *ptr; int64_t len; } fl_arr_Hop__975;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Hop__975) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Mark__976
#define FL_TYPE_fl_arr_Mark__976
typedef struct { Mark__976 *ptr; int64_t len; } fl_arr_Mark__976;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Mark__976) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Answer__978
#define FL_TYPE_fl_arr_Answer__978
typedef struct { Answer__978 *ptr; int64_t len; } fl_arr_Answer__978;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Answer__978) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_Way__979
#define FL_TYPE_fl_arr_Way__979
typedef struct { Way__979 *ptr; int64_t len; } fl_arr_Way__979;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__979) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Way__980
#define FL_TYPE_fl_arr_Way__980
typedef struct { Way__980 *ptr; int64_t len; } fl_arr_Way__980;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Way__980) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__981
#define FL_TYPE_fl_arr_Gate__981
typedef struct { Gate__981 *ptr; int64_t len; } fl_arr_Gate__981;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__981) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Gate__982
#define FL_TYPE_fl_arr_Gate__982
typedef struct { Gate__982 *ptr; int64_t len; } fl_arr_Gate__982;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Gate__982) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_fn_int_DraftMaterial_str_bool_str_str__int
#define FL_TYPE_fl_fn_int_DraftMaterial_str_bool_str_str__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, DraftMaterial, fl_str, bool, fl_str, fl_str); void *ctx; } fl_fn_int_DraftMaterial_str_bool_str_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_DraftMaterial_str_bool_str_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__void
#define FL_TYPE_fl_fn_int__void
typedef struct { void (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_DraftPart__void
#define FL_TYPE_fl_fn_DraftPart__void
typedef struct { void (*fn)(void *ctx, DraftPart); void *ctx; } fl_fn_DraftPart__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_DraftPart__void) == FL_ALIGNOF(void *));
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
#ifndef FL_TYPE_fl_arr_ui_patch_Cell
#define FL_TYPE_fl_arr_ui_patch_Cell
typedef struct { ui_patch_Cell *ptr; int64_t len; } fl_arr_ui_patch_Cell;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ui_patch_Cell) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_arr_TreeShoot
#define FL_TYPE_fl_arr_TreeShoot
typedef struct { TreeShoot *ptr; int64_t len; } fl_arr_TreeShoot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TreeShoot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_ShootLeaf__void
#define FL_TYPE_fl_fn_ShootLeaf__void
typedef struct { void (*fn)(void *ctx, ShootLeaf); void *ctx; } fl_fn_ShootLeaf__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ShootLeaf__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_SprigCopy
#define FL_TYPE_fl_arr_SprigCopy
typedef struct { SprigCopy *ptr; int64_t len; } fl_arr_SprigCopy;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SprigCopy) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ShootLeaf
#define FL_TYPE_fl_arr_ShootLeaf
typedef struct { ShootLeaf *ptr; int64_t len; } fl_arr_ShootLeaf;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ShootLeaf) == FL_ALIGNOF(int64_t));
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
fl_arr_Stop__967 nemi_fdg_nav_find(fl_arr_Room rooms, fl_arr_Door__968 doors, fl_arr_Fix spot, fl_arr_Fix prices, uint64_t areas, Stop__967 from, Stop__967 to, int32_t start, int32_t end, fl_arr_Hop__969 hops, int64_t most, bool by_doors, fl_arr_Mark__970 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__972 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Stop__973 nemi_fdg_nav_find_float(fl_arr_Room rooms, fl_arr_Door__974 doors, fl_arr_Float spot, fl_arr_Float prices, uint64_t areas, Stop__973 from, Stop__973 to, int32_t start, int32_t end, fl_arr_Hop__975 hops, int64_t most, bool by_doors, fl_arr_Mark__976 marks, fl_arr_int state, int32_t turn, fl_arr_int row, fl_arr_int ways, fl_arr_Answer__978 answer);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_nav_rooms_Rect nemi_fdg_nav_rooms(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_nav_rooms_Rect nemi_fdg_nav_rooms_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int area, bool flat, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__979 nemi_fdg_nav_ways(int32_t w, int32_t d, fl_arr_int first, fl_arr_Fix y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_nav_rooms_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Way__980 nemi_fdg_nav_ways_float(int32_t w, int32_t d, fl_arr_int first, fl_arr_Float y, fl_arr_int owner, fl_fn_int_int_int_int_int_int__bool link, fl_arr_nav_rooms_Rect rooms, int32_t own);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends(fl_arr_Gate__981 gates);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_nav_bends_float(fl_arr_Gate__982 gates);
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
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_texture_half(fl_arr_u8 rgba, int32_t width, int32_t height, bool colour, bool normal);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_texture_pack(fl_arr_u8 rgba, int32_t width, int32_t height, Format format, bool colour, bool normal, bool mips, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_texture_wrap(int32_t width, int32_t height, Format format, bool colour, int32_t levels, fl_arr_u8 data, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
float nemi_fdg_texture_light(float v);
/* *out lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
int32_t nemi_fdg_model_file(ModelFormat format, fl_str file, fl_str path, fl_fn_str__void warn, fl_fn_str_bool__int picture, fl_fn_str_str__int exact, fl_fn_str__bool has, fl_fn_void__str text, fl_fn_str_bool__int decode, fl_fn_int__int width, fl_fn_int__str pixels, fl_fn_int_str__void paint, fl_fn_str_int_bool_str__int draw, fl_fn_int_str_str__void embedded, fl_fn_DraftTexture_str_str_str__int texture, fl_fn_str_int__void alias, fl_fn_int_DraftMaterial_str_bool_str_str__int dress, fl_fn_int__void index, fl_fn_str__void mesh, fl_fn_DraftPart__void part, fl_fn_int__void slot, fl_fn_DraftNode_str__void node, fl_fn_DraftMaterial_str__void material, fl_fn_str__void skin, fl_fn_DraftJoint__void joint, fl_fn_f32_str__void clip, fl_fn_DraftChannel__void channel, fl_fn_f32__void number, fl_fn_More_str__void more, fl_arr_DraftVertex *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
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
int32_t nemi_fdg_strata_same_contour(fl_arr_int a, fl_arr_int b); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
int32_t nemi_fdg_strata_audit(fl_arr_int nodes, fl_arr_int indices, fl_arr_long counts); /* 0: done; 1: an error of `fail`, see nemi_fdg_error(); 101: a runtime error */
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
void nemi_fdg_lattice_rest(Fix density, Three__950 u, fl_arr_Fix a2);
void nemi_fdg_lattice_rest_float(Float density, Three__952 u, fl_arr_Float a2);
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
Three__950 nemi_fdg_liquid_placed(fl_arr_Fix setup, fl_arr_int counts, fl_arr_Fix numbers, Three__950 world);
Three__952 nemi_fdg_liquid_placed_float(fl_arr_Float setup, fl_arr_int counts, fl_arr_Float numbers, Three__952 world);
void nemi_fdg_liquid_kept(fl_arr_Fix numbers, fl_arr_Fix places);
void nemi_fdg_liquid_kept_float(fl_arr_Float numbers, fl_arr_Float places);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_fill(fl_arr_Fix setup, fl_arr_int counts, Three__950 low, Three__950 high, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_fill_float(fl_arr_Float setup, fl_arr_int counts, Three__952 low, Three__952 high, int32_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_liquid_emit(fl_arr_Fix setup, fl_arr_int counts, Three__950 at, Three__950 speed, Fix radius, fl_arr_Fix travel);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_liquid_emit_float(fl_arr_Float setup, fl_arr_int counts, Three__952 at, Three__952 speed, Float radius, fl_arr_Float travel);
bool nemi_fdg_liquid_ground(fl_arr_int solid, fl_arr_Fix solid_at, fl_arr_Fix solid_values, Three__950 k, fl_arr_Fix a4);
bool nemi_fdg_liquid_ground_float(fl_arr_int solid, fl_arr_Float solid_at, fl_arr_Float solid_values, Three__952 k, fl_arr_Float a4);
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
Fix nemi_fdg_wind_weight(Three__950 gap, Fix radius);
Float nemi_fdg_wind_weight_float(Three__952 gap, Float radius);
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
fl_arr_Fix nemi_fdg_bank_now(fl_arr_Fix bank, fl_arr_long words, uint64_t tick, Three__950 at);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_bank_now_float(fl_arr_Float bank, fl_arr_long words, uint64_t tick, Three__952 at);
Three__950 nemi_fdg_bank_way(fl_arr_Fix bank, fl_arr_long words);
Three__952 nemi_fdg_bank_way_float(fl_arr_Float bank, fl_arr_long words);
Fix nemi_fdg_bank_inside(fl_arr_Fix bank, fl_arr_long words, Three__950 at);
Float nemi_fdg_bank_inside_float(fl_arr_Float bank, fl_arr_long words, Three__952 at);
Fix nemi_fdg_bank_wall(fl_arr_Fix bank, fl_arr_long words, uint64_t tick, Three__950 at);
Float nemi_fdg_bank_wall_float(fl_arr_Float bank, fl_arr_long words, uint64_t tick, Three__952 at);
void nemi_fdg_bank_rain(fl_arr_Fix push, fl_arr_Fix banks, fl_arr_long words, fl_arr_Fix places, uint64_t tick);
void nemi_fdg_bank_rain_float(fl_arr_Float push, fl_arr_Float banks, fl_arr_long words, fl_arr_Float places, uint64_t tick);
void nemi_fdg_bank_drift(fl_arr_Fix banks, fl_arr_long words, uint64_t tick);
void nemi_fdg_bank_drift_float(fl_arr_Float banks, fl_arr_long words, uint64_t tick);
void nemi_fdg_weather_sample(fl_arr_Fix a0, fl_arr_Fix air, int32_t kind, bool misty, fl_arr_Fix cell, Three__950 blows, fl_arr_Fix banks, fl_arr_long words, uint64_t tick, Three__950 at);
void nemi_fdg_weather_sample_float(fl_arr_Float a0, fl_arr_Float air, int32_t kind, bool misty, fl_arr_Float cell, Three__952 blows, fl_arr_Float banks, fl_arr_long words, uint64_t tick, Three__952 at);
int32_t nemi_fdg_lightning_strokes(fl_arr_Fix a0, fl_arr_u64 bits, fl_arr_Fix banks, fl_arr_long words, uint64_t seed, uint64_t tick, int64_t rate);
int32_t nemi_fdg_lightning_strokes_float(fl_arr_Float a0, fl_arr_u64 bits, fl_arr_Float banks, fl_arr_long words, uint64_t seed, uint64_t tick, int64_t rate);
bool nemi_fdg_lightning_thunder(fl_arr_Fix a0, fl_arr_long ticks, Three__950 start, Three__950 end, Three__950 ear, Fix power, Fix sound, int64_t rate);
bool nemi_fdg_lightning_thunder_float(fl_arr_Float a0, fl_arr_long ticks, Three__952 start, Three__952 end, Three__952 ear, Float power, Float sound, int64_t rate);
int32_t nemi_fdg_lightning_bolt(fl_arr_Fix a0, Three__950 start, Three__950 end, uint64_t seed);
int32_t nemi_fdg_lightning_bolt_float(fl_arr_Float a0, Three__952 start, Three__952 end, uint64_t seed);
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
Flat__971 nemi_fdg_traffic_heading(fl_arr_Fix line, fl_arr_Fix at, Fix along);
Flat__977 nemi_fdg_traffic_heading_float(fl_arr_Float line, fl_arr_Float at, Float along);
Flat__971 nemi_fdg_traffic_middle(fl_arr_Fix line, fl_arr_Fix at, Fix size, Fix along);
Flat__977 nemi_fdg_traffic_middle_float(fl_arr_Float line, fl_arr_Float at, Float size, Float along);
Flat__971 nemi_fdg_traffic_place(fl_arr_Fix line, fl_arr_Fix at, Fix size, Fix along, Fix across);
Flat__977 nemi_fdg_traffic_place_float(fl_arr_Float line, fl_arr_Float at, Float size, Float along, Float across);
Flat__971 nemi_fdg_traffic_nearest(fl_arr_Fix line, fl_arr_Fix at, Flat__971 p);
Flat__977 nemi_fdg_traffic_nearest_float(fl_arr_Float line, fl_arr_Float at, Flat__977 p);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_traffic_lane_line(fl_arr_Fix line, fl_arr_Fix at, Fix size, Fix across, Fix from, Fix to, int32_t way);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_traffic_lane_line_float(fl_arr_Float line, fl_arr_Float at, Float size, Float across, Float from, Float to, int32_t way);
bool nemi_fdg_traffic_drive(fl_arr_Fix a0, Fix steer, Fix throttle, Fix brake, Fix near, Fix yaw, Fix speed, Flat__971 from, Flat__971 to, Fix wanted);
bool nemi_fdg_traffic_drive_float(fl_arr_Float a0, Float steer, Float throttle, Float brake, Float near, Float yaw, Float speed, Flat__977 from, Flat__977 to, Float wanted);
Flat__971 nemi_fdg_traffic_pursue(Flat__971 p, fl_arr_Fix points, Fix ahead);
Flat__977 nemi_fdg_traffic_pursue_float(Flat__977 p, fl_arr_Float points, Float ahead);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Fix nemi_fdg_traffic_bend(Flat__971 a, Flat__971 b, Flat__971 c, int32_t steps);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_Float nemi_fdg_traffic_bend_float(Flat__977 a, Flat__977 b, Flat__977 c, int32_t steps);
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
void nemi_fdg_minimap_ground(fl_arr_f32 at, fl_arr_int sizes, fl_arr_u8 cells, fl_arr_u8 painted, fl_arr_int painted_sizes, fl_arr_int a5);
void nemi_fdg_minimap_fog(fl_arr_f32 at, fl_arr_int sizes, fl_arr_u8 seen, fl_arr_int pixels);
void nemi_fdg_minimap_dots(fl_arr_f32 at, fl_arr_int sizes, fl_arr_f32 places, fl_arr_int colours, fl_arr_int pixels);
void nemi_fdg_minimap_marks(fl_arr_f32 at, fl_arr_int sizes, fl_arr_f32 places, fl_arr_int colours, fl_arr_u8 rings, fl_arr_int pixels);
void nemi_fdg_minimap_frame(fl_arr_f32 at, fl_arr_int sizes, fl_arr_f32 places, bool square, fl_arr_int pixels);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_effect_read(fl_str text, fl_str place, bool exact);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_str nemi_fdg_effect_write(fl_arr_u8 effect);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_f32 nemi_fdg_fx_shape(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_int nemi_fdg_fx_shape_corners(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_fdg_keep() to keep it until nemi_fdg_thread_end() */
fl_arr_u8 nemi_fdg_fx_pictures(void);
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
bool nemi_fdg_ui_touch_begin(fl_arr_f32 rules, fl_arr_int words, fl_arr_f32 now, fl_arr_f64 times, fl_arr_f32 spots, double at);
void nemi_fdg_ui_touch_move(fl_arr_f32 rules, fl_arr_int words, fl_arr_f32 now, fl_arr_f64 times, fl_arr_f32 spots, float dx, float dy, double at, fl_arr_f32 way);
bool nemi_fdg_ui_touch_end(fl_arr_f32 rules, fl_arr_int words, fl_arr_f32 now, fl_arr_f64 times, fl_arr_f32 spots, double at);
void nemi_fdg_ui_touch_step(fl_arr_f32 rules, fl_arr_int words, fl_arr_f32 now, fl_arr_f64 times, fl_arr_f32 spots, float dt, fl_arr_f32 way);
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
fl_arr_TreeShoot nemi_fdg_tree_shoots(fl_arr_Bough branches, fl_arr_Tuft leaves, uint64_t seed, Look look, fl_str name, int32_t most, fl_fn_ShootLeaf__void give, fl_arr_int problem);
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
